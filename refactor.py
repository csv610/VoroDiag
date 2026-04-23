#!/bin/bash

# Rename class names
grep -rl "VoronoicellNeighbor" . | xargs sed -i '' 's/VoronoicellNeighbor/VoroCellNeighbor/g'
grep -rl "VoronoicellBase" . | xargs sed -i '' 's/VoronoicellBase/VoroCellBase/g'
grep -rl "Voronoicell" . | xargs sed -i '' 's/Voronoicell/VoroCell/g'

# Rename include guard in VoroCell.hh (formerly Cell.hh)
sed -i '' 's/VOROPP_CELL_HH/VOROPP_VOROCELL_HH/g' src/VoroCell.hh

# Rename includes
grep -rl "Cell.hh" . | xargs sed -i '' 's/Cell.hh/VoroCell.hh/g'
# Handle potential lowercase cell.hh in Makefiles or elsewhere
grep -rl "cell.hh" . | xargs sed -i '' 's/cell.hh/VoroCell.hh/g'

# Rename source file references
grep -rl "Cell.cc" . | xargs sed -i '' 's/Cell.cc/VoroCell.cc/g'
# Handle potential lowercase cell.cc
grep -rl "cell.cc" . | xargs sed -i '' 's/cell.cc/VoroCell.cc/g'

# Rename object file references in Makefiles
grep -rl "Cell.o" . | xargs sed -i '' 's/Cell.o/VoroCell.o/g'

# Rename mention in comments/docs if necessary
# (Already handled by Voronoicell -> VoroCell replacement)

# Update CMakeLists.txt explicitly just in case (though grep -rl should have caught it)
sed -i '' 's/src\/Cell.cc/src\/VoroCell.cc/g' CMakeLists.txt
sed -i '' 's/src\/Cell.hh/src\/VoroCell.hh/g' CMakeLists.txt
