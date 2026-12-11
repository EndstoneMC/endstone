---
paths:
  - "Dockerfile"
  - "docker/**"
  - "docker-compose.yml"
  - ".github/docker/**"
  - ".github/workflows/docker.yml"
  - ".github/workflows/build.yml"
  - ".dockerignore"
---

# Docker

## The two images

- The root `Dockerfile` builds from source; `docker.yml` publishes it nightly as `ghcr.io/endstonemc/endstone:nightly`. `.github/docker/Dockerfile` is the release image, built by `build.yml`'s `docker` job from the cp313 manylinux wheel downloaded into `artifacts/` (pattern `endstone-*-cp313-cp313-manylinux_*x86_64.whl`).
- Keep the runtime stage of both Dockerfiles identical: base, labels, env, user, scripts, volume, ports, healthcheck, entrypoint and cmd.
- The root builder stage runs on the manylinux image the Linux wheels build in (`rules/build.md`). It runs `pip wheel` and `scripts/repair_wheel.py`, installs the repaired wheel and runs `pytest tests`; a failing test fails the image build.
- Use `python:<version>-slim-bookworm` as the runtime base, with the `PYTHON_VERSION` build arg defaulting to `3.13`, and keep the root `Dockerfile`'s `PYTHON_TAG` equal to it in `cpNNN` form. Change the release image's base Python and the wheel glob in `build.yml` together. Build for `linux/amd64` only.
- Copy `.conanrc`, `.conan2/remotes.json`, `.conan2/profiles/default` and `conanfile.py` before `COPY . .`, so the dependency layer caches across source-only changes. Seed Conan from the `conan-cache` named build context: `FROM scratch AS conan-cache` for a local build, `conan-cache=.conan2` in `docker.yml`.
- Pass `SENTRY_AUTH_TOKEN` as the BuildKit secret `sentry-auth-token` (`RUN --mount=type=secret,id=sentry-auth-token,env=SENTRY_AUTH_TOKEN`), never as a build arg or an env line, which bakes it into the image.

## Build context

- Keep `.git`, `tests/` and every git-tracked path in the build context: setuptools-scm derives the wheel version from `.git` and, when a tracked path is ignored, sees a dirty tree and versions the wheel as a dev build; the builder runs `pytest tests`. Exclude build outputs, virtual environments and caches, server data (`bedrock_server`, `data`) and untracked local config in `.dockerignore`.

## Runtime image

- Install `gosu`, `tzdata` and `libcurl4` with `--no-install-recommends`; BDS loads `libcurl.so.4`.
- Create user and group `endstone` with uid and gid 1000 and give it `/data`. Keep `/data` as the working directory and the only `VOLUME`.
- Install `entrypoint.sh` and `healthcheck.py` from `docker/` into `/usr/local/bin`, outside `/data`, so a bind mount cannot hide them.
- Expose `19132/tcp`, `19132/udp` and `19133/udp`, run the default command as `endstone --server-folder /data --yes`, and default `PUID` and `PGID` to 1000 and `TZ` to `UTC`.
- `entrypoint.sh` remaps `endstone` to `PUID` and `PGID` with `usermod -o` and `groupmod -o`, chowns only the files in `/data` not already owned by `endstone`, then runs `exec gosu endstone "$@"`. Started as non-root, it runs `exec "$@"` unchanged.
- `healthcheck.py` is stdlib-only; `SERVER_PORT` overrides port 19132. It sends the NetherNet signaling ping, `GET /v1/join` over plain HTTP, to `127.0.0.1` and exits 0 only on a 200. Declare `HEALTHCHECK` with `--start-period=120s --interval=30s --timeout=5s --retries=5`, and keep the script's connection timeout, 4.0 s, below 5 s.

## Compose

- `docker-compose.yml` builds the root `Dockerfile` as `endstone/endstone:latest`, maps every port the image exposes, mounts `./data:/data` and passes `PUID`, `PGID` and `TZ`. Keep `stdin_open` and `tty`, so the console works under `docker attach`, and `stop_grace_period: 15s`, so BDS saves the world before it is killed.

## Publishing

- Release images go to `ghcr.io/endstonemc/endstone` and Docker Hub `endstone/endstone`, tagged `X.Y.Z` and, on a tag push, `latest`; the nightly goes to GHCR only, as `:nightly`. `build.yml` pushes images only on a tag push; a `workflow_dispatch` or branch run builds without pushing.
- `docker.yml` runs at 00:00 UTC and on dispatch, only in `EndstoneMC/endstone`, and builds only when the checked-out branch, the default ref, has a commit in the last 24 hours or the run is a dispatch.
- In `build.yml`'s `docker` job, check out only `.github/docker` and `docker` (`sparse-checkout`). Add each new directory that feeds an image to that `sparse-checkout` and to the `changes` filter in `build.yml`. Docker builds restore the Conan cache and never save it.

## Checking an image change

- Ask the user whether to build and smoke-test the image now or defer it. Build the source image with `docker build -t endstone:local .` from the repository root; it passes only when the in-build `pytest tests` passes. Build the release image by copying a cp313 manylinux wheel into `artifacts/`, running `docker build -f .github/docker/Dockerfile -t endstone:local-release .`, then deleting `artifacts/`.
- An image works when a container on a named volume (`docker run -d --name endstone-smoke -p 20262:19132/tcp -p 20262:19132/udp -v endstone-smoke:/data endstone:local`) logs `Server started.`, `docker inspect --format '{{.State.Health.Status}}'` reads `healthy`, `docker exec ... id` and `ls -ln /data` show uid and gid 1000, and `docker stop` exits 0 within the grace period. Check a Compose change the same way through `docker compose up -d` and `docker compose down`, then remove the container and volume.
