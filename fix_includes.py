import os
import re

mapping = {
    "cell.hh": "Cell.hh",
    "common.hh": "Common.hh",
    "container.hh": "Container.hh",
    "unitcell.hh": "UnitCell.hh",
    "v_compute.hh": "VoroCompute.hh",
    "c_loops.hh": "CLoops.hh",
    "v_base.hh": "VoroBase.hh",
    "wall.hh": "Wall.hh",
    "pre_container.hh": "PreContainer.hh",
    "container_prd.hh": "ContainerPrd.hh",
    "plot_utils.hh": "PlotUtils.hh",
    "cell.cc": "Cell.cc",
    "common.cc": "Common.cc",
    "container.cc": "Container.cc",
    "unitcell.cc": "UnitCell.cc",
    "v_compute.cc": "VoroCompute.cc",
    "c_loops.cc": "CLoops.cc",
    "v_base.cc": "VoroBase.cc",
    "wall.cc": "Wall.cc",
    "pre_container.cc": "PreContainer.cc",
    "container_prd.cc": "ContainerPrd.cc",
    "plot_utils.cc": "PlotUtils.cc"
}

def replace_includes(content):
    # First, let's fix the corrupted ones from the previous run if any
    # (e.g., #include \x01\x02Common.hh\x03)
    # Actually, it's better to just re-run with a clean slate if possible, 
    # but I've already modified them. 
    # The corrupted ones look like #include <char><char>NewName.hh<char>
    
    # Let's just use a more robust replacement.
    for old, new in mapping.items():
        # Match #include "old" or #include <old>
        content = re.sub(f'#include\\s+([\\"<])(.*?/)?{re.escape(old)}([\\">])', 
                         f'#include \\1\\2{new}\\3', content)
        # Also fix the corrupted ones from previous run
        content = re.sub(f'#include\\s+\\x01\\x02(.*?/)?{re.escape(new)}\\x03',
                         f'#include "\\1{new}"', content) # Assuming quotes for simplicity or we can try to be smarter
    return content

directories = ['src', 'apps', 'tests', 'examples']
for d in directories:
    if not os.path.exists(d): continue
    for root, dirs, files in os.walk(d):
        for file in files:
            if file.endswith(('.cc', '.hh')):
                path = os.path.join(root, file)
                with open(path, 'r') as f:
                    content = f.read()
                new_content = replace_includes(content)
                if new_content != content:
                    print(f"Updating {path}")
                    with open(path, 'w') as f:
                        f.write(new_content)
