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

include ../../Makefile.plugins.mk

# ------------------------------------------------------------------------------
# --------------------------------------------------------------
# Enable all possible plugin types

TARGETS += jack
TARGETS += lv2_dsp
TARGETS += vst2
TARGETS += vst3

all: $(TARGETS)

