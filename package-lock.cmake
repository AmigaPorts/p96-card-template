# CPM Package Lock
# This file should be committed to version control

# CPMLicenses.cmake
CPMDeclarePackage(CPMLicenses.cmake
  VERSION 0.0.4
  GITHUB_REPOSITORY TheLartians/CPMLicenses.cmake
)
# Common CMake additions for Amiga
CPMDeclarePackage(CMakeAmigaCommon
  GIT_TAG 1.0.9
  GITHUB_REPOSITORY AmigaPorts/cmake-amiga-common-library
)

# Shared Picasso96 provider ABI
CPMDeclarePackage(rtg3d.library
  GIT_TAG d8006816d7fa4473330575786729dd342226fd6a
  GITHUB_REPOSITORY AmigaPorts/rtg3d.library
  EXCLUDE_FROM_ALL YES
)
