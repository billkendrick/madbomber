#!/bin/bash

# Indent source

echo "Indenting C files..."
indent -nbfda -npcs -npsl -bli0 --no-tabs *.c

