# Changelog

## [6.0.21] 2026-12-08

### Added

- Test class and tests for python/C++ reference counters bindings
- aims.rc_ptr() function supports type search to find a correct C++ rc_ptr type matching the object to wrap
- allow to read .npy tables with a .minf metadata file, in order to read tham as buckets, or textures.
- Basic (and probably still incomplete) support for .trx tractography format
- C++/Python new functions carto::isSammeHeader() and carto::isSameVolume()

### Changed

- Bundles readers have been reworked and support modularized readers
- Volume operator == (in both C++ and python) now checks sizes and throws an exception if they don't match. Comparison operators now behave like numpy. In Python, bool(Volume) also behaves like numpy and throws an exception in most cases.


## [6.0.20] 2026-08-06

### Changed

- fix in Tiff reader (`volume_dimension` in header)


## [6.0.18] 2026-06-26

### Changed

- AimsApplyTransform: fix in load_transformations() when no input header is provided
- fixed transformations graph reading from a relative path


## [6.0.16] 2026-05-29

### Added

- AimsApplyTransform improvements:
  - support `--output-coords` with transformations graph, and implement `--reference` auto (takes from deformation fields, when available)
  - take into account `--input-coords` also in the context of a transformations graph

### Changed

- fix in gray-level variants of Qt image reader
- fix in GIFTI mesh reader for 4D meshes with missing timesteps


## [6.0.15] 2026-04-07

### Added

- Laplacian smoothing has been extended for TimeTexture (it was formetly implemented only for Texture), and python bindings have been added.

### Changed

- fixes for pydicom >= 3 in dicom aggregator


## [6.0.3] 2026-03-06

### Added

- STL mesh format support
- new soma.aimsalgo.ffd module, containing:
  - field_extrapolate: extrapolate FFD deformation fields outside a validity domain mask using Voronoi propagation
  - field_from_meshes: build a FFD field from a pair of (origin mesh, deformed mesh)
  - new commandline: AimsFFDFromMeshDeformation.py


## [6.0.2] 2026-02-27

### Changed

- MINC IO fix: try to read only files with matching extensions to prevent resource leaks in underlying libminc/hdf5 when reading fails
- MINC IO fix: properly handle .mnc.gz files
- GLTF IO: fixed reading files using index=0
- fixed compilation with older compilers
- WAVEFRONT IO: completed previously unsupported tags in .mtl files, which thus caused reading to fail

## [6.0.1] 2026-02-06

### Changed

- Volume view transform to parent is now an option in `Volume` view constructor
- `AimsSubVolume` has now an option (`-p` / `--parent`) to optionally add the transformation from the extracted sub-volume to its parent space. It used to be the mandatory behavior in 6.0.0 but appeared to be confusing for external (but popular) software making too many assumptions on transformations target spaces.
- Preserve disk orientation when extracting a volume view


## [6.0.0] 2026-01-12

### Added

- Referential and axes manipulation in Volume: axes orientation is no longer fixed to LPI orientation but may be queried, and changed. Transformations are updated when axes orientation is changed.
- Support for MIF (MRTrix volumes) format reading
- pyaims functions to handle FSL warp fields
- Complete rework of Transformation classes: N-dimensional transforms are supported, non-linear ones (warp fields as FFD) etc.
- Support for reading .xfm (Freesurfer affine normalization transformations) files format
- Experimental support for reading .lta (Freesurfer affine transformations) files format
- Support for reading Freesurfer surface files format (meshes, such as lh.white, lh.pial etc)
- Support for reading Freesurfer texture files format (curvcature, such as lh.curv)
- Support for reading Freesurfer annotation files format (label textures, such as lh.aparc.annot)
- New module `soma.aims.demotools` in `pyaims`, providing functions to list and install demo and test datasets from the BrainVisa server.
- Transformation graphs implementation and IO
- FFD transformations composition. Transformation chains may also compose FFD fields (they did not, before). AimsComposeTransformation thus now also supports non-linear FFD fields.
- Volume views transformations are now autmatically adapted from the parent ones.
- Several API additions to make things easier, such as `Volume::allocateBorder()`.

### Changed

- Performance improvements in conversion, copy and assignation of pyaims vector classes. They used to be versy slow, they are now fast.
- Improvements and optimizations in GLTF IO (gloablly more than 10 times faster).
- `AimsApplyTransform` has been reworked and based on transformation graphs. It simplifies the way referentials and transformations are addressed, and in many cases also avoid the needs to supply a transformation file when all info is in the objects headers. Transformations from/to disk space is also supported. Output space can be completely specified also.
- Many other bug fixes

### Removed

- The old command `AimsResample`, obsolete since 5.0.0 and replaced with `AimsApplyTransform`, has been removed.


```{raw} html
:file: ../../doc/html/en/changelog.html
```

