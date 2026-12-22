# x64 porting — typical bugs and fix patterns

Accumulated knowledge from porting from 32-bit to 64-bit. Every pattern occurred in real code.

## Pointer truncation (address cut to 32 bits)

### Pointer alignment
```cpp
// BUG: (DWORD) cuts off the upper 32 bits of the address
ptr = (type*)(((DWORD)buffer + 31) & ~31);
// FIX:
ptr = (type*)(((uintptr_t)buffer + 31) & ~(uintptr_t)31);
```
**Where it occurred:** farfacet.cpp, fastprim.cpp, superfacet.cpp, aeng.cpp, figure_globals.cpp (7 places), figure.cpp.
**Syntax variants:** `(DWORD)var`, `(SLONG)var`, `DWORD(var)`, `SLONG(var)` — search for all of them.

### Pointer in a 32-bit field
```cpp
// BUG: the pointer doesn't fit in an SLONG
packet->pos.X = (SLONG)text_ptr;
// FIX: store an offset, not a pointer
packet->pos.X = (SLONG)(text_ptr - base_buffer) + 1;  // +1 if 0 = sentinel
```
**Where it occurred:** playcuts.cpp (cutscene text in GameCoord.X).

### Callback with pointer parameters
```cpp
// BUG: an SLONG parameter truncates the pointer
typedef SLONG (*Callback)(Widget*, SLONG code, SLONG data1, SLONG data2);
widget->data[0] = (SLONG)MemAlloc(sz);
// FIX:
typedef intptr_t (*Callback)(Widget*, SLONG code, intptr_t data1, intptr_t data2);
widget->data[0] = (intptr_t)MemAlloc(sz);
```
**Where it occurred:** widget.h/cpp (WIDGET_Data callback, INPUT/LISTS/TEXTS_Data).

### PRNG seed from a pointer
```cpp
// BUG: UB, although it doesn't crash
dr = ((SLONG)pyro) + b;
// FIX: double cast
dr = ((SLONG)(uintptr_t)pyro) + b;
```
**Where it occurred:** pyro.cpp (2 places), vehicle.cpp (siren animation).

## File I/O — sizeof mismatch

### fread of structures with pointers
```cpp
// BUG: sizeof(GameKeyFrame) = 20 on x86, 36 on x64
FileRead(handle, data, sizeof(GameKeyFrame) * count);
// FIX: an on-disk structure with uint32_t instead of pointers
FileRead(handle, disk_data, sizeof(GameKeyFrame_Disk) * count);
// + element-by-element copy with a (uintptr_t) cast
```
**Where it occurred:** anim_loader.cpp (load_game_chunk, load_append_game_chunk), playcuts.cpp (CPChannel).

### Pointer relocation with a changed sizeof
```cpp
// BUG: byte-offset relocation doesn't work if the element sizeof changed
new_ptr = old_ptr + (new_base - old_base);  // wrong if sizeof(Element) differs
// FIX: index-based relocation
idx = (old_ptr - old_base) / sizeof(Element_Disk);  // old sizeof
new_ptr = &new_array[idx];
```
**Where it occurred:** anim_loader.cpp (old-format relocation for GameKeyFrame, GameFightCol).

## Sentinel -1 in pointer fields

```cpp
// BUG: -1 (0xFFFFFFFF) loaded via uint32_t → uintptr_t
// zero-extends to 0x00000000FFFFFFFF → (intptr_t) sees it as POSITIVE
if (((intptr_t)p[c0].Fight) < 0)  // DOESN'T FIRE on x64!
// FIX: sign-extend via int32_t
int32_t idx = (int32_t)(uintptr_t)p[c0].Fight;
if (idx < 0) p[c0].Fight = NULL;
```
**Where it occurred:** memory.cpp (convert_keyframe_to_pointer, convert_animlist_to_pointer, convert_fightcol_to_pointer). The most insidious bug — it crashes not on load, but on the first access to fight collision.

## Custom allocators — sizeof(FreeNode)

```cpp
// BUG: allocation granularity is smaller than sizeof the free-list node on x64
#define HEAP_QUANTISE 16  // sizeof(HEAP_Free)==16 on x86, 32 on x64
// With a 16-byte remainder: a 32-byte node is written → overflow → heap corruption
// FIX:
#define HEAP_QUANTISE (sizeof(HEAP_Free) < 16 ? 16 : sizeof(HEAP_Free))
```
**Where it occurred:** heap.cpp (HEAP_QUANTISE). The crash showed up as corruption of `NIGHT_Square.colour` → `0xFFFFFFFFFFFFFFFF` → SIGSEGV in `HEAP_give`. The most insidious type of bug — the corruption is far from the overflow point and reproduces unreliably.

## Finding the remaining bugs

Patterns to grep across all of `new_game/src/` (excluding `backend_directx6/`):
```
(SLONG)ptr, (ULONG)ptr, SLONG(ptr), ULONG(ptr)
(DWORD)ptr, (int)ptr, (unsigned)ptr
(uint32_t)ptr, (int32_t)ptr
```
For every place found, check: is it a cast of a number or of a pointer?
