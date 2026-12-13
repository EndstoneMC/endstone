import functools
import logging
import platform
import sys
import time

import click
import colorlog

from endstone._version import __version__

handler = colorlog.StreamHandler()
handler.setFormatter(
    colorlog.ColoredFormatter(
        fmt="%(log_color)s[%(asctime)s %(levelname)s]: %(message)s",
        datefmt="%H:%M:%S",
        reset=True,
        log_colors={
            "DEBUG": "cyan",
            "INFO": "reset",
            "WARNING": "bold_yellow",
            "ERROR": "bold_red",
            "CRITICAL": "bold,bg_red",
        },
    )
)
logging.basicConfig(level=logging.INFO, handlers=[handler])
logger = logging.getLogger(__name__)

__all__ = ["main"]


def catch_exceptions(func):
    """Decorator to catch and log exceptions."""

    @functools.wraps(func)
    def wrapper(*args, **kwargs):
        try:
            return func(*args, **kwargs)
        except Exception as e:
            logger.exception(e)
            sys.exit(-1)

    return wrapper


@click.group(invoke_without_command=True, help="Starts an endstone server.")
@click.option(
    "-s",
    "--server-folder",
    default="bedrock_server",
    help="Specify the folder for the bedrock server. Defaults to 'bedrock_server'.",
)
@click.option(
    "-y",
    "--no-confirm",
    "--yes",
    default=False,
    is_flag=True,
    show_default=True,
    help="Assume yes as answer to all prompts",
)
@click.option(
    "-r",
    "--remote",
    default="https://raw.githubusercontent.com/EndstoneMC/bedrock-server-data/v2",
    help="The remote URL to retrieve bedrock server data from.",
)
@click.option(
    "-i",
    "--interactive/--no-interactive",
    default=True,
    help="Enable the interactive console (default: enabled). Use --no-interactive to disable.",
)
@click.version_option(__version__)
@click.pass_context
@catch_exceptions
def main(ctx, server_folder: str, no_confirm: bool, remote: str, interactive: bool) -> None:
    if ctx.invoked_subcommand is not None:
        return

    system = platform.system()
    if system == "Windows":
        from .windows import WindowsBootstrap

        cls = WindowsBootstrap

    elif system == "Linux":
        from .linux import LinuxBootstrap

        cls = LinuxBootstrap
    else:
        raise NotImplementedError(f"{system} is not supported.")

    bootstrap = cls(server_folder=server_folder, no_confirm=no_confirm, remote=remote, interactive=interactive)
    restart_marker = bootstrap.server_path / ".endstone_restart"

    while True:
        exit_code = bootstrap.run()

        if restart_marker.exists():
            try:
                timestamp = float(restart_marker.read_text().strip())
                elapsed = time.time() - timestamp
                if elapsed < 60:
                    restart_marker.unlink()
                    logger.info("Server is restarting...")
                    continue
            except (ValueError, OSError):
                pass
            restart_marker.unlink(missing_ok=True)

        if exit_code != 0:
            logger.error(f"Server exited with non-zero code {exit_code}.")
            time.sleep(2)

        sys.exit(exit_code)
