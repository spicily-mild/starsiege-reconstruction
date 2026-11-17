"""Minimal bit reader matching the game's BitStream: bits are taken LSB-first from each byte.
Independent implementation for analysis."""
import struct
class Bits:
    def __init__(self, data):
        self.d = data; self.pos = 0; self.max = len(data) * 8
    def flag(self):
        if self.pos >= self.max: raise EOFError(self.pos)
        b = (self.d[self.pos >> 3] >> (self.pos & 7)) & 1; self.pos += 1; return bool(b)
    def int(self, n):
        v = 0
        for i in range(n):
            if self.flag(): v |= 1 << i
        return v
    def sint(self, n):  # sign flag then magnitude (n-1 bits)
        neg = self.flag(); m = self.int(n - 1); return -m if neg else m
    def f32(self):
        return struct.unpack('<f', struct.pack('<I', self.int(32)))[0]
    def bytes(self, n):
        return bytes(self.int(8) for _ in range(n))
    def left(self): return self.max - self.pos
