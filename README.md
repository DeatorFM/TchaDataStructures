# Teachart Data Structures
Small C++ library with different realisations for a dynamic 2D array.  These array structures are suitable for a C++ version of the Teachart table model. They can be dynamically resized and can be compiled with or without seperate storage for horizontal or vertical header information (see instructions below).

Since they are made to be used together with a view that is repainted regularly the array structured are optimised for fast access so that the items can be iterated fast while adding and deleting items can be an expensive operation. 

## Modules
- **contiguous_struct.hpp** : Has classes that store items in a contiguous one-dimensional array . Row and column number are separate and are used to calculate the position in the array.
- **tree_struct.hpp**: Class that seperate the table structure in different levels. The items are stored in a separate column array representing the columns. To access a single item the column array needs to be accessed first but columns and items inside the columns are stored contiguously to ensure fast access. These classes have slower access times but adding and deleting isn't as expensive as the contiguous array structures.
- **shared_struct.hpp**: Provides HeaderDataItem that is used by both array classes for representing header information and Trindex to store index of both table and cell. 

## Lazy Structures
- Both **contiguous_struct.hpp** and **tree_struct.hpp** have "lazy" versions that only add items if changed by the user to minimize. These variants are created to quickly append rows and columns without the need to reallocate or shift items in the memory.

## Tests
This library provides simple tests to check if the classes are working without any external test library. Include all header files and tests.cpp and add `-DHORIZONTAL_HEADER` and `-DVERTICAL_HEADER` as compiler arguments. The Makefile is already set up for MSVC.