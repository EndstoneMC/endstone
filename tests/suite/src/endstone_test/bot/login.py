import base64
import json
import struct
import time
import uuid

import nethernet
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature

SELF_SIGNED_AUTHENTICATION_TYPE = 2
MULTIPLAYER_AUDIENCE = "api://auth-minecraft-services/multiplayer"
TOKEN_LIFETIME_SECONDS = 31536000
DEVICE_MODEL = "Endstone"
UNKNOWN_BUILD_PLATFORM = -1
PLATFORM_TYPE = 1
MOUSE_INPUT_MODE = 1
GUI_SCALE = -1
LANGUAGE_CODE = "en_GB"
SKIN_SIZE = 64
SKIN_ID = "endstone-bot-skin"
SKIN_RESOURCE_PATCH = b'{"geometry":{"default":"geometry.humanoid.custom"}}'
SKIN_GEOMETRY_ENGINE_VERSION = b"1.14.0"
SKIN_COLOR = "#ffb37b62"
SKIN_PIXEL = bytes([0x80, 0x80, 0x80, 0xFF])


def _base64(data):
    return base64.b64encode(data).decode()


def _base64url(data):
    return base64.urlsafe_b64encode(data).rstrip(b"=").decode()


def _sign_jwt(private_key, public_key_text, claims):
    header = {"alg": "ES384", "x5u": public_key_text}
    signing_input = ".".join(_base64url(json.dumps(part, separators=(",", ":")).encode()) for part in (header, claims))
    r, s = decode_dss_signature(private_key.sign(signing_input.encode(), ec.ECDSA(hashes.SHA384())))
    signature = r.to_bytes(48, "big") + s.to_bytes(48, "big")
    return f"{signing_input}.{_base64url(signature)}"


class Login:
    def __init__(self, name, server_address, game_version):
        self.name = name
        self.server_address = server_address
        self.game_version = game_version
        self.player_uuid = str(uuid.uuid4())
        self.device_id = str(uuid.uuid4())
        self.private_key = ec.generate_private_key(ec.SECP384R1())
        der = self.private_key.public_key().public_bytes(
            serialization.Encoding.DER, serialization.PublicFormat.SubjectPublicKeyInfo
        )
        self.public_key = _base64(der)
        self.token = self._create_token()

    def create_connection_request(self):
        return self._length_prefixed(self._create_auth_json()) + self._length_prefixed(self._create_client_data())

    def create_signer(self):
        return nethernet.PlayerSigner(self.token, self.private_key)

    def _create_auth_json(self):
        return json.dumps({"Token": self.token, "AuthenticationType": SELF_SIGNED_AUTHENTICATION_TYPE}).encode()

    def _create_token(self):
        return _sign_jwt(
            self.private_key,
            self.public_key,
            {
                "xid": "",
                "mid": "",
                "nid": "",
                "pid": "",
                "xname": self.name,
                "nname": "",
                "pname": "",
                "exp": int(time.time()) + TOKEN_LIFETIME_SECONDS,
                "cpk": self.public_key,
                "aud": MULTIPLAYER_AUDIENCE,
                "leguuid": self.player_uuid,
            },
        )

    def _create_client_data(self):
        claims = {
            "SelfSignedId": self.player_uuid,
            "ServerAddress": self.server_address,
            "ClientRandomId": int.from_bytes(uuid.uuid4().bytes[:8], "big") >> 1,
            **self._skin_claims(),
            "ClientIsEditorCapable": True,
            "ClientEditorConnectionIntent": 0,
            "GameVersion": self.game_version,
            "DeviceModel": DEVICE_MODEL,
            "DeviceOS": UNKNOWN_BUILD_PLATFORM,
            "DefaultInputMode": MOUSE_INPUT_MODE,
            "CurrentInputMode": MOUSE_INPUT_MODE,
            "GuiScale": GUI_SCALE,
            "LanguageCode": LANGUAGE_CODE,
            "ThirdPartyName": self.name,
            "PlatformOnlineId": "",
            "PlatformOfflineId": "",
            "PlatformType": PLATFORM_TYPE,
            "DeviceId": self.device_id,
            "CompatibleWithClientSideChunkGen": False,
            "MemoryTier": 0,
            "MaxViewDistance": 0,
            "GraphicsMode": 1,
            "UIProfile": 0,
            "FilterProfanity": False,
        }
        return _sign_jwt(self.private_key, self.public_key, claims).encode()

    @staticmethod
    def _skin_claims():
        return {
            "SkinId": SKIN_ID,
            "SkinData": _base64(SKIN_PIXEL * SKIN_SIZE * SKIN_SIZE),
            "SkinImageWidth": SKIN_SIZE,
            "SkinImageHeight": SKIN_SIZE,
            "CapeData": "",
            "CapeImageWidth": 0,
            "CapeImageHeight": 0,
            "SkinResourcePatch": _base64(SKIN_RESOURCE_PATCH),
            "SkinGeometryData": "",
            "SkinGeometryDataEngineVersion": _base64(SKIN_GEOMETRY_ENGINE_VERSION),
            "SkinAnimationData": "",
            "AnimatedImageData": [],
            "ArmSize": "wide",
            "SkinColor": SKIN_COLOR,
            "PersonaPieces": [],
            "PieceTintColors": [],
            "TrustedSkin": False,
            "PremiumSkin": False,
            "PersonaSkin": False,
            "OverrideSkin": False,
            "CapeOnClassicSkin": False,
            "CapeId": "",
            "ProfileHash": "",
        }

    @staticmethod
    def _length_prefixed(data):
        return struct.pack("<I", len(data)) + data
