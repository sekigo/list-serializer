# Doubly-linked list serializer

Reads a doubly-linked list with random pointers from a text file (`inlet.in`),
then serializes it to a binary file (`outlet.out`).

## Build

```bash
cmake -B build && cmake --build build
```

## Run

Place `inlet.in` next to the binary and run:

```bash
./build/list_serializer
```

## Input format (`inlet.in`)

One node per line:

```
<data>;<rand_index>
```

- `data` — arbitrary UTF-8 string (may contain `;`)
- `rand_index` — 0-based index of the `rand` node, or `-1` for `nullptr`

Example:

```
apple;2
banana;-1
carrot;1
```

## Binary format (`outlet.out`)

| Field | Type | Description |
|-------|------|-------------|
| N | uint32 | node count |
| data_len | uint32 | byte length of `data` |
| data | N bytes | UTF-8 string |
| rand_idx | int32 | 0-based index or -1 |

The N records follow sequentially in list order (head first).
`prev`/`next` links are implicit from record order.
