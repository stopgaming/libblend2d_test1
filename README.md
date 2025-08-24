msys2 mingw64 env

CMakeLists.txt for overwrite:
```
if (NOT DEFINED BLEND2D_STATIC)
  set(BLEND2D_STATIC TRUE)
endif()
```

```cmake -G Ninja```

```ninja all```

place libblend2d.a here

lib inc path in .bat:
```C:\prog\blend2d\blend2d-0.12.0-all\blend2d\src```
