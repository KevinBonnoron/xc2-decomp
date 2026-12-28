"""Give the sort of the clustered loads of clang 3.9.1 the order of a Visual C++ build, in the official binary (decision 66 of docs/decisions.md).

BaseMemOpClusterMutation::clusterNeighboringMemOps (LLVM 3.9.1, MachineScheduler.cpp:1411) sorts the loads and stores of a region with std::sort, by base
register and offset only. In the official binary that call is std::__introsort_loop<MemOpInfo *> (0x111a9e0) followed by an inlined insertion sort, which
leaves a sorted list as it is. The body of that function and of std::__adjust_heap<MemOpInfo> (0x111ad30), which only it calls, is replaced by the msvcSort
of msvc-load-clustering.cpp, which sorts the whole list; nothing else changes.

Usage: msvc-load-clustering.py CLANG OBJECT
OBJECT is msvc-load-clustering.cpp compiled with -ffreestanding -fPIC and no call, table or unwind information (see flake.nix).
"""
import hashlib
import struct
import sys

IMAGE_BASE = 0x400000
START, END = 0x111A9E0, 0x111AE90
# SHA-256 of the two functions of the official binary, with the padding behind them.
ORIGINAL = "0ddb9b8adea78bb30edbf9d64e55e56260bf27bf0066e017ce1578cac5f6c7f7"
# The only call: mov rdi,rbp; mov rsi,r15; call 0x111a9e0, then the compare of the final insertion sort.
CALL_ADDRESS, CALL = 0x111A140, bytes.fromhex("4889ef4c89fee8950800004881fb81010000")
SHT_SYMTAB, SHT_RELA, SHT_NOTE, SHT_REL, SHF_ALLOC = 2, 4, 7, 9, 2


def fail(message):
    sys.exit(f"msvc-load-clustering: {message}")


def sort_code(path):
    """The bytes of the .text section of an object which holds msvcSort alone."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:6] != b"\x7fELF\x02\x01":
        fail(f"{path} is not a 64-bit little-endian ELF object")
    table, = struct.unpack_from("<Q", data, 0x28)
    entry_size, count, names_index = struct.unpack_from("<HHH", data, 0x3A)
    sections = [struct.unpack_from("<IIQQQQIIQQ", data, table + i * entry_size) for i in range(count)]

    def string(section, offset):
        start = sections[section][4] + offset
        return data[start:data.index(b"\0", start)].decode()

    names = [string(names_index, s[0]) for s in sections]
    if ".text" not in names:
        fail(f"{path} has no .text section")
    text = names.index(".text")
    for name, section in zip(names, sections):
        _, kind, flags, _, _, size = section[:6]
        if size and flags & SHF_ALLOC and kind != SHT_NOTE and name != ".text":
            fail(f"{path}: the code needs the section {name}")
        if size and kind in (SHT_RELA, SHT_REL) and section[7] == text:
            fail(f"{path}: the code has relocations")
    for section in sections:
        if section[1] != SHT_SYMTAB:
            continue
        for at in range(section[4], section[4] + section[5], section[9]):
            name, _, _, index, value, _ = struct.unpack_from("<IBBHQQ", data, at)
            if index == text and string(section[6], name) == "msvcSort" and value == 0:
                return data[sections[text][4]:sections[text][4] + sections[text][5]]
    fail(f"{path}: msvcSort is not at the start of .text")


def main():
    clang, obj = sys.argv[1:3]
    code = sort_code(obj)
    if len(code) > END - START:
        fail(f"the sort has {len(code)} bytes, the room is {END - START}")
    with open(clang, "rb") as f:
        data = bytearray(f.read())
    start, end, call = START - IMAGE_BASE, END - IMAGE_BASE, CALL_ADDRESS - IMAGE_BASE
    if hashlib.sha256(data[start:end]).hexdigest() != ORIGINAL or data[call:call + len(CALL)] != CALL:
        fail(f"{clang}: the sort of the official clang 3.9.1 is not at {START:#x}")
    data[start:end] = code + b"\xcc" * (end - start - len(code))
    with open(clang, "wb") as f:
        f.write(data)


if __name__ == "__main__":
    main()
