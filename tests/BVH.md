# Compressed BVH8

miniRT uses AVX2 to test up to eight child bounding boxes at once. The renderer, benchmark and tests all use the same 104-byte node layout.

## Build and run

Run these commands from the repository root on an AVX2-capable machine. The renderer and benchmark require an X display.

```sh
make -j8
make test-bvh
make bench
./miniRT Maps/box.rt
./bench_minirt Maps/box.rt
./bench_minirt Maps/box.rt --scatter
```

The regression test checks that decoded bounds enclose the original boxes, compares individual sphere hits against brute force, and checks distance limits and object movement.

## How traversal works

The builder uses the surface area heuristic to split object ranges. It packs three levels of binary splits into one node. Singleton ranges become object references directly in the parent. A mask marks the occupied lanes.

| Node field | Bytes |
| --- | ---: |
| Three float origins | 12 |
| Three 16-bit grid steps | 6 |
| Active lane mask | 2 |
| Eight sets of six 8-bit bounds | 48 |
| Eight child references | 32 |
| Parent index | 4 |
| **Total** | **104** |

For each axis the builder chooses a grid step, rounds it up and checks the decoded endpoints. It expands bounds outward when needed so rounding cannot exclude geometry. Traversal decodes each coordinate as `origin + step * coordinate`.

A ray with one intersected child goes straight to that child. With multiple hits, traversal pushes the farthest first so the closest is processed next. It skips pending entries beyond the closest known hit. When an object moves, the renderer uses parent links to rebuild the grids along the path to the root.

## Benchmark results

Each run times ray setup and closest-hit queries for one million deterministic rays. Parsing, tree construction, random input generation and shading are excluded. The standard test samples directions from the first camera. The `--scatter` test starts rays one world unit above randomly selected object bounds, centered in X and Z, to exercise different parts of the tree.

These are medians of three runs on an Intel Core Ultra 7 255H with GCC 15.2 and `-Ofast -mavx2 -ffp-contract=off`.

| Scene or ray origin | Time per million rays |
| --- | ---: |
| Box | 211.1 ms |
| Angel | 64.3 ms |
| Saturn | 30.2 ms |
| Saturn 10M, camera at (330, 26, -1100) | 424.1 ms |
| Saturn 10M, camera at (900, 0, 0) | 421.2 ms |
| Saturn 10M, scattered | 1689.8 ms |

The external Saturn 10M scene took 1.917 seconds to build at the first camera position. Its 3,179,467 active nodes occupied 330.7 MB. The builder reserved 594.3 MB for node storage, including unused slots in the ranges assigned to parallel workers.
