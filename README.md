# cpp-linked-list-serializer
A lightweight C++17 utility that serializes and deserializes a doubly linked list with arbitrary (`rand`) pointers into a compact, cross-platform binary format. It reads a simple text input, resolves all pointer relationships into stable logical indices, and writes them to a binary file—preserving the exact structure, UTF-8 strings, and edge cases across different runs and systems.

- Max nodes: 10⁶
- Max `data` length: 1000 chars
