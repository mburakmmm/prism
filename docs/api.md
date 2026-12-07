# Prism Public API Reference & SemVer 1.0.0 Contract

> **Stable Entry Point:** [`prism.nox`](../prism.nox)  
> **Active Version:** `2.1.0` (`PRISM_VERSION`)  
> **Compatibility Policy:** Semantic Versioning (`MAJOR.MINOR.PATCH`)

---

## 1. SemVer 1.0.0 Stability Guarantee

Starting with `v1.0.0`, all symbols re-exported from [`prism.nox`](../prism.nox) form Prism's **stable public API**:

- **No breaking signature or behavioral changes** to stable public functions, classes, enums, or error types within `1.x`.
- **Exception messages** are human-readable diagnostics and are *not* part of the stability contract; callers should match typed `PrismError` subclasses.
- **Freestanding / WASM consumers** importing without hosted OS capabilities should import directly from the 55 pure submodules documented in [`docs/compatibility.md`](compatibility.md) rather than the top-level `prism.nox` facade.

---

## 2. Core Pixel, HDR, Limits & Errors

- **Images & Views (`core/image.nox`):** `Image` (immutable), `MutableImage`, `ImageView` (zero-copy parent-retained view), `new_image(w, h, pixel)`, `new_image_with_format(w, h, fmt, pixel, limits)`.
- **High Bit-Depth & HDR (`core/hdr.nox`):** `Pixel16`, `PixelF32`, `Image16` (`GRAY16`, `RGB16`, `RGBA16`), `ImageF32` (`RGBAF32`), `scale_exposure`, `apply_exposure`, `tonemap_reinhard`.
- **Pixel & Color Enums (`core/pixel.nox`):** `Pixel`, `PixelFormat`, `ColorSpace` (`SRGB`, `LINEAR_SRGB`, `DISPLAY_P3`, `ADOBE_RGB`, `REC2020`, `UNKNOWN`, `ICC_PROFILE`), `AlphaMode` (`OPAQUE`, `STRAIGHT`, `PREMULTIPLIED`).
- **Resource Budgets & Checked Math (`core/limits.nox`):** `ResourceLimits` (`default()`, `strict_server()`, `constrained_wasm()`), `checked_add`, `checked_sub`, `checked_mul`, `checked_stride`, `checked_buffer_size`.
- **Typed Error Hierarchy (`core/errors.nox`):** `PrismError` base class + `DimensionError`, `ResourceLimitError`, `CorruptDataError`, `UnsupportedFormatError`, `UnsupportedPixelFormatError`, `DecodeError`, `EncodeError`, `ImageIOError`, `ColorProfileError`, `InvalidImageError`, `PipelineError`, `CodecUnavailableError`, `NativeAdapterError`.

---

## 3. Color, Alpha & Metadata Hygiene

- **Color, ICC & Alpha (`core/color.nox`, `core/icc.nox`):** `clamp_u8`, `srgb_to_linear_channel`, `linear_to_srgb_channel`, `convert_color_space`, `premultiply_pixel`, `unpremultiply_pixel`, `image_to_premultiplied`, `image_to_straight`, `blend_source_over_straight`, `blend_source_over_linear`, `blend_images_source_over`, `Mat3x3`, `IccTrc`, `IccProfile`, `bradford_adapt_matrix`, `parse_icc_profile`, `build_minimal_icc_profile`, `transform_rgb_f32_icc`, `convert_image_icc`, `cmyk_pixel_to_rgb`, `convert_cmyk_buffer_to_image`.
- **Metadata & EXIF (`core/metadata.nox`):** `ImageInfo`, `ImageMetadata`, `ExifSummary`, `parse_exif_buffer`, `build_minimal_exif_orientation`, `sanitize_exif_buffer`, `strip_private_metadata_from_image_meta`.

---

## 4. Codecs & Safe I/O

- **Memory & File I/O (`adapters/memory.nox`, `adapters/file.nox`):** `probe(data, opt)`, `decode(data, opt)`, `encode(img, fmt, opt)`, `probe_file(path, opt)`, `open_image(path, opt)`, `save_image(img, path, opt)`, `save_image_as(img, path, fmt_name, opt)`, `open_image_confined(root, rel, opt)`, `save_image_confined(img, root, rel, opt)`.
- **Codec Sniffing & Registry (`codecs/sniff.nox`, `codecs/registry.nox`):** `ImageFormat`, `sniff_format`, `format_from_extension`, `format_from_name`, `CodecCapability`, `list_codec_capabilities`, `is_format_decode_supported`, `is_format_encode_supported`.
- **Format-Specific Pure-NOX Codecs:**
  - PPM / PGM / BMP: `probe_ppm`/`decode_ppm`/`encode_ppm`, `probe_pgm`/`decode_pgm`/`encode_pgm`, `probe_bmp`/`decode_bmp`/`encode_bmp`.
  - PNG & Zlib/DEFLATE: `probe_png`, `decode_png`, `decode_png16`, `encode_png`, `encode_png16`, `paeth_predictor`, `zlib_compress`, `zlib_decompress`, `crc32_bytes`, `adler32_bytes`.
  - GIF: `probe_gif`, `decode_gif`, `decode_gif_animation`, `encode_gif`, `encode_gif_animation`, `gif_lzw_compress`, `gif_lzw_decompress`.
  - Opt-in Native Probers & Shims: `probe_jpeg`/`decode_jpeg`/`encode_jpeg`, `probe_webp`/`decode_webp`/`encode_webp`, `probe_tiff`/`decode_tiff`/`encode_tiff`, `is_native_*_available()`.

---

## 5. Geometry, Filters, Compositing & Drawing

- **Transforms (`transforms/*`):** `crop_image`, `crop_with_policy` (`CropBoundsPolicy`), `pad_image`, `pad_with_mode` (`BorderMode`), `flip_horizontal`, `flip_vertical`, `transpose`, `transverse`, `rotate90`/`180`/`270`, `rotate_arbitrary`, `apply_exif_orientation`, `normalize_orientation`, `ResampleFilter`, `ResizeFit`, `ResizeOptions`, `resize_exact`, `resize_image`, `resize_with_options`, `thumbnail`, `AffineMatrix2D`, `affine_transform`, `PerspectiveMatrix3x3`, `perspective_transform`, `SmartCropRegion`, `find_smart_crop`, `smart_crop`, `resize_image16`, `resize_image_f32`, `gaussian_blur_f32`.
- **Filters & Analysis (`filters/*`):** `convolve`, `box_blur`, `gaussian_blur`, `sharpen`, `unsharp_mask`, `sobel`, `prewitt`, `laplacian`, `emboss`, `median_filter`, `erode`, `dilate`, `morphology_open`, `morphology_close`, `grayscale`, `invert`, `threshold`, `posterize`, `solarize`, `brightness`, `contrast`, `saturation`, `gamma_correct`, `apply_lut`, `split_channels`, `merge_channels`, `sepia`, `pixelate`, `vignette`, `histogram_equalize`, `clahe`, `canny_edges`, `bilateral_filter`, `otsu_threshold_value`, `otsu_threshold`, `ConnectedComponent`, `ConnectedComponentsResult`, `connected_components`, `DitherMode`, `build_median_cut_palette`, `quantize_with_palette`, `quantize_image`, `image_mse`, `image_mae`, `image_psnr`, `image_ssim`, `average_hash`, `difference_hash`.
- **Composite & Draw (`composite/*`, `draw/*`):** `PorterDuffMode`, `composite_porter_duff`, `BlendMode`, `blend_images`, `Layer`, `composite_layers`, `paste_image`, `apply_mask`, `masked_composite`, `Canvas`, `Point2D`, `draw_line_bresenham`, `draw_line_aa`, `flood_fill`, `draw_rect`, `fill_rect`, `draw_rounded_rect`, `fill_rounded_rect`, `draw_circle`, `fill_circle`, `draw_ellipse`, `fill_ellipse`, `draw_polygon`, `fill_polygon`, `draw_quadratic_bezier`, `draw_cubic_bezier`, `TextAlign`, `TextMetrics`, `measure_text`, `draw_text`, `TtfGlyphBitmap`, `TtfFont`, `parse_ttf_font`, `rasterize_ttf_glyph`, `measure_ttf_text`, `draw_ttf_text`, `build_minimal_test_ttf`, `LineCap`, `LineJoin`, `StrokeStyle`, `GradientStop`, `LinearGradient`, `RadialGradient`, `draw_styled_polyline`, `fill_rect_linear_gradient`, `fill_rect_radial_gradient`, `fill_circle_radial_gradient`.

---

## 6. Animation, Pipeline, Streaming, CLI & Ecosystem Adapters

- **Animation (`animation/*`):** `DisposalMethod`, `FrameBlend`, `Frame`, `Animation`, `Timeline`, `render_animation_frames`, `render_gif_frames`, `normalize_frame_delay_ms`, `probe_apng_frame_count`, `decode_apng_animation`, `encode_apng_animation`, `render_apng_frames`.
- **Pipeline, Streaming, Parallel & Optional GPU (`pipeline/*`):** `PipelineNode`, `PipelineGraph`, `ExecutionPlan`, `optimize_pipeline`, `execute_graph_eager`, `execute_plan`, `execute_pipeline`, `execute_pipeline_cached`, `PlanCache`, `execute_tiled_node`, `StreamImageReader` (`PPM`/`PGM`/`BMP`/`PNG`), `StreamImageWriter` (`create`, `create_format`), `SpillManager`, `execute_tiled_node_parallel`, `execute_pipeline_parallel`, `BatchProcessor`, `BatchResult`, `process_batch_images`, `GpuBackendKind`, `GpuCapabilities`, `GpuDispatchPlan`, `GpuPipelineAdapter`.
- **CLI & Ecosystem (`cli/*`, `adapters/*`):** `CliCommand`, `CliArgs`, `CliResult`, `parse_cli_args`, `run_cli`, `NyxUploadPolicy`, `NyxUploadedImage`, `validate_and_decode_upload`, `generate_responsive_variants`, `create_avatar_variant`, `save_upload_confined`, `AetherMediaErrorCode`, `AetherImageRequest`, `AetherImageResponse`, `handle_aether_image_request`, `EmberImageJob`, `EmberJobResult`, `execute_ember_job`, `AuraSurfaceBuffer`, `image_to_aura_surface`, `aura_surface_to_image`, `build_aura_preview`, `HttpFetchPolicy`, `validate_remote_image_url`, `fetch_remote_image_bytes`, `fetch_remote_image`.
