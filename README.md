# RASTERIZER

Rasterization is one of the core techniques of computer graphics along with ray tracing.
This repository contains a rasterizer implementation with the following features:
- JSON file parsing
- PPM format output
- Modelling transformations
- Viewing transformations
- Backface culling
- Frustum (viewing volume) culling
- Line clipping (Liang-Barsky algorithm)
- Line rasterization (Midpoint algorithm)
- Triangle rasterization (Barycentric coordinates based algorithm)
- SuperSampling Anti-Aliasing (optional)

**To activate SuperSampling, find SSAA_ON flag on main and make it true, default is false.**

**SuperSampling scale factor is also adjustable with SSAA_SCALE key on main. Note that to reach SSAA 4X, the key should be assigned with 2.**

## Supported Scene File Format

It can be used with JSON scene files. The following keys are supported and handled:
- Scene: backgroundColor, culling_enabled, (the following keywords, also)
- Cameras: id, type, position, gaze, up, imagePlane, outputName
- Vertices: id, position, color
- Translations: id, value
- Scalings: id, value
- Rotations: id, angle, axis
- Meshes: id, triangles (with 3 vertices, each)
- Instances: id, meshId, type, transformations
  	
## Compilation

**Windows/Linux/MAC:**
   
    1. Make sure "GCC" is installed.
    2. Use "make"

## Samples

**Input Samples :** `inputs/`

**Output Samples:** `outputs/`

**This project is implemented for METU-CENG477(Computer Graphics) course assignment.**
