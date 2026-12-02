# Translations

MidiEditor AI uses Qt's own translation system. The source text stays English;
every language is one `.ts` file in this folder, compiled to a `.qm` at build
time and copied next to the executable.

## Adding a language

1. Generate a `.ts` for your locale (Qt 6 required, `lupdate` ships with it):

   ```
   lupdate -recursive ../src -ts midieditor_<locale>.ts
   ```

   Use Qt locale ids: `de`, `fr`, `ja`, `zh_CN`, `pt_BR`, ...

2. Translate it with Qt Linguist:

   ```
   linguist midieditor_<locale>.ts
   ```

3. Re-run CMake so the new file is picked up, then build:

   ```
   cmake -S .. -B ../build
   cmake --build ../build
   ```

   The `.qm` lands in `<build>/translations/` and is copied next to the
   executable automatically.

## Testing without rebuilding

Drop `midieditor_<locale>.qm` into the `translations` folder next to
`MidiEditorAI.exe` (or one level above it) and start the editor with

```
MidiEditorAI.exe --lang=<locale>
```

The environment variable `MIDIEDITOR_LANGUAGE=<locale>` works the same way.
No setting change is needed, which makes it easy to review a pull request.

## What stays English

- Anything the AI reads or writes: tool descriptions, tool results, system
  prompts, model output.
- Story introductions and the documentation.
- Product and proper names (MidiPilot, FluidSynth, ONNX Runtime, ...),
  file filters and unit suffixes.

## Rules of thumb

- Missing translations fall back to English automatically - a partial `.ts`
  is always safe to submit.
- Keep placeholders (`%1`, `%2`, `%n`) and HTML tags exactly as in the source.
- Entries containing `%n` are plural messages: fill every `<numerusform>`.
- Do not translate the `MidiFile` context: those strings are the undo-history
  operation log and are intentionally English.

## Files in this folder

| File | Language |
|---|---|
| `midieditor_zh_CN.ts` | Simplified Chinese |
