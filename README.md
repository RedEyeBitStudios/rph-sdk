# RPH SDK
## Description
Redona Platform Helper provides some classes that implement such platform dependent stuff. Additionally contains some commons such as necessary CMake modules.
## Structure of project
- `old_code/include` headers files with code from previous iteration of SDK
- `old_code/source` source files with code from previous iteration of SDK
- `root` is where everything lives within installation by client. This should be pointed by `RPH_SDK_PATH` environment path. 
- `source` source files with code of SDK
- `source-tests` source files of unit tests that tests SDK features

Other informations are available [on external website](https://redeyebitstudios.github.io/red-eye-bit-developer/).