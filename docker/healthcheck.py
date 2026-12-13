#!/usr/bin/env python3
"""Docker healthcheck for the Endstone server.

Sends a NetherNet signaling ping, ``GET /v1/join``, over HTTP to the local
server port and exits 0 only on a 200 response. Set the ``SERVER_PORT``
environment variable if the server does not listen on the default port.
"""

import http.client
import os
import sys

HOST = "127.0.0.1"
PORT = int(os.environ.get("SERVER_PORT", "19132"))
TIMEOUT = 4.0


def main() -> int:
    try:
        conn = http.client.HTTPConnection(HOST, PORT, timeout=TIMEOUT)
        try:
            conn.request("GET", "/v1/join")
            status = conn.getresponse().status
        finally:
            conn.close()
    except (OSError, http.client.HTTPException):
        return 1
    return 0 if status == 200 else 1


if __name__ == "__main__":
    sys.exit(main())
