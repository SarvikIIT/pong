# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION ${CMAKE_VERSION}) # this file comes with cmake

# If CMAKE_DISABLE_SOURCE_CHANGES is set to true and the source directory is an
# existing directory in our source tree, calling file(MAKE_DIRECTORY) on it
# would cause a fatal error, even though it would be a no-op.
if(NOT EXISTS "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-src")
  file(MAKE_DIRECTORY "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-src")
endif()
file(MAKE_DIRECTORY
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-build"
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix"
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/tmp"
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp"
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/src"
  "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "C:/Users/sarvi/OneDrive/Desktop/Quant/Pong/out/build/x64-debug/_deps/sfml-subbuild/sfml-populate-prefix/src/sfml-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
