# Prism Codecs & Container Security

> **Modules:** `codecs/sniff.nox`, `codecs/registry.nox`, `codecs/reader.nox`, `codecs/writer.nox`, `codecs/deflate.nox`, `codecs/ppm.nox`, `codecs/pgm.nox`, `codecs/bmp.nox`, `codecs/png.nox`, `codecs/gif.nox`, `codecs/jpeg_adapter.nox`, `codecs/webp_adapter.nox`, `codecs/tiff_adapter.nox`

---

## 1. Extension-Independent Magic-Byte Sniffing

`sniff_format(data: Buffer) -> ImageFormat` inspects container signatures regardless of file extension:

| Format | Magic Signature | Pure-NOX Probe | Pure-NOX Decode | Pure-NOX Encode |
|---|---|---|---|---|
| **PPM** | `P6` + whitespace | Yes | Yes (8-bit RGB) | Yes |
| **PGM** | `P5` + whitespace | Yes | Yes (8-bit Gray) | Yes |
| **BMP** | `42 4D` (`BM`) | Yes | Yes (24/32-bit BI_RGB) | Yes |
| **PNG** | `89 50 4E 47 0D 0A 1A 0A` | Yes | Yes (8-bit & 16-bit `decode_png16`, Adam7, APNG) | Yes (8-bit, 16-bit `encode_png16`, APNG) |
| **GIF** | `GIF87a` / `GIF89a` | Yes | Yes (still & animated LZW) | Yes (GIF89a) |
| **JPEG** | `FF D8 FF` | Yes (`probe_jpeg`) | Opt-in C ABI | Opt-in C ABI |
| **WebP** | `RIFF....WEBP` | Yes (`probe_webp`, `probe_webp_animation`) | Opt-in C ABI | Opt-in C ABI |
| **TIFF** | `II*\0` / `MM\0*` | Yes (`probe_tiff`) | Opt-in C ABI | Opt-in C ABI |

---

## 2. Pure-NOX PNG & Zlib/DEFLATE Engine

- **RFC 1950 / 1951 (`codecs/deflate.nox`):** Supports Stored (`BTYPE=0`), Fixed Huffman (`BTYPE=1`), and Dynamic Huffman (`BTYPE=2`) inflate plus LZ77 DEFLATE compression, CRC-32, and Adler-32. Every inflate call enforces `max_output_bytes` to stop decompression bombs before heap exhaustion.
- **PNG (`codecs/png.nox`):** Supports Color Types `0`, `2`, `3` (`PLTE` + `tRNS`), `4`, and `6`; 8-bit (`decode_png`) and 16-bit big-endian (`decode_png16`); Adam7 7-pass interlacing (`interlace_method=1`); scanline filters `0..4` (`None`, `Sub`, `Up`, `Average`, `Paeth`); and `eXIf` orientation / `iCCP` carry / `tEXt` private metadata scrubbing.

---

## 3. Optional Native Codec Adapters (JPEG, WebP, TIFF)

By default (`"source": "nox"`), Prism requires zero native C libraries. `probe_jpeg`, `probe_webp`, and `probe_tiff` parse container dimensions and EXIF/chunk boundaries in pure NOX, while `decode_*` and `encode_*` deterministically raise `CodecUnavailableError` unless an explicit opt-in C ABI backend is linked (see [`docs/native-adapters.md`](native-adapters.md)).
