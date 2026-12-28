import zlib

from bedrock_protocol import PacketCompressionAlgorithm

NO_COMPRESSION_HEADER = 255
PACKET_ID_MASK = 0x3FF


def write_varint(value):
    out = bytearray()
    while value >= 0x80:
        out.append((value & 0x7F) | 0x80)
        value >>= 7
    out.append(value)
    return bytes(out)


def read_varint(buffer, offset):
    value = 0
    shift = 0
    while True:
        byte = buffer[offset]
        offset += 1
        value |= (byte & 0x7F) << shift
        if not byte & 0x80:
            return value, offset
        shift += 7


class Framer:
    def __init__(self):
        self.compression_ready = False
        self.compression_algorithm = PacketCompressionAlgorithm.ZLIB
        self.compression_threshold = 0

    def update_compressor_settings(self, packet):
        self.compression_algorithm = PacketCompressionAlgorithm(packet.compression_algorithm)
        self.compression_threshold = packet.compression_threshold
        self.compression_ready = True

    def encode(self, packets):
        frames = []
        for packet_id, body in packets:
            packet = write_varint(packet_id) + body
            frames.append(write_varint(len(packet)) + packet)
        batch = b"".join(frames)
        if not self.compression_ready:
            return batch
        if len(batch) > self.compression_threshold and self.compression_algorithm == PacketCompressionAlgorithm.ZLIB:
            compressor = zlib.compressobj(wbits=-15)
            return bytes([PacketCompressionAlgorithm.ZLIB]) + compressor.compress(batch) + compressor.flush()
        return bytes([NO_COMPRESSION_HEADER]) + batch

    def decode(self, buffer):
        batch = self._decompress(buffer[0], buffer[1:]) if self.compression_ready else buffer
        packets = []
        offset = 0
        while offset < len(batch):
            try:
                length, offset = read_varint(batch, offset)
                header, body_offset = read_varint(batch[offset : offset + length], 0)
            except IndexError as error:
                raise ValueError(
                    f"malformed batch, compression ready {self.compression_ready}: {buffer.hex()}"
                ) from error
            packets.append((header & PACKET_ID_MASK, bytes(batch[offset + body_offset : offset + length])))
            offset += length
        return packets

    @staticmethod
    def _decompress(algorithm, data):
        if algorithm == NO_COMPRESSION_HEADER:
            return data
        if algorithm == PacketCompressionAlgorithm.ZLIB:
            return zlib.decompress(data, wbits=-15)
        raise ValueError(f"unsupported compression algorithm {algorithm}")
