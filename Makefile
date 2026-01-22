# Makefile - makefile for Pressure Monitor Application
# 
# Copyright (c) 1984, 1996-1997, 2026 Wind River Systems, Inc. 
# 
# The right to copy, distribute, modify, or otherwise make use 
# of this software may be licensed only pursuant to the terms 
# of an applicable Wind River license agreement. 
#

# modification history
# --------------------
# 2024-06-10  jeevan  created
# DESCRIPTION
# This is the makefile for Pressure Monitor Application

#set compiler
CC = gcc

# set compiler flags
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -Iinclude

# set target executable and source files
TARGET = build/pressure_monitor
SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c, build/%.o, $(SRCS))

# build rules
all: $(TARGET)
$(TARGET): $(OBJS)
	@$(CC) $(CFLAGS) -o $@ $^
	@echo "Build successful: $(TARGET) created."

# compile source files to object files
build/%.o: src/%.c | build
	@$(CC) $(CFLAGS) -c $< -o $@
	@echo "Compiled $< successfully."

# create build directory if it doesn't exist
build:
	@mkdir -p build
	@echo "Created build directory."

# clean up build artifacts
clean:
	@echo "Cleaning up..."
	@rm -rf $(OBJS) $(TARGET) build
	@echo "Clean up complete."

