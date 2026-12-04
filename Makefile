# Build and run Kitdle from a terminal. This calls MSBuild, so it builds exactly
# what Visual Studio builds from Kitdle.sln - the project settings live there.
#
#   make               build Debug
#   make release       build Release
#   make run           build Debug, then start the game
#   make run-release   build Release, then start the game
#   make clean         delete build output
#
# Needs GNU Make and Visual Studio 2022 with the C++ workload.

VSWHERE := C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe

# Find MSBuild automatically. Override with: make MSBUILD="path\to\MSBuild.exe"
ifndef MSBUILD
MSBUILD := $(strip $(shell "$(VSWHERE)" -latest -requires Microsoft.Component.MSBuild -find "MSBuild\**\Bin\MSBuild.exe"))
endif
ifeq ($(MSBUILD),)
$(error Could not find MSBuild - install Visual Studio 2022 with "Desktop development with C++")
endif

MSBUILD_FLAGS := -m -nologo -v:minimal -p:Platform=x64

.PHONY: all debug release run run-release clean

all: debug

debug:
	"$(MSBUILD)" Kitdle.sln $(MSBUILD_FLAGS) -p:Configuration=Debug

release:
	"$(MSBUILD)" Kitdle.sln $(MSBUILD_FLAGS) -p:Configuration=Release

run: debug
	bin/Debug/Kitdle.exe

run-release: release
	bin/Release/Kitdle.exe

clean:
	"$(MSBUILD)" Kitdle.sln $(MSBUILD_FLAGS) -t:Clean -p:Configuration=Debug
	"$(MSBUILD)" Kitdle.sln $(MSBUILD_FLAGS) -t:Clean -p:Configuration=Release
