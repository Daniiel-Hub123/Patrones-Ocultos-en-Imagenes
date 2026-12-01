ifeq ($(OS),Windows_NT)
# Compilador y bibliotecas de la misma instalacion de OpenCV.
SHELL := C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
.SHELLFLAGS := -NoProfile -NonInteractive -Command
OPENCV_ROOT := C:/msys64/ucrt64
CXX := $(OPENCV_ROOT)/bin/g++.exe
CPPFLAGS := -isystem "$(OPENCV_ROOT)/include/opencv5"
LDLIBS := -L"$(OPENCV_ROOT)/lib" -lopencv_highgui -lopencv_imgcodecs -lopencv_imgproc -lopencv_core
WIN_ENV = $$env:Path = '$(OPENCV_ROOT)/bin;' + $$env:Path;
CALL := &
EXIT_CODE = ; exit $$LASTEXITCODE
export MSYS2_ARG_CONV_EXCL := *
else
CXX := g++
OPENCV := opencv5
CPPFLAGS := $(shell pkg-config --cflags $(OPENCV))
LDLIBS := $(shell pkg-config --libs $(OPENCV))
endif

CXXFLAGS := -std=c++17 -Wall -Wextra -Wno-unused-parameter -g
TARGET := vision.exe
SOURCES := Principal.cpp

.PHONY: all run prueba clean

all: $(TARGET)

$(TARGET): $(SOURCES) Makefile
	$(WIN_ENV) $(CALL) "$(CXX)" $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o "$@" $(LDLIBS) $(EXIT_CODE)

run: $(TARGET)
	$(WIN_ENV) $(CALL) "./$(TARGET)" $(EXIT_CODE)

prueba:
	$(MAKE) run SOURCES=Prueba.cpp TARGET=vision_prueba.exe

clean:
ifeq ($(OS),Windows_NT)
	Remove-Item -LiteralPath "$(TARGET)" -Force -ErrorAction SilentlyContinue
else
	$(RM) $(TARGET)
endif
