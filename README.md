
# Barcode Generator

## Overview
A barcode generation tool supporting multiple formats with visual ASCII output.

## Supported Formats
- EAN-13 (European Article Number)
- Code 39 (Alphanumeric)
- UPC-A (Universal Product Code)

## Features
- Generate EAN-13 with check digit
- Code 39 alphanumeric support
- UPC-A format
- ASCII art visualization
- Check digit calculation

## Build Instructions
```bash
g++ -std=c++11 barcode_gen.cpp -o barcode
./barcode
