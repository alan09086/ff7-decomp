#!/usr/bin/env python3
# shot_lit.py <png> [min]: the share of pixels brighter than 16 (grey levels) in a native screenshot, and exit 1
# when it is under min (default 0.25). Added 2026-10-27: from 2026-10-19 every native check's field shot was a black
# frame (the opening field waited for its movie behind an instant-black fade), and the checks passed because they
# looked only at the battle. A drawn field measures about 0.75, a text box on black about 0.03, a black frame 0.
import sys

from PIL import Image

path = sys.argv[1]
least = float(sys.argv[2]) if len(sys.argv) > 2 else 0.25
hist = Image.open(path).convert("L").histogram()
lit = sum(hist[17:]) / sum(hist)
print(f"{lit:.3f}")
sys.exit(0 if lit >= least else 1)
