# Playground - MidiEditor AI

Experimental work that is merged on `main` but not part of any official release:
source-only, community-maintained, no prebuilt binaries and no auto-updates.
The official [CHANGELOG](CHANGELOG.md) documents releases only; this file keeps
every experimental merge documented until an entry graduates into a release
section of the CHANGELOG.

Newest entries first, one section per merge (entry template at the end of this
file). Status values: `experimental` -> `graduated to X.Y.Z` (entry moves into
that CHANGELOG release section) or `retired`.

---

## [PR #14] - 2026-07-19 - macOS app icon and bundle metadata

**Status:** experimental · **PR:** [#14](https://github.com/happytunesai/MidiEditor_AI/pull/14)

The official app icon as `MidiEditorAI.icns` (bundled into `Resources/`) plus a
custom `macos/Info.plist.in`: bundle identity, MIDI file-type associations
(`.mid`/`.midi`/`.smf` as Editor role) and the matching UTI declaration, wired
through the `MACOSX_BUNDLE_*` CMake properties. The local `.app` from
`make mac-app` now looks and registers like a native macOS application.

---

## [PR #12] - 2026-07-14 - macOS build-from-source support

**Status:** experimental · **PR:** [#12](https://github.com/happytunesai/MidiEditor_AI/pull/12)

The project builds and runs on macOS: `make mac-setup && make mac-build`
(Homebrew Bundle with Qt 6 and FluidSynth, CMake bundle configuration, optional
local `.app` packaging via `make mac-app`). No prebuilt binaries and no
auto-updates; a build-only macOS CI job guards the platform against
regressions. Data-path migration for any *distributed* macOS build is tracked
in [issue #13](https://github.com/happytunesai/MidiEditor_AI/issues/13).

Note: the FluidSynth audio-driver hardening from the same PR benefits all
platforms and therefore ships as regular release content (see CHANGELOG,
2.1.0).

## Candidates - under consideration, no code yet

Ideas collected here before any code exists; an entry becomes a regular
playground section (with a PR) only if an experiment actually starts. Status
for everything below: `candidate` - explicitly no commitment and no timeline -
unless an entry says it graduated.

* **Music-generation models / "MidiCreator"** - **Status:** `graduated to 3.0.0`.
  Suggested in [issue #16](https://github.com/happytunesai/MidiEditor_AI/issues/16)
  as a generator surface next to MidiPilot, driven by MIDI-generation models
  such as midi-composer and the Orpheus Music Transformer. It shipped in 3.0.0
  as the MidiCreator tab (continue, compose and re-pitch with several variants
  per run), the Song Plan tab (whole songs built from a plan), the Transcribe
  tab (audio to MIDI), MidiPilot's Creator mode (bars regenerated from a
  selection), and models that run on this PC - see the 3.0.0 section of the
  [CHANGELOG](CHANGELOG.md).
* **Graphics cards without CUDA for the models on this PC** - today the models
  run on the processor or on an NVIDIA card (CUDA). Asked for in
  [issue #16](https://github.com/happytunesai/MidiEditor_AI/issues/16) as a
  Vulkan backend, for integrated Intel graphics among others. ONNX Runtime has
  no Vulkan execution provider. Tried outside the editor (2026-11-30):
  - DirectML (any DirectX 12 card on Windows): every model loads, but in a real
    generation loop it is not faster than the processor - the step time grows
    with the key/value cache.
  - [onnx-vulkan-rs](https://github.com/automataIA/onnx-vulkan-rs), an
    out-of-tree Vulkan plugin for ONNX Runtime: builds on Windows and computes
    the same results, but does not take the attention node of the Orpheus export,
    so the attention stays on the processor and several variants at once are
    slower than without it.
  - Not tried: WebGPU, and writing a model's forward pass on ggml (the library
    behind llama.cpp, with a Vulkan backend that is fast on integrated Intel
    graphics) - a second inference runtime next to ONNX Runtime, one port per
    model family.

  A dead end for now; it stays here until the options change.
* **MCP client side** - MidiEditor AI is an MCP server today; consuming
  external MCP servers as tool sources inside an agent run (e.g. Hugging Face
  Spaces) would require a client side that does not exist yet. Long-term idea
  from the same issue.

Related, already available without any code change: Hugging Face as an AI
provider via the Custom provider (documented in the manual under MidiPilot
Settings, Supported Providers).

---

<!--
Entry template - copy directly below the first "---" (newest first):

## [PR #NN] - YYYY-MM-DD - Title

**Status:** experimental · **PR:** [#NN](https://github.com/happytunesai/MidiEditor_AI/pull/NN)

What it does, how to use it, and what is explicitly out of scope.
Plain ASCII hyphens only (dedash.py does not cover this file).
-->
