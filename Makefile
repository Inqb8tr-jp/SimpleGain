BUILD_DIR = ./build
#!/usr/bin/make -f
# Makefile for SimpleGain plugin

# ------------------------------------------------------------------------------
# Project name, used for binaries

NAME = SimpleGain

# ------------------------------------------------------------------------------
# Files to build

FILES_DSP = \
    SimpleGain.cpp

# ------------------------------------------------------------------------------
# Do some magic

include $(DPF_PATH)/Makefile.plugins.mk

# ------------------------------------------------------------------------------
