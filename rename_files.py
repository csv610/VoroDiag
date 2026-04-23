import os

renames = {
    "src/container.cc": "src/Container.cc",
    "src/container.hh": "src/Container.hh",
    "src/unitcell.cc": "src/UnitCell.cc",
    "src/unitcell.hh": "src/UnitCell.hh",
    "src/wall.cc": "src/Wall.cc",
    "src/wall.hh": "src/Wall.hh",
    "src/pre_container.cc": "src/PreContainer.cc",
    "src/pre_container.hh": "src/PreContainer.hh",
}

for old, new in renames.items():
    if os.path.exists(old):
        os.rename(old, new)
        print(f"Renamed {old} to {new}")
    else:
        print(f"Skipped {old} (not found)")
