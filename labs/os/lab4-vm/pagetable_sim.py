#!/usr/bin/env python3
"""Lab 4 Part A: 2-level page table walk simulator (skeleton).

VA layout (16 bit):  [15:12] PD index | [11:8] PT index | [7:0] offset
PDE/PTE format (1 byte): bit7 = valid, bits 6:0 = physical page number.

Usage:
    python3 pagetable_sim.py <memdump-file> <vaddr> [<vaddr> ...]

Output, one line per address, EXACTLY:
    0x0011 -> 0x6011
    0x0123 -> fault(pte)
    0xf000 -> fault(pde)
"""

import sys


def load_memdump(path):
    """Parse the memdump file.

    Format:
        PDBR <page-number>
        <page>:<index>=<value>       (sparse; everything else is 0x00)

    Returns (pdbr, mem) where mem maps (page, index) -> byte value.
    """
    pdbr = None
    mem = {}
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            # TODO: parse "PDBR <n>" and "page:index=value" lines.
            # Values may be decimal or 0x-prefixed hex: int(s, 0) handles both.
            raise NotImplementedError("parse me")
    return pdbr, mem


def translate(pdbr, mem, va):
    """Walk the page table for one 16-bit virtual address.

    Returns one of:
        ("ok", physical_address)
        ("fault(pde)", None)
        ("fault(pte)", None)
    """
    # TODO:
    #   pd_index = (va >> 12) & 0xF
    #   pt_index = (va >> 8) & 0xF
    #   offset   = va & 0xFF
    #   pde = mem.get((pdbr, pd_index), 0)
    #   ... check valid bit (0x80), then fetch the PTE, then build the PA.
    raise NotImplementedError("translate me")


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)
    pdbr, mem = load_memdump(sys.argv[1])
    for arg in sys.argv[2:]:
        va = int(arg, 16)
        status, pa = translate(pdbr, mem, va)
        if status == "ok":
            print(f"0x{va:04x} -> 0x{pa:04x}")
        else:
            print(f"0x{va:04x} -> {status}")


if __name__ == "__main__":
    main()
