"""Reads the section headers and symbols of a little-endian ELF32 object with struct (the build's per-object tools;
importing pyelftools costs more than their work)."""
import struct

SHN_UNDEF, SHN_ABS, SHN_COMMON = 0, 0xFFF1, 0xFFF2


class Symbol:
    __slots__ = ("index", "name", "value", "size", "info", "shndx")

    def __init__(self, index, name, value, size, info, shndx):
        self.index, self.name, self.value, self.size, self.info, self.shndx = index, name, value, size, info, shndx


class Section:
    __slots__ = ("name", "type", "flags", "offset", "size", "link", "info", "entsize")

    def __init__(self, name, h):
        self.name = name
        self.type, self.flags, self.offset, self.size, self.link, self.info, self.entsize = (
            h[1], h[2], h[4], h[5], h[6], h[7], h[9])


class Elf:
    def __init__(self, data):
        self.data = data
        shoff, = struct.unpack_from("<I", data, 32)
        entsize, count, shstrndx = struct.unpack_from("<HHH", data, 46)
        heads = [struct.unpack_from("<10I", data, shoff + i * entsize) for i in range(count)]
        names = heads[shstrndx][4] if count else 0
        self.sections = [Section(self.string(names, h[0]), h) for h in heads]

    def string(self, at, off):
        end = self.data.index(b"\0", at + off)
        return bytes(self.data[at + off:end]).decode("latin-1")

    def section(self, name):
        return next((s for s in self.sections if s.name == name), None)

    def symbols(self, symtab):
        """(index, name, value, st_info, st_shndx) of each symbol in SYMTAB."""
        strs = self.sections[symtab.link].offset
        for i in range(symtab.size // symtab.entsize):
            name, value, _, info, _, shndx = struct.unpack_from("<IIIBBH", self.data, symtab.offset + i * symtab.entsize)
            yield i, self.string(strs, name), value, info, shndx

    def symbol_list(self, symtab):
        """A Symbol, with its size, for each symbol in SYMTAB."""
        strs = self.sections[symtab.link].offset
        out = []
        for i in range(symtab.size // symtab.entsize):
            name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", self.data, symtab.offset + i * symtab.entsize)
            out.append(Symbol(i, self.string(strs, name), value, size, info, shndx))
        return out
