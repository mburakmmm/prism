# Prism Animation & Timeline Engine

> **Modules:** `animation/frame.nox`, `animation/timeline.nox`, `animation/gif.nox`, `animation/apng.nox`, `codecs/gif.nox`

---

## 1. Core Types

- **`DisposalMethod`:** `NONE (0)`, `KEEP (1)`, `RESTORE_BACKGROUND (2)`, `RESTORE_PREVIOUS (3)`.
- **`FrameBlend`:** `SOURCE` (replace canvas region), `OVER` (alpha-blend over current canvas).
- **`Frame`:** Holds an `Image`, canvas offset `(offset_x, offset_y)`, `delay_ms`, `disposal`, and `blend`.
- **`Animation`:** Holds canvas `(width, height)`, `loop_count` (`0` = infinite), `background` pixel, and `frames: list[Frame]`.

---

## 2. Safety & Budget Invariants

1. **Multi-Frame Resource Budget:** `Animation` enforces `frame_count <= limits.max_frames`, `offset + frame.width <= canvas_width`, `offset + frame.height <= canvas_height`, and total `frame_count * canvas_width * canvas_height * 4 <= limits.max_decoded_bytes`.
2. **Delay Normalization:** `normalize_frame_delay_ms(delay_ms)` clamps sub-10ms / zero GIF delays to `DEFAULT_NORMALIZED_DELAY_MS` (`100` ms) to match standard browser/viewer behavior while preserving explicit valid durations.
3. **Timeline Composition:** `Timeline.render_frames()` materializes each frame into a full-canvas `RGBA8` `Image`, faithfully executing `KEEP`, `RESTORE_BACKGROUND`, and `RESTORE_PREVIOUS` snapshots.

---

## 3. Pure-NOX GIF87a / GIF89a Engine

- **Decoding (`decode_gif_animation`, `decode_gif`, `render_gif_frames`):** Parses Logical Screen Descriptor, Global/Local Color Tables, Graphic Control Extension (`GCE` delay, disposal, transparency index), `NETSCAPE2.0` loop extension, interlaced image passes, and variable-width LSB LZW streams.
- **Encoding (`encode_gif_animation`, `encode_gif`):** Encodes multi-frame GIF89a streams with `NETSCAPE2.0` looping, GCE timing/transparency, and hash-table LZW compression with automatic clear-code resets.
