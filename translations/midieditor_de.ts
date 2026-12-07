<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="de" sourcelanguage="en">
<context>
    <name>AboutDialog</name>
    <message>
        <source>About</source>
        <translation>Über</translation>
    </message>
    <message>
        <source>Version: %1 (%2-Bit)</source>
        <extracomment>%1 = version number, %2 = 32 or 64</extracomment>
        <translation>Version: %1 (%2-Bit)</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>MIT License - runs the models on this PC, downloaded on demand with its LICENSE.txt and ThirdPartyNotices.txt</source>
        <translation>MIT-Lizenz - führt die Modelle auf diesem PC aus, wird bei Bedarf heruntergeladen, mit LICENSE.txt und ThirdPartyNotices.txt</translation>
    </message>
    <message>
        <source>Models</source>
        <comment>About dialog: heading</comment>
        <translation>Modelle</translation>
    </message>
    <message>
        <source>The models for MidiCreator, Song Plan and Transcribe are downloaded on demand and are licensed by their authors. The Native models window (Models...) shows each model&apos;s license; its Hugging Face page button opens the model&apos;s page.</source>
        <translation>Die Modelle für MidiCreator, Song Plan und Transcribe werden bei Bedarf heruntergeladen und von ihren Autoren lizenziert. Das Fenster „Native Modelle“ (Modelle...) zeigt die Lizenz jedes Modells; die Hugging-Face-Schaltfläche öffnet die Seite des Modells.</translation>
    </message>
    <message>
        <source>AI-powered fork by %1</source>
        <translation>KI-gestützter Fork von %1</translation>
    </message>
    <message>
        <source>the models converted for the editor and its ONNX Runtime</source>
        <translation>die für den Editor und seine ONNX Runtime konvertierten Modelle</translation>
    </message>
    <message>
        <source>Based on MidiEditor by %1</source>
        <translation>Basiert auf MidiEditor von %1</translation>
    </message>
    <message>
        <source>Original MidiEditor by</source>
        <comment>About dialog heading: the author&apos;s name follows</comment>
        <translation>Original-MidiEditor von</translation>
    </message>
    <message>
        <source>Website: %1</source>
        <translation>Website: %1</translation>
    </message>
    <message>
        <source>Fork Heritage</source>
        <comment>About dialog heading: the projects this one comes from</comment>
        <translation>Herkunft des Forks</translation>
    </message>
    <message>
        <source>Contributors</source>
        <comment>About dialog: heading</comment>
        <translation>Mitwirkende</translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>About dialog: heading</comment>
        <translation>Danksagungen</translation>
    </message>
    <message>
        <source>3D icons by %1</source>
        <translation>3D-Icons von %1</translation>
    </message>
    <message>
        <source>Flat icons designed by %1</source>
        <translation>Flache Icons gestaltet von %1</translation>
    </message>
    <message>
        <source>Metronome sound by %1</source>
        <translation>Metronom-Klang von %1</translation>
    </message>
    <message>
        <source>Third party Libraries</source>
        <comment>About dialog: heading</comment>
        <translation>Bibliotheken von Drittanbietern</translation>
    </message>
</context>
<context>
    <name>AdditionalMidiSettingsWidget</name>
    <message>
        <source>Additional Midi Settings</source>
        <translation>Weitere MIDI-Einstellungen</translation>
    </message>
    <message>
        <source>Default ticks per quarter note:</source>
        <translation>Standard-Ticks pro Viertelnote:</translation>
    </message>
    <message>
        <source>Note: There aren&apos;t many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files.</source>
        <translation>Hinweis: Es gibt kaum Gründe, das zu ändern. MIDI-Dateien haben eine Auflösung dafür, wie viele Ticks in eine Viertelnote passen. Höhere Werte = mehr Details. Niedrigere Werte können für die Kompatibilität nötig sein. Wirkt sich nur auf neue Dateien aus.</translation>
    </message>
    <message>
        <source>Manually stop notes</source>
        <translation>Noten manuell stoppen</translation>
    </message>
    <message>
        <source>Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly).</source>
        <translation>Hinweis: Die obige Option sollte im Allgemeinen nicht aktiviert werden. Sie ist nur nötig, wenn die Stopp-Schaltfläche die Wiedergabe nicht wie erwartet beendet (z. B. wenn manche Noten nicht korrekt gestoppt werden).</translation>
    </message>
    <message>
        <source>Smooth playback scrolling</source>
        <translation>Gleichmäßiges Scrollen bei der Wiedergabe</translation>
    </message>
    <message>
        <source>Modern grid snap (snap to the nearest grid line)</source>
        <translation>Modernes Einrasten am Raster (an der nächsten Rasterlinie einrasten)</translation>
    </message>
    <message>
        <source>With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line).</source>
        <translation>Bei eingeschaltetem Magnet: Modern rastet Noten hart an der nächsten Rasterlinie ein (wie in einer DAW) — auch beim Zeichnen neuer Noten. Ausschalten für das Legacy-Verhalten (magnetischer Zug nur nahe einer Rasterlinie).</translation>
    </message>
    <message>
        <source>Metronome loudness:</source>
        <translation>Metronomlautstärke:</translation>
    </message>
    <message>
        <source>Start command:</source>
        <translation>Startbefehl:</translation>
    </message>
    <message>
        <source>The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below.</source>
        <translation>Der Startbefehl kann genutzt werden, um bei jedem Start von MidiEditor zusätzliche Software-Komponenten (z. B. MIDI-Synthesizer) zu starten. Die Ausgabe der gestarteten Software bzw. des Skripts siehst du im Feld darunter.</translation>
    </message>
</context>
<context>
    <name>AgentRunner</name>
    <message>
        <source>Model does not support tool calling — pick a different model in Settings → AI, or switch to Simple mode for this request. (Provider response: %1)</source>
        <translation>Das Modell unterstützt keine Tool-Aufrufe — wähle in Einstellungen → KI ein anderes Modell oder wechsle für diese Anfrage in den Einfach-Modus. (Antwort des Anbieters: %1)</translation>
    </message>
    <message>
        <source>Agent stopped because the model repeated the same write tool call without making progress. Try again with a shorter request or a different model.</source>
        <translation>Der Agent wurde gestoppt, weil das Modell denselben schreibenden Tool-Aufruf wiederholt hat, ohne voranzukommen. Versuche es mit einer kürzeren Anfrage oder einem anderen Modell erneut.</translation>
    </message>
    <message>
        <source>Agent stopped: setup steps were applied but the model did not produce musical notes after repeated attempts. Try a different model (Claude, Gemini, GPT-5.4) or refine the prompt.</source>
        <translation>Der Agent wurde gestoppt: Die Einrichtungsschritte wurden angewendet, aber das Modell hat auch nach mehreren Versuchen keine Noten erzeugt. Probiere ein anderes Modell (Claude, Gemini, GPT-5.4) oder formuliere den Prompt genauer.</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (nach %n Wiederholungsversuch)</numerusform>
            <numerusform>%1 (nach %n Wiederholungsversuchen)</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent is already running.</source>
        <translation>Der Agent läuft bereits.</translation>
    </message>
    <message>
        <source>Agent cancelled by user.</source>
        <translation>Der Agent wurde vom Benutzer abgebrochen.</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step of the Agent Steps pane, %2 = the title of the tab the step works in</extracomment>
        <translation>%1 [in %2]</translation>
    </message>
    <message>
        <source>%1 (dry run)</source>
        <extracomment>a step label of a tool call that only reports what it would change</extracomment>
        <translation>%1 (Probelauf)</translation>
    </message>
    <message>
        <source>New track</source>
        <translation>Neue Spur</translation>
    </message>
    <message>
        <source>New track — %1</source>
        <translation>Neue Spur — %1</translation>
    </message>
    <message>
        <source>Write — bars %1-%2 (pick a variant in the window)</source>
        <translation>Schreiben — Takte %1-%2 (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Write: %1 — bars %2-%3 (pick a variant in the window)</source>
        <translation>Schreiben: %1 — Takte %2-%3 (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Write — from bar %1 (pick a variant in the window)</source>
        <translation>Schreiben — ab Takt %1 (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Write: %1 — from bar %2 (pick a variant in the window)</source>
        <translation>Schreiben: %1 — ab Takt %2 (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Write (pick a variant in the window)</source>
        <translation>Schreiben (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Write: %1 (pick a variant in the window)</source>
        <translation>Schreiben: %1 (Variante im Fenster wählen)</translation>
    </message>
    <message>
        <source>Create track</source>
        <translation>Spur erstellen</translation>
    </message>
    <message>
        <source>Create track — %1</source>
        <translation>Spur erstellen — %1</translation>
    </message>
    <message numerus="yes">
        <source>Insert events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Ereignisse einfügen — Spur %1 (%n Ereignis)</numerusform>
            <numerusform>Ereignisse einfügen — Spur %1 (%n Ereignisse)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Replace events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Ereignisse ersetzen — Spur %1 (%n Ereignis)</numerusform>
            <numerusform>Ereignisse ersetzen — Spur %1 (%n Ereignisse)</numerusform>
        </translation>
    </message>
    <message>
        <source>Delete events — Track %1</source>
        <translation>Ereignisse löschen — Spur %1</translation>
    </message>
    <message numerus="yes">
        <source>Delete selected events — %n by index</source>
        <translation>
            <numerusform>Ausgewählte Ereignisse löschen — %n per Index</numerusform>
            <numerusform>Ausgewählte Ereignisse löschen — %n per Index</numerusform>
        </translation>
    </message>
    <message>
        <source>Rename track — Track %1 → %2</source>
        <translation>Spur umbenennen — Spur %1 → %2</translation>
    </message>
    <message>
        <source>Set channel — Track %1 → Ch %2</source>
        <translation>Kanal setzen — Spur %1 → Kan %2</translation>
    </message>
    <message>
        <source>Remove track — Track %1</source>
        <translation>Spur entfernen — Spur %1</translation>
    </message>
    <message>
        <source>Read selection</source>
        <translation>Auswahl lesen</translation>
    </message>
    <message>
        <source>Set tempo — %1 µs/quarter</source>
        <translation>Tempo setzen — %1 µs/Viertelnote</translation>
    </message>
    <message>
        <source>Set tempo — %1 BPM</source>
        <translation>Tempo setzen — %1 BPM</translation>
    </message>
    <message>
        <source>Set tempo</source>
        <translation>Tempo setzen</translation>
    </message>
    <message>
        <source>Read timing map</source>
        <translation>Zeitkarte lesen</translation>
    </message>
    <message>
        <source>Set time signature — %1/%2</source>
        <translation>Taktart setzen — %1/%2</translation>
    </message>
    <message>
        <source>Set time signature</source>
        <translation>Taktart setzen</translation>
    </message>
    <message>
        <source>Move events — Track %1 → Track %2</source>
        <translation>Ereignisse verschieben — Spur %1 → Spur %2</translation>
    </message>
    <message>
        <source>Search manual</source>
        <translation>Handbuch durchsuchen</translation>
    </message>
    <message>
        <source>Search manual — &quot;%1&quot;</source>
        <translation>Handbuch durchsuchen — „%1“</translation>
    </message>
    <message>
        <source>Read manual — %1</source>
        <translation>Handbuch lesen — %1</translation>
    </message>
    <message>
        <source>Read MidiCreator guide — %1</source>
        <translation>MidiCreator-Anleitung lesen — %1</translation>
    </message>
    <message>
        <source>Transpose %1 st + fold to C3-C6</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transponieren %1 HT + in C3-C6 umlegen</translation>
    </message>
    <message>
        <source>Transpose %1 st</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transponieren %1 HT</translation>
    </message>
    <message>
        <source>Split chords — Track %1 → voice tracks</source>
        <translation>Akkorde aufteilen — Spur %1 → Stimmenspuren</translation>
    </message>
    <message>
        <source>Copy notes — Track %1 → Track %2</source>
        <translation>Noten kopieren — Spur %1 → Spur %2</translation>
    </message>
    <message>
        <source>Convert tempo — %1 → %2 BPM</source>
        <translation>Tempo umrechnen — %1 → %2 BPM</translation>
    </message>
    <message>
        <source>Convert tempo — to %1 BPM</source>
        <translation>Tempo umrechnen — auf %1 BPM</translation>
    </message>
    <message>
        <source>Convert tempo</source>
        <translation>Tempo umrechnen</translation>
    </message>
    <message>
        <source>Thin tempo map</source>
        <translation>Tempokarte ausdünnen</translation>
    </message>
    <message>
        <source>Query events — Track %1</source>
        <translation>Ereignisse abfragen — Spur %1</translation>
    </message>
    <message>
        <source>Get track info</source>
        <translation>Spurinformationen abrufen</translation>
    </message>
    <message>
        <source>Get editor state</source>
        <translation>Editorzustand abrufen</translation>
    </message>
    <message>
        <source>List open documents</source>
        <translation>Offene Dokumente auflisten</translation>
    </message>
    <message>
        <source>Read document overview — #%1</source>
        <translation>Dokumentübersicht lesen — #%1</translation>
    </message>
    <message numerus="yes">
        <source>Import %n track(s) — from document #%1</source>
        <translation>
            <numerusform>%n Spur importieren — aus Dokument #%1</numerusform>
            <numerusform>%n Spuren importieren — aus Dokument #%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Import tracks — from document #%1</source>
        <translation>Spuren importieren — aus Dokument #%1</translation>
    </message>
    <message>
        <source>Save document</source>
        <translation>Dokument speichern</translation>
    </message>
    <message>
        <source>Save as new file</source>
        <translation>Als neue Datei speichern</translation>
    </message>
    <message>
        <source>Save as — %1</source>
        <translation>Speichern unter — %1</translation>
    </message>
    <message>
        <source>New document</source>
        <translation>Neues Dokument</translation>
    </message>
    <message>
        <source>Open document</source>
        <translation>Dokument öffnen</translation>
    </message>
    <message>
        <source>Open document — %1</source>
        <translation>Dokument öffnen — %1</translation>
    </message>
    <message>
        <source>Close document — #%1</source>
        <translation>Dokument schließen — #%1</translation>
    </message>
    <message>
        <source>⇄ SWITCH DOCUMENT → #%1</source>
        <extracomment>written in capitals on purpose - it stands out among the other steps</extracomment>
        <translation>⇄ DOKUMENT WECHSELN → #%1</translation>
    </message>
    <message>
        <source>Validate FFXIV constraints</source>
        <translation>FFXIV-Vorgaben prüfen</translation>
    </message>
    <message>
        <source>Delete colliding notes (FFXIV)</source>
        <translation>Kollidierende Noten löschen (FFXIV)</translation>
    </message>
    <message>
        <source>Setup channel pattern &amp; guitar switches</source>
        <translation>Kanalmuster &amp; Gitarrenwechsel einrichten</translation>
    </message>
    <message>
        <source>Convert GM drums — Track %1</source>
        <translation>GM-Schlagzeug umwandeln — Spur %1</translation>
    </message>
    <message>
        <source>Clone document</source>
        <translation>Dokument klonen</translation>
    </message>
    <message numerus="yes">
        <source>Agent stopped at step limit (%n step(s)).</source>
        <translation>
            <numerusform>Agent am Schrittlimit gestoppt (%n Schritt).</numerusform>
            <numerusform>Agent am Schrittlimit gestoppt (%n Schritte).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiClient</name>
    <message>
        <source>No API key configured. Please set your API key in Settings.</source>
        <translation>Kein API-Schlüssel eingestellt. Trage deinen API-Schlüssel in den Einstellungen ein.</translation>
    </message>
    <message>
        <source>A request is already in progress.</source>
        <translation>Eine Anfrage läuft bereits.</translation>
    </message>
    <message>
        <source>No API key configured.</source>
        <translation>Kein API-Schlüssel eingestellt.</translation>
    </message>
    <message>
        <source>Connection test timed out. The server did not answer in time - with a local model this can simply mean it is still loading.</source>
        <translation>Zeitüberschreitung beim Verbindungstest. Der Server hat nicht rechtzeitig geantwortet - bei einem lokalen Modell kann das einfach heißen, dass es noch lädt.</translation>
    </message>
    <message>
        <source>Request timed out. The prompt may be too complex for this model, or the provider is slow. Try a simpler prompt or a different model.</source>
        <translation>Zeitüberschreitung bei der Anfrage. Der Prompt ist für dieses Modell vielleicht zu komplex, oder der Anbieter ist langsam. Versuche einen einfacheren Prompt oder ein anderes Modell.</translation>
    </message>
    <message>
        <source>Invalid API key. Please check your key in Settings.</source>
        <translation>Ungültiger API-Schlüssel. Prüfe deinen Schlüssel in den Einstellungen.</translation>
    </message>
    <message>
        <source>You exceeded your current quota, please check your plan and billing details.</source>
        <translation>Dein aktuelles Kontingent ist aufgebraucht. Prüfe deinen Tarif und die Abrechnungsdetails.</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Please wait a moment and try again - if it keeps happening, check your provider quota or switch model.</source>
        <translation>Anfragelimit für %1 erreicht. Warte einen Moment und versuche es erneut - wenn es weiter passiert, prüfe das Kontingent bei deinem Anbieter oder wechsle das Modell.</translation>
    </message>
    <message>
        <source>The model produced a tool call that %1 could not parse - usually because one call tried to write too much and ran out of context. Ask for a smaller step (one track, a few bars at a time), or give the model a larger context window. Server said: %2</source>
        <translation>Das Modell hat einen Tool-Aufruf erzeugt, den %1 nicht lesen konnte - meist, weil ein Aufruf zu viel auf einmal schreiben wollte und der Kontext nicht reichte. Bitte um einen kleineren Schritt (eine Spur, einige Takte auf einmal) oder gib dem Modell ein größeres Kontextfenster. Antwort des Servers: %2</translation>
    </message>
    <message>
        <source>%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.</source>
        <translation>%1 ist ausgelastet oder vorübergehend nicht erreichbar (HTTP %2). Versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>Can&apos;t reach the Ollama server at %1. Is Ollama installed and running? Start it (run &quot;ollama serve&quot; or launch the Ollama app), then try again. See the manual for local-AI setup.</source>
        <translation>Der Ollama-Server unter %1 ist nicht erreichbar. Ist Ollama installiert und gestartet? Starte es („ollama serve“ ausführen oder die Ollama-App öffnen) und versuche es dann erneut. Zur Einrichtung lokaler KI siehe das Handbuch.</translation>
    </message>
    <message>
        <source>Unable to connect to the API. Please check your internet connection.</source>
        <translation>Verbindung zur API nicht möglich. Prüfe deine Internetverbindung.</translation>
    </message>
    <message>
        <source>Network hiccup talking to %1. Please try again.</source>
        <translation>Netzwerkaussetzer bei der Verbindung zu %1. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>API error (HTTP %1): %2</source>
        <translation>API-Fehler (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Rate limited - retrying in %1 s (%2/%3)...</source>
        <translation>Anfragelimit erreicht - neuer Versuch in %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Service busy - retrying in %1 s (%2/%3)...</source>
        <translation>Dienst ausgelastet - neuer Versuch in %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Try again in about %2 s - this is your provider account&apos;s limit, not a bug. Check your quota or switch model if it persists.</source>
        <translation>Anfragelimit für %1 erreicht. Versuche es in etwa %2 s erneut - das ist das Limit deines Anbieterkontos, kein Fehler. Prüfe dein Kontingent oder wechsle das Modell, falls es bleibt.</translation>
    </message>
    <message>
        <source>Invalid response from API.</source>
        <translation>Ungültige Antwort der API.</translation>
    </message>
    <message>
        <source>Connection successful! Model: %1</source>
        <translation>Verbindung erfolgreich! Modell: %1</translation>
    </message>
    <message>
        <source>Claude ended without output (stop_reason=%1) - the model returned no text and no tool call.</source>
        <translation>Claude hat ohne Ausgabe geendet (stop_reason=%1) - das Modell hat weder Text noch einen Tool-Aufruf geliefert.</translation>
    </message>
    <message>
        <source>Empty response from API.</source>
        <translation>Leere Antwort der API.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). Try a simpler request, reduce the number of tracks/measures, or increase the token limit in Settings.</source>
        <translation>Die Antwort wurde abgeschnitten (Token-Limit der Ausgabe erreicht). Versuche eine einfachere Anfrage, verringere die Anzahl der Spuren/Takte oder erhöhe das Token-Limit in den Einstellungen.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). This request may be too complex for Simple mode. Switch to Agent mode for large compositions.</source>
        <translation>Die Antwort wurde abgeschnitten (Token-Limit der Ausgabe erreicht). Diese Anfrage ist für den Einfach-Modus vielleicht zu komplex. Wechsle für große Kompositionen in den Agent-Modus.</translation>
    </message>
    <message>
        <source>Request timed out - no more data arrived from the server. With a local model the answer may simply need longer than the current limit; with a remote provider the connection dropped.</source>
        <translation>Zeitüberschreitung bei der Anfrage - vom Server kamen keine Daten mehr an. Bei einem lokalen Modell braucht die Antwort vielleicht einfach länger als das aktuelle Limit; bei einem entfernten Anbieter ist die Verbindung abgebrochen.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection changed to the ChatGPT plan meanwhile. Please send the request again.</source>
        <translation>Streaming ist fehlgeschlagen (%1), und die KI-Verbindung wurde inzwischen auf das ChatGPT-Abo umgestellt. Sende die Anfrage erneut.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection settings changed meanwhile. Please send the request again.</source>
        <translation>Streaming ist fehlgeschlagen (%1), und die Einstellungen der KI-Verbindung wurden inzwischen geändert. Sende die Anfrage erneut.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) — retrying without streaming…</source>
        <translation>Streaming ist fehlgeschlagen (%1) — neuer Versuch ohne Streaming…</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2 %3</source>
        <translation>Streaming-Fehler (HTTP %1): %2 %3</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2</source>
        <translation>Streaming-Fehler (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Gemini streaming error (HTTP %1): %2
%3</source>
        <translation>Gemini-Streaming-Fehler (HTTP %1): %2
%3</translation>
    </message>
    <message>
        <source>The answer reached the output token limit before it was complete. Ask for less at once, raise or switch off the token limit in Settings, or use Agent mode for large compositions.</source>
        <translation>Die Antwort hat das Token-Limit der Ausgabe erreicht, bevor sie vollständig war. Bitte um weniger auf einmal, erhöhe oder deaktiviere das Token-Limit in den Einstellungen oder nutze den Agent-Modus für große Kompositionen.</translation>
    </message>
    <message>
        <source>Streaming error: %1</source>
        <translation>Streaming-Fehler: %1</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.</source>
        <translation>Claude hat mitten in der Antwort aufgehört (%1, HTTP %2): %3 Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1): %2</source>
        <translation>Claude hat mitten in der Antwort aufgehört (%1): %2</translation>
    </message>
    <message>
        <source>No model selected for the ChatGPT plan. Pick one of your plan&apos;s models in Settings &gt; MidiPilot AI.</source>
        <translation>Für das ChatGPT-Abo ist kein Modell gewählt. Wähle in Einstellungen &gt; MidiPilot AI eines der Modelle deines Abos.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Please check your internet connection.</source>
        <translation>Der ChatGPT-Anmeldedienst ist nicht erreichbar. Prüfe deine Internetverbindung.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1). The request was not sent on.</source>
        <translation>Die API des ChatGPT-Abos hat mit einer unerwarteten Weiterleitung geantwortet (HTTP %1). Die Anfrage wurde nicht weitergeleitet.</translation>
    </message>
    <message>
        <source>Unable to connect to the ChatGPT plan API. Please check your internet connection.</source>
        <translation>Verbindung zur API des ChatGPT-Abos nicht möglich. Prüfe deine Internetverbindung.</translation>
    </message>
    <message>
        <source>Network error talking to the ChatGPT plan API: %1</source>
        <translation>Netzwerkfehler bei der Kommunikation mit der API des ChatGPT-Abos: %1</translation>
    </message>
    <message>
        <source>The model stopped its answer (content filter).</source>
        <translation>Das Modell hat seine Antwort abgebrochen (Inhaltsfilter).</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended incomplete (%1).</source>
        <translation>Die Antwort des ChatGPT-Abos ist unvollständig geendet (%1).</translation>
    </message>
    <message>
        <source>no reason given</source>
        <translation>kein Grund angegeben</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended without output - the model returned no text and no tool call.</source>
        <translation>Die Antwort des ChatGPT-Abos ist ohne Ausgabe geendet - das Modell hat weder Text noch einen Tool-Aufruf geliefert.</translation>
    </message>
    <message>
        <source>ChatGPT plan busy - retrying in %1 s (%2/%3)...</source>
        <translation>ChatGPT-Abo ausgelastet - neuer Versuch in %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Signed out of ChatGPT - the test was stopped.</source>
        <translation>Von ChatGPT abgemeldet - der Test wurde gestoppt.</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Use &quot;Continue with ChatGPT&quot; first.</source>
        <translation>Nicht mit ChatGPT angemeldet. Nutze zuerst „Mit ChatGPT fortfahren“.</translation>
    </message>
    <message>
        <source>Signed in, but plan usage was not granted for MidiEditor AI. Grant access in the account card.</source>
        <translation>Angemeldet, aber die Nutzung des Abos wurde für MidiEditor AI nicht erlaubt. Erteile den Zugriff in der Kontokarte.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Deine ChatGPT-Anmeldung ist abgelaufen. Melde dich erneut an.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>Der ChatGPT-Anmeldedienst ist nicht erreichbar.</translation>
    </message>
    <message>
        <source>Connection test timed out.</source>
        <translation>Zeitüberschreitung beim Verbindungstest.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1).</source>
        <translation>Die API des ChatGPT-Abos hat mit einer unerwarteten Weiterleitung geantwortet (HTTP %1).</translation>
    </message>
    <message>
        <source>Unable to reach the ChatGPT plan API: %1</source>
        <translation>API des ChatGPT-Abos nicht erreichbar: %1</translation>
    </message>
    <message>
        <source>Signed in, but your plan lists no models for MidiEditor AI.</source>
        <translation>Angemeldet, aber dein Abo listet keine Modelle für MidiEditor AI auf.</translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>Angemeldet - %n Modell in deinem Abo verfügbar.</numerusform>
            <numerusform>Angemeldet - %n Modelle in deinem Abo verfügbar.</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - nicht angemeldet. Melde dich in Einstellungen &gt; MidiPilot AI mit ChatGPT an.</translation>
    </message>
    <message>
        <source>ChatGPT plan - plan usage was not granted for this sign-in. Grant access in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - die Nutzung des Abos wurde für diese Anmeldung nicht erlaubt. Erteile den Zugriff in Einstellungen &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - deine Anmeldung ist abgelaufen. Melde dich in Einstellungen &gt; MidiPilot AI erneut an.</translation>
    </message>
    <message>
        <source>ChatGPT plan - the request was stopped because you signed out of ChatGPT.</source>
        <translation>ChatGPT-Abo - die Anfrage wurde gestoppt, weil du dich von ChatGPT abgemeldet hast.</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (Gemini produced an invalid function call — try a different model or simpler prompt)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1) (Gemini hat einen ungültigen Funktionsaufruf erzeugt — probiere ein anderes Modell oder einen einfacheren Prompt)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (response cut off — increase max tokens or reduce request size)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1) (Antwort abgeschnitten — erhöhe die maximale Token-Zahl oder verkleinere die Anfrage)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1) (vom Sicherheitsfilter von Gemini blockiert)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (model spent its budget on hidden thinking — try disabling thinking or lowering reasoning effort)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1) (das Modell hat sein Budget für verborgenes Denken verbraucht — deaktiviere das Denken oder senke den Denkaufwand)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (the model returned no text and no tool call — try rephrasing the prompt)</source>
        <translation>Gemini hat ohne Ausgabe geendet (finishReason=%1) (das Modell hat weder Text noch einen Tool-Aufruf geliefert — formuliere den Prompt um)</translation>
    </message>
    <message>
        <source>Your Hugging Face credits are used up (HTTP 402). Wait until the next month&apos;s free credits arrive, or add credits at %1</source>
        <translation>Deine Hugging-Face-Credits sind aufgebraucht (HTTP 402). Warte, bis die kostenlosen Credits des nächsten Monats eintreffen, oder lade Credits auf unter %1</translation>
    </message>
    <message>
        <source>Hugging Face refused the access token (HTTP 403). It needs the permission &quot;Make calls to Inference Providers&quot;. Edit the token at %1 and try again.</source>
        <translation>Hugging Face hat das Zugriffstoken abgelehnt (HTTP 403). Es braucht die Berechtigung „Make calls to Inference Providers“. Bearbeite das Token unter %1 und versuche es erneut.</translation>
    </message>
</context>
<context>
    <name>AiSettingsWidget</name>
    <message>
        <source>Named endpoint configurations: provider, base URL, API key and model.
Selecting one fills the fields below - nothing is stored until you
press OK. Editing a field afterwards switches back to (No profile).
Not to be confused with Prompt Profiles, which bind system prompts
to models.</source>
        <translation>Benannte Endpunkt-Konfigurationen: Anbieter, Basis-URL, API-Schlüssel und Modell.
Die Auswahl füllt die Felder darunter - gespeichert wird erst, wenn du
OK drückst. Änderst du danach ein Feld, springt die Auswahl zurück auf (Kein Profil).
Nicht zu verwechseln mit Prompt-Profilen, die Systemprompts
an Modelle binden.</translation>
    </message>
    <message>
        <source>Save as…</source>
        <translation>Speichern unter…</translation>
    </message>
    <message>
        <source>Store the current provider, base URL, API key and model under a name.
This is also how a profile is edited: the name of the profile on
screen is pre-filled - keep it to update that profile (you are
asked first), or type a new one to save a copy or rename it.</source>
        <translation>Speichert den aktuellen Anbieter, die Basis-URL, den API-Schlüssel und das Modell unter einem Namen.
So wird auch ein Profil bearbeitet: Der Name des angezeigten Profils
ist vorausgefüllt - behalte ihn, um dieses Profil zu aktualisieren (du wirst
vorher gefragt), oder gib einen neuen ein, um eine Kopie zu speichern oder es umzubenennen.</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Delete the selected provider profile. The fields keep their values.</source>
        <translation>Löscht das gewählte Anbieterprofil. Die Felder behalten ihre Werte.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider profile
appears as its own entry - picking one fills base URL, API key and
model from that profile, exactly like picking it in the row above.
The plain &quot;Custom&quot; entry is the unsaved, ad-hoc endpoint.</source>
        <translation>Wohin die Anfragen gehen. Unter dem Trenner erscheint jedes gespeicherte Anbieterprofil
als eigener Eintrag - die Auswahl füllt Basis-URL, API-Schlüssel und
Modell aus diesem Profil, genau wie die Auswahl in der Zeile darüber.
Der einfache Eintrag „Benutzerdefiniert“ ist der nicht gespeicherte Ad-hoc-Endpunkt.</translation>
    </message>
    <message>
        <source>Use:</source>
        <extracomment>label before the choice how OpenAI is paid for: &quot;ChatGPT plan&quot; or &quot;API key&quot;</extracomment>
        <translation>Verwenden:</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT-Abo</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>API-Schlüssel</translation>
    </message>
    <message>
        <source>Sign in with your ChatGPT account. Eligible usage counts toward your
ChatGPT plan instead of being billed to an API key.</source>
        <translation>Melde dich mit deinem ChatGPT-Konto an. Berechtigte Nutzung wird auf dein
ChatGPT-Abo angerechnet, statt einem API-Schlüssel in Rechnung gestellt zu werden.</translation>
    </message>
    <message>
        <source>Use your OpenAI API key. Requests are billed to your OpenAI API account.</source>
        <translation>Verwende deinen OpenAI-API-Schlüssel. Anfragen werden deinem OpenAI-API-Konto in Rechnung gestellt.</translation>
    </message>
    <message>
        <source>Not available on this system: signing in with ChatGPT needs a
system signature check that this platform does not provide.</source>
        <translation>Auf diesem System nicht verfügbar: Die Anmeldung mit ChatGPT braucht eine
Signaturprüfung des Systems, die diese Plattform nicht bietet.</translation>
    </message>
    <message>
        <source>Account:</source>
        <translation>Konto:</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Modellliste vom Anbieter aktualisieren</translation>
    </message>
    <message>
        <source>Streaming OK</source>
        <translation>Streaming OK</translation>
    </message>
    <message>
        <source>Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request.</source>
        <translation>Hebt die vorübergehende Streaming-Sperre für das gewählte Modell auf und versucht es bei der nächsten Anfrage wieder mit Live-Streaming.</translation>
    </message>
    <message>
        <source>Manage favourites…</source>
        <translation>Favoriten verwalten…</translation>
    </message>
    <message>
        <source>Pick the models that should appear in the dropdowns.
Image / audio / video / embedding models are filtered out automatically.</source>
        <translation>Wähle die Modelle, die in den Auswahllisten erscheinen sollen.
Bild-, Audio-, Video- und Embedding-Modelle werden automatisch ausgeblendet.</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Prompt-Profile…</translation>
    </message>
    <message>
        <source>Bind a custom system prompt to specific models.
Useful when one model needs different rules than others
(e.g. the shipped &apos;GPT-5.5 Decisive&apos; built-in).</source>
        <translation>Bindet einen eigenen Systemprompt an bestimmte Modelle.
Nützlich, wenn ein Modell andere Regeln braucht als die übrigen
(z. B. das mitgelieferte Standardprofil ‚GPT-5.5 Decisive‘).</translation>
    </message>
    <message>
        <source>Automatic (the model&apos;s maximum)</source>
        <translation>Automatisch (Maximum des Modells)</translation>
    </message>
    <message>
        <source>The most tokens one answer may use - thinking counts toward it.
Automatic lets the model use its full output capacity (recommended).
A step caps the cost of a single answer; a step above what the selected
model can write is lowered to the model&apos;s maximum.
Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic.</source>
        <translation>Die meisten Token, die eine Antwort verbrauchen darf - das Denken zählt mit.
Bei Automatisch nutzt das Modell seine volle Ausgabekapazität (empfohlen).
Eine Stufe begrenzt die Kosten einer einzelnen Antwort; eine Stufe über dem,
was das gewählte Modell schreiben kann, wird auf das Maximum des Modells gesenkt.
Der Agent-Modus mit OpenAI-Modellen GPT-5 und GPT-6 läuft immer auf Automatisch.</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Aktualisierung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Eine ChatGPT-Anmeldung kann nicht als Anbieterprofil gespeichert werden.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT first (Continue with ChatGPT above).</source>
        <translation>Melde dich zuerst mit ChatGPT an („Mit ChatGPT fortfahren“ oben).</translation>
    </message>
    <message>
        <source>Already loading your plan&apos;s models...</source>
        <translation>Die Modelle deines Abos werden bereits geladen...</translation>
    </message>
    <message>
        <source>Checking your ChatGPT sign-in (loads the model list, uses no plan usage)...</source>
        <translation>Deine ChatGPT-Anmeldung wird geprüft (lädt die Modellliste, verbraucht keine Abo-Nutzung)...</translation>
    </message>
    <message>
        <source>Loading your plan&apos;s models…</source>
        <translation>Modelle deines Abos werden geladen…</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Deine ChatGPT-Anmeldung ist abgelaufen. Melde dich erneut an.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>Der ChatGPT-Anmeldedienst ist nicht erreichbar.</translation>
    </message>
    <message>
        <source>ChatGPT plan: %1</source>
        <translation>ChatGPT-Abo: %1</translation>
    </message>
    <message>
        <source>ChatGPT plan check failed: %1</source>
        <translation>Prüfung des ChatGPT-Abos fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.</source>
        <translation>Live-Streaming ist für dieses Modell in dieser Sitzung sowohl im Einfach- als auch im Agent-Modus fehlgeschlagen. Wähle es aus und klicke auf „Streaming erzwingen“, um es erneut zu versuchen.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.</source>
        <translation>Live-Streaming ist in dieser Sitzung im Einfach-Modus fehlgeschlagen. Der Agent-Modus streamt weiterhin. Wähle es aus und klicke auf „Streaming erzwingen“, um den Einfach-Modus erneut zu versuchen.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.</source>
        <translation>Live-Streaming ist in dieser Sitzung im Agent-Modus fehlgeschlagen. Der Einfach-Modus streamt weiterhin. Wähle es aus und klicke auf „Streaming erzwingen“, um den Agent-Modus erneut zu versuchen.</translation>
    </message>
    <message>
        <source>(click refresh to load your plan&apos;s models)</source>
        <translation>(zum Laden der Modelle deines Abos auf Aktualisieren klicken)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(anmelden, um die Modelle deines Abos zu laden)</translation>
    </message>
    <message>
        <source>Force Streaming (Simple + Agent blocked)</source>
        <translation>Streaming erzwingen (Einfach + Agent gesperrt)</translation>
    </message>
    <message>
        <source>Streaming was disabled for this model in both Simple and Agent mode this session.</source>
        <translation>Das Streaming wurde für dieses Modell in dieser Sitzung sowohl im Einfach- als auch im Agent-Modus deaktiviert.</translation>
    </message>
    <message>
        <source>Force Streaming (Simple Mode blocked)</source>
        <translation>Streaming erzwingen (Einfach-Modus gesperrt)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Simple Mode this session. Agent Mode still streams.</source>
        <translation>Das Streaming wurde in dieser Sitzung für den Einfach-Modus deaktiviert. Der Agent-Modus streamt weiterhin.</translation>
    </message>
    <message>
        <source>Force Streaming (Agent Mode blocked)</source>
        <translation>Streaming erzwingen (Agent-Modus gesperrt)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Agent Mode this session. Simple Mode still streams.</source>
        <translation>Das Streaming wurde in dieser Sitzung für den Agent-Modus deaktiviert. Der Einfach-Modus streamt weiterhin.</translation>
    </message>
    <message>
        <source>Not used with the ChatGPT plan</source>
        <translation>Beim ChatGPT-Abo nicht verwendet</translation>
    </message>
    <message>
        <source>This model: up to %1 - used instead</source>
        <translation>Dieses Modell: bis zu %1 - wird stattdessen verwendet</translation>
    </message>
    <message>
        <source>This model: up to %1</source>
        <translation>Dieses Modell: bis zu %1</translation>
    </message>
    <message>
        <source>Models: enter a base URL, then click 🔄 to fetch them</source>
        <translation>Modelle: Basis-URL eingeben, dann auf 🔄 klicken, um sie abzurufen</translation>
    </message>
    <message>
        <source>Models: sign in, then click 🔄 to load your plan&apos;s models</source>
        <translation>Modelle: anmelden, dann auf 🔄 klicken, um die Modelle deines Abos zu laden</translation>
    </message>
    <message>
        <source>Models: built-in list (click 🔄 to fetch from provider)</source>
        <translation>Modelle: eingebaute Liste (auf 🔄 klicken, um sie vom Anbieter abzurufen)</translation>
    </message>
    <message>
        <source>today</source>
        <translation>heute</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>gestern</translation>
    </message>
    <message>
        <source>Enter the endpoint&apos;s base URL first.</source>
        <translation>Gib zuerst die Basis-URL des Endpunkts ein.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Modelle von %1 werden abgerufen…</translation>
    </message>
    <message>
        <source>(not used with the ChatGPT plan)</source>
        <translation>(beim ChatGPT-Abo nicht verwendet)</translation>
    </message>
    <message>
        <source>(not required for Ollama)</source>
        <translation>(für Ollama nicht erforderlich)</translation>
    </message>
    <message>
        <source>(not required for a local endpoint)</source>
        <translation>(für einen lokalen Endpunkt nicht erforderlich)</translation>
    </message>
    <message>
        <source>(No profile)</source>
        <translation>(Kein Profil)</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI-Modelle</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile&apos;s token - chosen on the %1 page.</source>
        <translation>Die MIDI-Modelle (MidiCreator, Song Plan) laufen mit dem Token dieses Profils auf den Spaces - gewählt auf der Seite %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this profile&apos;s token: choose it on the %1 page.</source>
        <translation>Die MIDI-Modelle (MidiCreator, Song Plan) können mit dem Token dieses Profils auf den Spaces laufen: Wähle es auf der Seite %1.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; loaded into the fields.</source>
        <translation>Anbieterprofil „%1“ in die Felder geladen.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Anbieterprofil speichern</translation>
    </message>
    <message>
        <source>Save or update provider profile</source>
        <translation>Anbieterprofil speichern oder aktualisieren</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model).
Keep the name to update that profile, or type a new one to save a copy:</source>
        <translation>Name für diesen Endpunkt (Anbieter, Basis-URL, API-Schlüssel und Modell).
Behalte den Namen, um dieses Profil zu aktualisieren, oder gib einen neuen ein, um eine Kopie zu speichern:</translation>
    </message>
    <message>
        <source>Please enter a name for the profile.</source>
        <translation>Gib einen Namen für das Profil ein.</translation>
    </message>
    <message>
        <source>Update provider profile</source>
        <translation>Anbieterprofil aktualisieren</translation>
    </message>
    <message>
        <source>Update the provider profile &quot;%1&quot;?

Its provider, base URL, API key and model are replaced by what the fields show now.</source>
        <translation>Das Anbieterprofil „%1“ aktualisieren?

Anbieter, Basis-URL, API-Schlüssel und Modell werden durch das ersetzt, was die Felder jetzt zeigen.</translation>
    </message>
    <message>
        <source>Could not store the profile.</source>
        <translation>Das Profil konnte nicht gespeichert werden.</translation>
    </message>
    <message>
        <source>Rename provider profile</source>
        <translation>Anbieterprofil umbenennen</translation>
    </message>
    <message>
        <source>&quot;%1&quot; was saved, and the profile &quot;%2&quot; still describes the same endpoint.

Delete &quot;%2&quot; as well, so &quot;%1&quot; simply replaces it? Answer No to keep both.</source>
        <translation>„%1“ wurde gespeichert, und das Profil „%2“ beschreibt weiterhin denselben Endpunkt.

„%2“ ebenfalls löschen, sodass „%1“ es einfach ersetzt? Mit Nein behältst du beide.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; saved.</source>
        <translation>Anbieterprofil „%1“ gespeichert.</translation>
    </message>
    <message>
        <source>Delete provider profile</source>
        <translation>Anbieterprofil löschen</translation>
    </message>
    <message>
        <source>Delete the provider profile &quot;%1&quot;? The fields keep their current values.</source>
        <translation>Das Anbieterprofil „%1“ löschen? Die Felder behalten ihre aktuellen Werte.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; deleted.</source>
        <translation>Anbieterprofil „%1“ gelöscht.</translation>
    </message>
    <message numerus="yes">
        <source>%Ln token(s)</source>
        <translation>
            <numerusform>%Ln Token</numerusform>
            <numerusform>%Ln Token</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>Angemeldet - %n Modell in deinem Abo verfügbar.</numerusform>
            <numerusform>Angemeldet - %n Modelle in deinem Abo verfügbar.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>vor %n Tag</numerusform>
            <numerusform>vor %n Tagen</numerusform>
        </translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1 — refresh recommended</source>
        <translation>Modelle aus deinem ChatGPT-Abo, aktualisiert %1 — Aktualisierung empfohlen</translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1</source>
        <translation>Modelle aus deinem ChatGPT-Abo, aktualisiert %1</translation>
    </message>
    <message>
        <source>Models updated %1 — refresh recommended</source>
        <translation>Modelle aktualisiert %1 — Aktualisierung empfohlen</translation>
    </message>
    <message>
        <source>Models updated %1</source>
        <translation>Modelle aktualisiert %1</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Plan usage is not granted yet - use &quot;Grant access&quot; above.</source>
        <translation>Die Nutzung des Abos ist noch nicht erlaubt - nutze oben „Zugriff erteilen“.</translation>
    </message>
    <message>
        <source>The selected model &quot;%1&quot; is not on your plan&apos;s list.</source>
        <translation>Das gewählte Modell „%1“ steht nicht auf der Liste deines Abos.</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Einfach+Agent)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Einfach)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agent)</translation>
    </message>
    <message>
        <source>Ollama (local)</source>
        <translation>Ollama (lokal)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Benutzerdefiniert</translation>
    </message>
    <message>
        <source>Provider profile:</source>
        <translation>Anbieterprofil:</translation>
    </message>
    <message>
        <source>Provider:</source>
        <translation>Anbieter:</translation>
    </message>
    <message>
        <source>Base URL:</source>
        <translation>Basis-URL:</translation>
    </message>
    <message>
        <source>API Key:</source>
        <translation>API-Schlüssel:</translation>
    </message>
    <message>
        <source>Show</source>
        <extracomment>button: show the API key in plain text</extracomment>
        <translation>Anzeigen</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modell:</translation>
    </message>
    <message>
        <source>Token Limit:</source>
        <translation>Token-Limit:</translation>
    </message>
    <message>
        <source>Thinking:</source>
        <translation>Denken:</translation>
    </message>
    <message>
        <source>Enable reasoning (for o-series and GPT-5.x models)</source>
        <translation>Denken aktivieren (für Modelle der o-Serie und GPT-5.x)</translation>
    </message>
    <message>
        <source>Reasoning Effort:</source>
        <translation>Denkaufwand:</translation>
    </message>
    <message>
        <source>None (no reasoning, fastest)</source>
        <translation>Keiner (kein Denken, am schnellsten)</translation>
    </message>
    <message>
        <source>Low (fast, less thorough)</source>
        <translation>Niedrig (schnell, weniger gründlich)</translation>
    </message>
    <message>
        <source>Medium (balanced)</source>
        <translation>Mittel (ausgewogen)</translation>
    </message>
    <message>
        <source>High (thorough, slower)</source>
        <translation>Hoch (gründlich, langsamer)</translation>
    </message>
    <message>
        <source>Extra High (most thorough)</source>
        <translation>Sehr hoch (am gründlichsten)</translation>
    </message>
    <message>
        <source>Max (GPT-6 Astra, Claude; other models use Extra High)</source>
        <translation>Max (GPT-6 Astra, Claude; andere Modelle nutzen Sehr hoch)</translation>
    </message>
    <message>
        <source>Live Streaming:</source>
        <translation>Live-Streaming:</translation>
    </message>
    <message>
        <source>Context Range:</source>
        <translation>Kontextbereich:</translation>
    </message>
    <message>
        <source>FFXIV Mode:</source>
        <translation>FFXIV-Modus:</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode</source>
        <translation>FFXIV-Barden-Performance-Modus aktivieren</translation>
    </message>
    <message>
        <source>System Prompts:</source>
        <translation>Systemprompts:</translation>
    </message>
    <message>
        <source>Edit System Prompts...</source>
        <translation>Systemprompts bearbeiten...</translation>
    </message>
    <message>
        <source>Open the system prompt editor to customize AI behavior</source>
        <translation>Öffnet den Systemprompt-Editor, um das Verhalten der KI anzupassen</translation>
    </message>
    <message>
        <source>Agent Max Steps:</source>
        <translation>Max. Agent-Schritte:</translation>
    </message>
    <message>
        <source>Limit steps per request</source>
        <translation>Schritte pro Anfrage begrenzen</translation>
    </message>
    <message>
        <source>AI saves your file:</source>
        <translation>KI speichert deine Datei:</translation>
    </message>
    <message>
        <source>Ask each time</source>
        <translation>Jedes Mal fragen</translation>
    </message>
    <message>
        <source>Always save a copy</source>
        <translation>Immer eine Kopie speichern</translation>
    </message>
    <message>
        <source>Always overwrite</source>
        <translation>Immer überschreiben</translation>
    </message>
    <message>
        <source>No extra context</source>
        <translation>Kein zusätzlicher Kontext</translation>
    </message>
    <message>
        <source>&lt;b&gt;MCP Server&lt;/b&gt;</source>
        <translation>&lt;b&gt;MCP-Server&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Enable:</source>
        <translation>Aktivieren:</translation>
    </message>
    <message>
        <source>Start MCP server on launch</source>
        <translation>MCP-Server beim Start starten</translation>
    </message>
    <message>
        <source>Port:</source>
        <translation>Port:</translation>
    </message>
    <message>
        <source>TCP port for the MCP server (localhost only).</source>
        <translation>TCP-Port für den MCP-Server (nur localhost).</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Gestoppt</translation>
    </message>
    <message>
        <source>Auth Token:</source>
        <translation>Auth-Token:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Erzeugen</translation>
    </message>
    <message>
        <source>Client Config:</source>
        <translation>Client-Konfiguration:</translation>
    </message>
    <message>
        <source>Copy MCP Config to Clipboard</source>
        <translation>MCP-Konfiguration in die Zwischenablage kopieren</translation>
    </message>
    <message>
        <source>Copied!</source>
        <translation>Kopiert!</translation>
    </message>
    <message>
        <source>Test Connection</source>
        <translation>Verbindung testen</translation>
    </message>
    <message>
        <source>Please enter an API key first.</source>
        <translation>Gib zuerst einen API-Schlüssel ein.</translation>
    </message>
    <message>
        <source>Testing connection...</source>
        <translation>Verbindung wird getestet...</translation>
    </message>
    <message>
        <source>Hide</source>
        <extracomment>button: hide the API key again</extracomment>
        <translation>Ausblenden</translation>
    </message>
    <message>
        <source>MidiPilot AI</source>
        <translation>MidiPilot AI</translation>
    </message>
    <message>
        <source>Configure the AI API connection for MidiPilot. Select your provider, enter an API key (if required), and choose a model.</source>
        <translation>Konfiguriere die KI-API-Verbindung für MidiPilot. Wähle deinen Anbieter, gib einen API-Schlüssel ein (falls nötig) und wähle ein Modell.</translation>
    </message>
    <message>
        <source>Stream agent responses live (text + tool-call arguments)</source>
        <translation>Agent-Antworten live streamen (Text + Argumente der Tool-Aufrufe)</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot streams the AI&apos;s response token-by-token instead of waiting for the full reply. Recommended; turn off only if your network is flaky or your provider&apos;s SSE implementation is buggy.
The ChatGPT plan always streams - OpenAI requires it for plan requests - whatever this setting says.</source>
        <translation>Wenn aktiviert, streamt MidiPilot die Antwort der KI Token für Token, statt auf die vollständige Antwort zu warten. Empfohlen; schalte es nur aus, wenn dein Netzwerk instabil ist oder die SSE-Implementierung deines Anbieters fehlerhaft ist.
Das ChatGPT-Abo streamt immer - OpenAI verlangt das für Anfragen mit dem Abo - egal, was hier eingestellt ist.</translation>
    </message>
    <message numerus="yes">
        <source> measure(s)</source>
        <comment>spin box suffix</comment>
        <extracomment>spin box suffix after the number of measures (with its leading space)</extracomment>
        <translation>
            <numerusform> Takt</numerusform>
            <numerusform> Takte</numerusform>
        </translation>
    </message>
    <message>
        <source>Off (no surrounding context)</source>
        <translation>Aus (kein umgebender Kontext)</translation>
    </message>
    <message>
        <source>Number of measures before and after the cursor to include as context.
Higher values give the AI more musical context but cost more tokens.
Set to 0 to disable surrounding context.</source>
        <translation>Anzahl der Takte vor und nach dem Cursor, die als Kontext mitgeschickt werden.
Höhere Werte geben der KI mehr musikalischen Kontext, kosten aber mehr Token.
Mit 0 wird der umgebende Kontext deaktiviert.</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:
- All notes in C3-C6 (MIDI 48-84), player auto-transposes
- Monophonic per track (one note at a time)
- Track names must match valid instrument names
- Drums are separate tonal tracks (no GM drum kit)
- Each track needs its own channel with program_change at tick 0</source>
        <translation>Wenn aktiviert, beschränkt MidiPilot die Ausgabe auf die Regeln der FFXIV-Barden-Performance:
- Alle Noten in C3-C6 (MIDI 48-84), der Player transponiert automatisch
- Monophon pro Spur (immer nur eine Note)
- Spurnamen müssen gültigen Instrumentennamen entsprechen
- Schlagzeug sind getrennte tonale Spuren (kein GM-Schlagzeug)
- Jede Spur braucht einen eigenen Kanal mit program_change bei Tick 0</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>system prompts: customised</comment>
        <translation>Benutzerdefiniert</translation>
    </message>
    <message>
        <source>Default</source>
        <comment>system prompts: the built-in ones</comment>
        <translation>Standard</translation>
    </message>
    <message>
        <source>Off: the Agent keeps working until the task is done - Stop in the panel
ends a run at any time. On: at the number set, the Agent asks whether
to continue.</source>
        <translation>Aus: Der Agent arbeitet weiter, bis die Aufgabe erledigt ist - Stopp im Bereich
beendet einen Lauf jederzeit. Ein: Bei der eingestellten Zahl fragt der Agent,
ob er weitermachen soll.</translation>
    </message>
    <message>
        <source>Steps (rounds of tool calls) per request before the Agent asks whether
to continue (1-999).</source>
        <translation>Schritte (Runden von Tool-Aufrufen) pro Anfrage, bevor der Agent fragt,
ob er weitermachen soll (1-999).</translation>
    </message>
    <message>
        <source>When MidiPilot or an MCP client saves a document you opened from a MIDI file:
- Ask each time: the AI asks you whether to overwrite the file or save a copy
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); your answer counts for that tab.
- Always save a copy: the file stays untouched, the tab continues on the copy.
- Always overwrite: the file itself is saved, like Ctrl+S.
Other files are never overwritten by the AI.</source>
        <extracomment>the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)</extracomment>
        <translation>Wenn MidiPilot oder ein MCP-Client ein Dokument speichert, das du aus einer MIDI-Datei geöffnet hast:
- Jedes Mal fragen: Die KI fragt dich, ob die Datei überschrieben oder eine Kopie gespeichert werden soll
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); deine Antwort gilt für diesen Tab.
- Immer eine Kopie speichern: Die Datei bleibt unangetastet, der Tab wird mit der Kopie fortgesetzt.
- Immer überschreiben: Die Datei selbst wird gespeichert, wie mit Strg+S.
Andere Dateien überschreibt die KI nie.</translation>
    </message>
    <message numerus="yes">
        <source>±%n measure(s) around cursor</source>
        <translation>
            <numerusform>±%n Takt um den Cursor</numerusform>
            <numerusform>±%n Takte um den Cursor</numerusform>
        </translation>
    </message>
    <message>
        <source>When enabled, MidiEditor exposes its MIDI editing tools via the
Model Context Protocol (MCP). Any MCP-compatible AI client
(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect
and use the tools to edit MIDI files.</source>
        <translation>Wenn aktiviert, stellt MidiEditor seine MIDI-Bearbeitungswerkzeuge über das
Model Context Protocol (MCP) bereit. Jeder MCP-fähige KI-Client
(Claude Desktop, VS Code Copilot, Cursor usw.) kann sich verbinden
und die Werkzeuge nutzen, um MIDI-Dateien zu bearbeiten.</translation>
    </message>
    <message>
        <source>(optional - leave empty for no auth)</source>
        <translation>(optional - leer lassen für keine Authentifizierung)</translation>
    </message>
    <message>
        <source>Optional Bearer token for authentication.
If set, MCP clients must include it in the Authorization header.</source>
        <translation>Optionales Bearer-Token zur Authentifizierung.
Wenn gesetzt, müssen MCP-Clients es im Authorization-Header mitsenden.</translation>
    </message>
    <message>
        <source>Copies the JSON config snippet that MCP clients need.
Paste it into your client&apos;s MCP configuration file.</source>
        <translation>Kopiert den JSON-Konfigurationsausschnitt, den MCP-Clients brauchen.
Füge ihn in die MCP-Konfigurationsdatei deines Clients ein.</translation>
    </message>
    <message>
        <source>Running on port %1</source>
        <translation>Läuft auf Port %1</translation>
    </message>
    <message>
        <source>(enter model name)</source>
        <translation>(Modellnamen eingeben)</translation>
    </message>
    <message>
        <source>Enter a Hugging Face access token. Create one at %1 and give it the permission &quot;Make calls to Inference Providers&quot;.</source>
        <translation>Gib ein Hugging-Face-Zugriffstoken ein. Erstelle eines unter %1 und gib ihm die Berechtigung „Make calls to Inference Providers“.</translation>
    </message>
    <message>
        <source>Task:</source>
        <translation>Aufgabe:</translation>
    </message>
    <message>
        <source>Instructions you write once for a recurring job. Choose a task, and from then on a
short request is enough - MidiPilot and connected MCP clients know the rest.
Tasks are written in the prompt profiles.</source>
        <translation>Anweisungen, die du einmal für eine wiederkehrende Arbeit schreibst. Wähle eine Aufgabe, danach
genügt eine kurze Anfrage - MidiPilot und verbundene MCP-Clients kennen den Rest.
Aufgaben werden in den Prompt-Profilen geschrieben.</translation>
    </message>
    <message>
        <source>None</source>
        <comment>task</comment>
        <extracomment>no task chosen</extracomment>
        <translation>Keine</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered below - chosen on the %1 page.</source>
        <translation>Die MIDI-Modelle (MidiCreator, Song Plan) laufen mit dem unten eingegebenen Token auf den Spaces - gewählt auf der Seite %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token entered below: choose it on the %1 page.</source>
        <translation>Die MIDI-Modelle (MidiCreator, Song Plan) können mit dem unten eingegebenen Token auf den Spaces laufen: Wähle es auf der Seite %1.</translation>
    </message>
</context>
<context>
    <name>AnthropicMessages</name>
    <message>
        <source>Claude: %1 With the API credits of a Max or Team plan, the key must belong to the Console organization linked to the plan (platform.claude.com, Settings &gt; Billing).</source>
        <translation>Claude: %1 Bei den API-Guthaben eines Max- oder Team-Tarifs muss der Schlüssel zur Console-Organisation gehören, die mit dem Tarif verknüpft ist (platform.claude.com, Settings &gt; Billing).</translation>
    </message>
    <message>
        <source>Claude API error (HTTP 404): %1 - check the model name.</source>
        <translation>Claude-API-Fehler (HTTP 404): %1 - prüfe den Modellnamen.</translation>
    </message>
    <message>
        <source>Claude API error (HTTP %1): %2</source>
        <translation>Claude-API-Fehler (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Claude declined this request (refusal, category: %1). Rephrase the request or pick another model.</source>
        <translation>Claude hat diese Anfrage abgelehnt (Ablehnung, Kategorie: %1). Formuliere die Anfrage um oder wähle ein anderes Modell.</translation>
    </message>
    <message>
        <source>The connection closed before the answer was complete.</source>
        <translation>Die Verbindung wurde geschlossen, bevor die Antwort vollständig war.</translation>
    </message>
    <message>
        <source>Claude produced a tool call with invalid JSON arguments (%1) - usually because one call tried to write too much at once.</source>
        <translation>Claude hat einen Tool-Aufruf mit ungültigen JSON-Argumenten erzeugt (%1) - meist, weil ein Aufruf zu viel auf einmal schreiben wollte.</translation>
    </message>
</context>
<context>
    <name>Appearance</name>
    <message>
        <source>Default</source>
        <comment>colour preset</comment>
        <translation>Standard</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <comment>colour preset</comment>
        <translation>Regenbogen</translation>
    </message>
    <message>
        <source>Neon</source>
        <comment>colour preset</comment>
        <translation>Neon</translation>
    </message>
    <message>
        <source>Fire</source>
        <comment>colour preset</comment>
        <translation>Feuer</translation>
    </message>
    <message>
        <source>Ocean</source>
        <comment>colour preset</comment>
        <translation>Ozean</translation>
    </message>
    <message>
        <source>Pastel</source>
        <comment>colour preset</comment>
        <translation>Pastell</translation>
    </message>
    <message>
        <source>Sakura</source>
        <comment>colour preset</comment>
        <translation>Sakura</translation>
    </message>
    <message>
        <source>AMOLED</source>
        <comment>colour preset</comment>
        <translation>AMOLED</translation>
    </message>
    <message>
        <source>Emerald</source>
        <comment>colour preset</comment>
        <translation>Emerald</translation>
    </message>
    <message>
        <source>Punk</source>
        <comment>colour preset</comment>
        <translation>Punk</translation>
    </message>
    <message>
        <source>Unknown</source>
        <comment>colour preset</comment>
        <translation>Unbekannt</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsWidget</name>
    <message>
        <source>Theme Change</source>
        <translation>Designwechsel</translation>
    </message>
    <message>
        <source>Changing the theme requires restarting the application.
Your current file will be saved and reopened automatically.</source>
        <translation>Für den Designwechsel muss die Anwendung neu gestartet werden.
Die aktuelle Datei wird gespeichert und automatisch wieder geöffnet.</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>Neu starten</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Sprache</translation>
    </message>
    <message>
        <source>The language changes at the next start.</source>
        <translation>Die Sprache ändert sich beim nächsten Start.</translation>
    </message>
    <message>
        <source>Languages...</source>
        <translation>Sprachen...</translation>
    </message>
    <message>
        <source>Download or remove interface languages</source>
        <translation>Oberflächensprachen herunterladen oder entfernen</translation>
    </message>
    <message>
        <source>The interface changes to %1 when the editor restarts.</source>
        <translation>Die Oberfläche wechselt zu %1, wenn der Editor neu startet.</translation>
    </message>
    <message>
        <source>%1 is installed and chosen as the interface language. It is used when the editor restarts.</source>
        <translation>%1 ist installiert und als Oberflächensprache gewählt. Sie wird beim Neustart des Editors verwendet.</translation>
    </message>
    <message>
        <source>The interface returns to English when the editor restarts.</source>
        <translation>Die Oberfläche wechselt beim Neustart des Editors zurück auf Englisch.</translation>
    </message>
    <message>
        <source>Restart now</source>
        <translation>Jetzt neu starten</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>Später</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Darstellung</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>Design</translation>
    </message>
    <message>
        <source>System (Auto)</source>
        <translation>System (automatisch)</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>Dunkel</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>Hell</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>Klassisch</translation>
    </message>
    <message>
        <source>Sakura</source>
        <translation>Sakura</translation>
    </message>
    <message>
        <source>AMOLED</source>
        <translation>AMOLED</translation>
    </message>
    <message>
        <source>Material Dark</source>
        <translation>Material Dark</translation>
    </message>
    <message>
        <source>MidiEditor AI (Default)</source>
        <translation>MidiEditor AI (Standard)</translation>
    </message>
    <message>
        <source>Application Style</source>
        <translation>Anwendungsstil</translation>
    </message>
    <message>
        <source>Color Preset</source>
        <translation>Farbschema</translation>
    </message>
    <message>
        <source>Strip Style</source>
        <translation>Streifenstil</translation>
    </message>
    <message>
        <source>Highlight between octaves</source>
        <translation>Zwischen Oktaven hervorheben</translation>
    </message>
    <message>
        <source>Highlight notes by keys</source>
        <translation>Noten nach Tasten hervorheben</translation>
    </message>
    <message>
        <source>Highlight alternatively</source>
        <translation>Abwechselnd hervorheben</translation>
    </message>
    <message>
        <source>Event Opacity</source>
        <translation>Deckkraft der Ereignisse</translation>
    </message>
    <message>
        <source>Show C3/C6 Range Lines</source>
        <translation>C3/C6-Bereichslinien anzeigen</translation>
    </message>
    <message>
        <source>Smooth Playback Scrolling</source>
        <translation>Gleichmäßiges Scrollen bei der Wiedergabe</translation>
    </message>
    <message>
        <source>Show Program Change Markers</source>
        <translation>Programmwechsel-Marker anzeigen</translation>
    </message>
    <message>
        <source>Show Control Change Markers</source>
        <translation>Control-Change-Marker anzeigen</translation>
    </message>
    <message>
        <source>Show Text/Marker Events</source>
        <translation>Text-/Marker-Ereignisse anzeigen</translation>
    </message>
    <message>
        <source>Auto-show Lyric Timeline</source>
        <translation>Liedtext-Zeitleiste automatisch einblenden</translation>
    </message>
    <message>
        <source>Lyric Color Mode</source>
        <translation>Farbmodus für Liedtext</translation>
    </message>
    <message>
        <source>Fixed Color</source>
        <translation>Feste Farbe</translation>
    </message>
    <message>
        <source>Track Color</source>
        <translation>Spurfarbe</translation>
    </message>
    <message>
        <source>Lyric Block Color</source>
        <translation>Farbe des Textblocks</translation>
    </message>
    <message>
        <source>Marker Color Mode</source>
        <translation>Farbmodus für Marker</translation>
    </message>
    <message>
        <source>By Track</source>
        <translation>Nach Spur</translation>
    </message>
    <message>
        <source>By Channel</source>
        <translation>Nach Kanal</translation>
    </message>
    <message>
        <source>Channel Colors</source>
        <translation>Kanalfarben</translation>
    </message>
    <message>
        <source>Track Colors</source>
        <translation>Spurfarben</translation>
    </message>
    <message>
        <source>Reset Colors</source>
        <translation>Farben zurücksetzen</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message>
        <source>General Events (affecting all channels)</source>
        <translation>Allgemeine Ereignisse (betreffen alle Kanäle)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Spur %1</translation>
    </message>
    <message>
        <source>%1 (cannot be loaded)</source>
        <extracomment>A language in the interface language list whose file is damaged; %1 = the language&apos;s name</extracomment>
        <translation>%1 (kann nicht geladen werden)</translation>
    </message>
    <message>
        <source>The language file for %1 is damaged and cannot be loaded. Download it again under Languages...</source>
        <extracomment>%1 = the language&apos;s name; &quot;Languages...&quot; is the button next to the language list</extracomment>
        <translation>Die Sprachdatei für %1 ist beschädigt und kann nicht geladen werden. Lade sie unter „Sprachen...“ erneut herunter.</translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadDialog</name>
    <message>
        <source>Auto-Fit Voice Load</source>
        <translation>Auto-Fit Stimmenauslastung</translation>
    </message>
    <message>
        <source>Thin the selected range so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Dünnt den gewählten Bereich so aus, dass er in die FFXIV-Mixer-Grenzen passt. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</translation>
    </message>
    <message>
        <source>Thin the selected range where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Dünnt den gewählten Bereich dort aus, wo zu viele Noten gleichzeitig erklingen oder Passagen zu dicht werden. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</translation>
    </message>
    <message>
        <source>Thin the song so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Dünnt den Song so aus, dass er in die FFXIV-Mixer-Grenzen passt. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</translation>
    </message>
    <message>
        <source>Thin the song where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Dünnt den Song dort aus, wo zu viele Noten gleichzeitig erklingen oder Passagen zu dicht werden. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</translation>
    </message>
    <message>
        <source>Density desaturation (per track)</source>
        <translation>Dichteglättung (pro Spur)</translation>
    </message>
    <message>
        <source>Thin passages that are too dense for one FFXIV performer</source>
        <translation>Passagen ausdünnen, die für einen FFXIV-Performer zu dicht sind</translation>
    </message>
    <message>
        <source>Thin passages where the note rate is too dense</source>
        <translation>Passagen ausdünnen, in denen die Notendichte zu hoch ist</translation>
    </message>
    <message>
        <source>mild</source>
        <translation>mild</translation>
    </message>
    <message>
        <source>aggressive</source>
        <translation>aggressiv</translation>
    </message>
    <message>
        <source>In dense runs skip:</source>
        <translation>In dichten Läufen überspringen:</translation>
    </message>
    <message>
        <source>The higher voice of each group survives (in two-voice passages the upper voice carries the melody).</source>
        <translation>Die höhere Stimme jeder Gruppe bleibt erhalten (in zweistimmigen Passagen trägt die Oberstimme die Melodie).</translation>
    </message>
    <message>
        <source>Advanced</source>
        <translation>Erweitert</translation>
    </message>
    <message>
        <source>Voice ceiling:</source>
        <translation>Stimmenobergrenze:</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes. 16 is the documented in-game limit.</source>
        <translation>Maximale Zahl gleichzeitig erklingender Noten. 16 ist das dokumentierte Limit im Spiel.</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes.</source>
        <translation>Maximale Zahl gleichzeitig erklingender Noten.</translation>
    </message>
    <message>
        <source>simultaneous voices</source>
        <translation>gleichzeitige Stimmen</translation>
    </message>
    <message>
        <source>Limit chords to</source>
        <translation>Akkorde begrenzen auf</translation>
    </message>
    <message>
        <source>voices per channel (only in overflows)</source>
        <translation>Stimmen pro Kanal (nur bei Überläufen)</translation>
    </message>
    <message>
        <source>Prefer louder notes (accents) - for files WITHOUT normalized velocity</source>
        <translation>Lautere Noten bevorzugen (Akzente) - für Dateien OHNE normalisierte Anschlagstärke</translation>
    </message>
    <message>
        <source>After Fix X|V Channels all velocities are 100, so loudness carries no information and the higher voice wins. Enable this only for raw files where accents should survive the thinning.</source>
        <translation>Nach „X|V-Kanäle korrigieren“ haben alle Anschlagstärken den Wert 100, die Lautstärke trägt also keine Information, und die höhere Stimme gewinnt. Aktiviere das nur für Rohdateien, in denen Akzente das Ausdünnen überstehen sollen.</translation>
    </message>
    <message>
        <source>Live preview: highlight affected notes in the editor</source>
        <translation>Live-Vorschau: betroffene Noten im Editor hervorheben</translation>
    </message>
    <message>
        <source>Preview as selection</source>
        <translation>Vorschau als Auswahl</translation>
    </message>
    <message>
        <source>Highlights the notes that would be removed. Only needed while &quot;Live preview&quot; is off - with it on the highlight already follows every change.</source>
        <translation>Hebt die Noten hervor, die entfernt würden. Nur nötig, solange „Live-Vorschau“ aus ist - bei eingeschalteter Live-Vorschau folgt die Hervorhebung bereits jeder Änderung.</translation>
    </message>
    <message>
        <source>Select in editor</source>
        <translation>Im Editor auswählen</translation>
    </message>
    <message>
        <source>Closes the dialog and leaves these notes selected instead of removing them - then use any editor operation on them (transpose, move to another track, change velocity).</source>
        <translation>Schließt den Dialog und lässt diese Noten ausgewählt, statt sie zu entfernen - danach kannst du beliebige Editor-Funktionen auf sie anwenden (transponieren, auf eine andere Spur verschieben, Anschlagstärke ändern).</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Anwenden</translation>
    </message>
    <message>
        <source>Apply to tracks</source>
        <translation>Auf Spuren anwenden</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Alle</translation>
    </message>
    <message>
        <source>Visible</source>
        <translation>Sichtbar</translation>
    </message>
    <message>
        <source>None</source>
        <translation>Keine</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Show/hide this track in the editor (undoable)</source>
        <translation>Diese Spur im Editor ein-/ausblenden (rückgängig machbar)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Spur einblenden</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Spur ausblenden</translation>
    </message>
    <message>
        <source>Analysis failed: %1</source>
        <translation>Analyse fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Target: thin about %1% of each selected track (densest passages first) - overall removes %2% of the notes</source>
        <translation>Ziel: etwa %1% jeder gewählten Spur ausdünnen (dichteste Passagen zuerst) - insgesamt werden %2% der Noten entfernt</translation>
    </message>
    <message>
        <source>Nothing to remove - the range already fits.</source>
        <translation>Nichts zu entfernen - der Bereich passt bereits.</translation>
    </message>
    <message>
        <source>Peak afterwards: %1. One Ctrl+Z restores everything.</source>
        <translation>Spitze danach: %1. Einmal Strg+Z stellt alles wieder her.</translation>
    </message>
    <message>
        <source>not applied</source>
        <translation>nicht angewendet</translation>
    </message>
    <message>
        <source>no notes in range</source>
        <translation>keine Noten im Bereich</translation>
    </message>
    <message>
        <source>Apply failed: %1</source>
        <translation>Anwenden fehlgeschlagen: %1</translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) so they fit the FFXIV mixer limits - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>NUR die %n gewählte Note ausdünnen, damit sie in die FFXIV-Mixer-Grenzen passt - alles außerhalb der Auswahl bleibt unverändert. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</numerusform>
            <numerusform>NUR die %n gewählten Noten ausdünnen, damit sie in die FFXIV-Mixer-Grenzen passen - alles außerhalb der Auswahl bleibt unverändert. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>NUR die %n gewählte Note ausdünnen - alles außerhalb der Auswahl bleibt unverändert. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</numerusform>
            <numerusform>NUR die %n gewählten Noten ausdünnen - alles außerhalb der Auswahl bleibt unverändert. Stimmen zählen Noten, die wirklich gleichzeitig erklingen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Skips %1 of every %n note(s) in a dense run (about %2% of the run)</source>
        <translation>
            <numerusform>Überspringt %1 von je %n Note in einem dichten Lauf (etwa %2% des Laufs)</numerusform>
            <numerusform>Überspringt %1 von je %n Noten in einem dichten Lauf (etwa %2% des Laufs)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Peak %1/%2 sounding voices, %n overflow range(s).</source>
        <translation>
            <numerusform>Spitze %1/%2 erklingende Stimmen, %n Überlaufbereich.</numerusform>
            <numerusform>Spitze %1/%2 erklingende Stimmen, %n Überlaufbereiche.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.</source>
        <translation>
            <numerusform>Entfernt %1 von %n Note (%2%): %3, %4 Akkordlimit, %5 Stimmenobergrenze, %6 Notendichte.</numerusform>
            <numerusform>Entfernt %1 von %n Noten (%2%): %3, %4 Akkordlimit, %5 Stimmenobergrenze, %6 Notendichte.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n duplicate(s)</source>
        <comment>Will remove %1 of %n note(s) ...</comment>
        <extracomment>inserted as %3 into &quot;Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.&quot;</extracomment>
        <translation>
            <numerusform>%n Duplikat</numerusform>
            <numerusform>%n Duplikate</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>not applied (%n note(s))</source>
        <translation>
            <numerusform>nicht angewendet (%n Note)</numerusform>
            <numerusform>nicht angewendet (%n Noten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>no removals (%n note(s))</source>
        <translation>
            <numerusform>keine Entfernungen (%n Note)</numerusform>
            <numerusform>keine Entfernungen (%n Noten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>target %1% - -%2 of %n note(s) (%3%)</source>
        <translation>
            <numerusform>Ziel %1% - -%2 von %n Note (%3%)</numerusform>
            <numerusform>Ziel %1% - -%2 von %n Noten (%3%)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: %n note(s) selected - unchanged</source>
        <translation>
            <numerusform>Auto-Fit Stimmenauslastung: %n Note ausgewählt - unverändert</numerusform>
            <numerusform>Auto-Fit Stimmenauslastung: %n Noten ausgewählt - unverändert</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: removed %n note(s), peak %1 -&gt; %2 voices</source>
        <translation>
            <numerusform>Auto-Fit Stimmenauslastung: %n Note entfernt, Spitze %1 -&gt; %2 Stimmen</numerusform>
            <numerusform>Auto-Fit Stimmenauslastung: %n Noten entfernt, Spitze %1 -&gt; %2 Stimmen</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadService</name>
    <message>
        <source>No MIDI file.</source>
        <translation>Keine MIDI-Datei.</translation>
    </message>
    <message>
        <source>Empty tick range.</source>
        <translation>Leerer Tickbereich.</translation>
    </message>
    <message>
        <source>Auto-fit voice load</source>
        <translation>Auto-Fit Stimmenauslastung</translation>
    </message>
</context>
<context>
    <name>AutoUpdater</name>
    <message>
        <source>In-place updates are available on Windows only - the releases page has been opened in your browser.</source>
        <translation>Updates direkt in der Anwendung gibt es nur unter Windows - die Seite mit den Releases wurde in deinem Browser geöffnet.</translation>
    </message>
    <message>
        <source>No download URL available for this release.</source>
        <translation>Für dieses Release ist keine Download-URL verfügbar.</translation>
    </message>
    <message>
        <source>Could not create temporary file for download:
%1</source>
        <translation>Die temporäre Datei für den Download konnte nicht erstellt werden:
%1</translation>
    </message>
    <message>
        <source>Downloading update...</source>
        <translation>Update wird heruntergeladen...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Automatisches Update</translation>
    </message>
    <message>
        <source>Downloading update (%1 MB)...</source>
        <translation>Update wird heruntergeladen (%1 MB)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Download fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Update Error</source>
        <translation>Update-Fehler</translation>
    </message>
    <message>
        <source>Update file not found. Please try again.</source>
        <translation>Die Update-Datei wurde nicht gefunden. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Could not rename the running application.

Make sure you have write permissions to:
%1</source>
        <translation>Die laufende Anwendung konnte nicht umbenannt werden.

Prüfe, ob du Schreibrechte hast für:
%1</translation>
    </message>
    <message>
        <source>Failed to extract the update ZIP.

%1</source>
        <translation>Die Update-ZIP-Datei konnte nicht entpackt werden.

%1</translation>
    </message>
    <message>
        <source>Could not start the extractor (PowerShell).</source>
        <translation>Das Entpackprogramm (PowerShell) konnte nicht gestartet werden.</translation>
    </message>
    <message>
        <source>The extractor timed out.</source>
        <translation>Zeitüberschreitung beim Entpacken.</translation>
    </message>
    <message>
        <source>The update package did not contain %1.

The previous version was restored.</source>
        <translation>Das Update-Paket enthielt %1 nicht.

Die vorherige Version wurde wiederhergestellt.</translation>
    </message>
    <message>
        <source>Update extracted successfully but failed to restart.

Please start %1 manually.</source>
        <translation>Das Update wurde entpackt, aber der Neustart ist fehlgeschlagen.

Starte %1 manuell.</translation>
    </message>
    <message numerus="yes">
        <source>Downloaded file is too small (%n byte(s)). The download may have failed.</source>
        <translation>
            <numerusform>Die heruntergeladene Datei ist zu klein (%n Byte). Der Download ist möglicherweise fehlgeschlagen.</numerusform>
            <numerusform>Die heruntergeladene Datei ist zu klein (%n Bytes). Der Download ist möglicherweise fehlgeschlagen.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatGrid</name>
    <message numerus="yes">
        <source>Only %n beat(s) were found - too few to tell a tempo.</source>
        <translation>
            <numerusform>Nur %n Schlag gefunden - zu wenig, um ein Tempo zu bestimmen.</numerusform>
            <numerusform>Nur %n Schläge gefunden - zu wenig, um ein Tempo zu bestimmen.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatTracker</name>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 muss eine positive Zahl sein</translation>
    </message>
    <message>
        <source>%1 must be at least the hop</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)</extracomment>
        <translation>%1 muss mindestens so groß sein wie der Hop</translation>
    </message>
    <message>
        <source>%1 must not be negative</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 darf nicht negativ sein</translation>
    </message>
    <message>
        <source>%1 must be longer than its two borders</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 muss länger sein als seine beiden Ränder</translation>
    </message>
    <message>
        <source>No beat tracker in &quot;%1&quot; (it needs beat_frontend.onnx, beat_model.onnx and beat_this.json).</source>
        <translation>Kein Beat-Tracker in „%1“ (er braucht beat_frontend.onnx, beat_model.onnx und beat_this.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor.</source>
        <translation>„%1“ beschreibt keinen beat-this-Export für den Editor.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor: %2.</source>
        <extracomment>%1 the file beat_this.json, %2 what is wrong in it (&quot;hop must be a positive number&quot;)</extracomment>
        <translation>„%1“ beschreibt keinen beat-this-Export für den Editor: %2.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - tempo detection is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - die Tempoerkennung ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>The graphics card failed during tempo detection - it ran on the processor.</source>
        <translation>Die Grafikkarte ist bei der Tempoerkennung ausgefallen - sie lief auf dem Prozessor.</translation>
    </message>
    <message>
        <source>No beat tracker loaded.</source>
        <translation>Kein Beat-Tracker geladen.</translation>
    </message>
    <message>
        <source>The recording is too short to tell a tempo.</source>
        <translation>Die Aufnahme ist zu kurz, um ein Tempo zu bestimmen.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s front end returned an unexpected shape.</source>
        <translation>Das Frontend des Beat-Trackers hat eine unerwartete Form zurückgegeben.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s model returned an unexpected shape.</source>
        <translation>Das Modell des Beat-Trackers hat eine unerwartete Form zurückgegeben.</translation>
    </message>
</context>
<context>
    <name>C64Mode</name>
    <message>
        <source>Commodore 64 Sound</source>
        <translation>Commodore-64-Sound</translation>
    </message>
    <message>
        <source>How should Commodore 64 tunes play?</source>
        <translation>Wie sollen Commodore-64-Stücke klingen?</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with authentic C64 timbres.
Emulation — play the original .sid through the cycle-accurate engine.

You can switch anytime. The C64 SoundFont (~11 MB) is downloaded in the background so either choice works instantly later.</source>
        <translation>SoundFont — die konvertierte MIDI mit authentischen C64-Klangfarben abspielen.
Emulation — die originale .sid-Datei über die zyklusgenaue Engine abspielen.

Du kannst jederzeit wechseln. Der C64-SoundFont (~11 MB) wird im Hintergrund heruntergeladen, damit später beide Möglichkeiten sofort funktionieren.</translation>
    </message>
    <message>
        <source>C64 SoundFont</source>
        <translation>C64-SoundFont</translation>
    </message>
    <message>
        <source>Emulation</source>
        <translation>Emulation</translation>
    </message>
</context>
<context>
    <name>C64ModeSwitchWidget</name>
    <message>
        <source>Emulation needs an imported .sid file — C64 stays on SoundFont (chiptune).</source>
        <translation>Die Emulation braucht eine importierte .sid-Datei — C64 bleibt bei SoundFont (Chiptune).</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Emulation is locked — it needs an imported .sid file.
Open a .sid to switch to authentic libsidplayfp playback.</source>
        <translation>C64-Engine: SoundFont (konvertierte MIDI mit C64-Klangfarben).
Die Emulation ist gesperrt — sie braucht eine importierte .sid-Datei.
Öffne eine .sid-Datei, um zur authentischen libsidplayfp-Wiedergabe zu wechseln.</translation>
    </message>
    <message>
        <source>C64 engine: Emulation (plays the original .sid).
Click to switch to SoundFont (converted MIDI with C64 timbres).
The C64 toolbar button still activates playback.</source>
        <translation>C64-Engine: Emulation (spielt die originale .sid-Datei).
Klicken, um zu SoundFont zu wechseln (konvertierte MIDI mit C64-Klangfarben).
Die C64-Schaltfläche der Symbolleiste aktiviert weiterhin die Wiedergabe.</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Click to switch to Emulation (plays the original .sid).
The C64 toolbar button still activates playback.</source>
        <translation>C64-Engine: SoundFont (konvertierte MIDI mit C64-Klangfarben).
Klicken, um zur Emulation zu wechseln (spielt die originale .sid-Datei).
Die C64-Schaltfläche der Symbolleiste aktiviert weiterhin die Wiedergabe.</translation>
    </message>
</context>
<context>
    <name>C64SoundFontHelper</name>
    <message>
        <source>Download C64 SoundFont</source>
        <translation>C64-SoundFont herunterladen</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode needs a Commodore 64 SoundFont (Commodore_64.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>Der C64-SoundFont-Modus braucht einen Commodore-64-SoundFont (Commodore_64.sf2), der noch nicht installiert ist.

Den SoundFont-Download-Dialog jetzt öffnen?</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64-SoundFont-Modus</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the C64 SoundFont can be used.</source>
        <translation>Die MIDI-Ausgabe wurde auf „%1“ umgestellt, damit der C64-SoundFont genutzt werden kann.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot;.</source>
        <translation>Es sind keine SoundFonts geladen. Die MIDI-Ausgabe wurde auf „%1“ umgestellt.</translation>
    </message>
</context>
<context>
    <name>C64ToggleWidget</name>
    <message>
        <source>Authentic SID mode: ARMED — click to disarm.
Use Play/Stop to play the original .sid (libsidplayfp) from
the cursor, instead of the converted MIDI.</source>
        <translation>Authentischer SID-Modus: SCHARFGESCHALTET — klicken zum Entschärfen.
Mit Abspielen/Stopp wird die originale .sid-Datei (libsidplayfp) ab
dem Cursor abgespielt statt der konvertierten MIDI.</translation>
    </message>
    <message>
        <source>Authentic SID mode: OFF — click to arm.
Then Play plays the original .sid via libsidplayfp.
(Mode set in Settings → MIDI I/O → Commodore 64 / SID.)</source>
        <translation>Authentischer SID-Modus: AUS — klicken zum Scharfschalten.
Dann spielt Abspielen die originale .sid-Datei über libsidplayfp.
(Modus einstellbar unter Einstellungen → MIDI-Ein-/Ausgabe → Commodore 64 / SID.)</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: ON — click to disable.
Remaps to the C64 SoundFont&apos;s waveform presets. Load a C64 .sf2 in the SoundFont manager first.</source>
        <translation>C64-SoundFont-Modus: EIN — klicken zum Deaktivieren.
Ordnet die Klänge den Wellenform-Voreinstellungen des C64-SoundFonts zu. Lade zuerst eine C64-.sf2 im SoundFont-Manager.</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: OFF — click to enable.
Plays imported SID tunes with real C64 timbres (needs a C64 .sf2 loaded).</source>
        <translation>C64-SoundFont-Modus: AUS — klicken zum Aktivieren.
Spielt importierte SID-Stücke mit echten C64-Klangfarben (braucht eine geladene C64-.sf2).</translation>
    </message>
</context>
<context>
    <name>ChannelListItem</name>
    <message>
        <source>General Events</source>
        <translation>Allgemeine Ereignisse</translation>
    </message>
    <message>
        <source>Percussion</source>
        <translation>Percussion</translation>
    </message>
    <message>
        <source>none</source>
        <translation>keine</translation>
    </message>
    <message>
        <source>Channel visible</source>
        <translation>Kanal sichtbar</translation>
    </message>
    <message>
        <source>Channel audible</source>
        <translation>Kanal hörbar</translation>
    </message>
    <message>
        <source>Solo mode</source>
        <translation>Solomodus</translation>
    </message>
    <message>
        <source>Select instrument</source>
        <translation>Instrument wählen</translation>
    </message>
    <message>
        <source>Hide channel</source>
        <translation>Kanal ausblenden</translation>
    </message>
    <message>
        <source>Show channel</source>
        <translation>Kanal einblenden</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Kanal stummschalten</translation>
    </message>
    <message>
        <source>Events affecting all channels</source>
        <translation>Ereignisse, die alle Kanäle betreffen</translation>
    </message>
    <message>
        <source>Drums and percussion events</source>
        <translation>Schlagzeug- und Percussion-Ereignisse</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message>
        <source>Enter solo mode</source>
        <translation>Solomodus aktivieren</translation>
    </message>
    <message>
        <source>Exited solo mode</source>
        <translation>Solomodus beendet</translation>
    </message>
</context>
<context>
    <name>ChannelListWidget</name>
    <message>
        <source>Select All Events</source>
        <translation>Alle Ereignisse auswählen</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Ereignisse entfernen</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Tempo umrechnen, Dauer beibehalten...</translation>
    </message>
</context>
<context>
    <name>ChatGptAccountCard</name>
    <message>
        <source>&lt;b&gt;ChatGPT account&lt;/b&gt;</source>
        <translation>&lt;b&gt;ChatGPT-Konto&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Counted by MidiEditor AI on this computer only - not your plan&apos;s limit or what is left of it. On ChatGPT Plus, a five-hour limit is shared across all apps that use your plan.</source>
        <translation>Nur von MidiEditor AI auf diesem Computer gezählt - nicht das Limit deines Abos und auch nicht, was davon übrig ist. Bei ChatGPT Plus wird ein Fünf-Stunden-Limit von allen Apps geteilt, die dein Abo nutzen.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Nutzung verwalten</translation>
    </message>
    <message>
        <source>Opens your ChatGPT usage settings in the browser.</source>
        <translation>Öffnet deine ChatGPT-Nutzungseinstellungen im Browser.</translation>
    </message>
    <message>
        <source>Open the sign-in page again</source>
        <translation>Anmeldeseite erneut öffnen</translation>
    </message>
    <message>
        <source>Continue with ChatGPT</source>
        <translation>Mit ChatGPT fortfahren</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Erneut anmelden</translation>
    </message>
    <message>
        <source>Grant access</source>
        <translation>Zugriff erteilen</translation>
    </message>
    <message>
        <source>Sign in once more and allow MidiEditor AI to use your plan.</source>
        <translation>Melde dich noch einmal an und erlaube MidiEditor AI, dein Abo zu nutzen.</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Abo erneut versuchen</translation>
    </message>
    <message>
        <source>MidiPilot paused plan requests when the usage limit was reached.
Resume them now - the next request tells whether usage is available again.</source>
        <translation>MidiPilot hat Anfragen an das Abo pausiert, als das Nutzungslimit erreicht war.
Jetzt fortsetzen - die nächste Anfrage zeigt, ob die Nutzung wieder verfügbar ist.</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Stattdessen API-Schlüssel nutzen</translation>
    </message>
    <message>
        <source>Switch the OpenAI entry to your API key. Requests are then billed to your
OpenAI API account. Takes effect when you press OK.</source>
        <translation>Stellt den OpenAI-Eintrag auf deinen API-Schlüssel um. Anfragen werden dann deinem
OpenAI-API-Konto in Rechnung gestellt. Wird wirksam, wenn du OK drückst.</translation>
    </message>
    <message>
        <source>Use another account</source>
        <translation>Anderes Konto verwenden</translation>
    </message>
    <message>
        <source>Sign out</source>
        <translation>Abmelden</translation>
    </message>
    <message>
        <source>On this system the sign-in is kept only in memory: you&apos;ll sign in again after restarting MidiEditor AI.</source>
        <translation>Auf diesem System wird die Anmeldung nur im Arbeitsspeicher gehalten: Nach einem Neustart von MidiEditor AI musst du dich erneut anmelden.</translation>
    </message>
    <message>
        <source>Sign-in cancelled.</source>
        <translation>Anmeldung abgebrochen.</translation>
    </message>
    <message>
        <source>Plan requests resumed.</source>
        <translation>Anfragen an das Abo fortgesetzt.</translation>
    </message>
    <message>
        <source>Sign-in did not complete.</source>
        <translation>Die Anmeldung wurde nicht abgeschlossen.</translation>
    </message>
    <message>
        <source>Signed out.</source>
        <translation>Abgemeldet.</translation>
    </message>
    <message>
        <source>Signed out on this computer. To be sure, disconnect MidiEditor AI in your ChatGPT settings.</source>
        <translation>Auf diesem Computer abgemeldet. Trenne zur Sicherheit MidiEditor AI zusätzlich in deinen ChatGPT-Einstellungen.</translation>
    </message>
    <message>
        <source>%1, %2</source>
        <translation>%1, %2</translation>
    </message>
    <message>
        <source>Sign out of ChatGPT</source>
        <translation>Von ChatGPT abmelden</translation>
    </message>
    <message>
        <source>Sign out of your ChatGPT account?

MidiPilot stops using your ChatGPT plan, the sign-in is revoked and removed from this computer. Your OpenAI API key is not affected.</source>
        <translation>Von deinem ChatGPT-Konto abmelden?

MidiPilot nutzt dein ChatGPT-Abo dann nicht mehr, die Anmeldung wird widerrufen und von diesem Computer entfernt. Dein OpenAI-API-Schlüssel ist davon nicht betroffen.</translation>
    </message>
    <message>
        <source>Signing out...</source>
        <translation>Abmeldung läuft...</translation>
    </message>
    <message>
        <source>Signing in with ChatGPT is not available on this system: it needs the system&apos;s signature check for OpenAI&apos;s sign-in, which this platform does not provide. Use an OpenAI API key instead.</source>
        <translation>Die Anmeldung mit ChatGPT ist auf diesem System nicht verfügbar: Sie braucht die Signaturprüfung des Systems für die Anmeldung bei OpenAI, die diese Plattform nicht bietet. Nutze stattdessen einen OpenAI-API-Schlüssel.</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan instead of an API key. Eligible usage counts toward your plan.</source>
        <translation>Nutze dein ChatGPT-Abo statt eines API-Schlüssels. Berechtigte Nutzung wird auf dein Abo angerechnet.</translation>
    </message>
    <message>
        <source>Waiting for your browser... Finish signing in on the ChatGPT page, then return here.</source>
        <translation>Warte auf deinen Browser... Schließe die Anmeldung auf der ChatGPT-Seite ab und kehre dann hierher zurück.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired or was disconnected. Sign in again to keep using your plan, or use your OpenAI API key.</source>
        <translation>Deine ChatGPT-Anmeldung ist abgelaufen oder wurde getrennt. Melde dich erneut an, um dein Abo weiter zu nutzen, oder nutze deinen OpenAI-API-Schlüssel.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin - or use your OpenAI API key instead.</source>
        <translation>Dieses ChatGPT-Konto bzw. dieser Workspace kann sein Abo nicht in MidiEditor AI nutzen. Prüfe dein Abo oder frage den Admin deines Workspace - oder nutze stattdessen deinen OpenAI-API-Schlüssel.</translation>
    </message>
    <message>
        <source>Signed in with ChatGPT. MidiPilot uses your ChatGPT plan.</source>
        <translation>Mit ChatGPT angemeldet. MidiPilot nutzt dein ChatGPT-Abo.</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>Signed-in ChatGPT account</source>
        <translation>Angemeldetes ChatGPT-Konto</translation>
    </message>
    <message>
        <source>Plan usage: granted</source>
        <translation>Abo-Nutzung: erlaubt</translation>
    </message>
    <message>
        <source>Plan usage: not granted - MidiPilot can&apos;t use your plan until you allow it.</source>
        <translation>Abo-Nutzung: nicht erlaubt - MidiPilot kann dein Abo erst nutzen, wenn du es erlaubst.</translation>
    </message>
    <message>
        <source>The usage available to MidiEditor AI on your plan is used up for now. Manage usage in your ChatGPT settings, try the plan again later, or use your OpenAI API key.</source>
        <translation>Die für MidiEditor AI in deinem Abo verfügbare Nutzung ist vorerst aufgebraucht. Verwalte die Nutzung in deinen ChatGPT-Einstellungen, versuche es später erneut mit dem Abo oder nutze deinen OpenAI-API-Schlüssel.</translation>
    </message>
    <message>
        <source>Models: not loaded yet - &lt;a href=&quot;refresh&quot;&gt;Load from your plan&lt;/a&gt;</source>
        <translation>Modelle: noch nicht geladen - &lt;a href=&quot;refresh&quot;&gt;Aus deinem Abo laden&lt;/a&gt;</translation>
    </message>
    <message>
        <source>today</source>
        <translation>heute</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>gestern</translation>
    </message>
    <message>
        <source>Models: %1 from your ChatGPT plan, updated %2 - &lt;a href=&quot;refresh&quot;&gt;Refresh&lt;/a&gt;</source>
        <translation>Modelle: %1 aus deinem ChatGPT-Abo, aktualisiert %2 - &lt;a href=&quot;refresh&quot;&gt;Aktualisieren&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Used by MidiEditor AI today: %1. This week: %2.</source>
        <translation>Von MidiEditor AI heute genutzt: %1. Diese Woche: %2.</translation>
    </message>
    <message numerus="yes">
        <source>%1 request(s)</source>
        <translation>
            <numerusform>%1 Anfrage</numerusform>
            <numerusform>%1 Anfragen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 token(s)</source>
        <translation>
            <numerusform>%1 Token</numerusform>
            <numerusform>%1 Token</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>vor %n Tag</numerusform>
            <numerusform>vor %n Tagen</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT-Abo</translation>
    </message>
    <message>
        <source>You&apos;re using your ChatGPT plan</source>
        <translation>Du nutzt dein ChatGPT-Abo</translation>
    </message>
    <message>
        <source>Eligible usage in this app uses your ChatGPT plan. Manage usage in your ChatGPT settings.</source>
        <translation>Berechtigte Nutzung in dieser App wird auf dein ChatGPT-Abo angerechnet. Verwalte die Nutzung in deinen ChatGPT-Einstellungen.</translation>
    </message>
    <message>
        <source>Got it</source>
        <translation>Verstanden</translation>
    </message>
</context>
<context>
    <name>ChatGptAuth</name>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - deine Anmeldung ist abgelaufen. Melde dich in Einstellungen &gt; MidiPilot AI erneut an.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - nicht angemeldet. Melde dich in Einstellungen &gt; MidiPilot AI mit ChatGPT an.</translation>
    </message>
    <message>
        <source>Sign-in was cancelled.</source>
        <translation>Die Anmeldung wurde abgebrochen.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save your ChatGPT sign-in on this computer. You may need to sign in again after restarting MidiEditor AI.</source>
        <translation>Deine ChatGPT-Anmeldung konnte nicht auf diesem Computer gespeichert werden. Nach einem Neustart von MidiEditor AI musst du dich eventuell erneut anmelden.</translation>
    </message>
    <message>
        <source>The ChatGPT sign-in service couldn&apos;t renew your session right now (HTTP %1). Your sign-in is kept; please try again in a moment.</source>
        <translation>Der ChatGPT-Anmeldedienst konnte deine Sitzung gerade nicht erneuern (HTTP %1). Deine Anmeldung bleibt erhalten; versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT is not available on this system.</source>
        <translation>Die Anmeldung mit ChatGPT ist auf diesem System nicht verfügbar.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Check your connection and try again.</source>
        <translation>Der ChatGPT-Anmeldedienst ist nicht erreichbar. Prüfe deine Verbindung und versuche es erneut.</translation>
    </message>
    <message>
        <source>Sign-in timed out. Please try again.</source>
        <translation>Zeitüberschreitung bei der Anmeldung. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Couldn&apos;t open your web browser for the sign-in.</source>
        <translation>Dein Webbrowser konnte für die Anmeldung nicht geöffnet werden.</translation>
    </message>
    <message>
        <source>Sign-in did not complete (%1). Please try again.</source>
        <translation>Die Anmeldung wurde nicht abgeschlossen (%1). Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed safely. Please try again.</source>
        <translation>Die Anmeldung konnte nicht sicher abgeschlossen werden. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed. Please try again.</source>
        <translation>Die Anmeldung konnte nicht abgeschlossen werden. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Sign-in did not return a lasting session. Please try again.</source>
        <translation>Die Anmeldung hat keine dauerhafte Sitzung geliefert. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Sign-in could not be verified. Please try again.</source>
        <translation>Die Anmeldung konnte nicht verifiziert werden. Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service (network error). Please try again.</source>
        <translation>Der ChatGPT-Anmeldedienst ist nicht erreichbar (Netzwerkfehler). Versuche es noch einmal.</translation>
    </message>
</context>
<context>
    <name>ChatGptResponses</name>
    <message>
        <source>ChatGPT plan usage is temporarily unavailable. Please try again in a moment.</source>
        <translation>Die Nutzung des ChatGPT-Abos ist vorübergehend nicht verfügbar. Versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>unknown capability</source>
        <translation>unbekannte Fähigkeit</translation>
    </message>
    <message>
        <source>Rate limit reached for the ChatGPT plan. Please wait a moment and try again.</source>
        <translation>Anfragelimit für das ChatGPT-Abo erreicht. Warte einen Moment und versuche es erneut.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). Please try again in a moment.</source>
        <translation>Der ChatGPT-Abo-Dienst ist ausgelastet oder vorübergehend nicht verfügbar (HTTP %1). Versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.</source>
        <translation>Der ChatGPT-Abo-Dienst ist mitten in der Antwort ausgefallen (%1, HTTP 500). Versuche es noch einmal.</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1).</source>
        <translation>Anfrage an das ChatGPT-Abo fehlgeschlagen (HTTP %1).</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1): %2</source>
        <translation>Anfrage an das ChatGPT-Abo fehlgeschlagen (HTTP %1): %2</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed.</source>
        <translation>Die Antwort des ChatGPT-Abos ist fehlgeschlagen.</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed: %1</source>
        <translation>Die Antwort des ChatGPT-Abos ist fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>The ChatGPT plan stream was interrupted before it completed (connection closed).</source>
        <translation>Der Stream des ChatGPT-Abos wurde unterbrochen, bevor er abgeschlossen war (Verbindung geschlossen).</translation>
    </message>
    <message>
        <source>ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in your ChatGPT settings, or switch MidiPilot to your OpenAI API key.</source>
        <translation>ChatGPT-Abo - die für MidiEditor AI verfügbare Nutzung ist vorerst aufgebraucht. Verwalte die Nutzung in deinen ChatGPT-Einstellungen oder stelle MidiPilot auf deinen OpenAI-API-Schlüssel um.</translation>
    </message>
    <message>
        <source>ChatGPT plan - this account or workspace can&apos;t use its plan in MidiEditor AI (check your plan, or ask your workspace admin). You can switch to an OpenAI API key.</source>
        <translation>ChatGPT-Abo - dieses Konto oder dieser Workspace kann sein Abo nicht in MidiEditor AI nutzen (prüfe dein Abo oder frage die Administratoren deines Workspace). Du kannst auf einen OpenAI-API-Schlüssel umstellen.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Remove the attachment and try again.</source>
        <translation>ChatGPT-Abo - für diese Anfrage nicht unterstützt: %1. Entferne den Anhang und versuche es erneut.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Pick another model.</source>
        <translation>ChatGPT-Abo - für diese Anfrage nicht unterstützt: %1. Wähle ein anderes Modell.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1.</source>
        <translation>ChatGPT-Abo - für diese Anfrage nicht unterstützt: %1.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT-Abo - deine Anmeldung ist abgelaufen. Melde dich in Einstellungen &gt; MidiPilot AI erneut an.</translation>
    </message>
</context>
<context>
    <name>CollabChatWidget</name>
    <message>
        <source>No chat yet. Type a message to start the conversation.</source>
        <translation>Noch kein Chat. Tippe eine Nachricht, um die Unterhaltung zu beginnen.</translation>
    </message>
    <message>
        <source>Type a message — Enter to send</source>
        <translation>Nachricht eingeben — Eingabetaste zum Senden</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Senden</translation>
    </message>
    <message>
        <source>No live session. Start or join one to chat.</source>
        <translation>Keine Live-Sitzung. Starte eine oder tritt einer bei, um zu chatten.</translation>
    </message>
</context>
<context>
    <name>CollabHistoryWidget</name>
    <message>
        <source>just now</source>
        <translation>gerade eben</translation>
    </message>
    <message>
        <source>Show only my commits</source>
        <translation>Nur meine Commits anzeigen</translation>
    </message>
    <message>
        <source>Hide commits from other authors. Useful in busy sessions to focus on your own contributions.</source>
        <translation>Commits anderer Autoren ausblenden. In vollen Sitzungen hilfreich, um sich auf die eigenen Beiträge zu konzentrieren.</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Autor</translation>
    </message>
    <message>
        <source>When</source>
        <extracomment>column header: when the entry was made (date and time)</extracomment>
        <translation>Wann</translation>
    </message>
    <message>
        <source>Message</source>
        <translation>Nachricht</translation>
    </message>
    <message>
        <source>Hash</source>
        <translation>Hash</translation>
    </message>
    <message>
        <source>Collaboration features are disabled.
Enable them in Settings → Collaboration.</source>
        <translation>Die Zusammenarbeitsfunktionen sind deaktiviert.
Aktiviere sie unter Einstellungen → Zusammenarbeit.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>This file is not initialized for collaboration yet.

Use File → Collaboration → Initialize for this file…
to start tracking changes here.</source>
        <translation>Diese Datei ist noch nicht für die Zusammenarbeit initialisiert.

Verwende Datei → Zusammenarbeit → Für diese Datei initialisieren…
um hier Änderungen zu verfolgen.</translation>
    </message>
    <message>
        <source>No commits yet.</source>
        <translation>Noch keine Commits.</translation>
    </message>
    <message>
        <source>Machine ID: %1</source>
        <translation>Geräte-ID: %1</translation>
    </message>
    <message>
        <source>Click to copy full hash:
%1</source>
        <translation>Klicken, um den vollständigen Hash zu kopieren:
%1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>T. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>T. %1–%2</translation>
    </message>
    <message>
        <source>Tick range: %1–%2
Added: %3   Removed: %4   Modified: %5

Click to select these events on the piano roll.</source>
        <translation>Tick-Bereich: %1–%2
Hinzugefügt: %3   Entfernt: %4   Geändert: %5

Klicken, um diese Ereignisse im Piano Roll auszuwählen.</translation>
    </message>
    <message>
        <source>No commits by %1 in this file&apos;s history.

Uncheck &quot;Show only my commits&quot; to see contributions from other peers.</source>
        <translation>Keine Commits von %1 im Verlauf dieser Datei.

Deaktiviere „Nur meine Commits anzeigen“, um Beiträge anderer Teilnehmer zu sehen.</translation>
    </message>
    <message numerus="yes">
        <source>%n min ago</source>
        <translation>
            <numerusform>vor %n Min.</numerusform>
            <numerusform>vor %n Min.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n h ago</source>
        <translation>
            <numerusform>vor %n Std.</numerusform>
            <numerusform>vor %n Std.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n d ago</source>
        <translation>
            <numerusform>vor %n Tg.</numerusform>
            <numerusform>vor %n Tg.</numerusform>
        </translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>Kan %1  Spur %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
</context>
<context>
    <name>CollabSettingsWidget</name>
    <message>
        <source>Collaboration</source>
        <translation>Zusammenarbeit</translation>
    </message>
    <message>
        <source>Collaboration features let you exchange named change-sets (&quot;PRs&quot;) with other MidiEditor users — GitHub-style. Phase 1 ships as file-bundle exchange (no network required); transport over P2P is planned for a later phase.&lt;br&gt;&lt;br&gt;&lt;b&gt;This feature is fully opt-in.&lt;/b&gt; Enabling it here unlocks the menu entries; nothing is written next to your MIDI files until you explicitly click &quot;Initialize for collaboration&quot; on a specific file.</source>
        <translation>Mit den Zusammenarbeitsfunktionen tauschst du benannte Änderungssätze („PRs“) mit anderen MidiEditor-Nutzern aus — wie bei GitHub. Phase 1 kommt als Austausch per Bundle-Datei (kein Netzwerk nötig); der Transport per P2P ist für eine spätere Phase geplant.&lt;br&gt;&lt;br&gt;&lt;b&gt;Diese Funktion ist komplett optional.&lt;/b&gt; Hier aktiviert, schaltet sie die Menüeinträge frei; neben deinen MIDI-Dateien wird nichts geschrieben, bis du bei einer bestimmten Datei ausdrücklich auf „Für die Zusammenarbeit initialisieren“ klickst.</translation>
    </message>
    <message>
        <source>Enable collaboration features</source>
        <translation>Zusammenarbeitsfunktionen aktivieren</translation>
    </message>
    <message>
        <source>When off, no collaboration menu items appear, no signals are connected, and no sidecar files are written.</source>
        <translation>Wenn deaktiviert, erscheinen keine Menüeinträge zur Zusammenarbeit, es werden keine Signale verbunden und keine Begleitdateien (Sidecar-Dateien) geschrieben.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Your identity&lt;/b&gt;</source>
        <translation>&lt;b&gt;Deine Identität&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Your display name and a per-machine ID are attached to every PR you create. No keys, no certificates, no pairing phrase — same trust model as a Git patch.</source>
        <translation>Dein Anzeigename und eine Geräte-ID werden an jeden PR angehängt, den du erstellst. Keine Schlüssel, keine Zertifikate, keine Kopplungsphrase — dasselbe Vertrauensmodell wie bei einem Git-Patch.</translation>
    </message>
    <message>
        <source>Display name:</source>
        <translation>Anzeigename:</translation>
    </message>
    <message>
        <source>Your display name</source>
        <translation>Dein Anzeigename</translation>
    </message>
    <message>
        <source>Machine ID:</source>
        <translation>Geräte-ID:</translation>
    </message>
    <message>
        <source>Regenerate</source>
        <translation>Neu erzeugen</translation>
    </message>
    <message>
        <source>Generate a new machine ID. Existing PRs you already created keep their old ID; new PRs use the new one. Use only if you cloned a VM or want a fresh identity.</source>
        <translation>Erzeugt eine neue Geräte-ID. Bereits erstellte PRs behalten ihre alte ID; neue PRs verwenden die neue. Nur nötig, wenn du eine VM geklont hast oder eine frische Identität willst.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Discord webhook (optional)&lt;/b&gt;</source>
        <translation>&lt;b&gt;Discord-Webhook (optional)&lt;/b&gt;</translation>
    </message>
    <message>
        <source>If set, every save will POST a Discord embed with the smart-paste token + bundle attachment to this URL. Peers in the channel can copy the token and paste it directly into MidiEditor (Ctrl+V).&lt;br&gt;Get one via Discord: &lt;i&gt;Server settings → Integrations → Webhooks&lt;/i&gt;.</source>
        <translation>Wenn gesetzt, sendet jedes Speichern ein Discord-Embed mit dem Smart-Paste-Token und dem Bundle-Anhang per POST an diese URL. Teilnehmer im Kanal können das Token kopieren und direkt in MidiEditor einfügen (Strg+V).&lt;br&gt;So bekommst du einen Webhook über Discord: &lt;i&gt;Servereinstellungen → Integrationen → Webhooks&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>Webhook URL:</source>
        <translation>Webhook-URL:</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Anzeigen</translation>
    </message>
    <message>
        <source>Hide</source>
        <translation>Ausblenden</translation>
    </message>
    <message>
        <source>&lt;b&gt;Hosting&lt;/b&gt;</source>
        <translation>&lt;b&gt;Hosting&lt;/b&gt;</translation>
    </message>
    <message>
        <source>When you start a Live Session as host, save your file as a copy under &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; first and edit the copy — your original stays untouched. Joining peers always work on a copy; this option gives the host the same safety net.</source>
        <translation>Wenn du eine Live-Sitzung als Host startest, wird deine Datei zuerst als Kopie unter &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; gespeichert und die Kopie bearbeitet — dein Original bleibt unberührt. Beitretende Teilnehmer arbeiten immer an einer Kopie; diese Option gibt dem Host dasselbe Sicherheitsnetz.</translation>
    </message>
    <message>
        <source>Work on a copy when hosting (keeps the original safe)</source>
        <translation>Beim Hosten an einer Kopie arbeiten (schützt das Original)</translation>
    </message>
    <message>
        <source>On by default. Turn off if you want hosting to edit your original file directly (matches the pre-2026-05-07 behaviour).</source>
        <translation>Standardmäßig aktiviert. Deaktiviere es, wenn das Hosten deine Originaldatei direkt bearbeiten soll (entspricht dem Verhalten vor 2026-05-07).</translation>
    </message>
    <message>
        <source>&lt;b&gt;WAN Live Session — rendezvous&lt;/b&gt;</source>
        <translation>&lt;b&gt;WAN-Live-Sitzung — Rendezvous&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tiny stateless service that swaps a 4-character code for the WebRTC offer/answer. After the data channel opens it is no longer touched — your edits flow directly peer-to-peer over DTLS-encrypted WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;The bundled default URL is a shared Cloudflare Worker&lt;/b&gt; with the free-tier limit of ~250 sessions / day across all users of this build combined. Fine for casual use; for guilds / classrooms / heavy daily use deploy your own and paste its URL below. Setup walkthrough is in &lt;code&gt;cloudflare/README.md&lt;/code&gt; next to the source — Cloudflare&apos;s web UI deploy is ~5 minutes, no Node.js needed.</source>
        <translation>Winziger zustandsloser Dienst, der einen 4-stelligen Code gegen das WebRTC-Offer/Answer tauscht. Sobald der Datenkanal offen ist, wird er nicht mehr angefragt — deine Änderungen fließen direkt per Peer-to-Peer über DTLS-verschlüsseltes WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;Die mitgelieferte Standard-URL ist ein gemeinsam genutzter Cloudflare Worker&lt;/b&gt; mit dem Free-Tier-Limit von etwa 250 Sitzungen pro Tag für alle Nutzer dieser Version zusammen. Für gelegentliche Nutzung in Ordnung; für Gilden, Klassen oder intensive tägliche Nutzung stelle einen eigenen bereit und füge dessen URL unten ein. Eine Anleitung steht in &lt;code&gt;cloudflare/README.md&lt;/code&gt; neben dem Quellcode — die Bereitstellung über die Cloudflare-Weboberfläche dauert etwa 5 Minuten, Node.js ist nicht nötig.</translation>
    </message>
    <message>
        <source>Rendezvous URL:</source>
        <translation>Rendezvous-URL:</translation>
    </message>
    <message>
        <source>ICE timeout (ms):</source>
        <translation>ICE-Timeout (ms):</translation>
    </message>
    <message>
        <source>How long to wait for ICE candidate gathering before publishing the offer/answer. Default 8000 ms. Lower for faster connect on healthy networks; raise on slow / firewalled networks where STUN takes longer.</source>
        <translation>Wie lange auf das Sammeln der ICE-Kandidaten gewartet wird, bevor Offer/Answer veröffentlicht werden. Standard 8000 ms. Niedriger für schnelleren Verbindungsaufbau in gesunden Netzwerken; höher in langsamen oder durch Firewalls geschützten Netzwerken, in denen STUN länger braucht.</translation>
    </message>
    <message>
        <source>Auto-reconnect on transport failure</source>
        <translation>Bei Transportfehler automatisch neu verbinden</translation>
    </message>
    <message>
        <source>If enabled, the WAN session will automatically retry up to N times when the data channel fails (e.g. transient network blip). Host gets a NEW rendezvous code on each retry; peer reuses the old code (may need a fresh one).</source>
        <translation>Wenn aktiviert, versucht die WAN-Sitzung bis zu N-mal automatisch erneut, wenn der Datenkanal ausfällt (z. B. kurzer Netzaussetzer). Der Host erhält bei jedem Versuch einen NEUEN Rendezvous-Code; der Teilnehmer verwendet den alten Code weiter (braucht evtl. einen neuen).</translation>
    </message>
    <message>
        <source>Max retry attempts:</source>
        <translation>Max. Wiederholungsversuche:</translation>
    </message>
    <message>
        <source>Test connection</source>
        <translation>Verbindung testen</translation>
    </message>
    <message>
        <source>Pairs two WebRTC transports in this process via the configured rendezvous, then connects them through local-network host candidates (no STUN required). Verifies rendezvous reachability and that the local WebRTC + DTLS stack is functional. It does NOT test STUN servers or your NAT — only an actual two-machine session can do that.</source>
        <translation>Koppelt zwei WebRTC-Transporte in diesem Prozess über das eingestellte Rendezvous und verbindet sie dann über Host-Kandidaten im lokalen Netzwerk (kein STUN nötig). Prüft, ob das Rendezvous erreichbar ist und ob der lokale WebRTC- und DTLS-Stack funktioniert. Er testet NICHT die STUN-Server oder dein NAT — das kann nur eine echte Sitzung mit zwei Rechnern.</translation>
    </message>
    <message>
        <source>End your live session before running the connection test — the test would close the active data channel.</source>
        <translation>Beende deine Live-Sitzung, bevor du den Verbindungstest startest — der Test würde den aktiven Datenkanal schließen.</translation>
    </message>
    <message>
        <source>Exercises the rendezvous + WebRTC stack with two transports paired in this process. Rendezvous reachability is meaningful here, but the in-process loopback can fail on routers without NAT hairpinning while real two-PC sessions still work — the test surfaces that as an Inconclusive result rather than Failed.</source>
        <translation>Prüft den Rendezvous- und WebRTC-Stack mit zwei in diesem Prozess gekoppelten Transporten. Die Erreichbarkeit des Rendezvous ist hier aussagekräftig, aber der prozessinterne Loopback kann bei Routern ohne NAT-Hairpinning scheitern, obwohl echte Sitzungen mit zwei PCs funktionieren — der Test zeigt das als Ergebnis „Nicht eindeutig“ statt „Fehlgeschlagen“.</translation>
    </message>
    <message>
        <source>Not run yet.</source>
        <translation>Noch nicht ausgeführt.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Collaboration logging&lt;/b&gt;</source>
        <translation>&lt;b&gt;Logging der Zusammenarbeit&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Turn this on while reproducing a session issue (sync gap, disconnect, rendezvous error). Logs go to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. The general log level (Qt internals, MIDI engine, AI runner) is configured separately under &lt;i&gt;Settings → Logging&lt;/i&gt;.</source>
        <translation>Schalte das ein, während du ein Sitzungsproblem nachstellst (Synchronisationslücke, Verbindungsabbruch, Rendezvous-Fehler). Die Logs gehen in &lt;i&gt;midieditor_ai.log&lt;/i&gt; neben der ausführbaren Datei. Die allgemeine Log-Stufe (Qt-Interna, MIDI-Engine, KI-Runner) wird separat unter &lt;i&gt;Einstellungen → Logging&lt;/i&gt; festgelegt.</translation>
    </message>
    <message>
        <source>Enable verbose collaboration logging</source>
        <translation>Ausführliches Logging der Zusammenarbeit aktivieren</translation>
    </message>
    <message>
        <source>Adds the `midieditor.collab.*=true` rule on top of your global logging level — every collab category logs at every severity, everything else stays at the level you picked in Settings → Logging.</source>
        <translation>Fügt zusätzlich zu deiner globalen Log-Stufe die Regel `midieditor.collab.*=true` hinzu — jede Collab-Kategorie loggt auf jeder Stufe, alles andere bleibt bei der Stufe, die du unter Einstellungen → Logging gewählt hast.</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Logdatei öffnen</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor or file viewer.</source>
        <translation>Öffnet midieditor_ai.log in deinem Standard-Texteditor oder Dateibetrachter.</translation>
    </message>
    <message>
        <source>Regenerate machine ID?</source>
        <translation>Geräte-ID neu erzeugen?</translation>
    </message>
    <message>
        <source>This generates a new machine ID for any future PRs you create.

Existing PR bundles you&apos;ve already exported will keep their original ID. Other peers who recognize you by your old ID will see new PRs as coming from a new (untrusted) machine.

Continue?</source>
        <translation>Dadurch wird eine neue Geräte-ID für alle künftigen PRs erzeugt, die du erstellst.

Bereits exportierte PR-Bundles behalten ihre ursprüngliche ID. Andere Teilnehmer, die dich an deiner alten ID erkennen, sehen neue PRs als von einem neuen (nicht vertrauten) Rechner.

Fortfahren?</translation>
    </message>
    <message>
        <source>Testing…</source>
        <translation>Test läuft…</translation>
    </message>
    <message>
        <source>Starting…</source>
        <translation>Wird gestartet…</translation>
    </message>
    <message>
        <source>Connection works.</source>
        <translation>Verbindung funktioniert.</translation>
    </message>
    <message>
        <source>Connection works, slower than expected.</source>
        <translation>Verbindung funktioniert, aber langsamer als erwartet.</translation>
    </message>
    <message>
        <source>Test inconclusive — real two-PC sessions may still work.</source>
        <translation>Test nicht eindeutig — echte Sitzungen mit zwei PCs funktionieren womöglich trotzdem.</translation>
    </message>
    <message>
        <source>Connection failed: %1</source>
        <translation>Verbindung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>code:        %1</source>
        <translation>Code:        %1</translation>
    </message>
    <message>
        <source>rendezvous:  %1 ms</source>
        <translation>Rendezvous:  %1 ms</translation>
    </message>
    <message>
        <source>handshake:   %1 ms</source>
        <translation>Handshake:   %1 ms</translation>
    </message>
    <message>
        <source>ping rtt:    %1 ms</source>
        <translation>Ping-RTT:    %1 ms</translation>
    </message>
    <message>
        <source>total:       %1 ms</source>
        <translation>Gesamt:      %1 ms</translation>
    </message>
    <message>
        <source>failed at:   %1</source>
        <translation>Fehler bei:  %1</translation>
    </message>
    <message>
        <source>
Rendezvous worked but the in-process WebRTC loopback
didn&apos;t complete. The test runs both transports on the
same machine and connects them via local-network host
candidates — Windows Firewall, antivirus, or another
endpoint-protection product blocking the app&apos;s UDP
between processes is the most common cause.
→ Real WAN sessions use a different network path, so
  they may still work — verify by hosting on one PC and
  joining from another. If you want the in-process test
  to pass, allow this app&apos;s UDP traffic in your firewall.</source>
        <translation>
Das Rendezvous hat funktioniert, aber der prozessinterne
WebRTC-Loopback wurde nicht abgeschlossen. Der Test lässt
beide Transporte auf demselben Rechner laufen und verbindet
sie über Host-Kandidaten im lokalen Netzwerk — meist blockiert
die Windows-Firewall, ein Virenscanner oder ein anderes
Schutzprogramm den UDP-Verkehr der App zwischen Prozessen.
→ Echte WAN-Sitzungen nutzen einen anderen Netzwerkweg und
  funktionieren womöglich trotzdem — prüfe das, indem du auf
  einem PC hostest und von einem anderen beitrittst. Soll der
  prozessinterne Test bestehen, erlaube den UDP-Verkehr dieser App in deiner Firewall.</translation>
    </message>
    <message>
        <source>
Rendezvous URL is reachable from your browser but not
from this app — that&apos;s the classic &apos;silent firewall block&apos;
signature: outbound HTTPS dropped without a &apos;allow this app&apos;
prompt. Two things to try:
  1) Windows Security → Firewall &amp; network protection →
     &apos;Allow an app through firewall&apos; → add MidiEditorAI.exe
     (both Private + Public).
  2) If you have third-party antivirus (Bitdefender, Norton,
     Kaspersky, etc.), add an exception for the .exe.
Browser tip: open the URL above in your browser. If the
browser shows JSON but this test fails, it&apos;s almost
certainly an outbound-block on the .exe specifically.</source>
        <translation>
Die Rendezvous-URL ist von deinem Browser aus erreichbar, aber
nicht von dieser App — das ist das typische Merkmal einer „stillen
Firewall-Sperre“: ausgehendes HTTPS wird ohne Rückfrage
verworfen. Zwei Dinge zum Ausprobieren:
  1) Windows-Sicherheit → Firewall- &amp; Netzwerkschutz →
     ‚App durch die Firewall zulassen‘ → MidiEditorAI.exe hinzufügen
     (sowohl Privat als auch Öffentlich).
  2) Falls du ein Antivirenprogramm eines Drittanbieters hast
     (Bitdefender, Norton, Kaspersky usw.), füge eine Ausnahme für die .exe hinzu.
Browser-Tipp: Öffne die obige URL in deinem Browser. Zeigt
der Browser JSON, dieser Test schlägt aber fehl, ist es fast
sicher eine Sperre ausgehender Verbindungen für genau diese .exe.</translation>
    </message>
    <message>
        <source>
Rendezvous service unreachable. Check the URL in
Settings → Collaboration → WAN Live Session — rendezvous,
or your firewall / proxy if the URL is correct.</source>
        <translation>
Rendezvous-Dienst nicht erreichbar. Prüfe die URL unter
Einstellungen → Zusammenarbeit → WAN-Live-Sitzung — Rendezvous
oder deine Firewall / deinen Proxy, falls die URL stimmt.</translation>
    </message>
    <message>
        <source>
Test exceeded its overall budget. If your network is
slow, raise ICE timeout in the WAN Live Session section
above and try again.</source>
        <translation>
Der Test hat sein Gesamtzeitbudget überschritten. Ist dein Netzwerk
langsam, erhöhe den ICE-Timeout im Abschnitt WAN-Live-Sitzung
oben und versuche es erneut.</translation>
    </message>
</context>
<context>
    <name>CompleteMidiSetupDialog</name>
    <message>
        <source>No Sound?</source>
        <translation>Kein Ton?</translation>
    </message>
    <message>
        <source>&lt;h1&gt;Complete MIDI Setup&lt;/h1&gt;</source>
        <translation>&lt;h1&gt;MIDI-Einrichtung abschließen&lt;/h1&gt;</translation>
    </message>
    <message>
        <source>It appears that you did not complete your midi setup!</source>
        <translation>Es sieht so aus, als hättest du deine MIDI-Einrichtung nicht abgeschlossen!</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Output is not connected&lt;/h3&gt;&lt;p&gt;In order to play your music, you have to connect MidiEditor to a midi device (on your computer or externally) which can play your sounds.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;Ausgang ist nicht verbunden&lt;/h3&gt;&lt;p&gt;Um deine Musik abzuspielen, musst du MidiEditor mit einem MIDI-Gerät (auf deinem Computer oder extern) verbinden, das deine Klänge wiedergeben kann.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Input is not connected&lt;/h3&gt;&lt;p&gt;In order to record music, MidiEditor must be connected to a midi device that you will record music on.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;Eingang ist nicht verbunden&lt;/h3&gt;&lt;p&gt;Um Musik aufzunehmen, muss MidiEditor mit einem MIDI-Gerät verbunden sein, auf dem du Musik einspielst.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;Please refer to the manual for further instructions.&lt;p/&gt;</source>
        <translation>&lt;p&gt;Weitere Anweisungen findest du im Handbuch.&lt;p/&gt;</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Einstellungen</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
</context>
<context>
    <name>ComposeFrame</name>
    <message>
        <source>None</source>
        <comment>drum kit</comment>
        <translation>Keins</translation>
    </message>
    <message>
        <source>Standard</source>
        <comment>drum kit</comment>
        <translation>Standard</translation>
    </message>
    <message>
        <source>Room</source>
        <comment>drum kit</comment>
        <translation>Room</translation>
    </message>
    <message>
        <source>Power</source>
        <comment>drum kit</comment>
        <translation>Power</translation>
    </message>
    <message>
        <source>Electric</source>
        <comment>drum kit</comment>
        <translation>Elektronisch</translation>
    </message>
    <message>
        <source>Jazz</source>
        <comment>drum kit</comment>
        <translation>Jazz</translation>
    </message>
    <message>
        <source>Orchestra</source>
        <comment>drum kit</comment>
        <translation>Orchester</translation>
    </message>
    <message>
        <source>auto</source>
        <comment>meter or key: the model chooses</comment>
        <translation>auto</translation>
    </message>
    <message>
        <source>Brush</source>
        <comment>drum kit</comment>
        <extracomment>the drum kit played with brushes (General MIDI&apos;s &quot;Brush&quot; kit)</extracomment>
        <translation>Besen</translation>
    </message>
</context>
<context>
    <name>ControlChangeSettingsWidget</name>
    <message>
        <source>Control Changes</source>
        <translation>Controller</translation>
    </message>
    <message>
        <source>Edit the names of Control Change (CC) messages.</source>
        <translation>Namen der Control-Change-Meldungen (CC) bearbeiten.</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Konfiguration löschen</translation>
    </message>
    <message>
        <source>Reset to default names</source>
        <translation>Auf Standardnamen zurücksetzen</translation>
    </message>
    <message>
        <source>CC #</source>
        <translation>CC #</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Name</translation>
    </message>
</context>
<context>
    <name>CreatorSession</name>
    <message>
        <source>channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator already works on bars (a generation or a pick) - finish that first.</source>
        <translation>Der Creator von MidiPilot arbeitet schon an Takten (eine Generierung oder eine Auswahl) - schließe das zuerst ab.</translation>
    </message>
    <message>
        <source>No document or no bars to write.</source>
        <translation>Kein Dokument oder keine Takte zum Schreiben.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Eine Generierung läuft - warte zuerst darauf.</translation>
    </message>
    <message>
        <source>The meter changes inside these bars (at bar %1) - write the bars before and after the change separately.</source>
        <translation>Die Taktart ändert sich innerhalb dieser Takte (bei Takt %1) - schreibe die Takte vor und nach der Änderung getrennt.</translation>
    </message>
    <message>
        <source>The bars before bar %1 cannot be the model&apos;s prompt: %2</source>
        <translation>Die Takte vor Takt %1 können nicht als Prompt des Modells dienen: %2</translation>
    </message>
    <message>
        <source>Nothing plays before or in bar %1 - name the channels to write (a new track: add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.</source>
        <translation>Vor oder in Takt %1 spielt nichts - nenne die zu schreibenden Kanäle (für eine neue Spur zuerst add_instrument_track) oder komponiere etwas Neues im MidiCreator-Tab oder im Song Plan.</translation>
    </message>
    <message numerus="yes">
        <source>No track of the document plays the channel(s) %1 - nothing could be written there.</source>
        <translation>
            <numerusform>Keine Spur des Dokuments spielt Kanal %1 - dort konnte nichts geschrieben werden.</numerusform>
            <numerusform>Keine Spur des Dokuments spielt die Kanäle %1 - dort konnte nichts geschrieben werden.</numerusform>
        </translation>
    </message>
    <message>
        <source>The MIDI model writes bars %1-%2 (%3) - %4...</source>
        <translation>Das MIDI-Modell schreibt die Takte %1-%2 (%3) - %4...</translation>
    </message>
    <message>
        <source>MidiPilot (Creator)</source>
        <translation>MidiPilot (Creator)</translation>
    </message>
    <message>
        <source>The model returned no variants.</source>
        <translation>Das Modell hat keine Varianten geliefert.</translation>
    </message>
    <message>
        <source>New variants could not be made (%1) - the earlier ones are on offer again.</source>
        <translation>Neue Varianten konnten nicht erzeugt werden (%1) - die früheren stehen wieder zur Auswahl.</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Das Dokument wurde geschlossen.</translation>
    </message>
    <message>
        <source>new bars</source>
        <translation>neue Takte</translation>
    </message>
    <message>
        <source>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep none.</source>
        <translation>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - Takte %2-%3 (%4)%5. Höre dir die Varianten an und verwende dann eine oder behalte keine.</translation>
    </message>
    <message>
        <source>, composed new (nothing plays before)</source>
        <translation>, neu komponiert (davor spielt nichts)</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document - MidiPilot hears which one.</source>
        <translation>Behält die ausgewählte Variante im Dokument - MidiPilot bekommt mit, welche.</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document; more runs then write the bars it leaves empty at the end - MidiPilot hears which one.</source>
        <translation>Behält die ausgewählte Variante im Dokument; weitere Läufe schreiben dann die Takte, die sie am Ende leer lässt - MidiPilot bekommt mit, welche.</translation>
    </message>
    <message>
        <source>Keep None</source>
        <translation>Keine behalten</translation>
    </message>
    <message>
        <source>Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.</source>
        <translation>Nimmt die Variante wieder heraus: Die Takte sind wieder so wie vorher. MidiPilot bekommt mit, dass keine behalten wurde.</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting and the selected one stays in the bars for listening. &quot;Show Pick Window&quot; (right-click the piano roll&apos;s ruler) opens it again; Keep None or MidiPilot&apos;s Stop ends the pick.</source>
        <translation>Blendet dieses Fenster aus - die Varianten warten weiter, und die ausgewählte bleibt zum Probehören in den Takten. „Auswahlfenster anzeigen“ (Rechtsklick auf das Lineal des Piano Roll) öffnet es wieder; Keine behalten oder Stopp in MidiPilot beendet die Auswahl.</translation>
    </message>
    <message>
        <source>Pick a Variant - MidiPilot Creator</source>
        <translation>Variante wählen - MidiPilot Creator</translation>
    </message>
    <message>
        <source>The variants keep waiting for your pick - right-click the piano roll&apos;s ruler: Show Pick Window. Keep None there, or Stop in MidiPilot, ends the pick.</source>
        <translation>Die Varianten warten weiter auf deine Wahl - Rechtsklick auf das Lineal des Piano Roll: Auswahlfenster anzeigen. Dort Keine behalten oder in MidiPilot Stopp beendet die Auswahl.</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (v%4)</source>
        <translation>%1 Creator: Takte %2-%3 (v%4)</translation>
    </message>
    <message>
        <source>No variants wait for a pick.</source>
        <translation>Keine Varianten warten auf eine Auswahl.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>Es gibt keine Variante %1.</translation>
    </message>
    <message>
        <source>The document&apos;s meter changed since the variants were made - they no longer fit bars %1-%2. Keep None, then ask again for the bars as they are now.</source>
        <translation>Die Taktart des Dokuments hat sich geändert, seit die Varianten erzeugt wurden - sie passen nicht mehr zu den Takten %1-%2. Wähle Keine behalten und fordere die Takte dann so an, wie sie jetzt sind.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the written channels - pick another one.</source>
        <translation>v%1 hat nichts für die geschriebenen Kanäle - wähle eine andere.</translation>
    </message>
    <message>
        <source>v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars %2-%3 (%4)...</source>
        <translation>v%1 wird behalten; sie endet vor Takt %2. Das MIDI-Modell führt sie von dort weiter und schreibt die Takte %2-%3 (%4)...</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (end, v%4)</source>
        <translation>%1 Creator: Takte %2-%3 (Ende, v%4)</translation>
    </message>
    <message>
        <source>%1 Creator: remove empty track</source>
        <translation>%1 Creator: leere Spur entfernen</translation>
    </message>
    <message>
        <source>The MIDI model writes new variants for bars %1-%2...</source>
        <translation>Das MIDI-Modell schreibt neue Varianten für die Takte %1-%2...</translation>
    </message>
    <message numerus="yes">
        <source>MidiPilot&apos;s Creator stopped: the empty track(s) %1 made for this part were removed again (Undo brings them back).</source>
        <translation>
            <numerusform>Der Creator von MidiPilot wurde gestoppt: Die für diesen Teil angelegte leere Spur %1 wurde wieder entfernt (Rückgängig bringt sie zurück).</numerusform>
            <numerusform>Der Creator von MidiPilot wurde gestoppt: Die für diesen Teil angelegten leeren Spuren %1 wurden wieder entfernt (Rückgängig bringt sie zurück).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>the voices the model writes for</comment>
        <translation>
            <numerusform>%n Stimme</numerusform>
            <numerusform>%n Stimmen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model writes about %n bar(s) per run for %1</source>
        <translation>
            <numerusform>das Modell schreibt etwa %n Takt pro Lauf für %1</numerusform>
            <numerusform>das Modell schreibt etwa %n Takte pro Lauf für %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model continues every instrument that plays before the bars (%1), not only the written channels, and writes about %n bar(s) of that per run</source>
        <translation>
            <numerusform>das Modell führt jedes Instrument weiter, das vor den Takten spielt (%1), nicht nur die geschriebenen Kanäle, und schreibt davon etwa %n Takt pro Lauf</numerusform>
            <numerusform>das Modell führt jedes Instrument weiter, das vor den Takten spielt (%1), nicht nur die geschriebenen Kanäle, und schreibt davon etwa %n Takte pro Lauf</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, then for the next bars from there.</source>
        <translation>
            <numerusform>%n Takt ist zu viel: %1, und für einen Bereich sind höchstens %2 möglich. Fordere %3 an und danach die nächsten Takte ab dort.</numerusform>
            <numerusform>%n Takte sind zu viel: %1, und für einen Bereich sind höchstens %2 möglich. Fordere %3 an und danach die nächsten Takte ab dort.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from there.</source>
        <translation>
            <numerusform>%n Takt ist für einen Lauf zu viel: %1. Fordere %2 an und danach die nächsten Takte ab dort.</numerusform>
            <numerusform>%n Takte sind für einen Lauf zu viel: %1. Fordere %2 an und danach die nächsten Takte ab dort.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it to bar %2.</source>
        <translation>
            <numerusform>Ein Lauf schreibt etwa %1 von diesem %n Takt: Nachdem du eine Variante verwendet hast, führen weitere Läufe sie bis Takt %2 weiter.</numerusform>
            <numerusform>Ein Lauf schreibt etwa %1 von diesen %n Takten: Nachdem du eine Variante verwendet hast, führen weitere Läufe sie bis Takt %2 weiter.</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>ab Takt %1 (Vorzähler übersprungen), %2</translation>
    </message>
</context>
<context>
    <name>CreatorTools</name>
    <message>
        <source>%1 Creator: new track - %2</source>
        <translation>%1 Creator: neue Spur - %2</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsDialog</name>
    <message>
        <source>Delete Overlaps</source>
        <translation>Überlappungen löschen</translation>
    </message>
    <message>
        <source>Delete Mode</source>
        <translation>Löschmodus</translation>
    </message>
    <message>
        <source>Delete Overlaps (Mono)</source>
        <translation>Überlappungen löschen (Mono)</translation>
    </message>
    <message>
        <source>Delete Overlaps (Poly)</source>
        <translation>Überlappungen löschen (Poly)</translation>
    </message>
    <message>
        <source>Delete Doubles</source>
        <translation>Doppelte löschen</translation>
    </message>
    <message>
        <source>Boundary Options</source>
        <translation>Grenzoptionen</translation>
    </message>
    <message>
        <source>Respect track boundaries</source>
        <translation>Spurgrenzen beachten</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same track.
When unchecked: Process overlaps across all selected tracks.</source>
        <translation>Wenn aktiviert: Nur Überlappungen innerhalb derselben Spur verarbeiten.
Wenn deaktiviert: Überlappungen über alle ausgewählten Spuren hinweg verarbeiten.</translation>
    </message>
    <message>
        <source>Respect channel boundaries</source>
        <translation>Kanalgrenzen beachten</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same MIDI channel.
When unchecked: Process overlaps across all channels.</source>
        <translation>Wenn aktiviert: Nur Überlappungen innerhalb desselben MIDI-Kanals verarbeiten.
Wenn deaktiviert: Überlappungen über alle Kanäle hinweg verarbeiten.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Removes overlapping notes of the same pitch. When notes of the same pitch overlap, longer notes are preserved and shorter overlapping notes are removed or shortened. This is useful for cleaning up duplicate notes or notes hidden under long sustains.</source>
        <translation>Entfernt überlappende Noten gleicher Tonhöhe. Überlappen sich Noten gleicher Tonhöhe, bleiben die längeren erhalten und die kürzeren überlappenden werden entfernt oder gekürzt. Nützlich, um doppelte Noten oder unter langen Haltetönen versteckte Noten aufzuräumen.</translation>
    </message>
    <message>
        <source>Makes the part monophonic by shortening all overlapping notes regardless of pitch. No two notes will overlap after this operation. This is useful for preparing parts for monophonic synthesizers or removing unwanted overlaps in solo lines.</source>
        <translation>Macht die Stimme monophon, indem alle überlappenden Noten unabhängig von der Tonhöhe gekürzt werden. Danach überlappen sich keine zwei Noten mehr. Nützlich, um Stimmen für monophone Synthesizer vorzubereiten oder unerwünschte Überlappungen in Soloinstrumenten zu entfernen.</translation>
    </message>
    <message>
        <source>Removes notes that are exact duplicates (same pitch, start time, end time, and duration). This is useful for cleaning up accidentally duplicated notes or MIDI recording artifacts.</source>
        <translation>Entfernt Noten, die exakte Duplikate sind (gleiche Tonhöhe, Startzeit, Endzeit und Dauer). Nützlich, um versehentlich duplizierte Noten oder Artefakte von MIDI-Aufnahmen aufzuräumen.</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsTool</name>
    <message>
        <source>Delete overlaps (mono)</source>
        <translation>Überlappungen löschen (Mono)</translation>
    </message>
    <message>
        <source>Delete overlaps (poly)</source>
        <translation>Überlappungen löschen (Poly)</translation>
    </message>
    <message>
        <source>Delete doubles</source>
        <translation>Doppelte löschen</translation>
    </message>
</context>
<context>
    <name>DownloadSoundFontDialog</name>
    <message>
        <source>FFXIV Bard SoundFont (C3-C6 Fixed)</source>
        <translation>FFXIV-Barden-SoundFont (C3-C6 korrigiert)</translation>
    </message>
    <message>
        <source>13.2 MB</source>
        <translation>13.2 MB</translation>
    </message>
    <message>
        <source>SF2</source>
        <translation>SF2</translation>
    </message>
    <message>
        <source>FFXIV Bard SoundFont (Normal)</source>
        <translation>FFXIV-Barden-SoundFont (Normal)</translation>
    </message>
    <message>
        <source>Commodore 64 / SID (C64 Mode)</source>
        <translation>Commodore 64 / SID (C64-Modus)</translation>
    </message>
    <message>
        <source>11.4 MB</source>
        <translation>11.4 MB</translation>
    </message>
    <message>
        <source>GeneralUser GS</source>
        <translation>GeneralUser GS</translation>
    </message>
    <message>
        <source>30.8 MB</source>
        <translation>30.8 MB</translation>
    </message>
    <message>
        <source>MS Basic v2.0 (MuseScore 4)</source>
        <translation>MS Basic v2.0 (MuseScore 4)</translation>
    </message>
    <message>
        <source>38 MB</source>
        <translation>38 MB</translation>
    </message>
    <message>
        <source>SF3</source>
        <translation>SF3</translation>
    </message>
    <message>
        <source>MS Basic v2.0 (Uncompressed)</source>
        <translation>MS Basic v2.0 (unkomprimiert)</translation>
    </message>
    <message>
        <source>205 MB</source>
        <translation>205 MB</translation>
    </message>
    <message>
        <source>MS Basic (MuseScore 4)</source>
        <translation>MS Basic (MuseScore 4)</translation>
    </message>
    <message>
        <source>48.9 MB</source>
        <translation>48.9 MB</translation>
    </message>
    <message>
        <source>MS Basic (Uncompressed)</source>
        <translation>MS Basic (unkomprimiert)</translation>
    </message>
    <message>
        <source>466 MB</source>
        <translation>466 MB</translation>
    </message>
    <message>
        <source>MuseScore_General (MuseScore 3)</source>
        <translation>MuseScore_General (MuseScore 3)</translation>
    </message>
    <message>
        <source>35.9 MB</source>
        <translation>35.9 MB</translation>
    </message>
    <message>
        <source>MuseScore_General (Uncompressed)</source>
        <translation>MuseScore_General (unkomprimiert)</translation>
    </message>
    <message>
        <source>208 MB</source>
        <translation>208 MB</translation>
    </message>
    <message>
        <source>FluidR3Mono_GM (MuseScore 2)</source>
        <translation>FluidR3Mono_GM (MuseScore 2)</translation>
    </message>
    <message>
        <source>22.6 MB</source>
        <translation>22.6 MB</translation>
    </message>
    <message>
        <source>TimGM6mb (MuseScore 1)</source>
        <translation>TimGM6mb (MuseScore 1)</translation>
    </message>
    <message>
        <source>5.7 MB</source>
        <translation>5.7 MB</translation>
    </message>
    <message>
        <source>Download SoundFonts</source>
        <translation>SoundFonts herunterladen</translation>
    </message>
    <message>
        <source>Select a SoundFont to download and install automatically.
Files will be saved to the soundfonts folder.</source>
        <translation>Wähle eine SoundFont, die automatisch heruntergeladen und installiert wird.
Die Dateien werden im Ordner soundfonts gespeichert.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Name</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Größe</translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Format</translation>
    </message>
    <message>
        <source>Show Legacy SoundFonts</source>
        <translation>Ältere SoundFonts anzeigen</translation>
    </message>
    <message>
        <source>Find More Online...</source>
        <translation>Mehr online finden...</translation>
    </message>
    <message>
        <source>Download Selected</source>
        <translation>Auswahl herunterladen</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>Already Downloaded</source>
        <translation>Bereits heruntergeladen</translation>
    </message>
    <message>
        <source>This SoundFont is already downloaded.</source>
        <translation>Diese SoundFont ist bereits heruntergeladen.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Fehler</translation>
    </message>
    <message>
        <source>Could not create file for writing:
%1</source>
        <translation>Die Datei konnte nicht zum Schreiben erstellt werden:
%1</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>%1 wird heruntergeladen...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Download</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Download fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not write to file:
%1

%2</source>
        <translation>In die Datei konnte nicht geschrieben werden:
%1

%2</translation>
    </message>
    <message>
        <source>Failed to download SoundFont: %1</source>
        <translation>Download der SoundFont fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Extraction Complete</source>
        <translation>Entpacken abgeschlossen</translation>
    </message>
    <message>
        <source>ZIP file extracted successfully. Proceeding to add SoundFont.</source>
        <translation>ZIP-Datei erfolgreich entpackt. Die SoundFont wird hinzugefügt.</translation>
    </message>
    <message>
        <source>Extraction Failed</source>
        <translation>Entpacken fehlgeschlagen</translation>
    </message>
    <message>
        <source>Downloaded the ZIP, but could not extract the SF2 file automatically. You may need to unzip it manually.</source>
        <translation>Die ZIP-Datei wurde heruntergeladen, aber die SF2-Datei konnte nicht automatisch entpackt werden. Entpacke sie eventuell manuell.</translation>
    </message>
    <message>
        <source>Download Complete</source>
        <translation>Download abgeschlossen</translation>
    </message>
    <message>
        <source>SoundFont saved successfully and added to your configuration.</source>
        <translation>SoundFont erfolgreich gespeichert und zu deiner Konfiguration hinzugefügt.</translation>
    </message>
    <message>
        <source>%1 (Downloaded)</source>
        <translation>%1 (heruntergeladen)</translation>
    </message>
</context>
<context>
    <name>EraserTool</name>
    <message>
        <source>Remove event</source>
        <translation>Ereignis entfernen</translation>
    </message>
</context>
<context>
    <name>EventMoveTool</name>
    <message>
        <source>Move events</source>
        <translation>Ereignisse verschieben</translation>
    </message>
</context>
<context>
    <name>EventTool</name>
    <message numerus="yes">
        <source>Paste %n event(s)</source>
        <translation>
            <numerusform>%n Ereignis einfügen</numerusform>
            <numerusform>%n Ereignisse einfügen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n event(s) from shared clipboard</source>
        <translation>
            <numerusform>%n Ereignis aus der gemeinsamen Zwischenablage einfügen</numerusform>
            <numerusform>%n Ereignisse aus der gemeinsamen Zwischenablage einfügen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto another channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n Programmwechsel nicht auf einen anderen Kanal eingefügt - der Kanal behält sein Instrument</numerusform>
            <numerusform>%n Programmwechsel nicht auf einen anderen Kanal eingefügt - der Kanal behält sein Instrument</numerusform>
        </translation>
    </message>
    <message>
        <source>All pasted notes are already present here - nothing pasted</source>
        <translation>Alle eingefügten Noten sind hier schon vorhanden - nichts eingefügt</translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n event(s) (%1 skipped)</source>
        <translation>
            <numerusform>%n Ereignis eingefügt (%1 übersprungen)</numerusform>
            <numerusform>%n Ereignisse eingefügt (%1 übersprungen)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n already-present note(s)</source>
        <comment>Pasted %n event(s) (%1 skipped)</comment>
        <translation>
            <numerusform>%n bereits vorhandene Note</numerusform>
            <numerusform>%n bereits vorhandene Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto the edit channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n Programmwechsel nicht auf den Bearbeitungskanal eingefügt - der Kanal behält sein Instrument</numerusform>
            <numerusform>%n Programmwechsel nicht auf den Bearbeitungskanal eingefügt - der Kanal behält sein Instrument</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to track %1</source>
        <translation>
            <numerusform>%n Ereignis auf Spur %1 kopieren</numerusform>
            <numerusform>%n Ereignisse auf Spur %1 kopieren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to channel %1</source>
        <translation>
            <numerusform>%n Ereignis auf Kanal %1 kopieren</numerusform>
            <numerusform>%n Ereignisse auf Kanal %1 kopieren</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>EventWidget</name>
    <message>
        <source>Property</source>
        <translation>Eigenschaft</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Wert</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Typ</translation>
    </message>
    <message>
        <source>Midi Event</source>
        <translation>MIDI-Ereignis</translation>
    </message>
    <message>
        <source>Channel Pressure Event</source>
        <translation>Kanal-Aftertouch-Ereignis</translation>
    </message>
    <message>
        <source>Control Change Event</source>
        <translation>Control-Change-Ereignis</translation>
    </message>
    <message>
        <source>Key Pressure Event</source>
        <translation>Poly-Aftertouch-Ereignis</translation>
    </message>
    <message>
        <source>Key Signature Event</source>
        <translation>Tonart-Ereignis</translation>
    </message>
    <message>
        <source>Note On/Off Event</source>
        <translation>Note-On/Off-Ereignis</translation>
    </message>
    <message>
        <source>Pitch Bend Event</source>
        <translation>Pitch-Bend-Ereignis</translation>
    </message>
    <message>
        <source>Program Change Event</source>
        <translation>Programmwechsel-Ereignis</translation>
    </message>
    <message>
        <source>Sysex Event</source>
        <translation>SysEx-Ereignis</translation>
    </message>
    <message>
        <source>Text Event</source>
        <translation>Textereignis</translation>
    </message>
    <message>
        <source>Time Signature Event</source>
        <translation>Taktart-Ereignis</translation>
    </message>
    <message>
        <source>Unknown Event</source>
        <translation>Unbekanntes Ereignis</translation>
    </message>
    <message>
        <source>On Tick</source>
        <translation>Start-Tick</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Kanal</translation>
    </message>
    <message>
        <source>Control</source>
        <translation>Controller</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Note</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>Tonart</translation>
    </message>
    <message>
        <source>Off Tick</source>
        <translation>End-Tick</translation>
    </message>
    <message>
        <source>Duration</source>
        <translation>Dauer</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Anschlagstärke</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programm</translation>
    </message>
    <message>
        <source>Data</source>
        <translation>Daten</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Text</translation>
    </message>
    <message>
        <source>Numerator</source>
        <translation>Zähler</translation>
    </message>
    <message>
        <source>Denominator</source>
        <translation>Nenner</translation>
    </message>
    <message>
        <source>Track</source>
        <translation>Spur</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Tempo Change Event</source>
        <translation>Tempowechsel-Ereignis</translation>
    </message>
    <message>
        <source>Edited on tick</source>
        <translation>Start-Tick bearbeitet</translation>
    </message>
    <message>
        <source>Edited off tick</source>
        <translation>End-Tick bearbeitet</translation>
    </message>
    <message>
        <source>Edited duration</source>
        <translation>Dauer bearbeitet</translation>
    </message>
    <message>
        <source>Edited value</source>
        <translation>Wert bearbeitet</translation>
    </message>
    <message>
        <source>Edited channel</source>
        <translation>Kanal bearbeitet</translation>
    </message>
    <message>
        <source>Edited control</source>
        <translation>Controller bearbeitet</translation>
    </message>
    <message>
        <source>Edited note</source>
        <translation>Note bearbeitet</translation>
    </message>
    <message>
        <source>Edited key</source>
        <translation>Tonart bearbeitet</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Anschlagstärke bearbeitet</translation>
    </message>
    <message>
        <source>Edited program</source>
        <translation>Programm bearbeitet</translation>
    </message>
    <message>
        <source>Edited data</source>
        <translation>Daten bearbeitet</translation>
    </message>
    <message>
        <source>Edited tempo</source>
        <translation>Tempo bearbeitet</translation>
    </message>
    <message>
        <source>Edited type</source>
        <translation>Typ bearbeitet</translation>
    </message>
    <message>
        <source>Edited text</source>
        <translation>Text bearbeitet</translation>
    </message>
    <message>
        <source>Edited numerator</source>
        <translation>Zähler bearbeitet</translation>
    </message>
    <message>
        <source>Edited denominator</source>
        <translation>Nenner bearbeitet</translation>
    </message>
    <message>
        <source>Edited track</source>
        <translation>Spur bearbeitet</translation>
    </message>
    <message>
        <source>Edited event</source>
        <translation>Ereignis bearbeitet</translation>
    </message>
</context>
<context>
    <name>EventWidgetDelegate</name>
    <message>
        <source>The data must not contain byte 0xF7 (End of SysEx)</source>
        <translation>Die Daten dürfen das Byte 0xF7 (Ende von SysEx) nicht enthalten</translation>
    </message>
    <message>
        <source>The entered type refers to known Meta Event (%1)</source>
        <extracomment>%1 is the event type&apos;s name as the MIDI file names it (English, e.g. &quot;Text Event&quot;)</extracomment>
        <translation>Der eingegebene Typ verweist auf ein bekanntes Meta-Ereignis (%1)</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Fehler</translation>
    </message>
</context>
<context>
    <name>ExplodeChordsDialog</name>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Akkorde auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Chord Detection Strategy</source>
        <translation>Strategie der Akkorderkennung</translation>
    </message>
    <message>
        <source>Same start tick</source>
        <translation>Gleicher Start-Tick</translation>
    </message>
    <message>
        <source>Same start tick &amp; note length</source>
        <translation>Gleicher Start-Tick &amp; Notenlänge</translation>
    </message>
    <message>
        <source>How to identify which notes belong to the same chord</source>
        <translation>Woran erkannt wird, welche Noten zum selben Akkord gehören</translation>
    </message>
    <message>
        <source>Grouping Mode</source>
        <translation>Gruppierungsmodus</translation>
    </message>
    <message>
        <source>Group equal parts (voices) into tracks</source>
        <translation>Gleiche Teile (Stimmen) in Spuren gruppieren</translation>
    </message>
    <message>
        <source>Each chord into separate track</source>
        <translation>Jeden Akkord in eine eigene Spur</translation>
    </message>
    <message>
        <source>All chords into single track</source>
        <translation>Alle Akkorde in eine einzige Spur</translation>
    </message>
    <message>
        <source>How to organize the separated chord notes into new tracks</source>
        <translation>Wie die getrennten Akkordnoten in neuen Spuren angeordnet werden</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Einstellungen</translation>
    </message>
    <message>
        <source>Minimum simultaneous notes:</source>
        <translation>Mindestanzahl gleichzeitiger Noten:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Optionen</translation>
    </message>
    <message>
        <source>Insert new tracks at end of track list</source>
        <translation>Neue Spuren am Ende der Spurliste einfügen</translation>
    </message>
    <message>
        <source>When unchecked, new tracks are inserted directly below the source track</source>
        <translation>Wenn deaktiviert, werden neue Spuren direkt unter der Quellspur eingefügt</translation>
    </message>
    <message>
        <source>Keep original notes on source track</source>
        <translation>Originalnoten auf der Quellspur behalten</translation>
    </message>
    <message>
        <source>When checked, chord notes are copied instead of moved</source>
        <translation>Wenn aktiviert, werden Akkordnoten kopiert statt verschoben</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>Vorschau</translation>
    </message>
    <message>
        <source>Analysis: ...</source>
        <translation>Analyse: ...</translation>
    </message>
    <message>
        <source>No chords found matching the criteria.</source>
        <translation>Keine Akkorde gefunden, die den Kriterien entsprechen.</translation>
    </message>
    <message numerus="yes">
        <source>Found %n chord group(s) with up to %1.
Will create %2.</source>
        <translation>
            <numerusform>Gefunden: %n Akkordgruppe mit bis zu %1.
Dabei entstehen %2.</numerusform>
            <numerusform>Gefunden: %n Akkordgruppen mit bis zu %1.
Dabei entstehen %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>Found %n chord group(s) with up to %1.</comment>
        <translation>
            <numerusform>%n Stimme</numerusform>
            <numerusform>%n Stimmen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n new track(s)</source>
        <comment>Will create %2.</comment>
        <translation>
            <numerusform>%n neue Spur</numerusform>
            <numerusform>%n neue Spuren</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ExportDialog</name>
    <message>
        <source>Export Audio</source>
        <translation>Audio exportieren</translation>
    </message>
    <message>
        <source>(no file)</source>
        <translation>(keine Datei)</translation>
    </message>
    <message>
        <source>Source: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Quelle: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Duration: %1:%2</source>
        <translation>Dauer: %1:%2</translation>
    </message>
    <message>
        <source>Exporting: &lt;b&gt;Original SID&lt;/b&gt; (authentic Commodore 64 emulation)</source>
        <translation>Export: &lt;b&gt;Original-SID&lt;/b&gt; (authentische Commodore-64-Emulation)</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Bereich</translation>
    </message>
    <message>
        <source>Full song</source>
        <translation>Ganzer Song</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Auswahl</translation>
    </message>
    <message>
        <source>Custom range (measures):</source>
        <translation>Benutzerdefinierter Bereich (Takte):</translation>
    </message>
    <message>
        <source>From: </source>
        <translation>Von: </translation>
    </message>
    <message>
        <source>To: </source>
        <translation>Bis: </translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Format</translation>
    </message>
    <message>
        <source>Format:</source>
        <translation>Format:</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Qualität:</translation>
    </message>
    <message>
        <source>OGG Quality:</source>
        <translation>OGG-Qualität:</translation>
    </message>
    <message>
        <source>Bitrate:</source>
        <translation>Bitrate:</translation>
    </message>
    <message>
        <source>128 kbps (small file)</source>
        <translation>128 kbps (kleine Datei)</translation>
    </message>
    <message>
        <source>192 kbps (recommended)</source>
        <translation>192 kbps (empfohlen)</translation>
    </message>
    <message>
        <source>256 kbps (high quality)</source>
        <translation>256 kbps (hohe Qualität)</translation>
    </message>
    <message>
        <source>320 kbps (maximum)</source>
        <translation>320 kbps (Maximum)</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Optionen</translation>
    </message>
    <message>
        <source>Include reverb tail (2s after last note)</source>
        <translation>Hallfahne einschließen (2 s nach der letzten Note)</translation>
    </message>
    <message>
        <source>&lt;i&gt;No SoundFont set - add one in Settings &amp;gt; Midi I/O&lt;/i&gt;</source>
        <translation>&lt;i&gt;Keine SoundFont festgelegt - füge unter Einstellungen &amp;gt; MIDI-Ein-/Ausgabe eine hinzu&lt;/i&gt;</translation>
    </message>
    <message>
        <source>SoundFont: %1</source>
        <translation>SoundFont: %1</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;i&gt;Rendered with the built-in FluidSynth and these SoundFonts - the selected MIDI output only plays live.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Gerendert mit dem eingebauten FluidSynth und diesen SoundFonts - der gewählte MIDI-Ausgang spielt nur live.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Authentic SID render - no SoundFont needed&lt;/i&gt;</source>
        <translation>&lt;i&gt;Authentisches SID-Rendering - keine SoundFont nötig&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Export...</source>
        <translation>Exportieren...</translation>
    </message>
    <message>
        <source>WAV — Uncompressed PCM (.wav)</source>
        <translation>WAV — Unkomprimiertes PCM (.wav)</translation>
    </message>
    <message>
        <source>FLAC — Lossless Compressed (.flac)</source>
        <translation>FLAC — Verlustfrei komprimiert (.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis — Lossy Compressed (.ogg)</source>
        <translation>OGG Vorbis — Verlustbehaftet komprimiert (.ogg)</translation>
    </message>
    <message>
        <source>MP3 — Lossy Compressed (.mp3)</source>
        <translation>MP3 — Verlustbehaftet komprimiert (.mp3)</translation>
    </message>
    <message>
        <source>Draft (16-bit, 22050 Hz)</source>
        <translation>Entwurf (16 Bit, 22050 Hz)</translation>
    </message>
    <message>
        <source>CD Quality (16-bit, 44100 Hz)</source>
        <translation>CD-Qualität (16 Bit, 44100 Hz)</translation>
    </message>
    <message>
        <source>Studio (24-bit, 48000 Hz)</source>
        <translation>Studio (24 Bit, 48000 Hz)</translation>
    </message>
    <message>
        <source>Hi-Res (24-bit, 96000 Hz)</source>
        <translation>Hi-Res (24 Bit, 96000 Hz)</translation>
    </message>
    <message>
        <source>Estimated file size: ~%1</source>
        <translation>Geschätzte Dateigröße: ~%1</translation>
    </message>
    <message>
        <source>Invalid Range</source>
        <translation>Ungültiger Bereich</translation>
    </message>
    <message>
        <source>The first measure of the export range must not be after the last measure.</source>
        <translation>Der erste Takt des Exportbereichs darf nicht nach dem letzten Takt liegen.</translation>
    </message>
    <message>
        <source>Add a SoundFont in Settings &gt; Midi I/O first</source>
        <translation>Füge zuerst unter Einstellungen &gt; MIDI-Ein-/Ausgabe eine SoundFont hinzu</translation>
    </message>
    <message>
        <source>Selection (Measure %1–%2, %3:%4–%5:%6)</source>
        <translation>Auswahl (Takt %1–%2, %3:%4–%5:%6)</translation>
    </message>
    <message>
        <source>WAV Audio (*.wav)</source>
        <translation>WAV-Audio (*.wav)</translation>
    </message>
    <message>
        <source>FLAC Audio (*.flac)</source>
        <translation>FLAC-Audio (*.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis Audio (*.ogg)</source>
        <translation>OGG-Vorbis-Audio (*.ogg)</translation>
    </message>
    <message>
        <source>MP3 Audio (*.mp3)</source>
        <translation>MP3-Audio (*.mp3)</translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation>Alle Dateien (*)</translation>
    </message>
    <message numerus="yes">
        <source>SoundFont: %1 (+%n more)</source>
        <translation>
            <numerusform>SoundFont: %1 (+%n weitere)</numerusform>
            <numerusform>SoundFont: %1 (+%n weitere)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVChannelFixer</name>
    <message>
        <source>No FFXIV instrument names detected. Track names must match FFXIV instruments (e.g. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</source>
        <translation>Keine FFXIV-Instrumentennamen erkannt. Spurnamen müssen FFXIV-Instrumenten entsprechen (z. B. Piano, Flute, ElectricGuitarOverdriven, Snare Drum usw.).</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>No tracks in file.</source>
        <translation>Keine Spuren in der Datei.</translation>
    </message>
    <message>
        <source>%1 and %2 more</source>
        <translation>%1 und %2 weitere</translation>
    </message>
    <message>
        <source>Track %1 is not an FFXIV instrument - rename it first.</source>
        <translation>Spur %1 ist kein FFXIV-Instrument - benenne sie zuerst um.</translation>
    </message>
    <message>
        <source>Tracks %1 are not FFXIV instruments - rename them first.</source>
        <translation>Die Spuren %1 sind keine FFXIV-Instrumente - benenne sie zuerst um.</translation>
    </message>
    <message numerus="yes">
        <source>This file has melodic tracks with notes beyond track 16 (MIDI has only 16 channels) - %1 would merge them onto channel 15. Use %2 instead, or merge tracks first. (%n track(s) with notes)</source>
        <translation>
            <numerusform>Diese Datei hat melodische Spuren mit Noten hinter Spur 16 (MIDI hat nur 16 Kanäle) - %1 würde sie auf Kanal 15 zusammenführen. Verwende stattdessen %2 oder führe zuerst Spuren zusammen. (%n Spur mit Noten)</numerusform>
            <numerusform>Diese Datei hat melodische Spuren mit Noten hinter Spur 16 (MIDI hat nur 16 Kanäle) - %1 würde sie auf Kanal 15 zusammenführen. Verwende stattdessen %2 oder führe zuerst Spuren zusammen. (%n Spuren mit Noten)</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>a track in a list: its number, its name</comment>
        <translation>%1 %2</translation>
    </message>
</context>
<context>
    <name>FFXIVDrumSplitDialog</name>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV-Schlagzeugaufteilung</translation>
    </message>
    <message>
        <source>Split the drum kit (channel 10) into separate FFXIV percussion tracks.</source>
        <translation>Das Drumkit (Kanal 10) auf einzelne FFXIV-Schlagzeugspuren aufteilen.</translation>
    </message>
    <message>
        <source>Pitch mapping</source>
        <translation>Tonhöhenzuordnung</translation>
    </message>
    <message>
        <source>Keep GM drum notes (tracks stay on channel 10)</source>
        <translation>GM-Schlagzeugnoten beibehalten (Spuren bleiben auf Kanal 10)</translation>
    </message>
    <message>
        <source>Edit kits...</source>
        <translation>Kits bearbeiten...</translation>
    </message>
    <message>
        <source>Duplicate a kit and change its note mappings</source>
        <translation>Ein Kit duplizieren und seine Notenzuordnungen ändern</translation>
    </message>
    <message>
        <source>Percussion groups</source>
        <translation>Schlagzeuggruppen</translation>
    </message>
    <message>
        <source>Overlapping notes</source>
        <translation>Überlappende Noten</translation>
    </message>
    <message>
        <source>Remove overlapping notes (recommended for FFXIV)</source>
        <translation>Überlappende Noten entfernen (für FFXIV empfohlen)</translation>
    </message>
    <message>
        <source>Move overlapping notes to a separate track</source>
        <translation>Überlappende Noten in eine eigene Spur verschieben</translation>
    </message>
    <message>
        <source>Keep overlapping notes</source>
        <translation>Überlappende Noten beibehalten</translation>
    </message>
    <message>
        <source>Drum lines often stack same-pitch notes to reinforce a hit. FFXIV plays those sequentially instead of together, which changes the beat, so redundant overlaps are removed by default.</source>
        <translation>Schlagzeugstimmen stapeln oft gleich hohe Noten, um einen Schlag zu verstärken. FFXIV spielt diese nacheinander statt gleichzeitig, was den Beat verändert, daher werden überflüssige Überlappungen standardmäßig entfernt.</translation>
    </message>
    <message>
        <source>Remove the original drum track if it becomes empty</source>
        <translation>Die ursprüngliche Schlagzeugspur entfernen, wenn sie leer wird</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Aufteilen</translation>
    </message>
    <message>
        <source>Drums are transposed onto the kit&apos;s pitches. All tracks stay on the drum channel; the FFXIV instrument follows the track name. Drums the kit does not map (e.g. hi-hats) go to &quot;Other Percussion&quot; unchanged.</source>
        <translation>Schlagzeugnoten werden auf die Tonhöhen des Kits transponiert. Alle Spuren bleiben auf dem Schlagzeugkanal; das FFXIV-Instrument folgt dem Spurnamen. Schlagzeugklänge, die das Kit nicht belegt (z. B. Hi-Hats), kommen unverändert in „Other Percussion“.</translation>
    </message>
    <message>
        <source>Notes keep their GM pitches and stay on the drum channel - only the track layout changes.</source>
        <translation>Die Noten behalten ihre GM-Tonhöhen und bleiben auf dem Schlagzeugkanal - nur die Spuraufteilung ändert sich.</translation>
    </message>
    <message numerus="yes">
        <source>%1  (%n note(s))</source>
        <translation>
            <numerusform>%1  (%n Note)</numerusform>
            <numerusform>%1  (%n Noten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Other Percussion  (%n note(s), keeps channel 10)</source>
        <translation>
            <numerusform>Other Percussion  (%n Note, behält Kanal 10)</numerusform>
            <numerusform>Other Percussion  (%n Noten, behält Kanal 10)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVFixerDialog</name>
    <message>
        <source>FFXIV Channel Fixer</source>
        <translation>FFXIV-Kanalkorrektur</translation>
    </message>
    <message>
        <source>File Analysis</source>
        <translation>Dateianalyse</translation>
    </message>
    <message>
        <source>Preserve (Minimal Changes)</source>
        <translation>Beibehalten (minimale Änderungen)</translation>
    </message>
    <message>
        <source>Rebuild (Full Reassignment)</source>
        <translation>Neu aufbauen (vollständige Neuzuordnung)</translation>
    </message>
    <message>
        <source>Select Action</source>
        <translation>Aktion wählen</translation>
    </message>
    <message>
        <source>Minimal-invasive preservation:
• Keeps all existing channel assignments
• Keeps the program changes of non-guitar channels
• Refreshes guitar program changes (tick 0 + switch points)
• Removes controllers, pitch bend, aftertouch and SysEx (FFXIV ignores them)
• Auto-renames guitar tracks if first note differs from track name
• Normalizes all note velocities to 127 (max)
Best for: Already configured files needing a guitar touch-up.</source>
        <translation>Minimal-invasive Beibehaltung:
• Behält alle bestehenden Kanalzuordnungen
• Behält die Programmwechsel von Nicht-Gitarren-Kanälen
• Aktualisiert die Gitarren-Programmwechsel (Tick 0 + Wechselstellen)
• Entfernt Controller, Pitch Bend, Aftertouch und SysEx (FFXIV ignoriert sie)
• Benennt Gitarrenspuren automatisch um, wenn die erste Note vom Spurnamen abweicht
• Normalisiert alle Anschlagstärken auf 127 (Maximum)
Am besten für: bereits eingerichtete Dateien, die nur eine Gitarren-Nachbesserung brauchen.</translation>
    </message>
    <message>
        <source>Re-sync non-guitar channel instruments from track names</source>
        <translation>Instrumente von Nicht-Gitarren-Kanälen anhand der Spurnamen neu abgleichen</translation>
    </message>
    <message>
        <source>Rewrites a channel&apos;s program change at tick 0 when it no longer matches
the track name (e.g. after renaming Trumpet to Trombone). Only channels
with a mismatch are touched; program changes later in the song are kept,
and running the fixer again changes nothing.
A non-guitar track on a guitar channel (a guitar track renamed to Cello)
gets a free channel of its own and its notes move there; the guitar
tracks and their channels stay as they are.</source>
        <translation>Schreibt den Programmwechsel eines Kanals bei Tick 0 neu, wenn er nicht mehr
zum Spurnamen passt (z. B. nach dem Umbenennen von Trumpet in Trombone). Nur Kanäle
mit Abweichung werden angefasst; spätere Programmwechsel im Song bleiben erhalten,
und ein erneuter Lauf der Korrektur ändert nichts.
Eine Nicht-Gitarren-Spur auf einem Gitarrenkanal (eine in Cello umbenannte Gitarrenspur)
bekommt einen eigenen freien Kanal, und ihre Noten wechseln dorthin; die
Gitarrenspuren und ihre Kanäle bleiben, wie sie sind.</translation>
    </message>
    <message>
        <source>Abort</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Weiter</translation>
    </message>
    <message numerus="yes">
        <source>Full channel reassignment:
• Maps each track to its matching channel (T0→CH0, T1→CH1, …)
• Percussion tracks → CH9
• Removes all %n existing program change(s)
• Removes controllers, pitch bend, aftertouch and SysEx (FFXIV ignores them)
• Moves all events to correct channels
• Inserts new program changes at tick 0
Best for: New or unconfigured MIDI files.</source>
        <translation>
            <numerusform>Vollständige Kanalneuzuordnung:
• Ordnet jede Spur ihrem passenden Kanal zu (T0→CH0, T1→CH1, …)
• Schlagzeugspuren → CH9
• Entfernt den %n vorhandenen Programmwechsel
• Entfernt Controller, Pitch Bend, Aftertouch und SysEx (FFXIV ignoriert sie)
• Verschiebt alle Ereignisse auf die richtigen Kanäle
• Fügt neue Programmwechsel bei Tick 0 ein
Am besten für: neue oder nicht eingerichtete MIDI-Dateien.</numerusform>
            <numerusform>Vollständige Kanalneuzuordnung:
• Ordnet jede Spur ihrem passenden Kanal zu (T0→CH0, T1→CH1, …)
• Schlagzeugspuren → CH9
• Entfernt alle %n vorhandenen Programmwechsel
• Entfernt Controller, Pitch Bend, Aftertouch und SysEx (FFXIV ignoriert sie)
• Verschiebt alle Ereignisse auf die richtigen Kanäle
• Fügt neue Programmwechsel bei Tick 0 ein
Am besten für: neue oder nicht eingerichtete MIDI-Dateien.</numerusform>
        </translation>
    </message>
    <message>
        <source>Tracks detected: &lt;b&gt;%1&lt;/b&gt;, FFXIV instruments recognized: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Erkannte Spuren: &lt;b&gt;%1&lt;/b&gt;, erkannte FFXIV-Instrumente: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tracks with notes: &lt;b&gt;%1&lt;/b&gt;, of them not FFXIV instruments: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Spuren mit Noten: &lt;b&gt;%1&lt;/b&gt;, davon keine FFXIV-Instrumente: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Existing program changes: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Vorhandene Programmwechsel: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Not FFXIV: &lt;b&gt;%1&lt;/b&gt;</source>
        <extracomment>%1 = track names</extracomment>
        <translation>Kein FFXIV: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>controller/pitch bend/aftertouch: %1</source>
        <comment>FFXIV fixer: a number of events</comment>
        <translation>Controller/Pitch Bend/Aftertouch: %1</translation>
    </message>
    <message>
        <source>SysEx: %1 (GM/GS/XG resets: %2)</source>
        <comment>FFXIV fixer: numbers of messages</comment>
        <translation>SysEx: %1 (GM/GS/XG-Resets: %2)</translation>
    </message>
    <message>
        <source>SysEx: %1</source>
        <comment>FFXIV fixer: a number of messages</comment>
        <translation>SysEx: %1</translation>
    </message>
    <message>
        <source>Events FFXIV ignores: &lt;b&gt;%1&lt;/b&gt; - both modes remove them</source>
        <translation>Von FFXIV ignorierte Ereignisse: &lt;b&gt;%1&lt;/b&gt; - beide Modi entfernen sie</translation>
    </message>
    <message>
        <source>Guitar variants: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Gitarrenvarianten: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3)</source>
        <comment>FFXIV fixer: track number, track name, channel</comment>
        <translation>%1 %2 (CH%3)</translation>
    </message>
    <message>
        <source>Guitar tracks without a guitar program: &lt;b&gt;%1&lt;/b&gt; - the program is taken from the track name</source>
        <translation>Gitarrenspuren ohne Gitarrenprogramm: &lt;b&gt;%1&lt;/b&gt; - das Programm wird aus dem Spurnamen übernommen</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3, %4)</source>
        <comment>FFXIV fixer: track number, track name, channel, the other instrument</comment>
        <translation>%1 %2 (CH%3, %4)</translation>
    </message>
    <message>
        <source>Guitar tracks on another instrument&apos;s channel: &lt;b&gt;%1&lt;/b&gt; - Preserve leaves these channels to that instrument; move the guitar notes onto a guitar channel</source>
        <translation>Gitarrenspuren auf dem Kanal eines anderen Instruments: &lt;b&gt;%1&lt;/b&gt; - Beibehalten überlässt diese Kanäle dem jeweiligen Instrument; verschiebe die Gitarrennoten auf einen Gitarrenkanal</translation>
    </message>
    <message>
        <source>Percussion: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Schlagzeug: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Auto-detected: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Automatisch erkannt: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitEditorDialog</name>
    <message>
        <source>Edit FFXIV Drum Kits</source>
        <translation>FFXIV-Drumkits bearbeiten</translation>
    </message>
    <message>
        <source>A kit maps each GM drum onto a pitch of an FFXIV percussion instrument. The shipped kits cannot be changed - pick one and press Duplicate to start your own from it.</source>
        <translation>Ein Kit ordnet jedes GM-Schlagzeuginstrument einer Tonhöhe eines FFXIV-Schlagzeuginstruments zu. Die mitgelieferten Kits lassen sich nicht ändern - wähle eines aus und drücke Duplizieren, um darauf aufbauend ein eigenes zu erstellen.</translation>
    </message>
    <message>
        <source>Kits</source>
        <translation>Kits</translation>
    </message>
    <message>
        <source>Duplicate...</source>
        <translation>Duplizieren...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Add mapping</source>
        <translation>Zuordnung hinzufügen</translation>
    </message>
    <message>
        <source>Remove selected</source>
        <translation>Ausgewählte entfernen</translation>
    </message>
    <message>
        <source>Preview group</source>
        <translation>Gruppenvorschau</translation>
    </message>
    <message>
        <source>Plays this instrument&apos;s mapped FFXIV pitches in drum order - hear whether the mapping makes musical sense as a run.</source>
        <translation>Spielt die zugeordneten FFXIV-Tonhöhen dieses Instruments in Schlagzeugreihenfolge - hör nach, ob die Zuordnung als Tonfolge musikalisch Sinn ergibt.</translation>
    </message>
    <message>
        <source>Save kit</source>
        <translation>Kit speichern</translation>
    </message>
    <message>
        <source>GM drum (source)</source>
        <translation>GM-Schlagzeug (Quelle)</translation>
    </message>
    <message>
        <source>FFXIV pitch (target)</source>
        <translation>FFXIV-Tonhöhe (Ziel)</translation>
    </message>
    <message>
        <source>A/B</source>
        <translation>A/B</translation>
    </message>
    <message>
        <source>%1 (program %2)</source>
        <translation>%1 (Programm %2)</translation>
    </message>
    <message>
        <source>Preview ready (FFXIV side only): no General MIDI drum kit is loaded, so the GM half of the A/B stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Vorschau bereit (nur FFXIV-Seite): Es ist kein General-MIDI-Drumkit geladen, daher bleibt die GM-Hälfte des A/B stumm. Aktiviere eine GM-SoundFont (z. B. GeneralUser GS über Einstellungen &gt; MIDI-Ein-/Ausgabe &gt; Standard herunterladen...) zusätzlich zur FFXIV-SoundFont, um beide zu hören.</translation>
    </message>
    <message>
        <source>Speaker button: plays the GM drum, then the FFXIV target. &quot;Preview group&quot; plays a tab&apos;s mapped pitches as a run.</source>
        <translation>Lautsprecher-Schaltfläche: spielt das GM-Schlagzeuginstrument, dann das FFXIV-Ziel. „Gruppenvorschau“ spielt die zugeordneten Tonhöhen eines Tabs als Tonfolge.</translation>
    </message>
    <message>
        <source>%1 (shipped)</source>
        <translation>%1 (mitgeliefert)</translation>
    </message>
    <message>
        <source>No kit selected</source>
        <translation>Kein Kit ausgewählt</translation>
    </message>
    <message>
        <source>Editing: %1</source>
        <translation>Bearbeitet: %1</translation>
    </message>
    <message>
        <source>%1 - shipped kit, read-only</source>
        <translation>%1 - mitgeliefertes Kit, schreibgeschützt</translation>
    </message>
    <message>
        <source>Play the GM drum, then the FFXIV target</source>
        <translation>Das GM-Schlagzeuginstrument abspielen, dann das FFXIV-Ziel</translation>
    </message>
    <message>
        <source>Editing: %1 *</source>
        <translation>Bearbeitet: %1 *</translation>
    </message>
    <message>
        <source>Select a mapping row first.</source>
        <translation>Wähle zuerst eine Zuordnungszeile aus.</translation>
    </message>
    <message>
        <source>Duplicate kit</source>
        <translation>Kit duplizieren</translation>
    </message>
    <message>
        <source>Name for the copy:</source>
        <translation>Name für die Kopie:</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (Kopie)</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists. Replace it with a copy of &quot;%2&quot;?</source>
        <translation>Ein Kit namens „%1“ gibt es bereits. Durch eine Kopie von „%2“ ersetzen?</translation>
    </message>
    <message>
        <source>Created &quot;%1&quot; - edit its mappings and press Save kit.</source>
        <translation>„%1“ erstellt - bearbeite die Zuordnungen und drücke Kit speichern.</translation>
    </message>
    <message>
        <source>Replaced &quot;%1&quot; with a copy of &quot;%2&quot;.</source>
        <translation>„%1“ durch eine Kopie von „%2“ ersetzt.</translation>
    </message>
    <message>
        <source>Delete kit</source>
        <translation>Kit löschen</translation>
    </message>
    <message>
        <source>Delete the kit &quot;%1&quot;?</source>
        <translation>Das Kit „%1“ löschen?</translation>
    </message>
    <message>
        <source>Deleted &quot;%1&quot;.</source>
        <translation>„%1“ gelöscht.</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Nicht gespeicherte Änderungen</translation>
    </message>
    <message>
        <source>Save the changes to &quot;%1&quot; first?</source>
        <translation>Änderungen an „%1“ zuerst speichern?</translation>
    </message>
    <message>
        <source>Stop playback to hear previews.</source>
        <translation>Stoppe die Wiedergabe, um Vorschauen zu hören.</translation>
    </message>
    <message>
        <source>This instrument is muted in the FFXIV SoundFont Equalizer - unmute it to hear the preview.</source>
        <translation>Dieses Instrument ist im FFXIV-SoundFont-Equalizer stummgeschaltet - hebe die Stummschaltung auf, um die Vorschau zu hören.</translation>
    </message>
    <message>
        <source>FFXIV</source>
        <translation>FFXIV</translation>
    </message>
    <message>
        <source>FFXIV target only - no General MIDI drum kit is loaded, so the GM half of the comparison stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Nur FFXIV-Ziel - es ist kein General-MIDI-Drumkit geladen, daher bleibt die GM-Hälfte des Vergleichs stumm. Aktiviere eine GM-SoundFont (z. B. GeneralUser GS über Einstellungen &gt; MIDI-Ein-/Ausgabe &gt; Standard herunterladen...) zusätzlich zur FFXIV-SoundFont, um beide zu hören.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4 - note: no FFXIV SoundFont is loaded, the target may not use the in-game sound.</source>
        <translation>Spielt GM %1 (%2), dann %3 bei %4 - Hinweis: Es ist keine FFXIV-SoundFont geladen, das Ziel verwendet womöglich nicht den Klang aus dem Spiel.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4.</source>
        <translation>Spielt GM %1 (%2), dann %3 bei %4.</translation>
    </message>
    <message>
        <source>This instrument has no mappings to play.</source>
        <translation>Dieses Instrument hat keine Zuordnungen zum Abspielen.</translation>
    </message>
    <message numerus="yes">
        <source>Saved &quot;%1&quot; with %n mapping(s).</source>
        <translation>
            <numerusform>„%1“ mit %n Zuordnung gespeichert.</numerusform>
            <numerusform>„%1“ mit %n Zuordnungen gespeichert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Playing %n mapped %1 pitch(es) in drum order.</source>
        <translation>
            <numerusform>Spielt %n zugeordnete %1-Tonhöhe in Schlagzeugreihenfolge.</numerusform>
            <numerusform>Spielt %n zugeordnete %1-Tonhöhen in Schlagzeugreihenfolge.</numerusform>
        </translation>
    </message>
    <message>
        <source>The built-in synthesizer is not running - select &quot;%1&quot; as the MIDI output to hear previews.</source>
        <translation>Der eingebaute Synthesizer läuft nicht - wähle „%1“ als MIDI-Ausgang, um Vorschauen zu hören.</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitStore</name>
    <message>
        <source>The kit needs a name.</source>
        <translation>Das Kit braucht einen Namen.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be overwritten - save it under a different name.</source>
        <translation>„%1“ ist ein mitgeliefertes Kit und kann nicht überschrieben werden - speichere es unter einem anderen Namen.</translation>
    </message>
    <message>
        <source>The kit name cannot contain slashes.</source>
        <translation>Der Kitname darf keine Schrägstriche enthalten.</translation>
    </message>
    <message>
        <source>Group %1 must stay &quot;%2&quot; with program %3.</source>
        <translation>Gruppe %1 muss „%2“ mit Programm %3 bleiben.</translation>
    </message>
    <message>
        <source>%1: source note %2 is outside the GM drum range %3-%4.</source>
        <translation>%1: Quellnote %2 liegt außerhalb des GM-Schlagzeugbereichs %3-%4.</translation>
    </message>
    <message>
        <source>%1: target pitch %2 is outside the playable range %3-%4.</source>
        <translation>%1: Zieltonhöhe %2 liegt außerhalb des spielbaren Bereichs %3-%4.</translation>
    </message>
    <message>
        <source>Source note %1 is mapped more than once - every drum can only go to one place.</source>
        <translation>Quellnote %1 ist mehrfach zugeordnet - jedes Schlagzeuginstrument kann nur an eine Stelle gehen.</translation>
    </message>
    <message>
        <source>The kit has no mappings at all.</source>
        <translation>Das Kit hat überhaupt keine Zuordnungen.</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists - kit names only differing in upper/lower case would share the same storage. Use that exact name to overwrite it, or pick a different one.</source>
        <translation>Ein Kit namens „%1“ gibt es bereits - Kitnamen, die sich nur in Groß-/Kleinschreibung unterscheiden, würden denselben Speicherplatz teilen. Verwende genau diesen Namen zum Überschreiben oder wähle einen anderen.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be deleted.</source>
        <translation>„%1“ ist ein mitgeliefertes Kit und kann nicht gelöscht werden.</translation>
    </message>
    <message numerus="yes">
        <source>A kit must carry exactly the %n FFXIV percussion group(s).</source>
        <translation>
            <numerusform>Ein Kit muss genau %n FFXIV-Schlagzeuggruppe enthalten.</numerusform>
            <numerusform>Ein Kit muss genau %n FFXIV-Schlagzeuggruppen enthalten.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivEqualizerDialog</name>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV-SoundFont-Equalizer</translation>
    </message>
    <message>
        <source>Preset</source>
        <translation>Voreinstellung</translation>
    </message>
    <message>
        <source>Active:</source>
        <translation>Aktiv:</translation>
    </message>
    <message>
        <source>Save As...</source>
        <translation>Speichern unter...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Reset to Built-in</source>
        <translation>Auf Integriert zurücksetzen</translation>
    </message>
    <message>
        <source>Master:</source>
        <translation>Master:</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>Filter:</translation>
    </message>
    <message>
        <source>Type to filter instruments...</source>
        <translation>Zum Filtern der Instrumente tippen...</translation>
    </message>
    <message>
        <source>Mute</source>
        <translation>Stumm</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Zurücksetzen</translation>
    </message>
    <message>
        <source>▶ Preview</source>
        <translation>▶ Vorschau</translation>
    </message>
    <message>
        <source>Plays C-D-E-G with this instrument so you can audition the gain change live.</source>
        <translation>Spielt C-D-E-G mit diesem Instrument, damit du die Verstärkungsänderung live anhören kannst.</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Anwenden</translation>
    </message>
    <message>
        <source>Save Equalizer Preset</source>
        <translation>Equalizer-Voreinstellung speichern</translation>
    </message>
    <message>
        <source>Preset name:</source>
        <translation>Name der Voreinstellung:</translation>
    </message>
    <message>
        <source>Reserved Name</source>
        <translation>Reservierter Name</translation>
    </message>
    <message>
        <source>&apos;%1&apos; is reserved for the built-in preset.</source>
        <translation>‚%1‘ ist für die integrierte Voreinstellung reserviert.</translation>
    </message>
    <message>
        <source>Preset Saved</source>
        <translation>Voreinstellung gespeichert</translation>
    </message>
    <message>
        <source>Preset &apos;%1&apos; has been saved.</source>
        <translation>Voreinstellung ‚%1‘ wurde gespeichert.</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Speichern fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not save preset &apos;%1&apos;. Please try a different name.</source>
        <translation>Die Voreinstellung ‚%1‘ konnte nicht gespeichert werden. Versuche einen anderen Namen.</translation>
    </message>
    <message>
        <source>Delete Preset</source>
        <translation>Voreinstellung löschen</translation>
    </message>
    <message>
        <source>Delete preset &apos;%1&apos;?</source>
        <translation>Voreinstellung ‚%1‘ löschen?</translation>
    </message>
    <message>
        <source>Reset all instruments to the built-in FFXIV Default values?</source>
        <translation>Alle Instrumente auf die integrierten FFXIV-Standardwerte zurücksetzen?</translation>
    </message>
    <message>
        <source>FFXIV Default</source>
        <translation>FFXIV-Standard</translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityDialog</name>
    <message>
        <source>Simultaneous notes (%1)</source>
        <translation>Gleichzeitige Noten (%1)</translation>
    </message>
    <message>
        <source>Stacked duplicates (%1)</source>
        <translation>Gestapelte Duplikate (%1)</translation>
    </message>
    <message>
        <source>Notes outside C3-C6 (%1)</source>
        <translation>Noten außerhalb von C3-C6 (%1)</translation>
    </message>
    <message>
        <source>Voice limit (%1)</source>
        <translation>Stimmenlimit (%1)</translation>
    </message>
    <message>
        <source>Note-rate hotspots (%1)</source>
        <translation>Hotspots bei der Notenrate (%1)</translation>
    </message>
    <message>
        <source>Channel spread - editor playback only (%1)</source>
        <translation>Kanalverteilung - nur Editor-Wiedergabe (%1)</translation>
    </message>
    <message>
        <source>Track names (%1)</source>
        <translation>Spurnamen (%1)</translation>
    </message>
    <message>
        <source>Empty instrument tracks (%1)</source>
        <translation>Leere Instrumentenspuren (%1)</translation>
    </message>
    <message>
        <source>Tempo map (%1)</source>
        <translation>Tempokarte (%1)</translation>
    </message>
    <message>
        <source>Events FFXIV ignores - editor playback only (%1)</source>
        <translation>Von FFXIV ignorierte Ereignisse - nur Editor-Wiedergabe (%1)</translation>
    </message>
    <message>
        <source>Mid-song program changes - editor playback only (%1)</source>
        <translation>Programmwechsel mitten im Song - nur Editor-Wiedergabe (%1)</translation>
    </message>
    <message>
        <source>FFXIV Playability Check</source>
        <translation>FFXIV-Spielbarkeitsprüfung</translation>
    </message>
    <message>
        <source>Chords</source>
        <translation>Akkorde</translation>
    </message>
    <message>
        <source>Several different pitches starting on the same tick on one performer. In game a performer plays one note at a time, so these play as a fast arpeggio. Often intentional - switch this off to hide them and look for real defects.</source>
        <translation>Mehrere verschiedene Tonhöhen, die auf demselben Tick bei einem Performer beginnen. Im Spiel spielt ein Performer jeweils eine Note, daher erklingen sie als schnelles Arpeggio. Oft beabsichtigt - schalte das aus, um sie auszublenden und nach echten Fehlern zu suchen.</translation>
    </message>
    <message>
        <source>Stacked notes</source>
        <translation>Gestapelte Noten</translation>
    </message>
    <message>
        <source>The same pitch starting twice on the same tick on one performer. Almost always a MIDI defect (a doubled note) - the game plays it once and the duplicate is wasted.</source>
        <translation>Dieselbe Tonhöhe beginnt zweimal auf demselben Tick bei einem Performer. Fast immer ein MIDI-Fehler (eine doppelte Note) - das Spiel spielt sie einmal, das Duplikat ist verschwendet.</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Bereich</translation>
    </message>
    <message>
        <source>Notes outside C3-C6</source>
        <translation>Noten außerhalb von C3-C6</translation>
    </message>
    <message>
        <source>Track names</source>
        <translation>Spurnamen</translation>
    </message>
    <message>
        <source>Names matching no FFXIV instrument (in game the track name selects the instrument)</source>
        <translation>Namen, die zu keinem FFXIV-Instrument passen (im Spiel wählt der Spurname das Instrument)</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Kanäle</translation>
    </message>
    <message>
        <source>Non-guitar tracks with notes spread over several channels - affects editor playback only</source>
        <translation>Nicht-Gitarren-Spuren mit Noten auf mehreren Kanälen - betrifft nur die Editor-Wiedergabe</translation>
    </message>
    <message>
        <source>Empty tracks</source>
        <translation>Leere Spuren</translation>
    </message>
    <message>
        <source>Instrument-named tracks without any notes</source>
        <translation>Nach Instrumenten benannte Spuren ohne Noten</translation>
    </message>
    <message>
        <source>Tempo map</source>
        <translation>Tempokarte</translation>
    </message>
    <message>
        <source>Tempo maps dense enough to weigh the file down - a tempo ramp exported by a DAW can carry one event every few ticks, and both the editor and the game pay for every one of them.</source>
        <translation>Tempokarten, die so dicht sind, dass sie die Datei beschweren - ein von einer DAW exportierter Tempoverlauf kann alle paar Ticks ein Ereignis enthalten, und sowohl der Editor als auch das Spiel zahlen für jedes einzelne.</translation>
    </message>
    <message>
        <source>Voice limit</source>
        <translation>Stimmenlimit</translation>
    </message>
    <message>
        <source>Raw voice peak vs the 16-voice ceiling and notes/sec hotspots</source>
        <translation>Roher Stimmenspitzenwert im Vergleich zur 16-Stimmen-Obergrenze und Noten-pro-Sekunde-Hotspots</translation>
    </message>
    <message>
        <source>Editor-only events</source>
        <translation>Nur-Editor-Ereignisse</translation>
    </message>
    <message>
        <source>Controllers, pitch bend, aftertouch and SysEx - FFXIV ignores them, the editor plays them (a GM/GS/XG reset turns every channel into a piano) - and program changes in the middle of the song on non-guitar channels. Affects editor playback only.</source>
        <translation>Controller, Pitch Bend, Aftertouch und SysEx - FFXIV ignoriert sie, der Editor spielt sie ab (ein GM/GS/XG-Reset macht jeden Kanal zum Klavier) - sowie Programmwechsel mitten im Song auf Nicht-Gitarren-Kanälen. Betrifft nur die Editor-Wiedergabe.</translation>
    </message>
    <message>
        <source>Run checks</source>
        <translation>Prüfungen ausführen</translation>
    </message>
    <message>
        <source>Click a finding to select its notes; Ctrl/Shift for several; click a group to take all of it. Right-click for actions.</source>
        <translation>Klicke auf einen Befund, um seine Noten auszuwählen; Strg/Umschalt für mehrere; klicke auf eine Gruppe, um die ganze Gruppe zu wählen. Rechtsklick für Aktionen.</translation>
    </message>
    <message>
        <source>Click an issue to select its notes and move the cursor there; double-click to jump to the spot with only the affected track shown (the previous visibility returns when this window closes). The buttons below offer the matching repair for what was found. Selecting findings - Ctrl/Shift for several, or a whole group row - limits the delete button and the right-click menu to exactly those.</source>
        <translation>Klicke auf ein Problem, um seine Noten auszuwählen und den Cursor dorthin zu setzen; ein Doppelklick springt an die Stelle und zeigt nur die betroffene Spur (die vorherige Sichtbarkeit kehrt zurück, wenn dieses Fenster geschlossen wird). Die Schaltflächen darunter bieten die passende Reparatur für das Gefundene an. Wenn du Befunde auswählst - Strg/Umschalt für mehrere oder eine ganze Gruppenzeile -, beziehen sich die Löschen-Schaltfläche und das Rechtsklickmenü genau darauf.</translation>
    </message>
    <message>
        <source>Select all offending notes</source>
        <translation>Alle beanstandeten Noten auswählen</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Kollidierende Noten löschen</translation>
    </message>
    <message>
        <source>Channel Fixer</source>
        <translation>Kanalkorrektur</translation>
    </message>
    <message>
        <source>Runs Fix X|V Channels: re-syncs the channels and programs of the tracks it recognises as FFXIV instruments. A rejected track name is not renamed for you - rename the track to an FFXIV instrument name instead.</source>
        <translation>Führt X|V-Kanäle korrigieren aus: gleicht Kanäle und Programme der Spuren ab, die als FFXIV-Instrumente erkannt werden. Ein abgelehnter Spurname wird nicht für dich umbenannt - benenne die Spur stattdessen selbst nach einem FFXIV-Instrument.</translation>
    </message>
    <message>
        <source>Auto-Fit...</source>
        <translation>Auto-Fit...</translation>
    </message>
    <message>
        <source>Opens Auto-Fit Voice Load to thin the overloaded passages</source>
        <translation>Öffnet Auto-Fit Stimmenauslastung, um die überlasteten Passagen auszudünnen</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Tempokarte ausdünnen...</translation>
    </message>
    <message>
        <source>Reduces the tempo map to the events that carry the timing, leaving the music where it is</source>
        <translation>Reduziert die Tempokarte auf die Ereignisse, die das Timing tragen, und lässt die Musik, wo sie ist</translation>
    </message>
    <message>
        <source>Analyze with MidiPilot</source>
        <translation>Mit MidiPilot analysieren</translation>
    </message>
    <message>
        <source>Sends the findings to MidiPilot and shows its assessment here</source>
        <translation>Sendet die Befunde an MidiPilot und zeigt seine Einschätzung hier an</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of every collision in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Löscht die überzähligen Noten jeder Kollision in einem Rückgängig-Schritt: Bei Duplikaten bleibt eine Kopie, bei gleichzeitigen Akkorden bleibt die höchste Note</translation>
    </message>
    <message>
        <source>Delete selected (nothing to delete)</source>
        <translation>Auswahl löschen (nichts zu löschen)</translation>
    </message>
    <message>
        <source>The selected findings are not collisions, so there are no surplus notes to remove</source>
        <translation>Die ausgewählten Befunde sind keine Kollisionen, daher gibt es keine überzähligen Noten zu entfernen</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of the selected findings only, in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Löscht nur die überzähligen Noten der ausgewählten Befunde, in einem Rückgängig-Schritt: Bei Duplikaten bleibt eine Kopie, bei gleichzeitigen Akkorden bleibt die höchste Note</translation>
    </message>
    <message>
        <source>Select these notes in editor</source>
        <translation>Diese Noten im Editor auswählen</translation>
    </message>
    <message>
        <source>Delete surplus notes of selected (%1)</source>
        <translation>Überzählige Noten der Auswahl löschen (%1)</translation>
    </message>
    <message>
        <source>Expand all</source>
        <translation>Alle aufklappen</translation>
    </message>
    <message>
        <source>Collapse all</source>
        <translation>Alle zuklappen</translation>
    </message>
    <message>
        <source>Waiting for MidiPilot...</source>
        <translation>Warte auf MidiPilot...</translation>
    </message>
    <message>
        <source>*Asking MidiPilot...*</source>
        <translation>*MidiPilot wird gefragt...*</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;File is FFXIV-playable.&lt;/b&gt; %n note(s) on %1 checked with the selected checks - nothing found.</source>
        <translation>
            <numerusform>&lt;b&gt;Datei ist in FFXIV spielbar.&lt;/b&gt; %n Note auf %1 mit den ausgewählten Prüfungen geprüft - nichts gefunden.</numerusform>
            <numerusform>&lt;b&gt;Datei ist in FFXIV spielbar.&lt;/b&gt; %n Noten auf %1 mit den ausgewählten Prüfungen geprüft - nichts gefunden.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>File is FFXIV-playable. %n note(s) on %1 checked</comment>
        <translation>
            <numerusform>%n Spur</numerusform>
            <numerusform>%n Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%n finding(s)&lt;/b&gt; in %1 on %2. A performer plays one note at a time: chords are rolled as a fast arpeggio, stacked notes waste the duplicate.</source>
        <translation>
            <numerusform>&lt;b&gt;%n Befund&lt;/b&gt; in %1 auf %2. Ein Performer spielt jeweils eine Note: Akkorde werden als schnelles Arpeggio gerollt, gestapelte Noten verschwenden das Duplikat.</numerusform>
            <numerusform>&lt;b&gt;%n Befunde&lt;/b&gt; in %1 auf %2. Ein Performer spielt jeweils eine Note: Akkorde werden als schnelles Arpeggio gerollt, gestapelte Noten verschwenden das Duplikat.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n Note</numerusform>
            <numerusform>%n Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n Spur</numerusform>
            <numerusform>%n Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete selected (%n note(s))</source>
        <translation>
            <numerusform>Auswahl löschen (%n Note)</numerusform>
            <numerusform>Auswahl löschen (%n Noten)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityValidator</name>
    <message>
        <source>one tempo, repeated over and over</source>
        <translation>ein Tempo, immer wieder wiederholt</translation>
    </message>
    <message>
        <source>continuous ramp up</source>
        <translation>kontinuierlicher Anstieg</translation>
    </message>
    <message>
        <source>continuous ramp down</source>
        <translation>kontinuierlicher Abfall</translation>
    </message>
    <message>
        <source>dense automation</source>
        <translation>dichte Automation</translation>
    </message>
    <message>
        <source>%1, %2 distinct tempos</source>
        <translation>%1, %2 verschiedene Tempowerte</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>Track name &apos;%1&apos; doesn&apos;t match any FFXIV instrument</source>
        <translation>Der Spurname ‚%1‘ passt zu keinem FFXIV-Instrument</translation>
    </message>
    <message>
        <source>Track &apos;%1&apos; is named like an instrument but has no notes</source>
        <translation>Die Spur ‚%1‘ ist wie ein Instrument benannt, hat aber keine Noten</translation>
    </message>
    <message>
        <source>Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3</source>
        <translation>Note %1 (%2) außerhalb von C3-C6 (MIDI 48-84) bei Tick %3</translation>
    </message>
    <message>
        <source>Duplicate %1 stacked on tick %2</source>
        <translation>Duplikat %1 gestapelt auf Tick %2</translation>
    </message>
    <message>
        <source>%1 x%2 stacked on tick %3</source>
        <translation>%1 x%2 gestapelt auf Tick %3</translation>
    </message>
    <message>
        <source>%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels removes them</source>
        <translation>%1 - FFXIV ignoriert sie, der Editor spielt sie ab; X|V-Kanäle korrigieren entfernt sie</translation>
    </message>
    <message>
        <source>Program change to %1 (%2) at tick %3 on CH%4 - the editor plays it from here, in game the track name stays the instrument</source>
        <translation>Programmwechsel zu %1 (%2) bei Tick %3 auf CH%4 - der Editor spielt ihn ab hier, im Spiel bleibt der Spurname das Instrument</translation>
    </message>
    <message numerus="yes">
        <source>Track &apos;%1&apos; has notes on %n channel(s) - editor playback will use different sounds for them (in game the track name decides; run the channel fixer to tidy up)</source>
        <translation>
            <numerusform>Die Spur ‚%1‘ hat Noten auf %n Kanal - die Editor-Wiedergabe verwendet dafür unterschiedliche Klänge (im Spiel entscheidet der Spurname; führe die Kanalkorrektur aus, um aufzuräumen)</numerusform>
            <numerusform>Die Spur ‚%1‘ hat Noten auf %n Kanälen - die Editor-Wiedergabe verwendet dafür unterschiedliche Klänge (im Spiel entscheidet der Spurname; führe die Kanalkorrektur aus, um aufzuräumen)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n simultaneous note(s) at tick %1 (%2)</source>
        <translation>
            <numerusform>%n gleichzeitige Note bei Tick %1 (%2)</numerusform>
            <numerusform>%n gleichzeitige Noten bei Tick %1 (%2)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Tempo map: %1 event(s) (%2), about %3 per bar - every one of them costs time in the editor and in game; Thin Tempo Map reduces the map while keeping the timing</source>
        <translation>
            <numerusform>Tempokarte: %1 Ereignis (%2), etwa %3 pro Takt - jedes einzelne kostet Zeit im Editor und im Spiel; Tempokarte ausdünnen verkleinert die Karte und erhält das Timing</numerusform>
            <numerusform>Tempokarte: %1 Ereignisse (%2), etwa %3 pro Takt - jedes einzelne kostet Zeit im Editor und im Spiel; Tempokarte ausdünnen verkleinert die Karte und erhält das Timing</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx (%1 - played from the start, every channel becomes a piano)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n SysEx (%1 - von Anfang an abgespielt, jeder Kanal wird zum Klavier)</numerusform>
            <numerusform>%n SysEx (%1 - von Anfang an abgespielt, jeder Kanal wird zum Klavier)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n GM/GS/XG reset(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n GM/GS/XG-Reset</numerusform>
            <numerusform>%n GM/GS/XG-Resets</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n SysEx</numerusform>
            <numerusform>%n SysEx</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s) (%1)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n Controller (%1)</numerusform>
            <numerusform>%n Controller (%1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bank select(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n Bank Select</numerusform>
            <numerusform>%n Bank Select</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n Controller</numerusform>
            <numerusform>%n Controller</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n pitch bend(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n Pitch Bend</numerusform>
            <numerusform>%n Pitch Bends</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n aftertouch event(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n Aftertouch-Ereignis</numerusform>
            <numerusform>%n Aftertouch-Ereignisse</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivSoundFontHelper</name>
    <message>
        <source>Download FFXIV SoundFont</source>
        <translation>FFXIV-SoundFont herunterladen</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode needs the FFXIV bard SoundFont (FF14-c3c6-fixed.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>Der FFXIV-SoundFont-Modus braucht den FFXIV-Barden-SoundFont (FF14-c3c6-fixed.sf2), der noch nicht installiert ist.

Den Download-Dialog für SoundFonts jetzt öffnen?</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV-SoundFont-Modus</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the FFXIV bard SoundFont can be used.</source>
        <translation>Die MIDI-Ausgabe wurde auf „%1“ umgestellt, damit der FFXIV-Barden-SoundFont verwendet werden kann.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot; so playback keeps working.</source>
        <translation>Es sind keine SoundFonts geladen. Die MIDI-Ausgabe wurde auf „%1“ umgestellt, damit die Wiedergabe weiter funktioniert.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded and the MIDI output could not be switched to &quot;%1&quot;. Playback will be silent until you pick another MIDI output or enable a SoundFont in the settings.</source>
        <translation>Es sind keine SoundFonts geladen, und die MIDI-Ausgabe konnte nicht auf „%1“ umgestellt werden. Die Wiedergabe bleibt stumm, bis du eine andere MIDI-Ausgabe wählst oder in den Einstellungen einen SoundFont aktivierst.</translation>
    </message>
</context>
<context>
    <name>FfxivToggleWidget</name>
    <message>
        <source>FFXIV SoundFont Mode: ON — click to disable</source>
        <translation>FFXIV-SoundFont-Modus: EIN — Klicken zum Deaktivieren</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode: OFF — click to enable</source>
        <translation>FFXIV-SoundFont-Modus: AUS — Klicken zum Aktivieren</translation>
    </message>
</context>
<context>
    <name>FfxivVoiceGaugeWidget</name>
    <message>
        <source>FFXIV voices: 0 / %1</source>
        <translation>FFXIV-Stimmen: 0 / %1</translation>
    </message>
    <message>
        <source>FFXIV voices: %1 / %2</source>
        <translation>FFXIV-Stimmen: %1 / %2</translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s) (overflow: %1)</source>
        <translation>
            <numerusform>Max. im Stück: %n Stimme (Überlauf: %1)</numerusform>
            <numerusform>Max. im Stück: %n Stimmen (Überlauf: %1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Max in piece: %n voice(s) (overflow: %1)</comment>
        <translation>
            <numerusform>%n Ereignis</numerusform>
            <numerusform>%n Ereignisse</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s)</source>
        <translation>
            <numerusform>Max. im Stück: %n Stimme</numerusform>
            <numerusform>Max. im Stück: %n Stimmen</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivVoiceLaneWidget</name>
    <message>
        <source>FFXIV Voice Limiter is disabled</source>
        <translation>Der FFXIV-Stimmenbegrenzer ist deaktiviert</translation>
    </message>
    <message>
        <source>Auto-fit this overflow range...</source>
        <translation>Auto-Fit für diesen Überlaufbereich...</translation>
    </message>
    <message>
        <source>Auto-fit this hotspot range...</source>
        <translation>Auto-Fit für diesen Hotspot-Bereich...</translation>
    </message>
    <message>
        <source>Auto-fit whole file...</source>
        <translation>Auto-Fit für die ganze Datei...</translation>
    </message>
    <message>
        <source>max %1</source>
        <comment>voice-load lane: the top of the scale</comment>
        <translation>max %1</translation>
    </message>
</context>
<context>
    <name>FileLengthDialog</name>
    <message>
        <source>File duration (ms): </source>
        <translation>Dateidauer (ms): </translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Übernehmen</translation>
    </message>
    <message>
        <source>File duration</source>
        <translation>Dateidauer</translation>
    </message>
    <message>
        <source>Change file duration</source>
        <translation>Dateidauer ändern</translation>
    </message>
</context>
<context>
    <name>FluidSynthEngine</name>
    <message>
        <source>Failed to create FluidSynth settings</source>
        <translation>FluidSynth-Einstellungen konnten nicht erstellt werden</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth synthesizer</source>
        <translation>FluidSynth-Synthesizer konnte nicht erstellt werden</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth audio driver</source>
        <translation>FluidSynth-Audiotreiber konnte nicht erstellt werden</translation>
    </message>
</context>
<context>
    <name>GeneratedSplice</name>
    <message>
        <source>The variant could not be read.</source>
        <translation>Die Variante konnte nicht gelesen werden.</translation>
    </message>
    <message>
        <source>The variant only added notes on instruments the prompt does not have.</source>
        <translation>Die Variante hat nur Noten auf Instrumenten hinzugefügt, die der Prompt nicht enthält.</translation>
    </message>
    <message>
        <source>The variant contains no new notes.</source>
        <translation>Die Variante enthält keine neuen Noten.</translation>
    </message>
</context>
<context>
    <name>GeneratorAccount</name>
    <message>
        <source>profile &quot;%1&quot;, shared</source>
        <translation>Profil „%1“, geteilt</translation>
    </message>
</context>
<context>
    <name>GeneratorService</name>
    <message>
        <source>The variant is not a readable MIDI file.</source>
        <translation>Die Variante ist keine lesbare MIDI-Datei.</translation>
    </message>
    <message>
        <source>this PC</source>
        <extracomment>where a model runs: on this computer; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>diesem PC</translation>
    </message>
    <message>
        <source>the Orpheus server %1</source>
        <translation>dem Orpheus-Server %1</translation>
    </message>
    <message>
        <source>the Orpheus Space</source>
        <extracomment>where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>dem Orpheus-Space</translation>
    </message>
    <message>
        <source>the midi-composer server %1</source>
        <translation>dem midi-composer-Server %1</translation>
    </message>
    <message>
        <source>the midi-composer Space</source>
        <translation>dem midi-composer-Space</translation>
    </message>
    <message>
        <source>the default model of %1</source>
        <translation>das Standardmodell von %1</translation>
    </message>
    <message>
        <source>%1 on %2</source>
        <translation>%1 auf %2</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>Es ist kein Dokument geöffnet.</translation>
    </message>
    <message>
        <source>No notes are selected.</source>
        <translation>Es sind keine Noten ausgewählt.</translation>
    </message>
    <message>
        <source>The prompt range needs 0 &lt;= startTick &lt; endTick.</source>
        <translation>Der Prompt-Bereich braucht 0 &lt;= startTick &lt; endTick.</translation>
    </message>
    <message>
        <source>Place the cursor (or give atTick) after the music to continue.</source>
        <translation>Setze den Cursor (oder gib atTick an) hinter die Musik, die weitergeführt werden soll.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches.</source>
        <translation>Wähle die Noten aus, die neue Tonhöhen bekommen sollen.</translation>
    </message>
    <message>
        <source>The selection is too long for one run - select fewer bars.</source>
        <translation>Die Auswahl ist für einen Lauf zu lang - wähle weniger Takte aus.</translation>
    </message>
    <message>
        <source>A generation is already running (started by %1). Wait for it, or cancel it in the MidiCreator tab.</source>
        <translation>Es läuft bereits eine Generierung (gestartet von %1). Warte, bis sie fertig ist, oder brich sie im MidiCreator-Tab ab.</translation>
    </message>
    <message>
        <source>someone else</source>
        <extracomment>who started the running generation, when that is not known; inserted as %1 into &quot;A generation is already running (started by %1). ...&quot;</extracomment>
        <translation>jemand anderem</translation>
    </message>
    <message>
        <source>The cancelled generation is still stopping - try again in a moment.</source>
        <translation>Die abgebrochene Generierung wird noch beendet - versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.</source>
        <translation>„%1“ gehört zum Transcribe-Tab (Aufnahmen zu MIDI) - es kann nicht komponieren.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - &quot;%1&quot; cannot run on this PC. Choose a Space model.</source>
        <translation>Diese Version enthält keine ONNX Runtime - „%1“ kann nicht auf diesem PC laufen. Wähle ein Space-Modell.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed on this PC - &quot;Models...&quot; in the MidiCreator tab downloads it, or choose another model.</source>
        <translation>Das Modell „%1“ ist nicht auf diesem PC installiert - „Modelle...“ im MidiCreator-Tab lädt es herunter, oder wähle ein anderes Modell.</translation>
    </message>
    <message>
        <source>There is no prompt to continue.</source>
        <translation>Es gibt keinen Prompt zum Weiterführen.</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator &gt; Models... downloads one).</source>
        <translation>Neue Tonhöhen erzeugt ein natives Orpheus-Modell: Wähle eines als Modell (MidiCreator &gt; Modelle... lädt eines herunter).</translation>
    </message>
    <message>
        <source>No notes to re-pitch.</source>
        <translation>Keine Noten für neue Tonhöhen.</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot; - instruments are named as in General MIDI.</source>
        <translation>Unbekanntes Instrument „%1“ - Instrumente werden wie in General MIDI benannt.</translation>
    </message>
    <message>
        <source>At most 15 instruments (%1 were asked for, names and program numbers together).</source>
        <translation>Höchstens 15 Instrumente (%1 wurden angefordert, Namen und Programmnummern zusammen).</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Abgebrochen.</translation>
    </message>
    <message>
        <source>Unknown jobId %1 (only the last %2 jobs of each caller are kept).</source>
        <translation>Unbekannte jobId %1 (es werden nur die letzten %2 Aufträge jedes Aufrufers behalten).</translation>
    </message>
    <message>
        <source>Job %1 is still running.</source>
        <translation>Auftrag %1 läuft noch.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself - open the variant as a new document to look at it.</source>
        <translation>Auftrag %1 gehört zum Song Plan oder zum Creator von MidiPilot, der seine Variante selbst platziert hat - öffne die Variante als neues Dokument, um sie anzusehen.</translation>
    </message>
    <message>
        <source>Insert is for continue jobs - open a compose variant as a new document.</source>
        <translation>Einfügen gilt nur für Weiterführen-Aufträge - öffne eine Variante aus „Komponieren“ als neues Dokument.</translation>
    </message>
    <message>
        <source>The source document of job %1 was closed - open the variant as a new document instead.</source>
        <translation>Das Quelldokument von Auftrag %1 wurde geschlossen - öffne stattdessen die Variante als neues Dokument.</translation>
    </message>
    <message>
        <source>Variant %1 of job %2 has no new pitches.</source>
        <translation>Variante %1 von Auftrag %2 hat keine neuen Tonhöhen.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself.</source>
        <translation>Auftrag %1 gehört zum Song Plan oder zum Creator von MidiPilot, der seine Variante selbst platziert hat.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Hauptfenster nicht verfügbar.</translation>
    </message>
    <message>
        <source>MidiCreator #%1 v%2</source>
        <translation>MidiCreator #%1 v%2</translation>
    </message>
    <message>
        <source>The MidiCreator is generating on this PC - wait for it or cancel it first.</source>
        <translation>Der MidiCreator generiert gerade auf diesem PC - warte, bis er fertig ist, oder brich ihn zuerst ab.</translation>
    </message>
    <message>
        <source>A song is being built on this PC - wait for it or stop it first.</source>
        <translation>Auf diesem PC wird gerade ein Song erstellt - warte, bis er fertig ist, oder stoppe ihn zuerst.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>Die abgebrochene Transkription beendet noch ihren letzten Schritt - versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.</source>
        <translation>Auf diesem PC läuft eine Transkription - warte, bis sie fertig ist, oder brich sie im Transcribe-Tab ab.</translation>
    </message>
    <message>
        <source>The MidiCreator features are not available during a live collaboration session - end the session first.</source>
        <translation>Die MidiCreator-Funktionen sind während einer Live-Sitzung nicht verfügbar - beende zuerst die Sitzung.</translation>
    </message>
    <message numerus="yes">
        <source>Invalid track index %1 (the document has %n track(s)).</source>
        <translation>
            <numerusform>Ungültiger Spurindex %1 (das Dokument hat %n Spur).</numerusform>
            <numerusform>Ungültiger Spurindex %1 (das Dokument hat %n Spuren).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Variant %1 does not exist (the job has %n variant(s)).</source>
        <translation>
            <numerusform>Variante %1 existiert nicht (der Auftrag hat %n Variante).</numerusform>
            <numerusform>Variante %1 existiert nicht (der Auftrag hat %n Varianten).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MidiCreator: re-pitch v%1 (%n note(s))</source>
        <translation>
            <numerusform>MidiCreator: neue Tonhöhen v%1 (%n Note)</numerusform>
            <numerusform>MidiCreator: neue Tonhöhen v%1 (%n Noten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1: MidiCreator re-pitch v%2 (%n note(s))</source>
        <translation>
            <numerusform>%1: MidiCreator, neue Tonhöhen v%2 (%n Note)</numerusform>
            <numerusform>%1: MidiCreator, neue Tonhöhen v%2 (%n Noten)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GlueTool</name>
    <message>
        <source>Glue notes</source>
        <translation>Noten verbinden</translation>
    </message>
</context>
<context>
    <name>GradioClient</name>
    <message>
        <source>The server&apos;s answer is larger than %1 MB.</source>
        <translation>Die Antwort des Servers ist größer als %1 MB.</translation>
    </message>
    <message>
        <source>The Space is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Der Space startet (oder seine Warteschlange ist voll) - neuer Versuch in %1 s...</translation>
    </message>
    <message>
        <source>The server is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Der Server startet (oder seine Warteschlange ist voll) - neuer Versuch in %1 s...</translation>
    </message>
    <message>
        <source>No answer from the server for %1 s.</source>
        <translation>Seit %1 s keine Antwort vom Server.</translation>
    </message>
    <message>
        <source>The connection failed.</source>
        <translation>Die Verbindung ist fehlgeschlagen.</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token)</source>
        <translation>HTTP %1 - der Server hat das Hugging-Face-Token abgelehnt (Einstellungen &gt; MIDI-Modelle &gt; Hugging-Face-Konto: das Token des Profils prüfen)</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login</source>
        <translation>HTTP %1 - der Server verweigert den Zugriff ohne Anmeldung</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too)</source>
        <translation>HTTP 404 - nicht gefunden (die Serveradresse prüfen; auch ein umbenannter oder gelöschter Space antwortet so)</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again</source>
        <translation>HTTP 429 - zu viele Anfragen; warte einen Moment und versuche es erneut</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly</source>
        <translation>HTTP %1 - der Server ist ausgelastet oder startet gerade (ein schlafender Space braucht etwa eine Minute zum Aufwachen); versuche es gleich noch einmal</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own</source>
        <translation>HTTP %1 - beim Server ist ein interner Fehler aufgetreten</translation>
    </message>
    <message>
        <source>The server did not answer with JSON.</source>
        <translation>Der Server hat nicht mit JSON geantwortet.</translation>
    </message>
    <message>
        <source>The server address %1 cannot be used: a server on another computer needs an https address (plain http works only for a server on this computer, for example http://127.0.0.1:7860).</source>
        <translation>Die Serveradresse %1 kann nicht verwendet werden: Ein Server auf einem anderen Computer braucht eine https-Adresse (einfaches http funktioniert nur für einen Server auf diesem Computer, zum Beispiel http://127.0.0.1:7860).</translation>
    </message>
    <message>
        <source>The Space did not accept the request.</source>
        <translation>Der Space hat die Anfrage nicht angenommen.</translation>
    </message>
    <message>
        <source>The Space did not accept the request. %1</source>
        <translation>Der Space hat die Anfrage nicht angenommen. %1</translation>
    </message>
    <message>
        <source>The server sent more than %1 MB without completing a message.</source>
        <translation>Der Server hat mehr als %1 MB gesendet, ohne eine Nachricht abzuschließen.</translation>
    </message>
    <message>
        <source>The connection to the Space timed out (no data for %1 s).</source>
        <translation>Zeitüberschreitung bei der Verbindung zum Space (seit %1 s keine Daten).</translation>
    </message>
    <message>
        <source>The Space closed the connection before the result arrived.</source>
        <translation>Der Space hat die Verbindung geschlossen, bevor das Ergebnis ankam.</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer. %1</source>
        <translation>Der Server hat eine Dateiadresse genannt, die nicht abgerufen wird. Erzeugte Dateien werden nur per https vom Server selbst oder per http von einem Server auf diesem Computer abgerufen. %1</translation>
    </message>
    <message>
        <source>The file is larger than %1 MB.</source>
        <translation>Die Datei ist größer als %1 MB.</translation>
    </message>
    <message>
        <source>Unexpected upload answer.</source>
        <translation>Unerwartete Antwort beim Hochladen.</translation>
    </message>
    <message>
        <source>Unexpected upload answer. %1</source>
        <translation>Unerwartete Antwort beim Hochladen. %1</translation>
    </message>
    <message>
        <source>The Space reported an error without a message (a wrong input or an exhausted GPU quota are the usual causes).</source>
        <translation>Der Space hat einen Fehler ohne Meldung gemeldet (meist ist eine falsche Eingabe oder ein aufgebrauchtes GPU-Kontingent die Ursache).</translation>
    </message>
    <message>
        <source>The Space reported an error. %1</source>
        <translation>Der Space hat einen Fehler gemeldet. %1</translation>
    </message>
    <message>
        <source>The Space closed the stream before the result arrived.</source>
        <translation>Der Space hat den Stream geschlossen, bevor das Ergebnis ankam.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error.</source>
        <translation>Der Space hat einen unerwarteten Fehler gemeldet.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error. %1</source>
        <translation>Der Space hat einen unerwarteten Fehler gemeldet. %1</translation>
    </message>
    <message>
        <source>The Space stopped (restart or sleep). Try again in a minute.</source>
        <translation>Der Space wurde angehalten (Neustart oder Ruhezustand). Versuche es in einer Minute erneut.</translation>
    </message>
    <message>
        <source>Server text: &quot;%1&quot;</source>
        <translation>Servertext: „%1“</translation>
    </message>
    <message>
        <source>The connection failed. %1</source>
        <translation>Die Verbindung ist fehlgeschlagen. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token). %2</source>
        <translation>HTTP %1 - der Server hat das Hugging-Face-Token abgelehnt (Einstellungen &gt; MIDI-Modelle &gt; Hugging-Face-Konto: das Token des Profils prüfen). %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login. %2</source>
        <translation>HTTP %1 - der Server verweigert den Zugriff ohne Anmeldung. %2</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too). %1</source>
        <translation>HTTP 404 - nicht gefunden (die Serveradresse prüfen; auch ein umbenannter oder gelöschter Space antwortet so). %1</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again. %1</source>
        <translation>HTTP 429 - zu viele Anfragen; warte einen Moment und versuche es erneut. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly. %2</source>
        <translation>HTTP %1 - der Server ist ausgelastet oder startet gerade (ein schlafender Space braucht etwa eine Minute zum Aufwachen); versuche es gleich noch einmal. %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own. %2</source>
        <translation>HTTP %1 - beim Server ist ein interner Fehler aufgetreten. %2</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer.</source>
        <translation>Der Server hat eine Dateiadresse genannt, die nicht abgerufen wird. Erzeugte Dateien werden nur per https vom Server selbst oder per http von einem Server auf diesem Computer abgerufen.</translation>
    </message>
</context>
<context>
    <name>InstrumentChooser</name>
    <message>
        <source>Instrument: </source>
        <translation>Instrument: </translation>
    </message>
    <message>
        <source>&lt;b&gt;Warning:&lt;/b&gt; this will edit the event at tick 0 of the file.&lt;br&gt;If there is a Program Change Event after this tick,&lt;br&gt;the instrument selected there will be audible!&lt;br&gt;If you want all other Program Change Events to be&lt;br&gt;removed, select the box below.</source>
        <translation>&lt;b&gt;Warnung:&lt;/b&gt; Dadurch wird das Ereignis bei Tick 0 der Datei bearbeitet.&lt;br&gt;Wenn nach diesem Tick ein Programmwechsel-Ereignis folgt,&lt;br&gt;ist das dort gewählte Instrument zu hören!&lt;br&gt;Wenn alle anderen Programmwechsel-Ereignisse&lt;br&gt;entfernt werden sollen, aktiviere das Kästchen unten.</translation>
    </message>
    <message>
        <source>Remove other Program Change Events</source>
        <translation>Andere Programmwechsel-Ereignisse entfernen</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Übernehmen</translation>
    </message>
    <message>
        <source>Edited instrument for channel</source>
        <translation>Instrument für Kanal bearbeitet</translation>
    </message>
    <message>
        <source>Choose Instrument for Channel %1</source>
        <translation>Instrument für Kanal %1 wählen</translation>
    </message>
</context>
<context>
    <name>InstrumentSettingsWidget</name>
    <message>
        <source>Instruments</source>
        <translation>Instrumente</translation>
    </message>
    <message>
        <source>Load an instrument definition file (.ins) to map MIDI program numbers to instrument names. You can also edit names in the table below.</source>
        <translation>Lade eine Instrumentdefinitionsdatei (.ins), um MIDI-Programmnummern Instrumentennamen zuzuordnen. Du kannst die Namen auch in der Tabelle unten bearbeiten.</translation>
    </message>
    <message>
        <source>Definition file:</source>
        <translation>Definitionsdatei:</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Durchsuchen...</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Konfiguration löschen</translation>
    </message>
    <message>
        <source>Reset to default (no instrument definitions)</source>
        <translation>Auf Standard zurücksetzen (keine Instrumentdefinitionen)</translation>
    </message>
    <message>
        <source>Instrument:</source>
        <translation>Instrument:</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programm</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Name</translation>
    </message>
    <message>
        <source>Open Instrument Definition</source>
        <translation>Instrumentdefinition öffnen</translation>
    </message>
    <message>
        <source>Instrument Definitions (*.ins);;All Files (*)</source>
        <translation>Instrumentdefinitionen (*.ins);;Alle Dateien (*)</translation>
    </message>
</context>
<context>
    <name>KeySignatureEvent</name>
    <message>
        <source>C major</source>
        <extracomment>a key: the root, then major or minor (a lower-case root is a minor key)</extracomment>
        <translation>C-Dur</translation>
    </message>
    <message>
        <source>G major</source>
        <translation>G-Dur</translation>
    </message>
    <message>
        <source>D major</source>
        <translation>D-Dur</translation>
    </message>
    <message>
        <source>A major</source>
        <translation>A-Dur</translation>
    </message>
    <message>
        <source>E major</source>
        <translation>E-Dur</translation>
    </message>
    <message>
        <source>B major</source>
        <translation>H-Dur</translation>
    </message>
    <message>
        <source>F sharp major</source>
        <translation>Fis-Dur</translation>
    </message>
    <message>
        <source>F major</source>
        <translation>F-Dur</translation>
    </message>
    <message>
        <source>B flat major</source>
        <translation>B-Dur</translation>
    </message>
    <message>
        <source>E flat major</source>
        <translation>Es-Dur</translation>
    </message>
    <message>
        <source>A flat major</source>
        <translation>As-Dur</translation>
    </message>
    <message>
        <source>D flat major</source>
        <translation>Des-Dur</translation>
    </message>
    <message>
        <source>G flat major</source>
        <translation>Ges-Dur</translation>
    </message>
    <message>
        <source>C sharp major</source>
        <translation>Cis-Dur</translation>
    </message>
    <message>
        <source>C flat major</source>
        <translation>Ces-Dur</translation>
    </message>
    <message>
        <source>a minor</source>
        <translation>a-Moll</translation>
    </message>
    <message>
        <source>e minor</source>
        <translation>e-Moll</translation>
    </message>
    <message>
        <source>b minor</source>
        <translation>h-Moll</translation>
    </message>
    <message>
        <source>f sharp minor</source>
        <translation>fis-Moll</translation>
    </message>
    <message>
        <source>c sharp minor</source>
        <translation>cis-Moll</translation>
    </message>
    <message>
        <source>g sharp minor</source>
        <translation>gis-Moll</translation>
    </message>
    <message>
        <source>d sharp minor</source>
        <translation>dis-Moll</translation>
    </message>
    <message>
        <source>d minor</source>
        <translation>d-Moll</translation>
    </message>
    <message>
        <source>g minor</source>
        <translation>g-Moll</translation>
    </message>
    <message>
        <source>c minor</source>
        <translation>c-Moll</translation>
    </message>
    <message>
        <source>f minor</source>
        <translation>f-Moll</translation>
    </message>
    <message>
        <source>b flat minor</source>
        <translation>b-Moll</translation>
    </message>
    <message>
        <source>e flat minor</source>
        <translation>es-Moll</translation>
    </message>
    <message>
        <source>a sharp minor</source>
        <translation>ais-Moll</translation>
    </message>
    <message>
        <source>a flat minor</source>
        <translation>as-Moll</translation>
    </message>
</context>
<context>
    <name>KeybindsSettingsWidget</name>
    <message>
        <source>Customize keyboard shortcuts for actions.</source>
        <translation>Tastenkürzel für Aktionen anpassen.</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Aktion</translation>
    </message>
    <message>
        <source>Shortcut</source>
        <translation>Tastenkürzel</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Zurücksetzen</translation>
    </message>
    <message>
        <source>Restore All Defaults</source>
        <translation>Alle Standards wiederherstellen</translation>
    </message>
    <message>
        <source>Duplicate shortcut</source>
        <translation>Doppeltes Tastenkürzel</translation>
    </message>
    <message>
        <source>Shortcut &apos;%1&apos; assigned to: %2</source>
        <translation>Tastenkürzel „%1“ zugewiesen an: %2</translation>
    </message>
    <message>
        <source>Duplicate Shortcuts</source>
        <translation>Doppelte Tastenkürzel</translation>
    </message>
    <message>
        <source>The following shortcuts are assigned to multiple actions:

%1

Please resolve these conflicts before saving.</source>
        <translation>Die folgenden Tastenkürzel sind mehreren Aktionen zugewiesen:

%1

Bitte löse diese Konflikte vor dem Speichern auf.</translation>
    </message>
    <message>
        <source>Keybinds</source>
        <translation>Tastenkürzel</translation>
    </message>
</context>
<context>
    <name>KnobWidget</name>
    <message>
        <source>Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.</source>
        <translation>Nach oben oder unten ziehen (Umschalt: feiner) oder das Mausrad benutzen. Doppelklick: Standard. Eingabetaste: einen Wert eintippen.</translation>
    </message>
</context>
<context>
    <name>LanLiveJoinDialog</name>
    <message>
        <source>Join LAN Live Session</source>
        <translation>LAN-Live-Sitzung beitreten</translation>
    </message>
    <message>
        <source>Enter the 4-character pairing code your host shared with you. Both peers must be on the same local network.</source>
        <translation>Gib den 4-stelligen Kopplungscode ein, den dein Host dir mitgeteilt hat. Beide Teilnehmer müssen im selben lokalen Netzwerk sein.</translation>
    </message>
    <message>
        <source>Pairing code:</source>
        <translation>Kopplungscode:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Verbinden</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>Der Code muss genau 4 Zeichen lang sein.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Suche im LAN nach Code %1…</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Verbunden mit %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message>
        <source>⚠ No host with code %1 found in 30 seconds. Make sure both peers are on the same network and the host has clicked Start.</source>
        <translation>⚠ Innerhalb von 30 Sekunden wurde kein Host mit Code %1 gefunden. Stelle sicher, dass beide Teilnehmer im selben Netzwerk sind und der Host auf „Start“ geklickt hat.</translation>
    </message>
</context>
<context>
    <name>LanLiveSession</name>
    <message>
        <source>LAN session ended — file was closed.</source>
        <translation>LAN-Sitzung beendet — Datei wurde geschlossen.</translation>
    </message>
    <message>
        <source>Could not open a TCP port for the LAN session.</source>
        <translation>Es konnte kein TCP-Port für die LAN-Sitzung geöffnet werden.</translation>
    </message>
    <message>
        <source>Could not bind multicast announce socket. Other peers in your LAN won&apos;t auto-discover this session.</source>
        <translation>Der Multicast-Ankündigungs-Socket konnte nicht gebunden werden. Andere Teilnehmer in deinem LAN finden diese Sitzung nicht automatisch.</translation>
    </message>
    <message>
        <source>Hosting LAN session — code %1, port %2.</source>
        <translation>LAN-Sitzung wird gehostet — Code %1, Port %2.</translation>
    </message>
    <message>
        <source>A pairing code is required.</source>
        <translation>Ein Kopplungscode ist erforderlich.</translation>
    </message>
    <message>
        <source>Could not bind to the multicast group. Try the manual-IP fallback if your network blocks UDP multicast.</source>
        <translation>Die Multicast-Gruppe konnte nicht gebunden werden. Probiere die Ausweichlösung mit manueller IP, wenn dein Netzwerk UDP-Multicast blockiert.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Suche im LAN nach Code %1…</translation>
    </message>
    <message>
        <source>Sharing code %1 — waiting for peer(s)…</source>
        <translation>Code %1 wird geteilt — warte auf Teilnehmer…</translation>
    </message>
    <message>
        <source>Peer joining — establishing connection…</source>
        <translation>Teilnehmer tritt bei — Verbindung wird aufgebaut…</translation>
    </message>
    <message>
        <source>WAN session failed (%1): %2</source>
        <translation>WAN-Sitzung fehlgeschlagen (%1): %2</translation>
    </message>
    <message>
        <source>Reconnecting (attempt %1 of %2)…</source>
        <translation>Neuverbindung (Versuch %1 von %2)…</translation>
    </message>
    <message>
        <source>WAN connection failed: %1</source>
        <translation>WAN-Verbindung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Starting WAN session — contacting rendezvous…</source>
        <translation>WAN-Sitzung wird gestartet — Rendezvous wird kontaktiert…</translation>
    </message>
    <message>
        <source>A rendezvous code is required.</source>
        <translation>Ein Rendezvous-Code ist erforderlich.</translation>
    </message>
    <message>
        <source>Code verified — gathering candidates…</source>
        <translation>Code geprüft — Kandidaten werden gesammelt…</translation>
    </message>
    <message>
        <source>Host answered — establishing connection…</source>
        <translation>Host hat geantwortet — Verbindung wird aufgebaut…</translation>
    </message>
    <message>
        <source>Rendezvous (%1): %2</source>
        <translation>Rendezvous (%1): %2</translation>
    </message>
    <message>
        <source>Transport: %1</source>
        <translation>Transport: %1</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Code %1 wird gesucht…</translation>
    </message>
    <message>
        <source>LAN session ended.</source>
        <translation>LAN-Sitzung beendet.</translation>
    </message>
    <message>
        <source>Host-takeover is a host-only privilege.</source>
        <translation>Die Host-Übernahme ist dem Host vorbehalten.</translation>
    </message>
    <message>
        <source>Only the current presenter can transfer the hat.</source>
        <translation>Nur der aktuelle Präsentator kann das Bearbeitungsrecht übergeben.</translation>
    </message>
    <message>
        <source>%1 has disconnected — the hat stays with you.</source>
        <translation>%1 hat die Verbindung getrennt — das Bearbeitungsrecht bleibt bei dir.</translation>
    </message>
    <message>
        <source>the target peer</source>
        <translation>der Zielteilnehmer</translation>
    </message>
    <message>
        <source>message too large</source>
        <translation>Nachricht zu groß</translation>
    </message>
    <message>
        <source>rate limit</source>
        <translation>Anfragelimit</translation>
    </message>
    <message>
        <source>Session is now in Show mode. You are the presenter.</source>
        <translation>Die Sitzung ist jetzt im Präsentationsmodus. Du bist der Präsentator.</translation>
    </message>
    <message>
        <source>Session is now in Edit mode. All peers can edit again.</source>
        <translation>Die Sitzung ist jetzt im Bearbeitungsmodus. Alle Teilnehmer können wieder bearbeiten.</translation>
    </message>
    <message>
        <source>Host switched the session to Show mode.</source>
        <translation>Der Host hat die Sitzung in den Präsentationsmodus geschaltet.</translation>
    </message>
    <message>
        <source>Host switched the session back to Edit mode.</source>
        <translation>Der Host hat die Sitzung wieder in den Bearbeitungsmodus geschaltet.</translation>
    </message>
    <message>
        <source>Live sync paused — last edit was too large to send. Save and split the change, or leave the session and rejoin.</source>
        <translation>Live-Sync pausiert — die letzte Bearbeitung war zu groß zum Senden. Speichere und teile die Änderung auf, oder verlasse die Sitzung und tritt erneut bei.</translation>
    </message>
    <message>
        <source>Connecting to %1 (%2:%3)…</source>
        <translation>Verbindung mit %1 (%2:%3) wird aufgebaut…</translation>
    </message>
    <message>
        <source>Joined LAN session hosted by %1.</source>
        <translation>LAN-Sitzung von %1 beigetreten.</translation>
    </message>
    <message>
        <source>Disconnected from host. LAN session ended.</source>
        <translation>Verbindung zum Host getrennt. LAN-Sitzung beendet.</translation>
    </message>
    <message>
        <source>Peer connected — %1 total.</source>
        <translation>Teilnehmer verbunden — insgesamt %1.</translation>
    </message>
    <message>
        <source>Peer disconnected — %1 remaining.</source>
        <translation>Teilnehmer getrennt — %1 verbleiben.</translation>
    </message>
    <message>
        <source>Peer %1 reconnected at the same commit — no merge needed.</source>
        <translation>Teilnehmer %1 hat sich beim selben Commit wieder verbunden — kein Zusammenführen nötig.</translation>
    </message>
    <message>
        <source>Host file is too large for the LAN transport (over 24 MB). Save a slimmer .mid before sharing.</source>
        <translation>Die Datei des Hosts ist für den LAN-Transport zu groß (über 24 MB). Speichere vor dem Teilen eine schlankere .mid.</translation>
    </message>
    <message>
        <source>Host hasn&apos;t saved this file yet. Tell the host to save the .mid before joining.</source>
        <translation>Der Host hat diese Datei noch nicht gespeichert. Sag dem Host, dass er die .mid speichern soll, bevor du beitrittst.</translation>
    </message>
    <message>
        <source>Joined LAN session — synced from %1</source>
        <translation>LAN-Sitzung beigetreten — synchronisiert von %1</translation>
    </message>
    <message>
        <source>Sync: extend file length</source>
        <translation>Sync: Dateilänge verlängern</translation>
    </message>
    <message>
        <source>Sync: shrink file length</source>
        <translation>Sync: Dateilänge verkürzen</translation>
    </message>
    <message>
        <source>Host rejected the connection.</source>
        <translation>Der Host hat die Verbindung abgelehnt.</translation>
    </message>
    <message>
        <source>Couldn&apos;t build a merge bundle from your history.</source>
        <translation>Aus deinem Verlauf konnte kein Merge-Bundle erstellt werden.</translation>
    </message>
    <message>
        <source>Merge was not applied - the peer is no longer connected.</source>
        <translation>Das Zusammenführen wurde nicht angewendet - der Teilnehmer ist nicht mehr verbunden.</translation>
    </message>
    <message>
        <source>Merge was not applied - the session has ended.</source>
        <translation>Das Zusammenführen wurde nicht angewendet - die Sitzung wurde beendet.</translation>
    </message>
    <message>
        <source>Merge from %1 was not applied - the session has ended.</source>
        <translation>Das Zusammenführen von %1 wurde nicht angewendet - die Sitzung wurde beendet.</translation>
    </message>
    <message>
        <source>Host doesn&apos;t want to merge your changes right now.</source>
        <translation>Der Host möchte deine Änderungen gerade nicht zusammenführen.</translation>
    </message>
    <message>
        <source>host</source>
        <translation>Host</translation>
    </message>
    <message>
        <source>(anonymous)</source>
        <translation>(anonym)</translation>
    </message>
    <message numerus="yes">
        <source>Peer %1 reconnected, fast-forwarded by %n commit(s).</source>
        <translation>
            <numerusform>Teilnehmer %1 hat sich wieder verbunden, %n Commit nachgezogen.</numerusform>
            <numerusform>Teilnehmer %1 hat sich wieder verbunden, %n Commits nachgezogen.</numerusform>
        </translation>
    </message>
    <message>
        <source>Peer %1 has unmerged commits — awaiting their bundle…</source>
        <translation>Teilnehmer %1 hat nicht zusammengeführte Commits — warte auf sein Bundle…</translation>
    </message>
    <message numerus="yes">
        <source>Live edits paused for review: %n hunk(s) waiting from %1.</source>
        <translation>
            <numerusform>Live-Bearbeitungen für die Prüfung angehalten: %n Hunk von %1 wartet.</numerusform>
            <numerusform>Live-Bearbeitungen für die Prüfung angehalten: %n Hunks von %1 warten.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Live sync from %1: %n hunk(s) applied, %2 skipped.</source>
        <translation>
            <numerusform>Live-Sync von %1: %n Hunk angewendet, %2 übersprungen.</numerusform>
            <numerusform>Live-Sync von %1: %n Hunks angewendet, %2 übersprungen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Warning: host&apos;s file has more tracks (%1) than yours (%2). %n event(s) will be skipped — open the same .mid on both PCs.</source>
        <translation>
            <numerusform>Warnung: Die Datei des Hosts hat mehr Spuren (%1) als deine (%2). %n Ereignis wird übersprungen — öffne auf beiden PCs dieselbe .mid.</numerusform>
            <numerusform>Warnung: Die Datei des Hosts hat mehr Spuren (%1) als deine (%2). %n Ereignisse werden übersprungen — öffne auf beiden PCs dieselbe .mid.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 accepted %n change(s).</source>
        <translation>
            <numerusform>✓ %1 hat %n Änderung übernommen.</numerusform>
            <numerusform>✓ %1 hat %n Änderungen übernommen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ %1 hat die %n Änderung abgelehnt — siehe Logdatei.</numerusform>
            <numerusform>⚠ %1 hat alle %n Änderungen abgelehnt — siehe Logdatei.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 accepted %2 of %n change(s) — %3 skipped.</source>
        <translation>
            <numerusform>⚠ %1 hat %2 von %n Änderung übernommen — %3 übersprungen.</numerusform>
            <numerusform>⚠ %1 hat %2 von %n Änderungen übernommen — %3 übersprungen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Collaboration history synced from host (%n entry(ies)).</source>
        <translation>
            <numerusform>Zusammenarbeitsverlauf vom Host synchronisiert (%n Eintrag).</numerusform>
            <numerusform>Zusammenarbeitsverlauf vom Host synchronisiert (%n Einträge).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Host has %n collaboration entry(ies) but Collaboration is disabled in your Settings — entries not adopted.</source>
        <translation>
            <numerusform>Der Host hat %n Zusammenarbeitseintrag, aber in deinen Einstellungen ist die Zusammenarbeit deaktiviert — Eintrag nicht übernommen.</numerusform>
            <numerusform>Der Host hat %n Zusammenarbeitseinträge, aber in deinen Einstellungen ist die Zusammenarbeit deaktiviert — Einträge nicht übernommen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Could not adopt host&apos;s %n collaboration entry(ies) — see midieditor_ai.log for details.</source>
        <translation>
            <numerusform>%n Zusammenarbeitseintrag des Hosts konnte nicht übernommen werden — Details in midieditor_ai.log.</numerusform>
            <numerusform>%n Zusammenarbeitseinträge des Hosts konnten nicht übernommen werden — Details in midieditor_ai.log.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Welcome back — fast-forwarded %n change(s) from %1.</source>
        <translation>
            <numerusform>Willkommen zurück — %n Änderung von %1 nachgezogen.</numerusform>
            <numerusform>Willkommen zurück — %n Änderungen von %1 nachgezogen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ The peer accepted %n change(s).</source>
        <translation>
            <numerusform>✓ Der Teilnehmer hat %n Änderung übernommen.</numerusform>
            <numerusform>✓ Der Teilnehmer hat %n Änderungen übernommen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ Der Teilnehmer hat die %n Änderung abgelehnt — siehe Logdatei.</numerusform>
            <numerusform>⚠ Der Teilnehmer hat alle %n Änderungen abgelehnt — siehe Logdatei.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer accepted %1 of %n change(s) — %2 skipped.</source>
        <translation>
            <numerusform>⚠ Der Teilnehmer hat %1 von %n Änderung übernommen — %2 übersprungen.</numerusform>
            <numerusform>⚠ Der Teilnehmer hat %1 von %n Änderungen übernommen — %2 übersprungen.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LanLiveStartDialog</name>
    <message>
        <source>LAN Live Session</source>
        <translation>LAN-Live-Sitzung</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a LAN Live Session.&lt;/b&gt;&lt;br&gt;Share the code with peers on the same network. Their edits will flow into your file every second, and yours into theirs.</source>
        <translation>&lt;b&gt;Du hostest eine LAN-Live-Sitzung.&lt;/b&gt;&lt;br&gt;Teile den Code mit Teilnehmern im selben Netzwerk. Ihre Bearbeitungen fließen jede Sekunde in deine Datei und deine in ihre.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Code kopieren</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Nur den 4-stelligen Code in die Zwischenablage kopieren.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Einladung kopieren</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Eine freundliche Einladungsnachricht kopieren, die du in Discord, Chat oder E-Mail einfügen kannst.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Verbundene Teilnehmer&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Sitzung stoppen</translation>
    </message>
    <message>
        <source>(waiting for someone to join…)</source>
        <translation>(warte darauf, dass jemand beitritt…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Code %1 in die Zwischenablage kopiert.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI LAN live session.

In MidiEditor: Collab → Join LAN Live Session…
Code: %1

(Both PCs must be on the same local network.)</source>
        <translation>Tritt meiner MidiEditor-AI-LAN-Live-Sitzung bei.

In MidiEditor: Zusammenarbeit → LAN-Live-Sitzung beitreten…
Code: %1

(Beide PCs müssen im selben lokalen Netzwerk sein.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Einladung kopiert — füge sie in Discord, Chat oder E-Mail ein.</translation>
    </message>
</context>
<context>
    <name>LanguagesDialog</name>
    <message>
        <source>Languages</source>
        <translation>Sprachen</translation>
    </message>
    <message>
        <source>English is built in. Other languages are downloaded here when you want them. A downloaded language is chosen in the Language list and is used after a restart of the editor.</source>
        <translation>Englisch ist eingebaut. Weitere Sprachen werden hier bei Bedarf heruntergeladen. Eine heruntergeladene Sprache wird in der Sprachliste gewählt und nach einem Neustart des Editors verwendet.</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Sprache</translation>
    </message>
    <message>
        <source>Texts</source>
        <translation>Texte</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Größe</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>Status</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Herunterladen</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Entfernen</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ordner öffnen</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>abgebrochen</translation>
    </message>
    <message>
        <source>This is a development build (version %1): languages are offered for released versions only. Languages put into the languages folder by hand are listed below.</source>
        <translation>Dies ist ein Entwicklungsstand (Version %1): Sprachen werden nur für veröffentlichte Versionen angeboten. Von Hand in den Sprachordner gelegte Sprachen sind unten aufgelistet.</translation>
    </message>
    <message>
        <source>Asking which languages version %1 offers...</source>
        <translation>Frage ab, welche Sprachen Version %1 anbietet...</translation>
    </message>
    <message>
        <source>the list is larger than allowed</source>
        <translation>die Liste ist größer als erlaubt</translation>
    </message>
    <message>
        <source>the server sent the request on to a place that is not allowed</source>
        <translation>der Server hat die Anfrage an einen nicht erlaubten Ort weitergeleitet</translation>
    </message>
    <message>
        <source>No languages are offered for version %1 - a version that is not released, or a release without languages. Languages put into the languages folder by hand are listed below.</source>
        <translation>Für Version %1 werden keine Sprachen angeboten - eine nicht veröffentlichte Version oder eine Veröffentlichung ohne Sprachen. Von Hand in den Sprachordner gelegte Sprachen sind unten aufgelistet.</translation>
    </message>
    <message>
        <source>the server answered %1</source>
        <translation>der Server antwortete %1</translation>
    </message>
    <message>
        <source>Version %1 offers no other language yet.</source>
        <translation>Version %1 bietet noch keine weitere Sprache an.</translation>
    </message>
    <message>
        <source>Languages offered for version %1:</source>
        <translation>Für Version %1 angebotene Sprachen:</translation>
    </message>
    <message>
        <source>the list of languages is not valid (%1)</source>
        <translation>die Sprachliste ist ungültig (%1)</translation>
    </message>
    <message>
        <source>The list of languages could not be loaded: %1. Languages that are installed are listed below.</source>
        <translation>Die Sprachliste konnte nicht geladen werden: %1. Installierte Sprachen sind unten aufgelistet.</translation>
    </message>
    <message>
        <source>%L1 of %L2 texts</source>
        <translation>%L1 von %L2 Texten</translation>
    </message>
    <message>
        <source>available</source>
        <translation>verfügbar</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>installiert</translation>
    </message>
    <message>
        <source>update available</source>
        <translation>Update verfügbar</translation>
    </message>
    <message>
        <source>installed by hand</source>
        <translation>von Hand installiert</translation>
    </message>
    <message>
        <source>%1, in use</source>
        <translation>%1, in Verwendung</translation>
    </message>
    <message>
        <source>Update</source>
        <translation>Aktualisieren</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>%1 wird heruntergeladen...</translation>
    </message>
    <message>
        <source>the languages folder %1 cannot be created</source>
        <translation>der Sprachordner %1 kann nicht angelegt werden</translation>
    </message>
    <message>
        <source>%1 cannot be replaced</source>
        <translation>%1 kann nicht ersetzt werden</translation>
    </message>
    <message>
        <source>%1 cannot be written</source>
        <translation>%1 kann nicht geschrieben werden</translation>
    </message>
    <message>
        <source>not an allowed file name: %1</source>
        <translation>kein erlaubter Dateiname: %1</translation>
    </message>
    <message>
        <source>%1 cannot be written: %2</source>
        <translation>%1 kann nicht geschrieben werden: %2</translation>
    </message>
    <message>
        <source>%1 is larger than the list says</source>
        <translation>%1 ist größer, als die Liste angibt</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>konnte nicht auf den Datenträger schreiben</translation>
    </message>
    <message>
        <source>%1 is not the expected file (%2)</source>
        <translation>%1 ist nicht die erwartete Datei (%2)</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 ist installiert.</translation>
    </message>
    <message>
        <source>%1 was not installed: %2</source>
        <translation>%1 wurde nicht installiert: %2</translation>
    </message>
    <message>
        <source>Remove language</source>
        <translation>Sprache entfernen</translation>
    </message>
    <message>
        <source>Remove %1 from the languages folder?</source>
        <translation>%1 aus dem Sprachordner entfernen?</translation>
    </message>
    <message>
        <source>%1 was removed.</source>
        <translation>%1 wurde entfernt.</translation>
    </message>
    <message>
        <source>%1 could not be removed completely: %2</source>
        <translation>%1 konnte nicht vollständig entfernt werden: %2</translation>
    </message>
    <message>
        <source>The languages folder %1 cannot be created.</source>
        <translation>Der Sprachordner %1 kann nicht angelegt werden.</translation>
    </message>
</context>
<context>
    <name>LayoutSettingsWidget</name>
    <message>
        <source>%1 (Essential)</source>
        <extracomment>%1 = the name of a toolbar action that cannot be removed</extracomment>
        <translation>%1 (unverzichtbar)</translation>
    </message>
    <message>
        <source>Customize Toolbar</source>
        <translation>Symbolleiste anpassen</translation>
    </message>
    <message>
        <source>Enable Customize Toolbar</source>
        <translation>Anpassung der Symbolleiste aktivieren</translation>
    </message>
    <message>
        <source>Enable this to customize individual actions and their order. When disabled, uses ideal default layouts.</source>
        <translation>Aktiviere dies, um einzelne Aktionen und ihre Reihenfolge anzupassen. Wenn deaktiviert, werden die idealen Standardlayouts verwendet.</translation>
    </message>
    <message>
        <source>Toolbar Layout</source>
        <translation>Symbolleistenlayout</translation>
    </message>
    <message>
        <source>Single row (compact)</source>
        <translation>Einzelne Zeile (kompakt)</translation>
    </message>
    <message>
        <source>Double row (larger icons with text)</source>
        <translation>Doppelte Zeile (größere Symbole mit Text)</translation>
    </message>
    <message>
        <source>Toolbar Icon Size:</source>
        <translation>Symbolgröße der Symbolleiste:</translation>
    </message>
    <message>
        <source>Toolbar Actions (drag to reorder):</source>
        <translation>Aktionen der Symbolleiste (zum Umsortieren ziehen):</translation>
    </message>
    <message>
        <source>Row 1:</source>
        <translation>Zeile 1:</translation>
    </message>
    <message>
        <source>Row 2:</source>
        <translation>Zeile 2:</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Auf Standard zurücksetzen</translation>
    </message>
    <message>
        <source>Standard Tool</source>
        <translation>Standardwerkzeug</translation>
    </message>
    <message>
        <source>Select Left</source>
        <translation>Links auswählen</translation>
    </message>
    <message>
        <source>Select Right</source>
        <translation>Rechts auswählen</translation>
    </message>
    <message>
        <source>Select Single</source>
        <translation>Einzeln auswählen</translation>
    </message>
    <message>
        <source>Select Box</source>
        <translation>Auswahlrahmen</translation>
    </message>
    <message>
        <source>--- Separator ---</source>
        <translation>--- Trenner ---</translation>
    </message>
    <message>
        <source>New Note</source>
        <translation>Neue Note</translation>
    </message>
    <message>
        <source>Remove Notes</source>
        <translation>Noten entfernen</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Kopieren</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Einfügen</translation>
    </message>
    <message>
        <source>Glue Notes (Same Channel)</source>
        <translation>Noten verbinden (gleicher Kanal)</translation>
    </message>
    <message>
        <source>Glue Notes (All Channels)</source>
        <translation>Noten verbinden (alle Kanäle)</translation>
    </message>
    <message>
        <source>Scissors</source>
        <translation>Schere</translation>
    </message>
    <message>
        <source>Delete Overlaps</source>
        <translation>Überlappungen löschen</translation>
    </message>
    <message>
        <source>Back to Begin</source>
        <translation>Zurück zum Anfang</translation>
    </message>
    <message>
        <source>Back Marker</source>
        <translation>Voriger Marker</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>Zurück</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Abspielen</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pause</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Aufnehmen</translation>
    </message>
    <message>
        <source>Forward</source>
        <translation>Vorwärts</translation>
    </message>
    <message>
        <source>Forward Marker</source>
        <translation>Nächster Marker</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Metronom</translation>
    </message>
    <message>
        <source>Align Left</source>
        <translation>Links ausrichten</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Angleichen</translation>
    </message>
    <message>
        <source>Align Right</source>
        <translation>Rechts ausrichten</translation>
    </message>
    <message>
        <source>Zoom Horizontal In</source>
        <translation>Horizontal vergrößern</translation>
    </message>
    <message>
        <source>Zoom Horizontal Out</source>
        <translation>Horizontal verkleinern</translation>
    </message>
    <message>
        <source>Zoom Vertical In</source>
        <translation>Vertikal vergrößern</translation>
    </message>
    <message>
        <source>Zoom Vertical Out</source>
        <translation>Vertikal verkleinern</translation>
    </message>
    <message>
        <source>Lock Screen</source>
        <translation>Ansicht fixieren</translation>
    </message>
    <message>
        <source>Quantize</source>
        <translation>Quantisieren</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Magnet</translation>
    </message>
    <message>
        <source>MIDI Thru</source>
        <translation>MIDI Thru</translation>
    </message>
    <message>
        <source>Measure</source>
        <translation>Takte</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Taktart</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Move All Directions</source>
        <translation>Alle Richtungen verschieben</translation>
    </message>
    <message>
        <source>Move Left/Right</source>
        <translation>Links/Rechts verschieben</translation>
    </message>
    <message>
        <source>Move Up/Down</source>
        <translation>Auf/Ab verschieben</translation>
    </message>
    <message>
        <source>Size Change</source>
        <translation>Größenänderung</translation>
    </message>
    <message>
        <source>MIDI Panic</source>
        <translation>MIDI-Panic</translation>
    </message>
    <message>
        <source>Transpose Selection</source>
        <translation>Auswahl transponieren</translation>
    </message>
    <message>
        <source>Transpose Up</source>
        <translation>Nach oben transponieren</translation>
    </message>
    <message>
        <source>Transpose Down</source>
        <translation>Nach unten transponieren</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Akkorde auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Kanäle auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>X|V-Kanäle korrigieren</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV-Schlagzeugaufteilung</translation>
    </message>
    <message>
        <source>Check FFXIV Playability</source>
        <translation>FFXIV-Spielbarkeit prüfen</translation>
    </message>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI-Visualizer</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Liedtext-Visualizer</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP Server</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV-SoundFont-Modus</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64-SoundFont-Modus</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64-Engine-Umschalter (SF2/EMU)</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV-Stimmenanzeige</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Cursor-Zeit</translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>Song Plan</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Monitor</source>
        <translation>Monitor</translation>
    </message>
    <message>
        <source>New</source>
        <translation>Neu</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Öffnen</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Speichern</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Rückgängig</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Wiederholen</translation>
    </message>
</context>
<context>
    <name>LoggingSettingsWidget</name>
    <message>
        <source>Logging</source>
        <translation>Logging</translation>
    </message>
    <message>
        <source>Controls how much detail the app writes to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. Pick the lowest level that still surfaces what you&apos;re investigating &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; can produce hundreds of lines per second on a busy session.&lt;br&gt;&lt;br&gt;These rules apply to the whole app (Qt internals, MIDI engine, AI runner, collaboration, &amp;hellip;). For just-collab verbose logging use &lt;i&gt;Settings &amp;rarr; Collaboration &amp;rarr; Enable verbose collaboration logging&lt;/i&gt; instead.</source>
        <translation>Legt fest, wie viele Details die App in die Datei &lt;i&gt;midieditor_ai.log&lt;/i&gt; neben der ausführbaren Datei schreibt. Wähle die niedrigste Stufe, die noch zeigt, was du untersuchst &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; kann bei einer ausgelasteten Sitzung hunderte Zeilen pro Sekunde erzeugen.&lt;br&gt;&lt;br&gt;Diese Regeln gelten für die ganze App (Qt-Interna, MIDI-Engine, KI-Runner, Zusammenarbeit, &amp;hellip;). Für ausführliches Logging nur der Zusammenarbeit nutze stattdessen &lt;i&gt;Einstellungen &amp;rarr; Zusammenarbeit &amp;rarr; Ausführliches Logging der Zusammenarbeit aktivieren&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>&lt;b&gt;What gets logged&lt;/b&gt;</source>
        <translation>&lt;b&gt;Was geloggt wird&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Aus</translation>
    </message>
    <message>
        <source>No logging. The file stops growing entirely.</source>
        <translation>Kein Logging. Die Datei wächst überhaupt nicht mehr.</translation>
    </message>
    <message>
        <source>Errors only</source>
        <translation>Nur Fehler</translation>
    </message>
    <message>
        <source>Critical / fatal entries. Catches crashes; misses everything else.</source>
        <translation>Kritische / schwerwiegende Einträge. Erfasst Abstürze, alles andere nicht.</translation>
    </message>
    <message>
        <source>Warnings (default)</source>
        <translation>Warnungen (Standard)</translation>
    </message>
    <message>
        <source>+ recoverable issues, suspect state, network warnings.</source>
        <translation>+ behebbare Probleme, verdächtige Zustände, Netzwerkwarnungen.</translation>
    </message>
    <message>
        <source>Info (verbose)</source>
        <translation>Info (ausführlich)</translation>
    </message>
    <message>
        <source>+ lifecycle events: session start/stop, file load, sync ticks.</source>
        <translation>+ Lebenszyklus-Ereignisse: Sitzungsstart/-ende, Datei laden, Sync-Ticks.</translation>
    </message>
    <message>
        <source>Debug (very verbose)</source>
        <translation>Debug (sehr ausführlich)</translation>
    </message>
    <message>
        <source>+ per-frame trace, every tool call, ICE candidates, raw frames.</source>
        <translation>+ Trace pro Frame, jeder Tool-Aufruf, ICE-Kandidaten, Rohframes.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview&lt;/b&gt; &amp;mdash; sample lines you&apos;d see at the selected level</source>
        <translation>&lt;b&gt;Vorschau&lt;/b&gt; &amp;mdash; Beispielzeilen, die du bei der gewählten Stufe sehen würdest</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Logdatei öffnen</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor / file viewer.</source>
        <translation>midieditor_ai.log im Standard-Texteditor / Dateibetrachter öffnen.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Rotates at 10 MB &amp;middot; .log.1 / .2 / .3 backups&lt;/i&gt;</source>
        <translation>&lt;i&gt;Rotation bei 10 MB &amp;middot; Sicherungen .log.1 / .2 / .3&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Advanced &amp;mdash; per-category overrides (one Qt filter rule per line)&lt;/i&gt;</source>
        <translation>&lt;i&gt;Erweitert &amp;mdash; Überschreibungen pro Kategorie (eine Qt-Filterregel pro Zeile)&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Standard Qt logging filter rules. Per-category overrides take precedence over the level above. One rule per line. Empty = no overrides.

Examples:
  midieditor.collab.diff=true        — enable a single category
  midieditor.collab.rtc.*.debug=false — silence rtc-only debug
  qt.*=false                          — silence all of Qt</source>
        <translation>Standard-Filterregeln von Qt. Überschreibungen pro Kategorie haben Vorrang vor der Stufe oben. Eine Regel pro Zeile. Leer = keine Überschreibungen.

Beispiele:
  midieditor.collab.diff=true        — eine einzelne Kategorie aktivieren
  midieditor.collab.rtc.*.debug=false — nur rtc-Debug stummschalten
  qt.*=false                          — ganz Qt stummschalten</translation>
    </message>
    <message>
        <source>(no log lines emitted at any severity)</source>
        <translation>(keine Logzeilen bei irgendeinem Schweregrad)</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: none.&lt;/b&gt; No entries written. Pick this if you don&apos;t need a log at all.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Dateiwachstum: keines.&lt;/b&gt; Es werden keine Einträge geschrieben. Wähle dies, wenn du gar kein Log brauchst.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: minimal.&lt;/b&gt; Only critical / fatal lines (~kilobytes per session). Best when you want to keep the log file tiny but still capture crashes.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Dateiwachstum: minimal.&lt;/b&gt; Nur kritische / schwerwiegende Zeilen (~Kilobytes pro Sitzung). Am besten, wenn die Logdatei winzig bleiben soll, aber Abstürze trotzdem erfasst werden.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: small.&lt;/b&gt; A few hundred lines per typical session (~tens of KB). The default and the right choice for normal use.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Dateiwachstum: gering.&lt;/b&gt; Ein paar hundert Zeilen pro typischer Sitzung (~einige zehn KB). Der Standard und die richtige Wahl für den normalen Gebrauch.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E1; &lt;b&gt;File growth: moderate.&lt;/b&gt; Sync-tick summaries, session lifecycle, traffic counters &amp;mdash; roughly a few MB per hour of active editing. Useful when reproducing a Live-Mode issue.</source>
        <translation>&amp;#x1F7E1; &lt;b&gt;Dateiwachstum: mäßig.&lt;/b&gt; Zusammenfassungen der Sync-Ticks, Sitzungslebenszyklus, Datenverkehrszähler &amp;mdash; grob einige MB pro Stunde aktiver Bearbeitung. Nützlich, wenn du ein Problem im Live-Modus nachstellst.</translation>
    </message>
    <message>
        <source>&amp;#x1F534; &lt;b&gt;File growth: large + perf hit.&lt;/b&gt; Every frame, every ICE candidate, every diff iteration &amp;mdash; tens to hundreds of MB per hour, can lag the editor while writing. Use only briefly while debugging; switch back to &lt;i&gt;Warnings&lt;/i&gt; afterwards. Files rotate at 10&amp;nbsp;MB so disk usage caps at ~40&amp;nbsp;MB.</source>
        <translation>&amp;#x1F534; &lt;b&gt;Dateiwachstum: groß + Leistungseinbuße.&lt;/b&gt; Jeder Frame, jeder ICE-Kandidat, jeder Diff-Durchlauf &amp;mdash; zehn bis hundert MB pro Stunde, kann den Editor beim Schreiben ausbremsen. Nur kurz zum Debuggen verwenden; danach wieder auf &lt;i&gt;Warnungen&lt;/i&gt; stellen. Dateien rotieren bei 10&amp;nbsp;MB, der Speicherplatz bleibt also auf ca. 40&amp;nbsp;MB begrenzt.</translation>
    </message>
</context>
<context>
    <name>LyricImportDialog</name>
    <message>
        <source>Import Lyrics</source>
        <translation>Liedtext importieren</translation>
    </message>
    <message>
        <source>Paste or type your lyrics below (one line = one phrase):</source>
        <translation>Füge deinen Liedtext unten ein oder tippe ihn ein (eine Zeile = eine Phrase):</translation>
    </message>
    <message>
        <source>Verse 1:
I walk along the empty road
The only one that I have ever known

Chorus:
And the stars are shining bright</source>
        <translation>Strophe 1:
Ich gehe die leere Straße entlang
Die einzige, die ich je gekannt habe

Refrain:
Und die Sterne leuchten hell</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Optionen</translation>
    </message>
    <message>
        <source>Skip empty lines (treat as phrase separators)</source>
        <translation>Leere Zeilen überspringen (als Phrasentrenner behandeln)</translation>
    </message>
    <message>
        <source>Skip lines starting with [ ] (section headers)</source>
        <translation>Zeilen überspringen, die mit [ ] beginnen (Abschnittsüberschriften)</translation>
    </message>
    <message>
        <source>Default phrase duration:</source>
        <translation>Standarddauer pro Phrase:</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Start offset:</source>
        <translation>Startversatz:</translation>
    </message>
    <message>
        <source>Preview: 0 phrases detected</source>
        <translation>Vorschau: 0 Phrasen erkannt</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Later</source>
        <translation>Importieren &amp;&amp; später synchronisieren</translation>
    </message>
    <message>
        <source>Creates blocks with placeholder timings.
Use Tap-to-Sync later to set precise timings.</source>
        <translation>Erstellt Blöcke mit Platzhalter-Zeiten.
Verwende später Tap-to-Sync, um genaue Zeiten festzulegen.</translation>
    </message>
    <message>
        <source>Import with Even Spacing</source>
        <translation>Mit gleichmäßigem Abstand importieren</translation>
    </message>
    <message>
        <source>Distributes phrases evenly across the file duration.</source>
        <translation>Verteilt die Phrasen gleichmäßig über die Dateidauer.</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Now</source>
        <translation>Importieren &amp;&amp; jetzt synchronisieren</translation>
    </message>
    <message>
        <source>Import with placeholder timings and immediately
open the Tap-to-Sync dialog.</source>
        <translation>Mit Platzhalter-Zeiten importieren und sofort
den Tap-to-Sync-Dialog öffnen.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message numerus="yes">
        <source>Preview: %n phrase(s) detected</source>
        <translation>
            <numerusform>Vorschau: %n Phrase erkannt</numerusform>
            <numerusform>Vorschau: %n Phrasen erkannt</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricManager</name>
    <message>
        <source>Edit Lyric Metadata</source>
        <translation>Liedtext-Metadaten bearbeiten</translation>
    </message>
    <message>
        <source>Add Lyric Block</source>
        <translation>Textblock hinzufügen</translation>
    </message>
    <message>
        <source>Remove Lyric Block</source>
        <translation>Textblock entfernen</translation>
    </message>
    <message>
        <source>Move Lyric Block</source>
        <translation>Textblock verschieben</translation>
    </message>
    <message>
        <source>Edit Lyric Text</source>
        <translation>Liedtext bearbeiten</translation>
    </message>
    <message>
        <source>Import Lyrics from Text</source>
        <translation>Liedtext aus Text importieren</translation>
    </message>
    <message>
        <source>Import Lyrics from SRT</source>
        <translation>Liedtext aus SRT importieren</translation>
    </message>
    <message>
        <source>Export Lyrics to MIDI</source>
        <translation>Liedtext in MIDI exportieren</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Gesamten Liedtext löschen</translation>
    </message>
</context>
<context>
    <name>LyricMetadataDialog</name>
    <message>
        <source>Lyric Settings</source>
        <translation>Liedtext-Einstellungen</translation>
    </message>
    <message>
        <source>These fields are used when exporting to LRC format.
They correspond to standard LRC header tags.</source>
        <translation>Diese Felder werden beim Export im LRC-Format verwendet.
Sie entsprechen den Standard-Headertags von LRC.</translation>
    </message>
    <message>
        <source>e.g. Happy Tunes</source>
        <translation>z. B. Happy Tunes</translation>
    </message>
    <message>
        <source>Artist [ar]:</source>
        <translation>Interpret [ar]:</translation>
    </message>
    <message>
        <source>e.g. Saufen</source>
        <translation>z. B. Saufen</translation>
    </message>
    <message>
        <source>Title [ti]:</source>
        <translation>Titel [ti]:</translation>
    </message>
    <message>
        <source>e.g. Greatest Hits</source>
        <translation>z. B. Greatest Hits</translation>
    </message>
    <message>
        <source>Album [al]:</source>
        <translation>Album [al]:</translation>
    </message>
    <message>
        <source>e.g. John Doe</source>
        <translation>z. B. John Doe</translation>
    </message>
    <message>
        <source>Lyrics by [by]:</source>
        <translation>Liedtext von [by]:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>Positive = lyrics appear later, Negative = earlier</source>
        <translation>Positiv = Liedtext erscheint später, Negativ = früher</translation>
    </message>
    <message>
        <source>Offset [offset]:</source>
        <translation>Versatz [offset]:</translation>
    </message>
</context>
<context>
    <name>LyricSyncDialog</name>
    <message>
        <source>Sync Lyrics</source>
        <translation>Liedtext synchronisieren</translation>
    </message>
    <message>
        <source>Stopped: 00:00 / %1</source>
        <translation>Gestoppt: 00:00 / %1</translation>
    </message>
    <message>
        <source>Current phrase (%1 / %2):</source>
        <translation>Aktuelle Phrase (%1 / %2):</translation>
    </message>
    <message>
        <source>Upcoming:</source>
        <translation>Als Nächstes:</translation>
    </message>
    <message>
        <source>HOLD [Space] while the phrase is being sung
Press = phrase starts    Release = phrase ends</source>
        <translation>Halte [Leertaste] gedrückt, solange die Phrase gesungen wird
Drücken = Phrase beginnt    Loslassen = Phrase endet</translation>
    </message>
    <message>
        <source>Scroll editor</source>
        <translation>Editor mitscrollen</translation>
    </message>
    <message>
        <source>Scroll the background editor during playback</source>
        <translation>Den Editor im Hintergrund während der Wiedergabe mitscrollen</translation>
    </message>
    <message>
        <source>Rewind 5s</source>
        <translation>5 s zurückspulen</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Abspielen</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Undo Last</source>
        <translation>Letzte rückgängig</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>Fertig</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Playing: %1 / %2</source>
        <translation>Wiedergabe: %1 / %2</translation>
    </message>
    <message>
        <source>Stopped: %1 / %2</source>
        <translation>Gestoppt: %1 / %2</translation>
    </message>
    <message>
        <source>All phrases synced!</source>
        <translation>Alle Phrasen synchronisiert!</translation>
    </message>
    <message>
        <source>No lyrics available</source>
        <translation>Kein Liedtext vorhanden</translation>
    </message>
    <message>
        <source>--- end of lyrics ---</source>
        <translation>--- Ende des Liedtexts ---</translation>
    </message>
    <message>
        <source>All phrases synced! Press Done to apply timings.</source>
        <translation>Alle Phrasen synchronisiert! Klicke auf „Fertig“, um die Zeiten zu übernehmen.</translation>
    </message>
    <message numerus="yes">
        <source>Synced: %1 / %n phrase(s)</source>
        <translation>
            <numerusform>Synchronisiert: %1 / %n Phrase</numerusform>
            <numerusform>Synchronisiert: %1 / %n Phrasen</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricTimelineWidget</name>
    <message>
        <source>Edit Text...</source>
        <translation>Text bearbeiten...</translation>
    </message>
    <message>
        <source>Delete Block</source>
        <translation>Textblock löschen</translation>
    </message>
    <message>
        <source>Split at Cursor</source>
        <translation>Am Cursor teilen</translation>
    </message>
    <message>
        <source>Merge with Next</source>
        <translation>Mit nächstem zusammenführen</translation>
    </message>
    <message>
        <source>Insert Block Before</source>
        <translation>Block davor einfügen</translation>
    </message>
    <message>
        <source>Insert Block After</source>
        <translation>Block danach einfügen</translation>
    </message>
    <message>
        <source>Edit Lyric</source>
        <translation>Liedtext bearbeiten</translation>
    </message>
    <message>
        <source>Lyric text:</source>
        <translation>Liedtext:</translation>
    </message>
    <message>
        <source>Insert Block Here</source>
        <translation>Block hier einfügen</translation>
    </message>
    <message>
        <source>Lyric Settings...</source>
        <translation>Liedtexteinstellungen...</translation>
    </message>
    <message>
        <source>No lyrics — add Text or Lyric events to see them here</source>
        <translation>Kein Liedtext — füge Text- oder Liedtext-Ereignisse hinzu, um sie hier zu sehen</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Einstellungen</translation>
    </message>
    <message>
        <source>Edit Lyric Block</source>
        <translation>Textblock bearbeiten</translation>
    </message>
    <message>
        <source>Delete Lyric Blocks</source>
        <translation>Textblöcke löschen</translation>
    </message>
    <message>
        <source>Split Lyric Block</source>
        <translation>Textblock teilen</translation>
    </message>
    <message>
        <source>Merge Lyric Blocks</source>
        <translation>Textblöcke zusammenführen</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI-Visualizer</translation>
    </message>
    <message>
        <source>MIDI activity visualizer - shows per-channel velocity during playback</source>
        <translation>MIDI-Aktivitätsanzeige - zeigt die Anschlagstärke pro Kanal während der Wiedergabe</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Cursor-Zeit</translation>
    </message>
    <message>
        <source>Retro time display — cursor / playback time, length, remaining, BPM, bar; click to cycle</source>
        <translation>Retro-Zeitanzeige — Cursor-/Wiedergabezeit, Länge, Restzeit, BPM, Takt; Klicken wechselt die Ansicht</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Liedtext-Visualizer</translation>
    </message>
    <message>
        <source>Live lyric display — shows current lyrics during playback (karaoke-style)</source>
        <translation>Live-Liedtextanzeige — zeigt den aktuellen Liedtext während der Wiedergabe (Karaoke-Stil)</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP Server</translation>
    </message>
    <message>
        <source>Toggle MCP Server on/off</source>
        <translation>MCP Server ein-/ausschalten</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV-SoundFont-Modus</translation>
    </message>
    <message>
        <source>Toggle FFXIV SoundFont Mode on/off</source>
        <translation>FFXIV-SoundFont-Modus ein-/ausschalten</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64-SoundFont-Modus</translation>
    </message>
    <message>
        <source>Toggle C64 SoundFont Mode (SID waveform presets) on/off</source>
        <translation>C64-SoundFont-Modus (SID-Wellenform-Voreinstellungen) ein-/ausschalten</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64-Engine-Umschalter (SF2/EMU)</translation>
    </message>
    <message>
        <source>Retro toolbar switch to pick the C64 engine: SoundFont or Emulation</source>
        <translation>Retro-Umschalter in der Symbolleiste zur Wahl der C64-Engine: SoundFont oder Emulation</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV-Stimmenanzeige</translation>
    </message>
    <message>
        <source>FFXIV voice-load gauge — shows how many of the 16 simultaneous voices are in use</source>
        <translation>FFXIV-Stimmenauslastung — zeigt, wie viele der 16 gleichzeitigen Stimmen belegt sind</translation>
    </message>
    <message>
        <source>New tab (new empty document)</source>
        <translation>Neuer Tab (neues leeres Dokument)</translation>
    </message>
    <message>
        <source>A second editor group is collapsed here - click to restore it</source>
        <translation>Hier ist eine zweite Editorgruppe eingeklappt - zum Wiederherstellen klicken</translation>
    </message>
    <message>
        <source>Close the collapsed second editor group and its tabs</source>
        <translation>Die eingeklappte zweite Editorgruppe und ihre Tabs schließen</translation>
    </message>
    <message>
        <source>Lyrics</source>
        <translation>Liedtext</translation>
    </message>
    <message>
        <source>FFXIV
Voices</source>
        <translation>FFXIV
Stimmen</translation>
    </message>
    <message>
        <source>Add track</source>
        <translation>Spur hinzufügen</translation>
    </message>
    <message>
        <source>All tracks audible</source>
        <translation>Alle Spuren hörbar</translation>
    </message>
    <message>
        <source>Mute all tracks</source>
        <translation>Alle Spuren stummschalten</translation>
    </message>
    <message>
        <source>Show all tracks</source>
        <translation>Alle Spuren einblenden</translation>
    </message>
    <message>
        <source>Hide all tracks</source>
        <translation>Alle Spuren ausblenden</translation>
    </message>
    <message>
        <source>Tracks</source>
        <translation>Spuren</translation>
    </message>
    <message>
        <source>All channels audible</source>
        <translation>Alle Kanäle hörbar</translation>
    </message>
    <message>
        <source>Mute all channels</source>
        <translation>Alle Kanäle stummschalten</translation>
    </message>
    <message>
        <source>Show all channels</source>
        <translation>Alle Kanäle einblenden</translation>
    </message>
    <message>
        <source>Hide all channels</source>
        <translation>Alle Kanäle ausblenden</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Kanäle</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Protokoll</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>Ereignis</translation>
    </message>
    <message>
        <source>Collaboration</source>
        <translation>Zusammenarbeit</translation>
    </message>
    <message>
        <source>Chat</source>
        <translation>Chat</translation>
    </message>
    <message>
        <source>Chat (%1)</source>
        <translation>Chat (%1)</translation>
    </message>
    <message>
        <source>Your last chat message wasn&apos;t delivered (%1). Other peers didn&apos;t see it.</source>
        <translation>Deine letzte Chatnachricht wurde nicht zugestellt (%1). Die anderen Teilnehmer haben sie nicht gesehen.</translation>
    </message>
    <message>
        <source>Add new events to ...</source>
        <translation>Neue Ereignisse hinzufügen zu ...</translation>
    </message>
    <message>
        <source>Channel: </source>
        <translation>Kanal: </translation>
    </message>
    <message>
        <source>Percussion channel</source>
        <translation>Schlagzeugkanal</translation>
    </message>
    <message>
        <source>Track: </source>
        <translation>Spur: </translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>Song Plan</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>A whole song from a description - the language model plans, the MIDI model composes</source>
        <translation>Ein ganzer Song aus einer Beschreibung - das Sprachmodell plant, das MIDI-Modell komponiert</translation>
    </message>
    <message>
        <source>MIDI generation with music-generation models: continue, compose, re-pitch - several variants per run</source>
        <translation>MIDI-Generierung mit Musikgenerierungsmodellen: weiterführen, komponieren, neue Tonhöhen - mehrere Varianten pro Lauf</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with a model that runs on this PC</source>
        <translation>Wandelt eine Aufnahme mit einem Modell, das auf diesem PC läuft, in MIDI um</translation>
    </message>
    <message>
        <source>CPU, memory, GPU and video memory, and what the local model servers use</source>
        <translation>CPU, Arbeitsspeicher, GPU und Grafikspeicher sowie das, was die lokalen Modellserver belegen</translation>
    </message>
    <message>
        <source>Auto-saved</source>
        <translation>Automatisch gespeichert</translation>
    </message>
    <message>
        <source>Undo history of the active document and the undo-snapshot memory of all open tabs (structural estimate; Task Manager shows more).
It is a running total: it does not drop on Undo (undone steps stay in memory so Redo can restore them) and it does not drop when redo steps are discarded by a new edit - read it as an upper bound. Closed tabs leave the figure, but their history stays in memory until the app closes.</source>
        <translation>Rückgängig-Verlauf des aktiven Dokuments und Speicher der Rückgängig-Schnappschüsse aller geöffneten Tabs (strukturelle Schätzung; der Task-Manager zeigt mehr).
Es ist eine laufende Summe: Sie sinkt weder bei „Rückgängig“ (rückgängig gemachte Schritte bleiben im Speicher, damit „Wiederholen“ sie wiederherstellen kann) noch wenn Wiederholen-Schritte durch eine neue Bearbeitung verworfen werden - sieh sie als Obergrenze. Geschlossene Tabs verlassen die Zahl, aber ihr Verlauf bleibt im Speicher, bis die Anwendung beendet wird.</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>Lokal</translation>
    </message>
    <message>
        <source>Online</source>
        <translation>Online</translation>
    </message>
    <message>
        <source>%1: hosting (%2) — waiting for peers</source>
        <translation>%1: Host (%2) — wartet auf Teilnehmer</translation>
    </message>
    <message>
        <source>%1: joined %2</source>
        <translation>%1: %2 beigetreten</translation>
    </message>
    <message>
        <source>Tabs are locked for the live collaboration session</source>
        <translation>Tabs sind für die Live-Sitzung zur Zusammenarbeit gesperrt</translation>
    </message>
    <message>
        <source>%1 cannot be opened. %2</source>
        <translation>%1 kann nicht geöffnet werden. %2</translation>
    </message>
    <message>
        <source>Tabs are locked</source>
        <translation>Tabs sind gesperrt</translation>
    </message>
    <message>
        <source>The live collaboration session keeps the editor on one document.</source>
        <translation>Die Live-Sitzung zur Zusammenarbeit hält den Editor bei einem Dokument.</translation>
    </message>
    <message>
        <source>Drop to transcribe</source>
        <translation>Zum Transkribieren ablegen</translation>
    </message>
    <message>
        <source>The recording goes to the Transcribe tab.</source>
        <translation>Die Aufnahme wird an den Tab „Transcribe“ übergeben.</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>Diese Aufnahme kann nicht gelesen werden</translation>
    </message>
    <message>
        <source>Drop to open</source>
        <translation>Zum Öffnen ablegen</translation>
    </message>
    <message>
        <source>Opens in a new tab in this group.</source>
        <translation>Wird in einem neuen Tab in dieser Gruppe geöffnet.</translation>
    </message>
    <message>
        <source>Opens in a new tab.</source>
        <translation>Wird in einem neuen Tab geöffnet.</translation>
    </message>
    <message>
        <source>This file type cannot be opened</source>
        <translation>Dieser Dateityp kann nicht geöffnet werden</translation>
    </message>
    <message>
        <source>Presenter is using: %1</source>
        <translation>Präsentator verwendet: %1</translation>
    </message>
    <message>
        <source>New tab in this editor group</source>
        <translation>Neuer Tab in dieser Editorgruppe</translation>
    </message>
    <message>
        <source>Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only</source>
        <translation>Diese Ansicht zum Vergleich mit der linken synchronisieren: Scrollen, Cursor und Wiedergabe folgen der linken Ansicht, und diese Seite wird schreibgeschützt</translation>
    </message>
    <message>
        <source>Collapse this group (keep its tabs; Split restores it)</source>
        <translation>Diese Gruppe einklappen (Tabs bleiben; Teilen stellt sie wieder her)</translation>
    </message>
    <message>
        <source>Close this group and all its tabs</source>
        <translation>Diese Gruppe und alle ihre Tabs schließen</translation>
    </message>
    <message>
        <source>Editor Groups</source>
        <translation>Editorgruppen</translation>
    </message>
    <message>
        <source>Open a second file in another tab, then split to move it into a second editor group.</source>
        <translation>Öffne eine zweite Datei in einem anderen Tab und teile dann, um sie in eine zweite Editorgruppe zu verschieben.</translation>
    </message>
    <message>
        <source>Moved %1 into a second editor group (click a pane to focus it)</source>
        <translation>%1 in eine zweite Editorgruppe verschoben (auf einen Bereich klicken, um ihn zu fokussieren)</translation>
    </message>
    <message>
        <source>Group 2 (%1)</source>
        <translation>Gruppe 2 (%1)</translation>
    </message>
    <message>
        <source>Second editor group collapsed - its tabs are kept (Split restores it)</source>
        <translation>Zweite Editorgruppe eingeklappt - ihre Tabs bleiben erhalten (Teilen stellt sie wieder her)</translation>
    </message>
    <message>
        <source>Second editor group restored</source>
        <translation>Zweite Editorgruppe wiederhergestellt</translation>
    </message>
    <message>
        <source>Second editor group closed</source>
        <translation>Zweite Editorgruppe geschlossen</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>Unbenannt</translation>
    </message>
    <message>
        <source>New Tab</source>
        <translation>Neuer Tab</translation>
    </message>
    <message>
        <source>Open a new empty document in a tab (in the focused group)</source>
        <translation>Ein neues leeres Dokument in einem Tab öffnen (in der fokussierten Gruppe)</translation>
    </message>
    <message>
        <source>Split into a second editor group / close it again</source>
        <translation>In eine zweite Editorgruppe teilen / wieder schließen</translation>
    </message>
    <message>
        <source>Duplicate the current document into a new tab</source>
        <translation>Das aktuelle Dokument in einen neuen Tab duplizieren</translation>
    </message>
    <message>
        <source>Close All Tabs</source>
        <translation>Alle Tabs schließen</translation>
    </message>
    <message>
        <source>Close all tabs in both editor groups (with save prompts), then start fresh</source>
        <translation>Alle Tabs in beiden Editorgruppen schließen (mit Speicherabfrage), dann neu beginnen</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (Kopie)</translation>
    </message>
    <message>
        <source>Clone Tab</source>
        <translation>Tab klonen</translation>
    </message>
    <message>
        <source>Could not duplicate the current document.</source>
        <translation>Das aktuelle Dokument konnte nicht dupliziert werden.</translation>
    </message>
    <message>
        <source>The editor is shutting down.</source>
        <translation>Der Editor wird beendet.</translation>
    </message>
    <message>
        <source>A live collaboration session keeps the editor on one document - the result can be opened as a tab when the session has ended.</source>
        <translation>Eine Live-Sitzung zur Zusammenarbeit hält den Editor bei einem Dokument - das Ergebnis kann nach Ende der Sitzung als Tab geöffnet werden.</translation>
    </message>
    <message>
        <source>The generated file could not be read.</source>
        <translation>Die erzeugte Datei konnte nicht gelesen werden.</translation>
    </message>
    <message>
        <source>A live session began: what the generator had under way was stopped. A song build can be resumed after the session.</source>
        <translation>Eine Live-Sitzung hat begonnen: Was der Generator in Arbeit hatte, wurde gestoppt. Eine Songerstellung kann nach der Sitzung fortgesetzt werden.</translation>
    </message>
    <message>
        <source>No variants of MidiPilot&apos;s Creator wait for a pick.</source>
        <translation>Keine Varianten des Creators von MidiPilot warten auf eine Wahl.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus model running here.</source>
        <translation>Diese Version hat keine ONNX Runtime und kann daher keine Modelle auf diesem PC ausführen: Neue Tonhöhen brauchen ein hier laufendes Orpheus-Modell.</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - set one up in Settings &gt; MidiPilot AI.</source>
        <translation>MidiPilot hat noch keinen KI-Anbieter - richte unter Einstellungen &gt; MidiPilot AI einen ein.</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator still works on other bars - pick a variant (or keep none) first.</source>
        <translation>Der Creator von MidiPilot arbeitet noch an anderen Takten - wähle zuerst eine Variante (oder keine).</translation>
    </message>
    <message>
        <source>MidiPilot is still answering - wait for it, or click Stop.</source>
        <translation>MidiPilot antwortet noch - warte darauf oder klicke auf „Stopp“.</translation>
    </message>
    <message>
        <source>MidiPilot stays in its current chat (the Creator mode starts a new one), or it is busy.</source>
        <translation>MidiPilot bleibt in seinem aktuellen Chat (der Creator-Modus startet einen neuen), oder es ist beschäftigt.</translation>
    </message>
    <message>
        <source>Select notes of the bars to write anew first.</source>
        <translation>Wähle zuerst Noten der Takte aus, die neu geschrieben werden sollen.</translation>
    </message>
    <message>
        <source>bar %1</source>
        <translation>Takt %1</translation>
    </message>
    <message>
        <source>bars %1-%2</source>
        <translation>Takte %1-%2</translation>
    </message>
    <message>
        <source>Write %1 anew: </source>
        <translation>%1 neu schreiben: </translation>
    </message>
    <message>
        <source>Creator mode: say how %1 should sound - e.g. &quot;more drive&quot;, &quot;calmer&quot;, &quot;like before but wilder&quot;. With only some instruments&apos; notes selected, only those are written anew; the MIDI model writes variants, you listen and keep one or none.</source>
        <translation>Creator-Modus: Sag, wie %1 klingen soll - z. B. „mehr Drive“, „ruhiger“, „wie vorher, aber wilder“. Sind nur die Noten einzelner Instrumente ausgewählt, werden nur diese neu geschrieben; das MIDI-Modell schreibt Varianten, du hörst sie dir an und behältst eine oder keine.</translation>
    </message>
    <message>
        <source>From bar %1, write 8 bars: </source>
        <translation>Ab Takt %1 8 Takte schreiben: </translation>
    </message>
    <message>
        <source>Creator mode: say what should come from bar %1 on - e.g. &quot;a calm interlude&quot;, &quot;4 bars, build up to the chorus&quot;. The MIDI model continues the music before it; you listen and keep one or none.</source>
        <translation>Creator-Modus: Sag, was ab Takt %1 kommen soll - z. B. „ein ruhiges Zwischenspiel“, „4 Takte, Aufbau zum Refrain“. Das MIDI-Modell führt die Musik davor weiter; du hörst sie dir an und behältst eine oder keine.</translation>
    </message>
    <message>
        <source>A check against the recording is still listening - wait for it or cancel it.</source>
        <translation>Ein Vergleich mit der Aufnahme hört noch zu - warte darauf oder brich ihn ab.</translation>
    </message>
    <message>
        <source>Closed all tabs</source>
        <translation>Alle Tabs geschlossen</translation>
    </message>
    <message>
        <source>Collaboration session ended - tabs unlocked</source>
        <translation>Sitzung zur Zusammenarbeit beendet - Tabs entsperrt</translation>
    </message>
    <message>
        <source>Sync on - the right view follows the left (scroll, cursor &amp; playback); right is read-only</source>
        <translation>Sync an - die rechte Ansicht folgt der linken (Scrollen, Cursor &amp; Wiedergabe); rechts ist schreibgeschützt</translation>
    </message>
    <message>
        <source>Sync off - both views are independent again</source>
        <translation>Sync aus - beide Ansichten sind wieder unabhängig</translation>
    </message>
    <message>
        <source>The primary group must keep at least one tab</source>
        <translation>Die primäre Gruppe muss mindestens einen Tab behalten</translation>
    </message>
    <message>
        <source>%1 overwrote %2</source>
        <translation>%1 hat %2 überschrieben</translation>
    </message>
    <message>
        <source>%1 saved %2</source>
        <translation>%1 hat %2 gespeichert</translation>
    </message>
    <message>
        <source>%1 created a new document</source>
        <translation>%1 hat ein neues Dokument erstellt</translation>
    </message>
    <message>
        <source>%1 opened %2</source>
        <translation>%1 hat %2 geöffnet</translation>
    </message>
    <message>
        <source>%1 closed %2</source>
        <translation>%1 hat %2 geschlossen</translation>
    </message>
    <message>
        <source>Could not start SID playback — check the audio output device.</source>
        <translation>SID-Wiedergabe konnte nicht gestartet werden — prüfe das Audioausgabegerät.</translation>
    </message>
    <message>
        <source>Information</source>
        <translation>Information</translation>
    </message>
    <message>
        <source>No events recorded.</source>
        <translation>Keine Ereignisse aufgenommen.</translation>
    </message>
    <message>
        <source>Save as MIDI</source>
        <translation>Als MIDI speichern</translation>
    </message>
    <message>
        <source>This file was imported from a format that can&apos;t be saved back in place (SID / Guitar Pro / MusicXML / MuseScore).

It will be saved as a Standard MIDI file (.mid). Your original file stays untouched.</source>
        <translation>Diese Datei wurde aus einem Format importiert, das nicht an Ort und Stelle zurückgespeichert werden kann (SID / Guitar Pro / MusicXML / MuseScore).

Sie wird als Standard-MIDI-Datei (.mid) gespeichert. Deine Originaldatei bleibt unberührt.</translation>
    </message>
    <message>
        <source>Channels/Tracks mute</source>
        <translation>Kanäle/Spuren stumm</translation>
    </message>
    <message>
        <source>One or more channels/tracks are not audible. They will be audible in the saved file.</source>
        <translation>Ein oder mehrere Kanäle/Spuren sind nicht hörbar. In der gespeicherten Datei werden sie hörbar sein.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Fehler</translation>
    </message>
    <message>
        <source>The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.</source>
        <translation>Die Datei konnte nicht gespeichert werden. Stelle sicher, dass der Zielordner existiert und du dort Schreibrechte hast.</translation>
    </message>
    <message>
        <source>Saved without the variant that was placed for listening - select it again in the pick window to hear it</source>
        <translation>Gespeichert ohne die Variante, die zum Anhören platziert wurde - wähle sie im Auswahlfenster erneut, um sie zu hören</translation>
    </message>
    <message>
        <source>Save file as...</source>
        <translation>Datei speichern unter...</translation>
    </message>
    <message>
        <source>MIDI files (*.mid *.midi);;All files (*)</source>
        <translation>MIDI-Dateien (*.mid *.midi);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Open file</source>
        <translation>Datei öffnen</translation>
    </message>
    <message>
        <source>Auto-Save Recovery</source>
        <translation>Wiederherstellung aus Autospeicherung</translation>
    </message>
    <message>
        <source>A more recent auto-saved backup was found for:
%1

Backup from: %2
Original from: %3

Would you like to recover the backup?</source>
        <translation>Für diese Datei wurde eine neuere automatisch gespeicherte Sicherung gefunden:
%1

Sicherung vom: %2
Original vom: %3

Möchtest du die Sicherung wiederherstellen?</translation>
    </message>
    <message>
        <source>Rendering SID via the libsidplayfp engine…</source>
        <translation>SID wird über die libsidplayfp-Engine gerendert…</translation>
    </message>
    <message>
        <source>Importing SID</source>
        <translation>SID wird importiert</translation>
    </message>
    <message>
        <source>Recovered from auto-save backup</source>
        <translation>Aus Autospeicherungs-Sicherung wiederhergestellt</translation>
    </message>
    <message>
        <source>The MusicXML file could not be imported. It may be malformed, empty, or use unsupported features.</source>
        <translation>Die MusicXML-Datei konnte nicht importiert werden. Sie ist möglicherweise fehlerhaft, leer oder verwendet nicht unterstützte Funktionen.</translation>
    </message>
    <message>
        <source>The MuseScore file could not be imported. It may be malformed, password-protected, or use an unsupported version.</source>
        <translation>Die MuseScore-Datei konnte nicht importiert werden. Sie ist möglicherweise fehlerhaft, passwortgeschützt oder verwendet eine nicht unterstützte Version.</translation>
    </message>
    <message>
        <source>The Guitar Pro file could not be imported. It may be damaged or use an unsupported version.</source>
        <translation>Die Guitar-Pro-Datei konnte nicht importiert werden. Sie ist möglicherweise beschädigt oder verwendet eine nicht unterstützte Version.</translation>
    </message>
    <message>
        <source>The MML file could not be imported. It may contain syntax errors.</source>
        <translation>Die MML-Datei konnte nicht importiert werden. Sie enthält möglicherweise Syntaxfehler.</translation>
    </message>
    <message>
        <source>The SID tune could not be imported. It may use a player the converter can&apos;t run yet (e.g. an RSID that installs its own IRQ with no play address).</source>
        <translation>Die SID-Melodie konnte nicht importiert werden. Sie verwendet möglicherweise einen Player, den der Konverter noch nicht ausführen kann (z. B. ein RSID, das seinen eigenen IRQ ohne Play-Adresse installiert).</translation>
    </message>
    <message>
        <source>The file is damaged and cannot be opened.</source>
        <translation>Die Datei ist beschädigt und kann nicht geöffnet werden.</translation>
    </message>
    <message>
        <source>All channels visible</source>
        <translation>Alle Kanäle sichtbar</translation>
    </message>
    <message>
        <source>Untitled document</source>
        <translation>Unbenanntes Dokument</translation>
    </message>
    <message>
        <source>Save file?</source>
        <translation>Datei speichern?</translation>
    </message>
    <message>
        <source>Save &quot;%1&quot; before closing?</source>
        <translation>„%1“ vor dem Schließen speichern?</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Speichern</translation>
    </message>
    <message>
        <source>Close without saving</source>
        <translation>Schließen ohne Speichern</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Scalefactor</source>
        <translation>Skalierungsfaktor</translation>
    </message>
    <message>
        <source>Scalefactor:</source>
        <translation>Skalierungsfaktor:</translation>
    </message>
    <message>
        <source>Scale events</source>
        <translation>Ereignisse skalieren</translation>
    </message>
    <message>
        <source>Align left</source>
        <translation>Links ausrichten</translation>
    </message>
    <message>
        <source>Align right</source>
        <translation>Rechts ausrichten</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Angleichen</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>X|V-Kanäle korrigieren</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>Fixing channels...</source>
        <translation>Kanäle werden korrigiert...</translation>
    </message>
    <message>
        <source>Fix X|V Channels - Result</source>
        <translation>X|V-Kanäle korrigieren - Ergebnis</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV-SoundFont-Equalizer</translation>
    </message>
    <message>
        <source>FluidSynth support is not compiled in.</source>
        <translation>FluidSynth-Unterstützung ist in dieser Version nicht enthalten.</translation>
    </message>
    <message>
        <source>Remove event(s)</source>
        <translation>Ereignis(se) entfernen</translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) stayed on their channel - a channel keeps its instrument</source>
        <translation>
            <numerusform>%n Programmwechsel blieb auf seinem Kanal - ein Kanal behält sein Instrument</numerusform>
            <numerusform>%n Programmwechsel blieben auf ihrem Kanal - ein Kanal behält sein Instrument</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not copied - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n Programmwechsel nicht kopiert - der Kanal behält sein Instrument</numerusform>
            <numerusform>%n Programmwechsel nicht kopiert - der Kanal behält sein Instrument</numerusform>
        </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Wie für neue Ereignisse ausgewählt</translation>
    </message>
    <message>
        <source>Keep track</source>
        <translation>Spur beibehalten</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Kanal stummschalten</translation>
    </message>
    <message>
        <source>Select solo channel</source>
        <translation>Solokanal auswählen</translation>
    </message>
    <message>
        <source>Channel visibility changed</source>
        <translation>Kanalsichtbarkeit geändert</translation>
    </message>
    <message>
        <source>Set Track Name</source>
        <translation>Spurnamen festlegen</translation>
    </message>
    <message>
        <source>Edit Track Name</source>
        <translation>Spurnamen bearbeiten</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Spur entfernen</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed!
 It&apos;s the last track of the file.</source>
        <translation>Die ausgewählte Spur kann nicht entfernt werden!
 Es ist die letzte Spur der Datei.</translation>
    </message>
    <message>
        <source>Track name (New Track)</source>
        <translation>Spurname (Neue Spur)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Spur einblenden</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Spur stummschalten</translation>
    </message>
    <message>
        <source>±2 semitones (General MIDI default)</source>
        <translation>±2 Halbtöne (General-MIDI-Standard)</translation>
    </message>
    <message>
        <source>±12 semitones (Guitar/Bass VSTs)</source>
        <translation>±12 Halbtöne (Gitarren-/Bass-VSTs)</translation>
    </message>
    <message>
        <source>±24 semitones (Extreme pitch modulation)</source>
        <translation>±24 Halbtöne (extreme Tonhöhenmodulation)</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>Benutzerdefiniert...</translation>
    </message>
    <message>
        <source>Pitch Bend Range</source>
        <translation>Pitch-Bend-Bereich</translation>
    </message>
    <message>
        <source>Select pitch bend sensitivity range:</source>
        <translation>Pitch-Bend-Empfindlichkeitsbereich wählen:</translation>
    </message>
    <message>
        <source>Custom Pitch Bend Range</source>
        <translation>Benutzerdefinierter Pitch-Bend-Bereich</translation>
    </message>
    <message>
        <source>Enter pitch bend range in semitones (±):</source>
        <translation>Pitch-Bend-Bereich in Halbtönen eingeben (±):</translation>
    </message>
    <message>
        <source>Convert pitch bends to notes</source>
        <translation>Pitch-Bends in Noten umwandeln</translation>
    </message>
    <message>
        <source>Explode chords to tracks</source>
        <translation>Akkorde auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Kanäle auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>This track only uses one channel - nothing to split.</source>
        <translation>Diese Spur verwendet nur einen Kanal - nichts zu teilen.</translation>
    </message>
    <message>
        <source>Split channels to tracks</source>
        <translation>Kanäle auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV-Schlagzeugaufteilung</translation>
    </message>
    <message>
        <source>This track looks like the result of a previous drum split. Splitting it again can re-map notes that are already correct.

Continue anyway?</source>
        <translation>Diese Spur sieht aus wie das Ergebnis einer früheren Schlagzeugaufteilung. Sie erneut aufzuteilen kann Noten neu zuordnen, die bereits richtig sind.

Trotzdem fortfahren?</translation>
    </message>
    <message>
        <source>The current track has no drum notes on channel 10 to split.</source>
        <translation>Die aktuelle Spur hat keine Schlagzeugnoten auf Kanal 10 zum Aufteilen.</translation>
    </message>
    <message>
        <source>FFXIV drum split</source>
        <translation>FFXIV-Schlagzeugaufteilung</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load: no notes selected</source>
        <translation>Auto-Fit Stimmenauslastung: keine Noten ausgewählt</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - use &quot;Open Settings&quot; in the panel to set one up.</source>
        <translation>MidiPilot hat noch keinen KI-Anbieter - richte über „Einstellungen öffnen“ im Panel einen ein.</translation>
    </message>
    <message>
        <source>MidiPilot is busy - try again when the current request finishes.</source>
        <translation>MidiPilot ist beschäftigt - versuche es erneut, wenn die aktuelle Anfrage beendet ist.</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Kollidierende Noten löschen</translation>
    </message>
    <message>
        <source>MidiPilot could not take the request right now (busy or not configured). Try again in a moment.</source>
        <translation>MidiPilot konnte die Anfrage gerade nicht annehmen (beschäftigt oder nicht konfiguriert). Versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Spur klonen</translation>
    </message>
    <message>
        <source>Merge Track</source>
        <translation>Spur zusammenführen</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed.</source>
        <translation>Die ausgewählte Spur kann nicht entfernt werden.</translation>
    </message>
    <message>
        <source>Move Track Up</source>
        <translation>Spur nach oben verschieben</translation>
    </message>
    <message>
        <source>Move Track Down</source>
        <translation>Spur nach unten verschieben</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Spur quantisieren</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Oktave nach oben transponieren</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Oktave nach unten transponieren</translation>
    </message>
    <message>
        <source>Clear Track Events</source>
        <translation>Spurereignisse löschen</translation>
    </message>
    <message>
        <source>Move Track Events to Channel</source>
        <translation>Spurereignisse in Kanal verschieben</translation>
    </message>
    <message>
        <source>PR token</source>
        <translation>PR-Token</translation>
    </message>
    <message>
        <source>Could not decode the smart-paste token.

%1

Falling back to a regular paste.</source>
        <translation>Das Smart-Paste-Token konnte nicht dekodiert werden.

%1

Es wird normal eingefügt.</translation>
    </message>
    <message>
        <source>Smart-paste token</source>
        <translation>Smart-Paste-Token</translation>
    </message>
    <message>
        <source>This PR was created against a different file you have locally:

%1

Switch to it and apply the PR there?</source>
        <translation>Dieser PR wurde für eine andere Datei erstellt, die du lokal hast:

%1

Zu ihr wechseln und den PR dort anwenden?</translation>
    </message>
    <message>
        <source>Paste Special</source>
        <translation>Inhalte einfügen</translation>
    </message>
    <message>
        <source>No cross-instance clipboard data is available.
Copy events in another MidiEditor window first.</source>
        <translation>Es sind keine Zwischenablagedaten aus einer anderen Instanz verfügbar.
Kopiere zuerst Ereignisse in einem anderen MidiEditor-Fenster.</translation>
    </message>
    <message>
        <source>Auto-saved - the variant that was placed for listening was taken out for the backup; select it again in the pick window to hear it</source>
        <translation>Automatisch gespeichert - die Variante, die zum Anhören platziert wurde, wurde für die Sicherung herausgenommen; wähle sie im Auswahlfenster erneut, um sie zu hören</translation>
    </message>
    <message numerus="yes">
        <source>... and %n more</source>
        <translation>
            <numerusform>... und %n weiteres</numerusform>
            <numerusform>... und %n weitere</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-saved backups of %n document(s) that had not been saved to a file were found:</source>
        <translation>
            <numerusform>Automatisch gespeicherte Sicherung von %n Dokument gefunden, das nicht in einer Datei gespeichert war:</numerusform>
            <numerusform>Automatisch gespeicherte Sicherungen von %n Dokumenten gefunden, die nicht in einer Datei gespeichert waren:</numerusform>
        </translation>
    </message>
    <message>
        <source>Recover them? Each one opens in a tab of its own. &quot;No&quot; deletes the backups.</source>
        <translation>Wiederherstellen? Jede öffnet sich in einem eigenen Tab. „Nein“ löscht die Sicherungen.</translation>
    </message>
    <message numerus="yes">
        <source>%n backup(s) could not be read and were deleted.</source>
        <translation>
            <numerusform>%n Sicherung konnte nicht gelesen werden und wurde gelöscht.</numerusform>
            <numerusform>%n Sicherungen konnten nicht gelesen werden und wurden gelöscht.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Recovered %n document(s) from auto-save backups</source>
        <translation>
            <numerusform>%n Dokument aus automatisch gespeicherten Sicherungen wiederhergestellt</numerusform>
            <numerusform>%n Dokumente aus automatisch gespeicherten Sicherungen wiederhergestellt</numerusform>
        </translation>
    </message>
    <message>
        <source>Set spread-time</source>
        <translation>Spreizzeit festlegen</translation>
    </message>
    <message>
        <source>Spread time [ms]</source>
        <translation>Spreizzeit [ms]</translation>
    </message>
    <message>
        <source>Spread events</source>
        <translation>Ereignisse spreizen</translation>
    </message>
    <message>
        <source>Spreading done</source>
        <translation>Spreizen abgeschlossen</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Datei</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>Bearbeiten</translation>
    </message>
    <message>
        <source>Tools</source>
        <translation>Werkzeuge</translation>
    </message>
    <message>
        <source>View</source>
        <translation>Ansicht</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Wiedergabe</translation>
    </message>
    <message>
        <source>Midi</source>
        <translation>MIDI</translation>
    </message>
    <message>
        <source>Help</source>
        <translation>Hilfe</translation>
    </message>
    <message>
        <source>New</source>
        <translation>Neu</translation>
    </message>
    <message>
        <source>Open...</source>
        <translation>Öffnen...</translation>
    </message>
    <message>
        <source>Open recent...</source>
        <translation>Zuletzt geöffnet...</translation>
    </message>
    <message>
        <source>Save as...</source>
        <translation>Speichern unter...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Audio exportieren...</translation>
    </message>
    <message>
        <source>Export MusicXML...</source>
        <translation>MusicXML exportieren...</translation>
    </message>
    <message>
        <source>Transcribe Audio...</source>
        <translation>Audio transkribieren...</translation>
    </message>
    <message>
        <source>Turn a recording (wav, mp3, ...) into MIDI on this PC</source>
        <translation>Eine Aufnahme (wav, mp3, ...) auf diesem PC in MIDI umwandeln</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it cannot transcribe recordings</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen und daher keine Aufnahmen transkribieren</translation>
    </message>
    <message>
        <source>Create PR...</source>
        <translation>PR erstellen...</translation>
    </message>
    <message>
        <source>Create a shareable PR from the current file&apos;s latest commit — copy as token or save as bundle file.</source>
        <translation>Einen teilbaren PR aus dem letzten Commit der aktuellen Datei erstellen — als Token kopieren oder als Bundle-Datei speichern.</translation>
    </message>
    <message>
        <source>Save first</source>
        <translation>Zuerst speichern</translation>
    </message>
    <message>
        <source>Save the file first — collaboration history is stored in a sidecar next to the .mid on disk.</source>
        <translation>Speichere zuerst die Datei — der Zusammenarbeitsverlauf wird in einer Sidecar-Datei neben der .mid auf dem Datenträger gespeichert.</translation>
    </message>
    <message>
        <source>Could not initialize collaboration</source>
        <translation>Zusammenarbeit konnte nicht initialisiert werden</translation>
    </message>
    <message>
        <source>Could not write the collaboration sidecar. Check directory permissions for the folder containing the MIDI file.</source>
        <translation>Die Zusammenarbeits-Sidecar-Datei konnte nicht geschrieben werden. Prüfe die Schreibrechte für den Ordner, in dem die MIDI-Datei liegt.</translation>
    </message>
    <message>
        <source>Compact history...</source>
        <translation>Verlauf verdichten...</translation>
    </message>
    <message>
        <source>Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved.</source>
        <translation>Diff-Daten älterer Commits entfernen, um die Sidecar-Datei zu verkleinern. Autoren, Nachrichten und die Hash-Kette bleiben erhalten.</translation>
    </message>
    <message>
        <source>Compact collaboration history?</source>
        <translation>Zusammenarbeitsverlauf verdichten?</translation>
    </message>
    <message>
        <source>This strips diff data (hunks) from commits older than the last %1.

Author, message, and hash chain are preserved — only the bulky before/after event arrays are dropped. This is one-way: removed hunks cannot be restored.

Continue?</source>
        <translation>Dadurch werden Diff-Daten (Hunks) aus Commits entfernt, die älter sind als die letzten %1.

Autor, Nachricht und Hash-Kette bleiben erhalten — nur die umfangreichen Vorher/Nachher-Ereignisarrays werden verworfen. Das ist unumkehrbar: Entfernte Hunks lassen sich nicht wiederherstellen.

Fortfahren?</translation>
    </message>
    <message>
        <source>Compact history</source>
        <translation>Verlauf verdichten</translation>
    </message>
    <message>
        <source>No older commits had hunk data — nothing to compact.</source>
        <translation>Keine älteren Commits hatten Hunk-Daten — nichts zu verdichten.</translation>
    </message>
    <message>
        <source>Import PR...</source>
        <translation>PR importieren...</translation>
    </message>
    <message>
        <source>Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging.</source>
        <translation>Eine PR-Bundle-Datei (.midiedit-pr.json) importieren und ihre Hunks vor dem Zusammenführen prüfen.</translation>
    </message>
    <message>
        <source>Import PR bundle</source>
        <translation>PR-Bundle importieren</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)</source>
        <translation>MidiEditor-PR-Bundle (*.midiedit-pr.json);;Alle Dateien (*.*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>Import fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not load the PR bundle.

%1</source>
        <translation>Das PR-Bundle konnte nicht geladen werden.

%1</translation>
    </message>
    <message>
        <source>This file hasn&apos;t been saved yet. Save it first — &quot;work on a copy when hosting&quot; needs the original on disk to base the copy off.</source>
        <translation>Diese Datei wurde noch nicht gespeichert. Speichere sie zuerst — „Beim Hosten an einer Kopie arbeiten“ braucht das Original auf dem Datenträger, um die Kopie davon abzuleiten.</translation>
    </message>
    <message>
        <source>Could not write the session copy to %1. The session has not started.</source>
        <translation>Die Sitzungskopie konnte nicht nach %1 geschrieben werden. Die Sitzung wurde nicht gestartet.</translation>
    </message>
    <message>
        <source>Wrote the session copy to %1 but couldn&apos;t open it. Try opening it manually.</source>
        <translation>Die Sitzungskopie wurde nach %1 geschrieben, konnte aber nicht geöffnet werden. Versuche, sie manuell zu öffnen.</translation>
    </message>
    <message>
        <source>Hosting on a copy: %1 (original unchanged)</source>
        <translation>Host mit einer Kopie: %1 (Original unverändert)</translation>
    </message>
    <message>
        <source>How should peers be able to edit?</source>
        <translation>Wie sollen Teilnehmer bearbeiten können?</translation>
    </message>
    <message>
        <source>Edit mode: every peer can edit and broadcast changes (the original co-editing behaviour).

Show mode: only you can edit; other peers see your edits live but cannot contribute. The hat (= editing rights) can be passed to a peer later, one at a time. Useful for tutorials, demos, and walkthroughs.</source>
        <translation>Bearbeitungsmodus: Jeder Teilnehmer kann bearbeiten und Änderungen senden (das ursprüngliche Gemeinschaftsbearbeiten).

Präsentationsmodus: Nur du kannst bearbeiten; andere Teilnehmer sehen deine Änderungen live, können aber nichts beitragen. Das Bearbeitungsrecht kann später an einen Teilnehmer übergeben werden, immer nur an einen. Nützlich für Tutorials, Demos und Vorführungen.</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Präsentieren</translation>
    </message>
    <message>
        <source>Start LAN Live Session...</source>
        <translation>LAN-Live-Sitzung starten...</translation>
    </message>
    <message>
        <source>Host a real-time co-editing session for peers on the same local network.</source>
        <translation>Eine Echtzeit-Sitzung zum gemeinsamen Bearbeiten für Teilnehmer im selben lokalen Netzwerk hosten.</translation>
    </message>
    <message>
        <source>LAN Live Session</source>
        <translation>LAN-Live-Sitzung</translation>
    </message>
    <message>
        <source>Open a MIDI file first — there&apos;s nothing to sync yet.</source>
        <translation>Öffne zuerst eine MIDI-Datei — es gibt noch nichts zu synchronisieren.</translation>
    </message>
    <message>
        <source>Could not start the LAN session (TCP port or multicast bind failed).</source>
        <translation>Die LAN-Sitzung konnte nicht gestartet werden (TCP-Port oder Multicast-Bindung fehlgeschlagen).</translation>
    </message>
    <message>
        <source>Join LAN Live Session...</source>
        <translation>LAN-Live-Sitzung beitreten...</translation>
    </message>
    <message>
        <source>Connect to a peer on the same local network using their pairing code.</source>
        <translation>Mit einem Teilnehmer im selben lokalen Netzwerk über dessen Kopplungscode verbinden.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot; — your currently loaded file is not touched.
Choosing No ends the session.</source>
        <translation>Der Host möchte diese MIDI-Datei teilen:

%1

Öffnen? Sie wird in deinem Freigabeordner als „&lt;name&gt;_shared.mid“ gespeichert — deine aktuell geladene Datei bleibt unberührt.
Mit „Nein“ endet die Sitzung.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file with you:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot;.
Choosing No ends the session — there&apos;s nothing to edit without a file.</source>
        <translation>Der Host möchte diese MIDI-Datei mit dir teilen:

%1

Öffnen? Sie wird in deinem Freigabeordner als „&lt;name&gt;_shared.mid“ gespeichert.
Mit „Nein“ endet die Sitzung — ohne Datei gibt es nichts zu bearbeiten.</translation>
    </message>
    <message>
        <source>Could not write the received MIDI to %1.</source>
        <translation>Die empfangene MIDI konnte nicht nach %1 geschrieben werden.</translation>
    </message>
    <message>
        <source>Could not open the received MIDI file. The session has been ended.</source>
        <translation>Die empfangene MIDI-Datei konnte nicht geöffnet werden. Die Sitzung wurde beendet.</translation>
    </message>
    <message>
        <source>Opened local copy of session file before connecting</source>
        <translation>Lokale Kopie der Sitzungsdatei vor dem Verbinden geöffnet</translation>
    </message>
    <message>
        <source>Leave Live Session</source>
        <translation>Live-Sitzung verlassen</translation>
    </message>
    <message>
        <source>End the current Live Session.</source>
        <translation>Die aktuelle Live-Sitzung beenden.</translation>
    </message>
    <message>
        <source>Leave Local Live Session</source>
        <translation>Lokale Live-Sitzung verlassen</translation>
    </message>
    <message>
        <source>End the current Local Live Session.</source>
        <translation>Die aktuelle lokale Live-Sitzung beenden.</translation>
    </message>
    <message>
        <source>Leave Online Live Session</source>
        <translation>Online-Live-Sitzung verlassen</translation>
    </message>
    <message>
        <source>End the current Online Live Session.</source>
        <translation>Die aktuelle Online-Live-Sitzung beenden.</translation>
    </message>
    <message>
        <source>Start WAN Live Session…</source>
        <translation>WAN-Live-Sitzung starten…</translation>
    </message>
    <message>
        <source>Host a live session over the internet — share a 4-character code with one peer to connect.</source>
        <translation>Eine Live-Sitzung über das Internet hosten — teile einen 4-stelligen Code mit einem Teilnehmer, um die Verbindung herzustellen.</translation>
    </message>
    <message>
        <source>Checking rendezvous…</source>
        <translation>Rendezvous wird geprüft…</translation>
    </message>
    <message>
        <source>Could not reach the rendezvous service.

Reason: %1
URL:    %2

Open Settings → Collaboration → WAN Live Session — rendezvous to switch to a different URL or clear the field to use the bundled default.</source>
        <translation>Der Rendezvous-Dienst konnte nicht erreicht werden.

Grund: %1
URL:    %2

Öffne Einstellungen → Zusammenarbeit → WAN-Live-Sitzung — Rendezvous, um zu einer anderen URL zu wechseln, oder leere das Feld, um den mitgelieferten Standard zu verwenden.</translation>
    </message>
    <message>
        <source>WAN Live Session</source>
        <translation>WAN-Live-Sitzung</translation>
    </message>
    <message>
        <source>Could not start the WAN session (transport setup failed).</source>
        <translation>Die WAN-Sitzung konnte nicht gestartet werden (Einrichtung des Transports fehlgeschlagen).</translation>
    </message>
    <message>
        <source>Join WAN Live Session…</source>
        <translation>WAN-Live-Sitzung beitreten…</translation>
    </message>
    <message>
        <source>Connect to a peer over the internet using the 4-character code they shared with you.</source>
        <translation>Über das Internet mit einem Teilnehmer verbinden, anhand des 4-stelligen Codes, den er dir gegeben hat.</translation>
    </message>
    <message>
        <source>Join WAN Live Session</source>
        <translation>WAN-Live-Sitzung beitreten</translation>
    </message>
    <message>
        <source>Pause incoming live edits for review</source>
        <translation>Eingehende Live-Änderungen zur Prüfung anhalten</translation>
    </message>
    <message>
        <source>Queue incoming live edits (LAN and WAN) instead of applying them immediately. Use &apos;Review pending live edits…&apos; to inspect and apply.</source>
        <translation>Eingehende Live-Änderungen (LAN und WAN) in eine Warteschlange stellen, statt sie sofort anzuwenden. Mit ‚Ausstehende Live-Änderungen prüfen…‘ lassen sie sich ansehen und anwenden.</translation>
    </message>
    <message>
        <source>Review pending live edits…</source>
        <translation>Ausstehende Live-Änderungen prüfen…</translation>
    </message>
    <message>
        <source>Open the cherry-pick review dialog for incoming live edits (LAN or WAN) that have been paused.</source>
        <translation>Den Cherry-Pick-Prüfdialog für angehaltene eingehende Live-Änderungen (LAN oder WAN) öffnen.</translation>
    </message>
    <message>
        <source>Review pending live edits</source>
        <translation>Ausstehende Live-Änderungen prüfen</translation>
    </message>
    <message>
        <source>No queued live edits to review.</source>
        <translation>Keine Live-Änderungen in der Warteschlange zu prüfen.</translation>
    </message>
    <message>
        <source>Open a MIDI file first.</source>
        <translation>Öffne zuerst eine MIDI-Datei.</translation>
    </message>
    <message>
        <source>Switch session mode</source>
        <translation>Sitzungsmodus wechseln</translation>
    </message>
    <message>
        <source>Host-only: flip the active session between Edit (everyone edits) and Show (you become the presenter, others watch). Useful for ad-hoc demos in the middle of a co-edit session.</source>
        <translation>Nur für den Host: Die aktive Sitzung zwischen Bearbeitungsmodus (alle bearbeiten) und Präsentationsmodus (du wirst zum Präsentator, die anderen schauen zu) umschalten. Nützlich für spontane Demos mitten in einer gemeinsamen Bearbeitungssitzung.</translation>
    </message>
    <message>
        <source>Pass the hat to...</source>
        <translation>Bearbeitungsrecht übergeben an...</translation>
    </message>
    <message>
        <source>Show Mode: hand editing rights to a peer. Only the current presenter can transfer the hat.</source>
        <translation>Präsentationsmodus: Bearbeitungsrecht an einen Teilnehmer übergeben. Nur der aktuelle Präsentator kann es übertragen.</translation>
    </message>
    <message>
        <source>Pass the hat</source>
        <translation>Bearbeitungsrecht übergeben</translation>
    </message>
    <message>
        <source>No peers are currently connected to pass the hat to.</source>
        <translation>Zurzeit ist kein Teilnehmer verbunden, dem das Bearbeitungsrecht übergeben werden könnte.</translation>
    </message>
    <message>
        <source>Choose a peer to hand editing rights to:</source>
        <translation>Wähle einen Teilnehmer, dem das Bearbeitungsrecht übergeben werden soll:</translation>
    </message>
    <message>
        <source>Yield the hat</source>
        <translation>Bearbeitungsrecht zurückgeben</translation>
    </message>
    <message>
        <source>Show Mode: hand the hat back to the host without picking a specific successor. Useful when you&apos;re done presenting and have no particular next presenter in mind.</source>
        <translation>Präsentationsmodus: Das Bearbeitungsrecht an den Host zurückgeben, ohne einen bestimmten Nachfolger zu wählen. Nützlich, wenn du fertig präsentiert hast und keinen bestimmten nächsten Präsentator im Sinn hast.</translation>
    </message>
    <message>
        <source>Request the hat</source>
        <translation>Bearbeitungsrecht anfordern</translation>
    </message>
    <message>
        <source>Show Mode: ask the current presenter for editing rights. They will see a prompt and can accept or decline.</source>
        <translation>Präsentationsmodus: Den aktuellen Präsentator um das Bearbeitungsrecht bitten. Er sieht eine Anfrage und kann sie annehmen oder ablehnen.</translation>
    </message>
    <message>
        <source>Hat request sent to the presenter.</source>
        <translation>Anfrage nach Bearbeitungsrecht an den Präsentator gesendet.</translation>
    </message>
    <message>
        <source>Take the hat</source>
        <translation>Bearbeitungsrecht übernehmen</translation>
    </message>
    <message>
        <source>Show Mode: host privilege — reclaim the hat when the current presenter has stopped responding.</source>
        <translation>Präsentationsmodus: Host-Privileg — das Bearbeitungsrecht zurückholen, wenn der aktuelle Präsentator nicht mehr reagiert.</translation>
    </message>
    <message>
        <source>Hat request</source>
        <translation>Anfrage nach Bearbeitungsrecht</translation>
    </message>
    <message>
        <source>%1 is requesting the hat.</source>
        <translation>%1 fordert das Bearbeitungsrecht an.</translation>
    </message>
    <message>
        <source>Accept to hand them editing rights, or decline to keep the hat.</source>
        <translation>Annehmen, um das Bearbeitungsrecht zu übergeben, oder ablehnen, um es zu behalten.</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Annehmen</translation>
    </message>
    <message>
        <source>Decline</source>
        <translation>Ablehnen</translation>
    </message>
    <message>
        <source>Hat request from %1 declined.</source>
        <translation>Anfrage nach Bearbeitungsrecht von %1 abgelehnt.</translation>
    </message>
    <message>
        <source>Host took the hat (presenter was silent).</source>
        <translation>Der Host hat das Bearbeitungsrecht übernommen (der Präsentator hat nicht reagiert).</translation>
    </message>
    <message>
        <source>Presenter yielded the hat back to %1.</source>
        <translation>Der Präsentator hat das Bearbeitungsrecht an %1 zurückgegeben.</translation>
    </message>
    <message>
        <source>Hat is now held by %1.</source>
        <translation>Das Bearbeitungsrecht liegt jetzt bei %1.</translation>
    </message>
    <message>
        <source>Older peer connected</source>
        <translation>Älterer Teilnehmer verbunden</translation>
    </message>
    <message>
        <source>Peer %1 is on an older build (pre-%2).

They will not see chat messages, Show Mode locks, or version warnings on their side. Their local edits won&apos;t reach the rest of the session if you&apos;re in Show Mode.

Consider asking them to update and reconnect.</source>
        <translation>Teilnehmer %1 hat eine ältere Version (vor %2).

Er sieht auf seiner Seite keine Chatnachrichten, Sperren des Präsentationsmodus oder Versionswarnungen. Seine lokalen Änderungen erreichen den Rest der Sitzung nicht, wenn du im Präsentationsmodus bist.

Bitte ihn am besten, zu aktualisieren und sich neu zu verbinden.</translation>
    </message>
    <message>
        <source>Peer %1 is on v%2 — you are on v%3. Some features may behave differently between the two builds.</source>
        <translation>Teilnehmer %1 hat v%2 — du hast v%3. Einige Funktionen verhalten sich zwischen den beiden Versionen möglicherweise unterschiedlich.</translation>
    </message>
    <message>
        <source>Host is on v%1 — you are on v%2. Some features may behave differently between the two builds.</source>
        <translation>Der Host hat v%1 — du hast v%2. Einige Funktionen verhalten sich zwischen den beiden Versionen möglicherweise unterschiedlich.</translation>
    </message>
    <message>
        <source>Host is on an older build</source>
        <translation>Der Host hat eine ältere Version</translation>
    </message>
    <message>
        <source>Host is on an older build (pre-%1).

Chat and Show Mode features won&apos;t work — they also can&apos;t see any warnings on their side.

Ask them to update and rejoin to get the full experience.</source>
        <translation>Der Host hat eine ältere Version (vor %1).

Chat und Präsentationsmodus funktionieren nicht — er sieht auf seiner Seite auch keine Warnungen.

Bitte ihn, zu aktualisieren und erneut beizutreten, um den vollen Funktionsumfang zu erhalten.</translation>
    </message>
    <message>
        <source>Switch to Edit mode</source>
        <translation>Zum Bearbeitungsmodus wechseln</translation>
    </message>
    <message>
        <source>Switch to Show mode</source>
        <translation>Zum Präsentationsmodus wechseln</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Beenden</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Rückgängig</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Wiederholen</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Alles auswählen</translation>
    </message>
    <message>
        <source>Select all visible events</source>
        <translation>Alle sichtbaren Ereignisse auswählen</translation>
    </message>
    <message>
        <source>Select all events from channel...</source>
        <translation>Alle Ereignisse aus Kanal auswählen...</translation>
    </message>
    <message>
        <source>Select all events from track...</source>
        <translation>Alle Ereignisse aus Spur auswählen...</translation>
    </message>
    <message>
        <source>Navigate selection up</source>
        <translation>Auswahl nach oben bewegen</translation>
    </message>
    <message>
        <source>Navigate selection down</source>
        <translation>Auswahl nach unten bewegen</translation>
    </message>
    <message>
        <source>Navigate selection left</source>
        <translation>Auswahl nach links bewegen</translation>
    </message>
    <message>
        <source>Navigate selection right</source>
        <translation>Auswahl nach rechts bewegen</translation>
    </message>
    <message>
        <source>Copy events</source>
        <translation>Ereignisse kopieren</translation>
    </message>
    <message>
        <source>Paste events</source>
        <translation>Ereignisse einfügen</translation>
    </message>
    <message>
        <source>Paste events at cursor position</source>
        <translation>Ereignisse an der Cursorposition einfügen</translation>
    </message>
    <message>
        <source>Paste to track...</source>
        <translation>In Spur einfügen...</translation>
    </message>
    <message>
        <source>Paste to channel...</source>
        <translation>In Kanal einfügen...</translation>
    </message>
    <message>
        <source>Paste options...</source>
        <translation>Einfügeoptionen...</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Kanal beibehalten</translation>
    </message>
    <message>
        <source>Paste Special...</source>
        <translation>Inhalte einfügen...</translation>
    </message>
    <message>
        <source>Choose how to map cross-instance clipboard tracks/channels</source>
        <translation>Wählen, wie Spuren/Kanäle aus der Zwischenablage einer anderen Instanz zugeordnet werden</translation>
    </message>
    <message>
        <source>Ask MidiPilot...</source>
        <translation>MidiPilot fragen...</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Einstellungen</translation>
    </message>
    <message>
        <source>Current tool...</source>
        <translation>Aktuelles Werkzeug...</translation>
    </message>
    <message>
        <source>Tweak...</source>
        <translation>Feinjustieren...</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>Zeit</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation>Startzeit</translation>
    </message>
    <message>
        <source>End time</source>
        <translation>Endzeit</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Note</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Wert</translation>
    </message>
    <message>
        <source>Small decrease</source>
        <translation>Kleine Verringerung</translation>
    </message>
    <message>
        <source>Small increase</source>
        <translation>Kleine Erhöhung</translation>
    </message>
    <message>
        <source>Medium decrease</source>
        <translation>Mittlere Verringerung</translation>
    </message>
    <message>
        <source>Medium increase</source>
        <translation>Mittlere Erhöhung</translation>
    </message>
    <message>
        <source>Large decrease</source>
        <translation>Große Verringerung</translation>
    </message>
    <message>
        <source>Large increase</source>
        <translation>Große Erhöhung</translation>
    </message>
    <message>
        <source>Note Duration...</source>
        <translation>Notendauer...</translation>
    </message>
    <message>
        <source>Drag Mode</source>
        <translation>Ziehmodus</translation>
    </message>
    <message>
        <source>Whole Note (1/1)</source>
        <translation>Ganze Note (1/1)</translation>
    </message>
    <message>
        <source>Half Note (1/2)</source>
        <translation>Halbe Note (1/2)</translation>
    </message>
    <message>
        <source>Quarter Note (1/4)</source>
        <translation>Viertelnote (1/4)</translation>
    </message>
    <message>
        <source>8th Note (1/8)</source>
        <translation>Achtelnote (1/8)</translation>
    </message>
    <message>
        <source>16th Note (1/16)</source>
        <translation>Sechzehntelnote (1/16)</translation>
    </message>
    <message>
        <source>32nd Note (1/32)</source>
        <translation>Zweiunddreißigstelnote (1/32)</translation>
    </message>
    <message>
        <source>64th Note (1/64)</source>
        <translation>Vierundsechzigstelnote (1/64)</translation>
    </message>
    <message>
        <source>Triplet (1/3)</source>
        <translation>Triole (1/3)</translation>
    </message>
    <message>
        <source>Quintuplet (1/5)</source>
        <translation>Quintole (1/5)</translation>
    </message>
    <message>
        <source>Sextuplet (1/6)</source>
        <translation>Sextole (1/6)</translation>
    </message>
    <message>
        <source>Septuplet (1/7)</source>
        <translation>Septole (1/7)</translation>
    </message>
    <message>
        <source>Nonuplet (1/9)</source>
        <translation>Nonole (1/9)</translation>
    </message>
    <message>
        <source>8th Triplet (1/12)</source>
        <translation>Achteltriole (1/12)</translation>
    </message>
    <message>
        <source>16th Triplet (1/24)</source>
        <translation>Sechzehnteltriole (1/24)</translation>
    </message>
    <message>
        <source>32nd Triplet (1/48)</source>
        <translation>Zweiunddreißigsteltriole (1/48)</translation>
    </message>
    <message>
        <source>Remove events</source>
        <translation>Ereignisse entfernen</translation>
    </message>
    <message>
        <source>Remove selected events</source>
        <translation>Ausgewählte Ereignisse entfernen</translation>
    </message>
    <message>
        <source>Equalize selection</source>
        <translation>Auswahl angleichen</translation>
    </message>
    <message>
        <source>Glue notes (same channel)</source>
        <translation>Noten verbinden (gleicher Kanal)</translation>
    </message>
    <message>
        <source>Glue notes (all channels)</source>
        <translation>Noten verbinden (alle Kanäle)</translation>
    </message>
    <message>
        <source>Delete overlaps</source>
        <translation>Überlappungen löschen</translation>
    </message>
    <message>
        <source>Strum selection</source>
        <translation>Auswahl strummen</translation>
    </message>
    <message>
        <source>Check FFXIV Playability...</source>
        <translation>FFXIV-Spielbarkeit prüfen...</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load...</source>
        <translation>Auto-Fit Stimmenauslastung...</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer...</source>
        <translation>FFXIV-SoundFont-Equalizer...</translation>
    </message>
    <message>
        <source>Lyrics...</source>
        <translation>Liedtext...</translation>
    </message>
    <message>
        <source>Import Lyrics (SRT)...</source>
        <translation>Liedtext importieren (SRT)...</translation>
    </message>
    <message>
        <source>Import Lyrics (Text)...</source>
        <translation>Liedtext importieren (Text)...</translation>
    </message>
    <message>
        <source>Sync Lyrics (Tap-to-Sync)...</source>
        <translation>Liedtext synchronisieren (Tap-to-Sync)...</translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)...</source>
        <translation>Liedtext importieren (LRC)...</translation>
    </message>
    <message>
        <source>Export Lyrics (SRT)...</source>
        <translation>Liedtext exportieren (SRT)...</translation>
    </message>
    <message>
        <source>Export Lyrics (LRC)...</source>
        <translation>Liedtext exportieren (LRC)...</translation>
    </message>
    <message>
        <source>Embed Lyrics in MIDI</source>
        <translation>Liedtext in MIDI einbetten</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Gesamten Liedtext löschen</translation>
    </message>
    <message>
        <source>Tempo Tools</source>
        <translation>Tempo-Werkzeuge</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Tempo umrechnen, Dauer beibehalten...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Tempokarte ausdünnen...</translation>
    </message>
    <message>
        <source>Quantify selection</source>
        <translation>Auswahl quantisieren</translation>
    </message>
    <message>
        <source>Quantization fractions...</source>
        <translation>Quantisierungsbruchteile...</translation>
    </message>
    <message>
        <source>Regular Notes</source>
        <translation>Reguläre Noten</translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Ganze Note</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Halbe Note</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Viertelnote</translation>
    </message>
    <message>
        <source>32nd note</source>
        <translation>Zweiunddreißigstelnote</translation>
    </message>
    <message>
        <source>Triplets</source>
        <translation>Triolen</translation>
    </message>
    <message>
        <source>Whole note triplets</source>
        <translation>Ganze-Noten-Triolen</translation>
    </message>
    <message>
        <source>Half note triplets</source>
        <translation>Halbe-Noten-Triolen</translation>
    </message>
    <message>
        <source>Quarter note triplets</source>
        <translation>Viertelnoten-Triolen</translation>
    </message>
    <message>
        <source>8th note triplets</source>
        <translation>Achtelnoten-Triolen</translation>
    </message>
    <message>
        <source>16th note triplets</source>
        <translation>Sechzehntelnoten-Triolen</translation>
    </message>
    <message>
        <source>32nd note triplets</source>
        <translation>Zweiunddreißigstelnoten-Triolen</translation>
    </message>
    <message>
        <source>Other Tuplets</source>
        <translation>Weitere Tuplets</translation>
    </message>
    <message>
        <source>Quintuplets</source>
        <translation>Quintolen</translation>
    </message>
    <message>
        <source>Quarter quintuplets</source>
        <translation>Viertel-Quintolen</translation>
    </message>
    <message>
        <source>8th quintuplets</source>
        <translation>Achtel-Quintolen</translation>
    </message>
    <message>
        <source>16th quintuplets</source>
        <translation>Sechzehntel-Quintolen</translation>
    </message>
    <message>
        <source>Sextuplets</source>
        <translation>Sextolen</translation>
    </message>
    <message>
        <source>Quarter sextuplets</source>
        <translation>Viertel-Sextolen</translation>
    </message>
    <message>
        <source>8th sextuplets</source>
        <translation>Achtel-Sextolen</translation>
    </message>
    <message>
        <source>Dotted Notes</source>
        <translation>Punktierte Noten</translation>
    </message>
    <message>
        <source>Dotted quarter notes</source>
        <translation>Punktierte Viertelnoten</translation>
    </message>
    <message>
        <source>Dotted 8th notes</source>
        <translation>Punktierte Achtelnoten</translation>
    </message>
    <message>
        <source>Quantify tuplet</source>
        <translation>Tuplet quantisieren</translation>
    </message>
    <message>
        <source>Repeat tuplet quantization</source>
        <translation>Tuplet-Quantisierung wiederholen</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Auswahl transponieren</translation>
    </message>
    <message>
        <source>Transpose octave up</source>
        <translation>Oktave nach oben transponieren</translation>
    </message>
    <message>
        <source>Transpose octave down</source>
        <translation>Oktave nach unten transponieren</translation>
    </message>
    <message>
        <source>Remove events from channel...</source>
        <translation>Ereignisse aus Kanal entfernen...</translation>
    </message>
    <message>
        <source>Move events to channel...</source>
        <translation>Ereignisse in Kanal verschieben...</translation>
    </message>
    <message>
        <source>Move events to track...</source>
        <translation>Ereignisse in Spur verschieben...</translation>
    </message>
    <message>
        <source>Copy events to channel...</source>
        <translation>Ereignisse in Kanal kopieren...</translation>
    </message>
    <message>
        <source>Copy events to track...</source>
        <translation>Ereignisse in Spur kopieren...</translation>
    </message>
    <message>
        <source>Set file duration</source>
        <translation>Dateidauer festlegen</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Magnet</translation>
    </message>
    <message>
        <source>Zoom...</source>
        <translation>Zoom...</translation>
    </message>
    <message>
        <source>Horizontal out</source>
        <translation>Horizontal verkleinern</translation>
    </message>
    <message>
        <source>Horizontal in</source>
        <translation>Horizontal vergrößern</translation>
    </message>
    <message>
        <source>Vertical out</source>
        <translation>Vertikal verkleinern</translation>
    </message>
    <message>
        <source>Vertical in</source>
        <translation>Vertikal vergrößern</translation>
    </message>
    <message>
        <source>Restore default zoom</source>
        <translation>Standardzoom wiederherstellen</translation>
    </message>
    <message>
        <source>Zoom to fit</source>
        <translation>Einpassen</translation>
    </message>
    <message>
        <source>Reset view</source>
        <translation>Ansicht zurücksetzen</translation>
    </message>
    <message>
        <source>Reset zoom, scroll position, and cursor to defaults</source>
        <translation>Zoom, Scrollposition und Cursor auf die Standardwerte zurücksetzen</translation>
    </message>
    <message>
        <source>Compare View (side by side)</source>
        <translation>Vergleichsansicht (nebeneinander)</translation>
    </message>
    <message>
        <source>Show another open document next to the editor for comparison</source>
        <translation>Ein anderes geöffnetes Dokument zum Vergleich neben dem Editor anzeigen</translation>
    </message>
    <message>
        <source>Show the Song Plan tab: a whole song from a description</source>
        <translation>Den Tab Song Plan anzeigen: ein ganzer Song aus einer Beschreibung</translation>
    </message>
    <message>
        <source>Show the MidiCreator tab: continue, compose and re-pitch with MIDI models</source>
        <translation>Den Tab MidiCreator anzeigen: mit MIDI-Modellen weiterführen, komponieren und neue Tonhöhen vergeben</translation>
    </message>
    <message>
        <source>Show the Transcribe tab: a recording to MIDI on this PC</source>
        <translation>Den Tab Transcribe anzeigen: eine Aufnahme auf diesem PC in MIDI umwandeln</translation>
    </message>
    <message>
        <source>Show the Monitor tab: processor, memory and graphics card, and what local models use</source>
        <translation>Den Tab Monitor anzeigen: Prozessor, Arbeitsspeicher und Grafikkarte sowie das, was lokale Modelle belegen</translation>
    </message>
    <message>
        <source>Lyric Timeline</source>
        <translation>Liedtext-Zeitleiste</translation>
    </message>
    <message>
        <source>Toggle Lyric Timeline panel (Ctrl+L)</source>
        <translation>Liedtext-Zeitleiste ein-/ausblenden (Strg+L)</translation>
    </message>
    <message>
        <source>Show FFXIV Voice Lane</source>
        <translation>FFXIV-Stimmenleiste anzeigen</translation>
    </message>
    <message>
        <source>Always show the voice-load graph beneath the piano roll.
Plots the simultaneous voice count vs the FFXIV 16-voice ceiling.</source>
        <translation>Das Stimmenauslastungs-Diagramm immer unter der Pianorolle anzeigen.
Zeichnet die Anzahl gleichzeitiger Stimmen gegen die FFXIV-Grenze von 16 Stimmen.</translation>
    </message>
    <message>
        <source>Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode</source>
        <translation>FFXIV-Stimmenleiste automatisch mit dem FFXIV-SoundFont-Modus anzeigen</translation>
    </message>
    <message>
        <source>When enabled, the FFXIV Voice Lane appears automatically while
FFXIV SoundFont Mode is on and hides again when you turn it off.
Independent of the explicit &quot;Show FFXIV Voice Lane&quot; toggle above.</source>
        <translation>Wenn aktiviert, erscheint die FFXIV-Stimmenleiste automatisch, solange
der FFXIV-SoundFont-Modus an ist, und verschwindet wieder, wenn du ihn ausschaltest.
Unabhängig vom ausdrücklichen Schalter „FFXIV-Stimmenleiste anzeigen“ oben.</translation>
    </message>
    <message>
        <source>Colors...</source>
        <translation>Farben...</translation>
    </message>
    <message>
        <source>From channels</source>
        <translation>Nach Kanälen</translation>
    </message>
    <message>
        <source>From tracks</source>
        <translation>Nach Spuren</translation>
    </message>
    <message>
        <source>Raster...</source>
        <translation>Raster...</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Aus</translation>
    </message>
    <message>
        <source>16th sextuplets</source>
        <translation>Sechzehntel-Sextolen</translation>
    </message>
    <message>
        <source>Septuplets</source>
        <translation>Septolen</translation>
    </message>
    <message>
        <source>Quarter septuplets</source>
        <translation>Viertel-Septolen</translation>
    </message>
    <message>
        <source>8th septuplets</source>
        <translation>Achtel-Septolen</translation>
    </message>
    <message>
        <source>16th septuplets</source>
        <translation>Sechzehntel-Septolen</translation>
    </message>
    <message>
        <source>Dotted half notes</source>
        <translation>Punktierte halbe Noten</translation>
    </message>
    <message>
        <source>Double dotted quarters</source>
        <translation>Doppelt punktierte Viertelnoten</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Abspielen</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pause</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Aufnehmen</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Back to begin</source>
        <translation>Zurück zum Anfang</translation>
    </message>
    <message>
        <source>Previous measure</source>
        <translation>Vorheriger Takt</translation>
    </message>
    <message>
        <source>Next measure</source>
        <translation>Nächster Takt</translation>
    </message>
    <message>
        <source>Previous marker</source>
        <translation>Vorheriger Marker</translation>
    </message>
    <message>
        <source>Next marker</source>
        <translation>Nächster Marker</translation>
    </message>
    <message>
        <source>Playback speed...</source>
        <translation>Wiedergabegeschwindigkeit...</translation>
    </message>
    <message>
        <source>Lock screen while playing</source>
        <translation>Ansicht während der Wiedergabe fixieren</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Metronom</translation>
    </message>
    <message>
        <source>Piano emulation</source>
        <translation>Klavieremulation</translation>
    </message>
    <message>
        <source>Connect Midi In/Out</source>
        <translation>MIDI-Ein-/Ausgang verbinden</translation>
    </message>
    <message>
        <source>Midi panic</source>
        <translation>MIDI-Panic</translation>
    </message>
    <message>
        <source>About MidiEditor</source>
        <translation>Über MidiEditor</translation>
    </message>
    <message>
        <source>Manual</source>
        <translation>Handbuch</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>Nach Updates suchen</translation>
    </message>
    <message>
        <source>WebRTC STUN Test (debug)</source>
        <translation>WebRTC-STUN-Test (Debug)</translation>
    </message>
    <message>
        <source>WebRTC STUN Test</source>
        <translation>WebRTC-STUN-Test</translation>
    </message>
    <message>
        <source>ICE gathering started. Watch the log for &apos;midieditor.collab.rtc.smoke&apos; entries — a candidate with &apos;typ srflx&apos; confirms STUN works.</source>
        <translation>ICE-Sammlung gestartet. Achte im Log auf Einträge von &apos;midieditor.collab.rtc.smoke&apos; — ein Kandidat mit &apos;typ srflx&apos; bestätigt, dass STUN funktioniert.</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test (debug)</source>
        <translation>WebRTC-Loopback-Test (Debug)</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test</source>
        <translation>WebRTC-Loopback-Test</translation>
    </message>
    <message>
        <source>Two in-process transports started. Watch the log — look for &apos;ROUND-TRIP COMPLETE&apos; confirming framed messages flow bidirectionally over DTLS.</source>
        <translation>Zwei prozessinterne Transporte wurden gestartet. Achte auf das Log — suche nach &apos;ROUND-TRIP COMPLETE&apos;, das bestätigt, dass gerahmte Nachrichten über DTLS in beide Richtungen fließen.</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Automatisches Update</translation>
    </message>
    <message>
        <source>No downloadable ZIP found in this release.
Opening the release page instead.</source>
        <translation>In dieser Version wurde keine herunterladbare ZIP-Datei gefunden.
Stattdessen wird die Release-Seite geöffnet.</translation>
    </message>
    <message>
        <source>Update Scheduled</source>
        <translation>Update geplant</translation>
    </message>
    <message>
        <source>The update will be applied when you close the application.</source>
        <translation>Das Update wird angewendet, wenn du die Anwendung schließt.</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Download fehlgeschlagen</translation>
    </message>
    <message>
        <source>Update Check</source>
        <translation>Update-Prüfung</translation>
    </message>
    <message>
        <source>You are using the latest version.</source>
        <translation>Du verwendest die neueste Version.</translation>
    </message>
    <message>
        <source>Update Check Failed</source>
        <translation>Update-Prüfung fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not check for updates: %1</source>
        <translation>Die Suche nach Updates ist fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Einfügen</translation>
    </message>
    <message>
        <source>Thin Tempo Map</source>
        <translation>Tempokarte ausdünnen</translation>
    </message>
    <message>
        <source>This file&apos;s tempo map already holds a single event - there is nothing to thin.</source>
        <translation>Die Tempokarte dieser Datei enthält nur ein Ereignis - es gibt nichts auszudünnen.</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far any point of the piece may end up from where it was when the file was opened. Smaller keeps more tempo events, larger keeps fewer.</source>
        <translation>Wie weit ein beliebiger Punkt des Stücks von seiner Position beim Öffnen der Datei abweichen darf. Kleiner behält mehr Tempoereignisse, größer weniger.</translation>
    </message>
    <message>
        <source>Allowed timing shift:</source>
        <translation>Erlaubte Zeitabweichung:</translation>
    </message>
    <message>
        <source>Nothing to remove at this setting - every tempo event is carrying part of the timing.</source>
        <translation>Bei dieser Einstellung gibt es nichts zu entfernen - jedes Tempoereignis trägt einen Teil des Timings.</translation>
    </message>
    <message>
        <source>Tempo map unchanged - every event carries part of the timing.</source>
        <translation>Tempokarte unverändert - jedes Ereignis trägt einen Teil des Timings.</translation>
    </message>
    <message>
        <source>Quantify events</source>
        <translation>Ereignisse quantisieren</translation>
    </message>
    <message>
        <source>Undo %1 | ~%2 MB</source>
        <translation>Rückgängig %1 | ~%2 MB</translation>
    </message>
    <message>
        <source>Import Lyrics</source>
        <translation>Liedtext importieren</translation>
    </message>
    <message>
        <source>Import SRT Lyrics</source>
        <translation>SRT-Liedtext importieren</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt);;All Files (*)</source>
        <translation>SRT-Untertiteldateien (*.srt);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Sync Lyrics</source>
        <translation>Liedtext synchronisieren</translation>
    </message>
    <message>
        <source>No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text).</source>
        <translation>Kein Liedtext zum Synchronisieren. Importiere zuerst Liedtext mit „Liedtext importieren (SRT)“ oder „Liedtext importieren (Text)“.</translation>
    </message>
    <message>
        <source>Export Lyrics</source>
        <translation>Liedtext exportieren</translation>
    </message>
    <message>
        <source>No lyrics to export.</source>
        <translation>Kein Liedtext zum Exportieren.</translation>
    </message>
    <message>
        <source>Export SRT Lyrics</source>
        <translation>SRT-Liedtext exportieren</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt)</source>
        <translation>SRT-Untertiteldateien (*.srt)</translation>
    </message>
    <message>
        <source>Failed to export lyrics to SRT file.</source>
        <translation>Der Liedtext konnte nicht in die SRT-Datei exportiert werden.</translation>
    </message>
    <message>
        <source>Import LRC Lyrics</source>
        <translation>LRC-Liedtext importieren</translation>
    </message>
    <message>
        <source>LRC Lyric Files (*.lrc)</source>
        <translation>LRC-Liedtextdateien (*.lrc)</translation>
    </message>
    <message>
        <source>No lyrics found in the LRC file.</source>
        <translation>In der LRC-Datei wurde kein Liedtext gefunden.</translation>
    </message>
    <message>
        <source>Export LRC Lyrics</source>
        <translation>LRC-Liedtext exportieren</translation>
    </message>
    <message>
        <source>Failed to export lyrics to LRC file.</source>
        <translation>Der Liedtext konnte nicht in die LRC-Datei exportiert werden.</translation>
    </message>
    <message>
        <source>Export MusicXML</source>
        <translation>MusicXML exportieren</translation>
    </message>
    <message>
        <source>Nothing to export — this file has no notes.</source>
        <translation>Nichts zu exportieren — diese Datei hat keine Noten.</translation>
    </message>
    <message>
        <source>MusicXML (*.musicxml)</source>
        <translation>MusicXML (*.musicxml)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>Schreiben nicht möglich in:
%1</translation>
    </message>
    <message>
        <source>Embed Lyrics</source>
        <translation>Liedtext einbetten</translation>
    </message>
    <message>
        <source>No lyrics to embed.</source>
        <translation>Kein Liedtext zum Einbetten.</translation>
    </message>
    <message>
        <source>Clear Lyrics</source>
        <translation>Liedtext löschen</translation>
    </message>
    <message>
        <source>No lyrics to clear.</source>
        <translation>Kein Liedtext zum Löschen.</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Export fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not prepare MIDI data for export.</source>
        <translation>Die MIDI-Daten konnten nicht für den Export vorbereitet werden.</translation>
    </message>
    <message>
        <source>Exporting audio...</source>
        <translation>Audio wird exportiert...</translation>
    </message>
    <message>
        <source>Encoding MP3...</source>
        <translation>MP3 wird kodiert...</translation>
    </message>
    <message>
        <source>Exporting SID audio...</source>
        <translation>SID-Audio wird exportiert...</translation>
    </message>
    <message>
        <source>Export Complete</source>
        <translation>Export abgeschlossen</translation>
    </message>
    <message>
        <source>Audio exported successfully to:
%1</source>
        <translation>Audio erfolgreich exportiert nach:
%1</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Öffnen</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <translation>Ordner öffnen</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>Failed to export audio to:
%1

Check that SoundFonts are loaded and the output path is writable.</source>
        <translation>Audio konnte nicht exportiert werden nach:
%1

Prüfe, ob SoundFonts geladen sind und der Ausgabepfad beschreibbar ist.</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message numerus="yes">
        <source>%n pending review</source>
        <comment>live session status: hunks waiting for review</comment>
        <translation>
            <numerusform>%n zur Prüfung ausstehend</numerusform>
            <numerusform>%n zur Prüfung ausstehend</numerusform>
        </translation>
    </message>
    <message>
        <source>🎩 PRESENTING</source>
        <translation>🎩 PRÄSENTIERT</translation>
    </message>
    <message>
        <source>👀 Watching %1</source>
        <translation>👀 Sieht %1 zu</translation>
    </message>
    <message>
        <source>%1  •  %2</source>
        <comment>live session status: two parts of the label</comment>
        <translation>%1  •  %2</translation>
    </message>
    <message numerus="yes">
        <source>%1: hosting (%2) — %n peer(s)</source>
        <translation>
            <numerusform>%1: Host (%2) — %n Teilnehmer</numerusform>
            <numerusform>%1: Host (%2) — %n Teilnehmer</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only the first of the %n files opens.</source>
        <translation>
            <numerusform>Nur die erste von %n Datei wird geöffnet.</numerusform>
            <numerusform>Nur die erste der %n Dateien wird geöffnet.</numerusform>
        </translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files, and recordings for Transcribe.</source>
        <translation>Der Editor öffnet MIDI-Dateien (.mid, .midi, .kar), Guitar-Pro-, MusicXML-, MuseScore-, MML- und SID-Dateien sowie Aufnahmen für Transcribe.</translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files.</source>
        <translation>Der Editor öffnet MIDI-Dateien (.mid, .midi, .kar), Guitar-Pro-, MusicXML-, MuseScore-, MML- und SID-Dateien.</translation>
    </message>
    <message>
        <source>%1 v%2 - Untitled Document[*]</source>
        <translation>%1 v%2 - Unbenanntes Dokument[*]</translation>
    </message>
    <message>
        <source>The file [%1] does not exist!</source>
        <translation>Die Datei [%1] existiert nicht!</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Track name (Track %1)</source>
        <translation>Spurname (Spur %1)</translation>
    </message>
    <message>
        <source>Split %1 into %2 (%3 moved)</source>
        <comment>split channels: channels, tracks, events</comment>
        <translation>%1 auf %2 aufgeteilt (%3 verschoben)</translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n Kanal</numerusform>
            <numerusform>%n Kanäle</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n Spur</numerusform>
            <numerusform>%n Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n Ereignis</numerusform>
            <numerusform>%n Ereignisse</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n percussion track(s)</source>
        <comment>FFXIV drum split: created ...</comment>
        <translation>
            <numerusform>%n Percussion-Spur</numerusform>
            <numerusform>%n Percussion-Spuren</numerusform>
        </translation>
    </message>
    <message>
        <source>FFXIV drum split: created %1</source>
        <translation>FFXIV-Schlagzeugaufteilung: %1 erstellt</translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, moved %n overlapping note(s)</source>
        <translation>
            <numerusform>FFXIV-Schlagzeugaufteilung: %1 erstellt, %n überlappende Note verschoben</numerusform>
            <numerusform>FFXIV-Schlagzeugaufteilung: %1 erstellt, %n überlappende Noten verschoben</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, removed %n overlapping note(s)</source>
        <translation>
            <numerusform>FFXIV-Schlagzeugaufteilung: %1 erstellt, %n überlappende Note entfernt</numerusform>
            <numerusform>FFXIV-Schlagzeugaufteilung: %1 erstellt, %n überlappende Noten entfernt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Raw peak %1/16 voices in %n overflow range(s) - more notes sound at once than the game mixes; Auto-Fit can thin them</source>
        <translation>
            <numerusform>Roher Spitzenwert: %1/16 Stimmen in %n Überlaufbereich - mehr Noten klingen gleichzeitig, als das Spiel mischt; Auto-Fit kann sie ausdünnen</numerusform>
            <numerusform>Roher Spitzenwert: %1/16 Stimmen in %n Überlaufbereichen - mehr Noten klingen gleichzeitig, als das Spiel mischt; Auto-Fit kann sie ausdünnen</numerusform>
        </translation>
    </message>
    <message>
        <source>Channel %1: %2 notes/sec around tick %3 (cap %4) - the game drops notes above the rate; Auto-Fit&apos;s density thinning helps</source>
        <translation>Kanal %1: %2 Noten/s um Tick %3 (Grenze %4) - das Spiel verwirft Noten oberhalb dieser Rate; die Dichte-Ausdünnung von Auto-Fit hilft</translation>
    </message>
    <message numerus="yes">
        <source>Spread %n event(s)</source>
        <translation>
            <numerusform>%n Ereignis spreizen</numerusform>
            <numerusform>%n Ereignisse spreizen</numerusform>
        </translation>
    </message>
    <message>
        <source>Note: %1</source>
        <translation>Hinweis: %1</translation>
    </message>
    <message numerus="yes">
        <source>Stripped hunk data from %n commit(s).</source>
        <translation>
            <numerusform>Hunk-Daten aus %n Commit entfernt.</numerusform>
            <numerusform>Hunk-Daten aus %n Commits entfernt.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>%1tel-Note</translation>
    </message>
    <message>
        <source>Toggle MidiPilot AI assistant panel (%1)</source>
        <translation>MidiPilot-KI-Assistent ein-/ausblenden (%1)</translation>
    </message>
    <message>
        <source>Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, Transcribe and Monitor tabs (%1)</source>
        <translation>MidiPilot-Dock ein-/ausblenden - der KI-Chat und die Tabs Song Plan, MidiCreator, Transcribe und Monitor (%1)</translation>
    </message>
    <message numerus="yes">
        <source>Would keep &lt;b&gt;%1&lt;/b&gt; of %Ln event(s) (removing %2). Largest timing shift anywhere in the piece: %L3 ms, end of the file: %L4 ms.</source>
        <translation>
            <numerusform>Würde &lt;b&gt;%1&lt;/b&gt; von %Ln Ereignis behalten (%2 werden entfernt). Größte Zeitabweichung im gesamten Stück: %L3 ms, am Dateiende: %L4 ms.</numerusform>
            <numerusform>Würde &lt;b&gt;%1&lt;/b&gt; von %Ln Ereignissen behalten (%2 werden entfernt). Größte Zeitabweichung im gesamten Stück: %L3 ms, am Dateiende: %L4 ms.</numerusform>
        </translation>
    </message>
    <message>
        <source>This tempo map has already been thinned in this session and sits %L1 ms away from the file as opened - the figures above count from there, not from now.</source>
        <translation>Diese Tempokarte wurde bereits ausgedünnt und weicht um %L1 ms von der beim Öffnen vorliegenden Datei ab - die obigen Werte zählen von dort aus, nicht von jetzt.</translation>
    </message>
    <message>
        <source>The piece is already further away than %L1 ms and the earlier thinning cannot be taken back from here - undo it first if the timing has to stay closer than that.</source>
        <translation>Das Stück weicht bereits um mehr als %L1 ms ab, und das frühere Ausdünnen lässt sich von hier aus nicht zurücknehmen - mache es zuerst rückgängig, wenn das Timing näher am Original bleiben muss.</translation>
    </message>
    <message numerus="yes">
        <source>Tempo map thinned: %1 -&gt; %Ln event(s), largest timing shift %L2 ms from the file as opened.</source>
        <translation>
            <numerusform>Tempokarte ausgedünnt: %1 -&gt; %Ln Ereignis, größte Zeitabweichung %L2 ms gegenüber der beim Öffnen vorliegenden Datei.</numerusform>
            <numerusform>Tempokarte ausgedünnt: %1 -&gt; %Ln Ereignisse, größte Zeitabweichung %L2 ms gegenüber der beim Öffnen vorliegenden Datei.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from SRT file.</source>
        <translation>
            <numerusform>%n Textblock aus SRT-Datei importiert.</numerusform>
            <numerusform>%n Textblöcke aus SRT-Datei importiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric phrase(s).</source>
        <translation>
            <numerusform>%n Liedtext-Phrase importiert.</numerusform>
            <numerusform>%n Liedtext-Phrasen importiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to SRT file.</source>
        <translation>
            <numerusform>%n Textblock in SRT-Datei exportiert.</numerusform>
            <numerusform>%n Textblöcke in SRT-Datei exportiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from LRC file.</source>
        <translation>
            <numerusform>%n Textblock aus LRC-Datei importiert.</numerusform>
            <numerusform>%n Textblöcke aus LRC-Datei importiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to LRC file.</source>
        <translation>
            <numerusform>%n Textblock in LRC-Datei exportiert.</numerusform>
            <numerusform>%n Textblöcke in LRC-Datei exportiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n part(s) to MusicXML: %1</source>
        <translation>
            <numerusform>%n Stimme nach MusicXML exportiert: %1</numerusform>
            <numerusform>%n Stimmen nach MusicXML exportiert: %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Embedded %n lyric event(s) into the MIDI file.</source>
        <translation>
            <numerusform>%n Liedtext-Ereignis in die MIDI-Datei eingebettet.</numerusform>
            <numerusform>%n Liedtext-Ereignisse in die MIDI-Datei eingebettet.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Are you sure you want to remove all %n lyric block(s)?
This action can be undone with Ctrl+Z.</source>
        <translation>
            <numerusform>Möchtest du wirklich %n Textblock entfernen?
Das lässt sich mit Strg+Z rückgängig machen.</numerusform>
            <numerusform>Möchtest du wirklich alle %n Textblöcke entfernen?
Das lässt sich mit Strg+Z rückgängig machen.</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove all events from channel %1</source>
        <translation>Alle Ereignisse aus Kanal %1 entfernen</translation>
    </message>
    <message>
        <source>Move selected events to channel %1</source>
        <translation>Ausgewählte Ereignisse in Kanal %1 verschieben</translation>
    </message>
    <message>
        <source>Move selected events to track %1</source>
        <translation>Ausgewählte Ereignisse in Spur %1 verschieben</translation>
    </message>
    <message numerus="yes">
        <source>This file&apos;s tempo map holds &lt;b&gt;%Ln&lt;/b&gt; tempo event(s). Thinning keeps the events that carry the timing and drops the rest, so the music stays where it is while the editor and the game have far less to read. The timing shift is counted from the file as it was opened, so running this tool a second time cannot move the music twice.</source>
        <translation>
            <numerusform>Die Tempokarte dieser Datei enthält &lt;b&gt;%Ln&lt;/b&gt; Tempoereignis. Beim Ausdünnen bleiben die Ereignisse erhalten, die das Timing tragen, der Rest wird entfernt - die Musik bleibt also an ihrem Platz, während der Editor und das Spiel deutlich weniger zu lesen haben. Die Zeitabweichung wird ab der beim Öffnen vorliegenden Datei gerechnet, daher kann ein zweiter Durchlauf dieses Werkzeugs die Musik nicht doppelt verschieben.</numerusform>
            <numerusform>Die Tempokarte dieser Datei enthält &lt;b&gt;%Ln&lt;/b&gt; Tempoereignisse. Beim Ausdünnen bleiben die Ereignisse erhalten, die das Timing tragen, der Rest wird entfernt - die Musik bleibt also an ihrem Platz, während der Editor und das Spiel deutlich weniger zu lesen haben. Die Zeitabweichung wird ab der beim Öffnen vorliegenden Datei gerechnet, daher kann ein zweiter Durchlauf dieses Werkzeugs die Musik nicht doppelt verschieben.</numerusform>
        </translation>
    </message>
    <message>
        <source>Monitor</source>
        <comment>tab name: the resource monitor</comment>
        <translation>Monitor</translation>
    </message>
    <message>
        <source>Sync</source>
        <comment>toggle: this view follows the left one</comment>
        <translation>Sync</translation>
    </message>
    <message>
        <source>Split</source>
        <comment>verb: split the editor area</comment>
        <translation>Teilen</translation>
    </message>
    <message>
        <source>Clone</source>
        <comment>verb: duplicate the document into a new tab</comment>
        <translation>Klonen</translation>
    </message>
    <message>
        <source>Thin</source>
        <comment>verb: thin out the tempo map</comment>
        <translation>Ausdünnen</translation>
    </message>
    <message>
        <source>Single mode</source>
        <translation>Einzelmodus</translation>
    </message>
    <message>
        <source>Free-hand mode</source>
        <translation>Freihandmodus</translation>
    </message>
    <message>
        <source>Line mode</source>
        <translation>Linienmodus</translation>
    </message>
    <message>
        <source>Action not yet implemented: %1</source>
        <extracomment>%1 = the identifier of an unknown toolbar action</extracomment>
        <translation>Aktion noch nicht implementiert: %1</translation>
    </message>
    <message>
        <source>● LIVE</source>
        <comment>live session status</comment>
        <translation>● LIVE</translation>
    </message>
    <message>
        <source>● LIVE [%1]</source>
        <comment>live session status; %1 = Local or Online</comment>
        <translation>● LIVE [%1]</translation>
    </message>
    <message>
        <source>Music Files (%1 %2 %3 %4 %5 %6);;MIDI Files (%1);;Guitar Pro Files (%2);;MML Files (%3);;MusicXML Files (%4);;MuseScore Files (%5);;C64 SID Files (%6);;All Files (*)</source>
        <extracomment>the file type list of the Open dialog: names before the brackets, &quot;;;&quot; between the types; %1-%6 = the file patterns</extracomment>
        <translation>Musikdateien (%1 %2 %3 %4 %5 %6);;MIDI-Dateien (%1);;Guitar-Pro-Dateien (%2);;MML-Dateien (%3);;MusicXML-Dateien (%4);;MuseScore-Dateien (%5);;C64-SID-Dateien (%6);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Success</source>
        <comment>Fix X|V Channels result: heading</comment>
        <translation>Erfolg</translation>
    </message>
    <message>
        <source>Mode:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Modus:</translation>
    </message>
    <message>
        <source>Tracks processed:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Verarbeitete Spuren:</translation>
    </message>
    <message>
        <source>Track</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Spur</translation>
    </message>
    <message>
        <source>Instrument</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Instrument</translation>
    </message>
    <message>
        <source>Channel</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Kanal</translation>
    </message>
    <message>
        <source>Program</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Programm</translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; old program change(s)</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; alter Programmwechsel entfernt</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; alte Programmwechsel entfernt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; controller, pitch bend and aftertouch event(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Controller-, Pitch-Bend- oder Aftertouch-Ereignis entfernt - FFXIV ignoriert es</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Controller-, Pitch-Bend- und Aftertouch-Ereignisse entfernt - FFXIV ignoriert sie</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; SysEx message(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; SysEx-Nachricht entfernt - FFXIV ignoriert sie</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; SysEx-Nachrichten entfernt - FFXIV ignoriert sie</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Moved the notes of &lt;b&gt;%n&lt;/b&gt; track(s) off guitar channels:</source>
        <translation>
            <numerusform>Noten von &lt;b&gt;%n&lt;/b&gt; Spur von den Gitarrenkanälen verschoben:</numerusform>
            <numerusform>Noten von &lt;b&gt;%n&lt;/b&gt; Spuren von den Gitarrenkanälen verschoben:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3 (new channel, was CH%4)</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels</extracomment>
        <translation>
            <numerusform>T%1 %2: %n Note &amp;rarr; CH%3 (neuer Kanal, war CH%4)</numerusform>
            <numerusform>T%1 %2: %n Noten &amp;rarr; CH%3 (neuer Kanal, war CH%4)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3</source>
        <translation>
            <numerusform>T%1 %2: %n Note &amp;rarr; CH%3</numerusform>
            <numerusform>T%1 %2: %n Noten &amp;rarr; CH%3</numerusform>
        </translation>
    </message>
    <message>
        <source>No free channel left for these tracks - they still play on a guitar channel:</source>
        <translation>Kein freier Kanal mehr für diese Spuren - sie spielen weiter auf einem Gitarrenkanal:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel</extracomment>
        <translation>
            <numerusform>T%1 %2: %n Note auf CH%3</numerusform>
            <numerusform>T%1 %2: %n Noten auf CH%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted &lt;b&gt;%n&lt;/b&gt; mid-song guitar switch(es)</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Gitarrenwechsel mitten im Song eingefügt</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Gitarrenwechsel mitten im Song eingefügt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Set the velocity of &lt;b&gt;%n&lt;/b&gt; note(s) to 127</source>
        <translation>
            <numerusform>Anschlagstärke von &lt;b&gt;%n&lt;/b&gt; Note auf 127 gesetzt</numerusform>
            <numerusform>Anschlagstärke von &lt;b&gt;%n&lt;/b&gt; Noten auf 127 gesetzt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Renamed &lt;b&gt;%n&lt;/b&gt; track(s):</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Spur umbenannt:</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; Spuren umbenannt:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Program taken from the track name on &lt;b&gt;%n&lt;/b&gt; channel(s):</source>
        <translation>
            <numerusform>Programm auf &lt;b&gt;%n&lt;/b&gt; Kanal aus dem Spurnamen übernommen:</numerusform>
            <numerusform>Programm auf &lt;b&gt;%n&lt;/b&gt; Kanälen aus dem Spurnamen übernommen:</numerusform>
        </translation>
    </message>
    <message>
        <source>T%1 %2 &amp;rarr; CH%3 program %4</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number</extracomment>
        <translation>T%1 %2 &amp;rarr; CH%3 Programm %4</translation>
    </message>
    <message>
        <source>Guitar notes on a channel without a guitar program - no switch was written for them; move them onto a guitar channel:</source>
        <translation>Gitarrennoten auf einem Kanal ohne Gitarrenprogramm - für sie wurde kein Wechsel geschrieben; verschiebe sie auf einen Gitarrenkanal:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3 (%4)</source>
        <translation>
            <numerusform>T%1 %2: %n Note auf CH%3 (%4)</numerusform>
            <numerusform>T%1 %2: %n Noten auf CH%3 (%4)</numerusform>
        </translation>
    </message>
    <message>
        <source>Press Ctrl+Z to undo all changes.</source>
        <translation>Drücke Strg+Z, um alle Änderungen rückgängig zu machen.</translation>
    </message>
    <message>
        <source>Select all events from channel %1</source>
        <translation>Alle Ereignisse aus Kanal %1 auswählen</translation>
    </message>
    <message>
        <source>Select all events from track %1</source>
        <translation>Alle Ereignisse aus Spur %1 auswählen</translation>
    </message>
    <message>
        <source>M:%1 B:%2 | T:%3</source>
        <comment>status bar: measure, beat, tick</comment>
        <translation>T:%1 S:%2 | Tick:%3</translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>status bar: the selected events</comment>
        <translation>
            <numerusform>%n Ereignis</numerusform>
            <numerusform>%n Ereignisse</numerusform>
        </translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)</source>
        <translation>Liedtext importieren (LRC)</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Schlagzeug)</translation>
    </message>
    <message numerus="yes">
        <source>All %n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: every removed message was a reset</extracomment>
        <translation>
            <numerusform>Die %n Nachricht war ein GM/GS/XG-Reset, der bei der Wiedergabe jeden Kanal auf Klavier schaltete</numerusform>
            <numerusform>Alle %n waren GM/GS/XG-Resets, die bei der Wiedergabe jeden Kanal auf Klavier schalteten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: %n of those messages were resets</extracomment>
        <translation>
            <numerusform>%n davon war ein GM/GS/XG-Reset, der bei der Wiedergabe jeden Kanal auf Klavier schaltete</numerusform>
            <numerusform>%n davon waren GM/GS/XG-Resets, die bei der Wiedergabe jeden Kanal auf Klavier schalteten</numerusform>
        </translation>
    </message>
    <message>
        <source>Play / Stop</source>
        <translation>Abspielen / Stopp</translation>
    </message>
    <message>
        <source>%1 cloned %2 into a new tab</source>
        <extracomment>%1 = MidiPilot or the MCP client, %2 = the title of the duplicated document</extracomment>
        <translation>%1 hat %2 in einen neuen Tab geklont</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A peer name that occurs more than once in the list; %1 = the name, %2 = a running number</extracomment>
        <translation>%1 (%2)</translation>
    </message>
</context>
<context>
    <name>MatrixWidget</name>
    <message>
        <source>Control Change</source>
        <translation>Control Change</translation>
    </message>
    <message>
        <source>Tempo Change</source>
        <translation>Tempowechsel</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Taktart</translation>
    </message>
    <message>
        <source>Key Signature</source>
        <translation>Tonart</translation>
    </message>
    <message>
        <source>Program Change</source>
        <translation>Programmwechsel</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>Poly-Aftertouch</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Kanal-Aftertouch</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Text</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>Pitch Bend</translation>
    </message>
    <message>
        <source>System Exclusive</source>
        <translation>System Exclusive</translation>
    </message>
    <message>
        <source>(Unknown)</source>
        <translation>(Unbekannt)</translation>
    </message>
    <message>
        <source>From PR: %1</source>
        <translation>Aus PR: %1</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Tempo umrechnen, Dauer beibehalten...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Tempokarte ausdünnen...</translation>
    </message>
    <message>
        <source>Zoom to Fit</source>
        <translation>Einpassen</translation>
    </message>
    <message>
        <source>Continue from Here with MidiCreator...</source>
        <translation>Mit MidiCreator von hier weiterführen...</translation>
    </message>
    <message>
        <source>Continue from Here with MidiPilot...</source>
        <translation>Mit MidiPilot von hier weiterführen...</translation>
    </message>
    <message>
        <source>Show Pick Window (MidiPilot Creator)</source>
        <translation>Auswahlfenster anzeigen (MidiPilot Creator)</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Unsichere Noten auswählen</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Mit der Aufnahme vergleichen...</translation>
    </message>
    <message>
        <source>Quantize Selection</source>
        <translation>Auswahl quantisieren</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load (selection)...</source>
        <translation>Auto-Fit Stimmenauslastung (Auswahl)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot about the selection</source>
        <translation>MidiPilot zur Auswahl fragen</translation>
    </message>
    <message>
        <source>Continue Selection with MidiCreator...</source>
        <translation>Auswahl mit MidiCreator weiterführen...</translation>
    </message>
    <message>
        <source>Re-pitch Selection with Orpheus...</source>
        <translation>Neue Tonhöhen für die Auswahl mit Orpheus...</translation>
    </message>
    <message>
        <source>Regenerate These Bars with MidiPilot...</source>
        <translation>Diese Takte mit MidiPilot neu erzeugen...</translation>
    </message>
    <message>
        <source>Check Selection Against the Recording...</source>
        <translation>Auswahl mit der Aufnahme vergleichen...</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Kopieren</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transponieren...</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Oktave nach oben transponieren</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Oktave nach unten transponieren</translation>
    </message>
    <message>
        <source>Move to Track</source>
        <translation>In Spur verschieben</translation>
    </message>
    <message>
        <source>Move to Channel</source>
        <translation>In Kanal verschieben</translation>
    </message>
    <message>
        <source>Copy to Track</source>
        <translation>In Spur kopieren</translation>
    </message>
    <message>
        <source>Copy to Channel</source>
        <translation>In Kanal kopieren</translation>
    </message>
    <message>
        <source>Scale Selection...</source>
        <translation>Auswahl skalieren...</translation>
    </message>
    <message>
        <source>Export Selection as Audio...</source>
        <translation>Auswahl als Audio exportieren...</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Takt %1</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Schlagzeug)</translation>
    </message>
</context>
<context>
    <name>McpToggleWidget</name>
    <message>
        <source>MCP Server running on port %1 - click to stop</source>
        <translation>MCP Server läuft auf Port %1 - zum Stoppen klicken</translation>
    </message>
    <message>
        <source>MCP Server stopped - click to start</source>
        <translation>MCP Server gestoppt - zum Starten klicken</translation>
    </message>
</context>
<context>
    <name>MeasureTool</name>
    <message>
        <source>Insert Measures</source>
        <translation>Takte einfügen</translation>
    </message>
    <message>
        <source>Number of measures:</source>
        <translation>Anzahl der Takte:</translation>
    </message>
    <message>
        <source>Insert measures</source>
        <translation>Takte einfügen</translation>
    </message>
    <message>
        <source>Remove measures</source>
        <translation>Takte entfernen</translation>
    </message>
</context>
<context>
    <name>MidiComposerBackend</name>
    <message>
        <source>The Space no longer offers the expected functions (lambda, lambda_1, run, finish_run) - its API has changed.</source>
        <translation>Der Space bietet die erwarteten Funktionen (lambda, lambda_1, run, finish_run) nicht mehr an - seine API hat sich geändert.</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (%1 inputs, expected %2).</source>
        <translation>Die Generierungsfunktion des Space hat sich geändert (%1 Eingaben, erwartet: %2).</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (input %1 is a %2, expected a %3).</source>
        <translation>Die Generierungsfunktion des Space hat sich geändert (Eingabe %1 ist ein %2, erwartet wurde ein %3).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (%1 inputs, expected 2).</source>
        <translation>Die Ergebnisfunktion des Space hat sich geändert (%1 Eingaben, erwartet: 2).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (it returns no files).</source>
        <translation>Die Ergebnisfunktion des Space hat sich geändert (sie liefert keine Dateien).</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>Der Space listet keine Modelle auf.</translation>
    </message>
    <message>
        <source>Unknown model &quot;%1&quot;. Models: %2.</source>
        <translation>Unbekanntes Modell „%1“. Modelle: %2.</translation>
    </message>
    <message>
        <source>Instrument program %1 is out of range (0-%2, General MIDI order).</source>
        <translation>Instrumentenprogramm %1 liegt außerhalb des Bereichs (0-%2, General-MIDI-Reihenfolge).</translation>
    </message>
    <message>
        <source>At most 15 instruments (got %1).</source>
        <translation>Höchstens 15 Instrumente (erhalten: %1).</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot;.</source>
        <translation>Unbekanntes Instrument „%1“.</translation>
    </message>
    <message>
        <source>Unknown drum kit &quot;%1&quot;. Drum kits: %2.</source>
        <translation>Unbekanntes Drumkit „%1“. Drumkits: %2.</translation>
    </message>
    <message>
        <source>Unknown time signature &quot;%1&quot;. Accepted: %2.</source>
        <translation>Unbekannte Taktart „%1“. Zulässig: %2.</translation>
    </message>
    <message>
        <source>Unknown key &quot;%1&quot;. Accepted: %2.</source>
        <translation>Unbekannte Tonart „%1“. Zulässig: %2.</translation>
    </message>
    <message>
        <source>Could not read the Space&apos;s configuration: %1</source>
        <translation>Die Konfiguration des Space konnte nicht gelesen werden: %1</translation>
    </message>
    <message>
        <source>Reading the Space&apos;s configuration...</source>
        <translation>Konfiguration des Space wird gelesen...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>Warten auf die GPU...</translation>
    </message>
    <message>
        <source>Collecting the variants...</source>
        <translation>Varianten werden eingesammelt...</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>Es gibt kein Prompt-Material zum Weiterführen.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Der Prompt wird hochgeladen...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Hochladen fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Collecting the variants failed - trying again in %1 s...</source>
        <translation>Einsammeln der Varianten fehlgeschlagen - neuer Versuch in %1 s...</translation>
    </message>
    <message>
        <source>The Space returned no MIDI files.</source>
        <translation>Der Space hat keine MIDI-Dateien zurückgegeben.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>In der Warteschlange: Position %1 von %2...</translation>
    </message>
    <message>
        <source>Generating...</source>
        <translation>Wird erzeugt...</translation>
    </message>
    <message>
        <source>Generating... %1 %</source>
        <translation>Wird erzeugt... %1 %</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Download fehlgeschlagen: %1</translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>%n Variante wird heruntergeladen...</numerusform>
            <numerusform>%n Varianten werden heruntergeladen...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%1 von %n Variante konnte nicht heruntergeladen werden (%2) - die übrigen %3 bleiben erhalten.</numerusform>
            <numerusform>%1 von %n Varianten konnten nicht heruntergeladen werden (%2) - die übrigen %3 bleiben erhalten.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiCreatorWidget</name>
    <message>
        <source>Stops the run on this PC at its next step.</source>
        <translation>Stoppt den Lauf auf diesem PC beim nächsten Schritt.</translation>
    </message>
    <message>
        <source>Stops waiting. The Space finishes the run anyway and it still counts against the GPU quota.</source>
        <translation>Hört auf zu warten. Der Space beendet den Lauf trotzdem, und er zählt weiter gegen das GPU-Kontingent.</translation>
    </message>
    <message>
        <source>%1
Model: %2</source>
        <translation>%1
Modell: %2</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Abgebrochen.</translation>
    </message>
    <message>
        <source>Cancelled. The Space may still finish the run on its side.</source>
        <translation>Abgebrochen. Der Space beendet den Lauf möglicherweise trotzdem auf seiner Seite.</translation>
    </message>
    <message>
        <source>Generates MIDI with a music-generation model: continue your music, compose something new, or give a selection new pitches. Every run returns several variants.</source>
        <translation>Erzeugt MIDI mit einem Musikgenerierungsmodell: Führe deine Musik weiter, komponiere etwas Neues oder gib einer Auswahl neue Tonhöhen. Jeder Lauf liefert mehrere Varianten.</translation>
    </message>
    <message>
        <source>Space: not checked</source>
        <translation>Space: nicht geprüft</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Prüfen</translation>
    </message>
    <message>
        <source>Check whether the Space is running and read its models</source>
        <translation>Prüfen, ob der Space läuft, und seine Modelle lesen</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelle...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modelle, die im Editor laufen: herunterladen, Hugging Face durchsuchen, eigenen Ordner hinzufügen</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modell:</translation>
    </message>
    <message>
        <source>Continue</source>
        <extracomment>a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)</extracomment>
        <translation>Weiterführen</translation>
    </message>
    <message>
        <source>Compose new</source>
        <translation>Neu komponieren</translation>
    </message>
    <message>
        <source>Re-pitch</source>
        <translation>Neue Tonhöhen</translation>
    </message>
    <message>
        <source>New pitches for the selected notes, chosen by Orpheus on this PC from the music around them: rhythm, lengths, velocities and instruments stay (a native Orpheus model).</source>
        <translation>Neue Tonhöhen für die ausgewählten Noten, von Orpheus auf diesem PC aus der Musik drumherum gewählt: Rhythmus, Längen, Anschlagstärken und Instrumente bleiben (ein natives Orpheus-Modell).</translation>
    </message>
    <message>
        <source>Re-pitching needs an Orpheus model running on this PC, and this build has no ONNX Runtime to run one.</source>
        <translation>Neue Tonhöhen brauchen ein Orpheus-Modell, das auf diesem PC läuft, und diese Version hat keine ONNX Runtime, um eines auszuführen.</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Auswahl</translation>
    </message>
    <message>
        <source>Bars before the cursor:</source>
        <translation>Takte vor dem Cursor:</translation>
    </message>
    <message>
        <source>Bars before the selection the model hears:</source>
        <translation>Takte vor der Auswahl, die das Modell hört:</translation>
    </message>
    <message>
        <source>Compose</source>
        <extracomment>the settings of the mode &quot;Compose new&quot;, as a verb: write new music from scratch</extracomment>
        <translation>Komponieren</translation>
    </message>
    <message>
        <source>Filter instruments...</source>
        <translation>Instrumente filtern...</translation>
    </message>
    <message>
        <source>From document</source>
        <translation>Aus Dokument</translation>
    </message>
    <message>
        <source>Check the instruments the open document uses</source>
        <translation>Die Instrumente anhaken, die das geöffnete Dokument verwendet</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Leeren</translation>
    </message>
    <message>
        <source> BPM</source>
        <translation> BPM</translation>
    </message>
    <message>
        <source>auto</source>
        <extracomment>the tempo knob all the way down: the model chooses the tempo</extracomment>
        <translation>auto</translation>
    </message>
    <message>
        <source>The tempo the model is asked for; all the way down = it chooses.</source>
        <translation>Das Tempo, das beim Modell angefragt wird; ganz nach unten = es wählt selbst.</translation>
    </message>
    <message>
        <source>Drums:</source>
        <translation>Schlagzeug:</translation>
    </message>
    <message>
        <source>Tempo:</source>
        <translation>Tempo:</translation>
    </message>
    <message>
        <source>Meter:</source>
        <translation>Taktart:</translation>
    </message>
    <message>
        <source>Key:</source>
        <translation>Tonart:</translation>
    </message>
    <message>
        <source>Generation</source>
        <translation>Generierung</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Länge</translation>
    </message>
    <message>
        <source>Number of MIDI events to generate (more events = longer result and more GPU time)</source>
        <translation>Anzahl der zu erzeugenden MIDI-Ereignisse (mehr Ereignisse = längeres Ergebnis und mehr GPU-Zeit)</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>Temperatur</translation>
    </message>
    <message>
        <source>How freely the model chooses: lower stays closer to the prompt and the style, higher takes more chances.</source>
        <translation>Wie frei das Modell wählt: niedriger bleibt näher an Prompt und Stil, höher geht mehr Risiken ein.</translation>
    </message>
    <message>
        <source>Top-p</source>
        <translation>Top-p</translation>
    </message>
    <message>
        <source>Only the most likely next events that together reach this share are considered.</source>
        <translation>Nur die wahrscheinlichsten nächsten Ereignisse, die zusammen diesen Anteil erreichen, werden berücksichtigt.</translation>
    </message>
    <message>
        <source>Top-k</source>
        <translation>Top-k</translation>
    </message>
    <message>
        <source>Only this many of the most likely next events are considered.</source>
        <translation>Nur so viele der wahrscheinlichsten nächsten Ereignisse werden berücksichtigt.</translation>
    </message>
    <message>
        <source>random</source>
        <extracomment>the seed field at its lowest value: each run uses a new random seed</extracomment>
        <translation>zufällig</translation>
    </message>
    <message>
        <source>Seed:</source>
        <translation>Seed:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Erzeugen</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Variants</source>
        <translation>Varianten</translation>
    </message>
    <message>
        <source>The runs that are kept - this tab&apos;s, MidiPilot&apos;s, MCP clients&apos;, the Song Plan&apos;s. The list below shows the selected one.</source>
        <translation>Die behaltenen Läufe - die dieses Tabs, von MidiPilot, von MCP-Clients und von Song Plan. Die Liste darunter zeigt den ausgewählten.</translation>
    </message>
    <message>
        <source>Open as tab</source>
        <translation>Als Tab öffnen</translation>
    </message>
    <message>
        <source>Open the variant as a new untitled document (double-click)</source>
        <translation>Die Variante als neues unbenanntes Dokument öffnen (Doppelklick)</translation>
    </message>
    <message>
        <source>Insert into source</source>
        <translation>In Quelle einfügen</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels - one undo step</source>
        <translation>Die neuen Noten der Variante in das Quelldokument einfügen, in die Spuren, die diese Kanäle spielen - ein Rückgängig-Schritt</translation>
    </message>
    <message>
        <source>As new tracks</source>
        <translation>Als neue Spuren</translation>
    </message>
    <message>
        <source>Insert the new notes into one new track per channel instead of the tracks that play those channels.</source>
        <translation>Die neuen Noten in je eine neue Spur pro Kanal einfügen statt in die Spuren, die diese Kanäle spielen.</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Abspielen</translation>
    </message>
    <message>
        <source>Plays the variant on its own, with its own instruments - a continuation together with the bars it continued from</source>
        <translation>Spielt die Variante allein mit ihren eigenen Instrumenten ab - eine Weiterführung zusammen mit den Takten, aus denen sie weitergeführt wurde</translation>
    </message>
    <message>
        <source>Play New Part</source>
        <translation>Neuen Teil abspielen</translation>
    </message>
    <message>
        <source>Plays a continuation from where the source ended: only what is new</source>
        <translation>Spielt eine Weiterführung ab dem Ende der Quelle ab: nur das Neue</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may generate, and where the models on this PC run - set in Settings &gt; MIDI Models.
With a Space model the prompt material (the selection or the bars) is sent to that server; with a model on this PC nothing leaves the machine.</source>
        <translation>Wohin die Läufe gehen, wessen GPU-Kontingent sie verwenden, ob MidiPilot und MCP-Clients erzeugen dürfen und wo die Modelle auf diesem PC laufen - einzustellen in Einstellungen &gt; MIDI-Modelle.
Bei einem Space-Modell wird das Prompt-Material (die Auswahl oder die Takte) an diesen Server gesendet; bei einem Modell auf diesem PC verlässt nichts den Rechner.</translation>
    </message>
    <message>
        <source>Servers: %1</source>
        <translation>Server: %1</translation>
    </message>
    <message>
        <source>Account: %1</source>
        <translation>Konto: %1</translation>
    </message>
    <message>
        <source>AI tools: %1</source>
        <translation>KI-Tools: %1</translation>
    </message>
    <message>
        <source>on</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>an</translation>
    </message>
    <message>
        <source>off</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>aus</translation>
    </message>
    <message>
        <source>Models on this PC: %1</source>
        <translation>Modelle auf diesem PC: %1</translation>
    </message>
    <message>
        <source>Settings...</source>
        <translation>Einstellungen...</translation>
    </message>
    <message>
        <source>A generation is running - check again when it is done.</source>
        <translation>Eine Generierung läuft - prüfe erneut, wenn sie fertig ist.</translation>
    </message>
    <message>
        <source>Custom server - reading its configuration...</source>
        <translation>Eigener Server - Konfiguration wird gelesen...</translation>
    </message>
    <message>
        <source>Space: checking...</source>
        <translation>Space: wird geprüft...</translation>
    </message>
    <message>
        <source>Space: status unknown (%1)</source>
        <translation>Space: Status unbekannt (%1)</translation>
    </message>
    <message>
        <source>Space: %1</source>
        <translation>Space: %1</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>unbekannt</translation>
    </message>
    <message>
        <source>(Space default)</source>
        <translation>(Standard des Space)</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer (asigalov61): 10 variants, the strongest continuation; top-k and the seed do not apply.</source>
        <translation>Orpheus Music Transformer (asigalov61): 10 Varianten, die stärkste Weiterführung; Top-k und der Seed gelten nicht.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 10 variants, the strongest continuation; no Python, no server, no quota; top-k does not apply.</source>
        <translation>Orpheus Music Transformer im Editor auf diesem PC (Prozessor oder Grafikkarte, wie in Einstellungen &gt; MIDI-Modelle festgelegt): 10 Varianten, die stärkste Weiterführung; kein Python, kein Server, kein Kontingent; Top-k gilt nicht.</translation>
    </message>
    <message>
        <source>Runs inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 8 variants, no Python, no server, no quota.</source>
        <translation>Läuft im Editor auf diesem PC (Prozessor oder Grafikkarte, wie in Einstellungen &gt; MIDI-Modelle festgelegt): 8 Varianten, kein Python, kein Server, kein Kontingent.</translation>
    </message>
    <message>
        <source>%1 - not installed</source>
        <translation>%1 - nicht installiert</translation>
    </message>
    <message>
        <source>This model is not installed on this PC any more: &quot;Models...&quot; downloads it again, or choose another one.</source>
        <translation>Dieses Modell ist auf diesem PC nicht mehr installiert: „Modelle...“ lädt es erneut herunter, oder wähle ein anderes.</translation>
    </message>
    <message>
        <source>The model chosen last. It is not in the list (yet): Check reads the server&apos;s models.</source>
        <translation>Das zuletzt gewählte Modell. Es steht (noch) nicht in der Liste: „Prüfen“ liest die Modelle des Servers.</translation>
    </message>
    <message>
        <source>Orpheus does not use top-k: it chooses by top-p alone.</source>
        <translation>Orpheus verwendet kein Top-k: Es wählt allein nach Top-p.</translation>
    </message>
    <message>
        <source>The same seed with the same settings and prompt repeats a run; random = a new one every time.</source>
        <translation>Derselbe Seed mit denselben Einstellungen und demselben Prompt wiederholt einen Lauf; zufällig = jedes Mal ein neuer.</translation>
    </message>
    <message>
        <source>The Orpheus Space chooses its own seed: a run cannot be repeated with it.</source>
        <translation>Der Orpheus-Space wählt seinen eigenen Seed: Ein Lauf lässt sich damit nicht wiederholen.</translation>
    </message>
    <message>
        <source>Orpheus takes at most 1.0.</source>
        <translation>Orpheus nimmt höchstens 1,0.</translation>
    </message>
    <message>
        <source>Re-pitching needs a native Orpheus model: download one in &quot;Models...&quot;.</source>
        <translation>Neue Tonhöhen brauchen ein natives Orpheus-Modell: Lade eines in „Modelle...“ herunter.</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: &quot;%1&quot; is the chosen model now.</source>
        <translation>Neue Tonhöhen laufen mit einem nativen Orpheus-Modell: „%1“ ist jetzt das gewählte Modell.</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>Es ist kein Dokument geöffnet.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches (read when you click Generate).</source>
        <translation>Wähle die Noten aus, die neue Tonhöhen bekommen sollen (wird beim Klick auf Erzeugen gelesen).</translation>
    </message>
    <message>
        <source>Choose a native Orpheus model above (&quot;Models...&quot; adds one).</source>
        <translation>Wähle oben ein natives Orpheus-Modell (mit „Modelle...“ kommt eines hinzu).</translation>
    </message>
    <message>
        <source>Select the notes to continue (the selection is read when you click Generate).</source>
        <translation>Wähle die Noten aus, die weitergeführt werden sollen (die Auswahl wird beim Klick auf Erzeugen gelesen).</translation>
    </message>
    <message>
        <source>The cursor is at the very start: there is nothing before it to continue. Move it after the music (or right-click the ruler there).</source>
        <translation>Der Cursor steht ganz am Anfang: Davor gibt es nichts zum Weiterführen. Setze ihn hinter die Musik (oder klicke dort mit der rechten Maustaste auf das Lineal).</translation>
    </message>
    <message>
        <source>No instruments: the model chooses</source>
        <translation>Keine Instrumente: Das Modell wählt</translation>
    </message>
    <message>
        <source>the MidiCreator tab</source>
        <translation>der Tab MidiCreator</translation>
    </message>
    <message>
        <source>%1 started a generation (job #%2)...</source>
        <translation>%1 hat eine Generierung gestartet (Auftrag #%2)...</translation>
    </message>
    <message>
        <source>Failed: %1</source>
        <translation>Fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>
For your own account&apos;s GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models.</source>
        <translation>
Für das GPU-Kontingent deines eigenen Kontos füge in Einstellungen &gt; MidiPilot AI ein Hugging-Face-Profil hinzu (Basis-URL https://router.huggingface.co/v1) und wähle es in Einstellungen &gt; MIDI-Modelle.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now.</source>
        <translation>
Das GPU-Kontingent deines Hugging-Face-Kontos ist vorerst aufgebraucht.</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>weiterführen</translation>
    </message>
    <message>
        <source>re-pitch</source>
        <translation>neue Tonhöhen</translation>
    </message>
    <message>
        <source>compose</source>
        <translation>komponieren</translation>
    </message>
    <message>
        <source>running</source>
        <translation>läuft</translation>
    </message>
    <message>
        <source>failed</source>
        <translation>fehlgeschlagen</translation>
    </message>
    <message>
        <source>#%1 %2 - %3 (%4)</source>
        <translation>#%1 %2 - %3 (%4)</translation>
    </message>
    <message>
        <source>No runs yet</source>
        <translation>Noch keine Läufe</translation>
    </message>
    <message>
        <source>Opened as &quot;%1&quot;.</source>
        <translation>Als „%1“ geöffnet.</translation>
    </message>
    <message>
        <source>Insert is for Continue results. Open this variant as a tab and copy what you like.</source>
        <translation>Einfügen ist nur für Ergebnisse von „Weiterführen“. Öffne diese Variante als Tab und kopiere, was dir gefällt.</translation>
    </message>
    <message>
        <source>This run belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself. Open it as a tab to look at it.</source>
        <translation>Dieser Lauf gehört zu Song Plan oder dem Creator von MidiPilot, die ihre Variante selbst platziert haben. Öffne ihn als Tab, um ihn dir anzusehen.</translation>
    </message>
    <message>
        <source>The source document was closed - open the variant as a tab instead.</source>
        <translation>Das Quelldokument wurde geschlossen - öffne die Variante stattdessen als Tab.</translation>
    </message>
    <message>
        <source>Switch to the source document&apos;s tab first.</source>
        <translation>Wechsle zuerst zum Tab des Quelldokuments.</translation>
    </message>
    <message>
        <source>into %1</source>
        <translation>in %1</translation>
    </message>
    <message>
        <source>v%1 plays from its new part.</source>
        <translation>v%1 spielt ab ihrem neuen Teil.</translation>
    </message>
    <message>
        <source>v%1 plays.</source>
        <translation>v%1 spielt.</translation>
    </message>
    <message>
        <source>Apply to source</source>
        <translation>Auf Quelle anwenden</translation>
    </message>
    <message>
        <source>The Song Plan or MidiPilot&apos;s Creator placed this run&apos;s variants itself - inserting one again would place it twice. Open it as a tab to look at it.</source>
        <translation>Song Plan oder der Creator von MidiPilot hat die Varianten dieses Laufs selbst platziert - sie noch einmal einzufügen würde sie doppelt platzieren. Öffne ihn als Tab, um ihn dir anzusehen.</translation>
    </message>
    <message>
        <source>Give the selected notes of the source document this variant&apos;s pitches - one undo step</source>
        <translation>Den ausgewählten Noten des Quelldokuments die Tonhöhen dieser Variante geben - ein Rückgängig-Schritt</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels (or as new tracks) - one undo step</source>
        <translation>Die neuen Noten der Variante in das Quelldokument einfügen, in die Spuren, die diese Kanäle spielen (oder als neue Spuren) - ein Rückgängig-Schritt</translation>
    </message>
    <message numerus="yes">
        <source>Configuration read: %n model(s), %1.</source>
        <translation>
            <numerusform>Konfiguration gelesen: %n Modell, %1.</numerusform>
            <numerusform>Konfiguration gelesen: %n Modelle, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n instrument(s)</source>
        <comment>Configuration read: %n model(s), %1.</comment>
        <translation>
            <numerusform>%n Instrument</numerusform>
            <numerusform>%n Instrumente</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.</source>
        <translation>
            <numerusform>Die %n ausgewählte Note bekommt neue Tonhöhen; Orpheus hört %1 davor und alles, was mitspielt.</numerusform>
            <numerusform>Die %n ausgewählten Noten bekommen neue Tonhöhen; Orpheus hört %1 davor und alles, was mitspielt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Orpheus hears %1 before them</comment>
        <extracomment>inserted as %1 into &quot;The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.&quot;</extracomment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) are the prompt; the model continues after them.</source>
        <translation>
            <numerusform>Die %n ausgewählte Note ist der Prompt; das Modell führt danach weiter.</numerusform>
            <numerusform>Die %n ausgewählten Noten sind der Prompt; das Modell führt danach weiter.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Cursor in bar %1: the %n bar(s) before it are the prompt (move the cursor or right-click the ruler to choose the position).</source>
        <translation>
            <numerusform>Cursor in Takt %1: der %n Takt davor ist der Prompt (verschiebe den Cursor oder klicke mit der rechten Maustaste auf das Lineal, um die Position zu wählen).</numerusform>
            <numerusform>Cursor in Takt %1: die %n Takte davor sind der Prompt (verschiebe den Cursor oder klicke mit der rechten Maustaste auf das Lineal, um die Position zu wählen).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of max. %n instrument(s)</source>
        <translation>
            <numerusform>%1 von max. %n Instrument</numerusform>
            <numerusform>%1 von max. %n Instrumenten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>At most %n instrument(s).</source>
        <translation>
            <numerusform>Höchstens %n Instrument.</numerusform>
            <numerusform>Höchstens %n Instrumente.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt was shortened by %n bar(s) to fit the model.</source>
        <translation>
            <numerusform>Der Prompt wurde um %n Takt gekürzt, damit er zum Modell passt.</numerusform>
            <numerusform>Der Prompt wurde um %n Takte gekürzt, damit er zum Modell passt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only %1 of the %n selected note(s) reach the model: the selection is longer than one run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.</source>
        <translation>
            <numerusform>Nur %1 der %n ausgewählten Note erreichen das Modell: Die Auswahl ist länger, als ein Lauf liest, daher behalten die ersten %2 ihre Tonhöhen. Wähle weniger Takte aus, damit auch sie neue Tonhöhen bekommen.</numerusform>
            <numerusform>Nur %1 der %n ausgewählten Noten erreichen das Modell: Die Auswahl ist länger, als ein Lauf liest, daher behalten die ersten %2 ihre Tonhöhen. Wähle weniger Takte aus, damit auch sie neue Tonhöhen bekommen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The model hears %n bar(s) less before the selection than asked for: more did not fit into one run.</source>
        <translation>
            <numerusform>Das Modell hört %n Takt weniger vor der Auswahl als angefordert: Mehr passte nicht in einen Lauf.</numerusform>
            <numerusform>Das Modell hört %n Takte weniger vor der Auswahl als angefordert: Mehr passte nicht in einen Lauf.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.</source>
        <translation>
            <numerusform>Auftrag #%1 (%2) ist fertig: %n Variante - wähle ihn in der Auftragsliste, um sie zu sehen.</numerusform>
            <numerusform>Auftrag #%1 (%2) ist fertig: %n Varianten - wähle ihn in der Auftragsliste, um sie zu sehen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s (seed %3) with %4.</source>
        <translation>
            <numerusform>Auftrag #%1: %n Variante in %2 s (Seed %3) mit %4.</numerusform>
            <numerusform>Auftrag #%1: %n Varianten in %2 s (Seed %3) mit %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s with %3.</source>
        <translation>
            <numerusform>Auftrag #%1: %n Variante in %2 s mit %3.</numerusform>
            <numerusform>Auftrag #%1: %n Varianten in %2 s mit %3.</numerusform>
        </translation>
    </message>
    <message>
        <source>Started by %1.</source>
        <translation>Gestartet von %1.</translation>
    </message>
    <message>
        <source>Insert one into the source (Ctrl+Z removes it again) or open it as a tab.</source>
        <translation>Füge eine in die Quelle ein (Strg+Z entfernt sie wieder) oder öffne sie als Tab.</translation>
    </message>
    <message>
        <source>Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.</source>
        <translation>Wende eine auf die Quelle an (Strg+Z stellt die Tonhöhen wieder her) oder öffne sie als Tab, um sie anzuhören.</translation>
    </message>
    <message>
        <source>Open one as a tab.</source>
        <translation>Öffne eine als Tab.</translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %2 of %n pitch(es) changed</source>
        <translation>
            <numerusform>v%1 - %2 von %n Tonhöhe geändert</numerusform>
            <numerusform>v%1 - %2 von %n Tonhöhen geändert</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n neue Note, Takte %2-%3</numerusform>
            <numerusform>v%1 - %n neue Noten, Takte %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n Note, Takte %2-%3</numerusform>
            <numerusform>v%1 - %n Noten, Takte %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s)</source>
        <translation>
            <numerusform>v%1 - %n neue Note</numerusform>
            <numerusform>v%1 - %n neue Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s)</source>
        <translation>
            <numerusform>v%1 - %n Note</numerusform>
            <numerusform>v%1 - %n Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n variant(s)</source>
        <translation>
            <numerusform>%n Variante</numerusform>
            <numerusform>%n Varianten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Applied v%1: %n note(s) got new pitches. Ctrl+Z restores them in one step.</source>
        <translation>
            <numerusform>v%1 angewendet: %n Note hat neue Tonhöhen bekommen. Strg+Z stellt sie in einem Schritt wieder her.</numerusform>
            <numerusform>v%1 angewendet: %n Noten haben neue Tonhöhen bekommen. Strg+Z stellt sie in einem Schritt wieder her.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were changed or removed since and were left alone.</source>
        <translation>
            <numerusform>%n Note wurde seither geändert oder entfernt und blieb unberührt.</numerusform>
            <numerusform>%n Noten wurden seither geändert oder entfernt und blieben unberührt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>into %1 and %n new track(s)</source>
        <translation>
            <numerusform>in %1 und %n neue Spur</numerusform>
            <numerusform>in %1 und %n neue Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>in %n new track(s)</source>
        <translation>
            <numerusform>in %n neue Spur</numerusform>
            <numerusform>in %n neue Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.</source>
        <translation>
            <numerusform>v%1 eingefügt: %n Note %2, Takte %3-%4. Strg+Z entfernt sie in einem Schritt wieder.</numerusform>
            <numerusform>v%1 eingefügt: %n Noten %2, Takte %3-%4. Strg+Z entfernt sie in einem Schritt wieder.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on instruments the prompt does not have were left out.</source>
        <translation>
            <numerusform>%n Note auf Instrumenten, die der Prompt nicht hat, wurde ausgelassen.</numerusform>
            <numerusform>%n Noten auf Instrumenten, die der Prompt nicht hat, wurden ausgelassen.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were left out: a note of the same key starts there already.</source>
        <translation>
            <numerusform>%n Note wurde ausgelassen: Dort beginnt schon eine Note mit derselben Taste.</numerusform>
            <numerusform>%n Noten wurden ausgelassen: Dort beginnt schon eine Note mit derselben Taste.</numerusform>
        </translation>
    </message>
    <message>
        <source>Space: %1 - the first run wakes it up (can take a minute)</source>
        <translation>Space: %1 - der erste Lauf weckt ihn auf (kann eine Minute dauern)</translation>
    </message>
    <message>
        <source>Space: %1 - the owner has paused it, generation is not possible</source>
        <translation>Space: %1 - der Besitzer hat ihn pausiert, Generierung ist nicht möglich</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>The new part starts before bar %1, where the prompt ended.</source>
        <translation>Der neue Teil beginnt vor Takt %1, wo der Prompt endete.</translation>
    </message>
</context>
<context>
    <name>MidiFile</name>
    <message>
        <source>undefined</source>
        <translation>undefiniert</translation>
    </message>
    <message>
        <source>File opened</source>
        <translation>Datei geöffnet</translation>
    </message>
    <message>
        <source>Acoustic Grand Piano</source>
        <translation>Akustischer Flügel</translation>
    </message>
    <message>
        <source>Bright Acoustic Piano</source>
        <translation>Helles Akustikklavier</translation>
    </message>
    <message>
        <source>Electric Grand Piano</source>
        <translation>Elektrischer Flügel</translation>
    </message>
    <message>
        <source>Honky-tonk Piano</source>
        <translation>Honky-Tonk-Klavier</translation>
    </message>
    <message>
        <source>Electric Piano 1</source>
        <translation>E-Piano 1</translation>
    </message>
    <message>
        <source>Electric Piano 2</source>
        <translation>E-Piano 2</translation>
    </message>
    <message>
        <source>Harpsichord</source>
        <translation>Cembalo</translation>
    </message>
    <message>
        <source>Clavinet (Clavi)</source>
        <translation>Clavinet (Clavi)</translation>
    </message>
    <message>
        <source>Celesta</source>
        <translation>Celesta</translation>
    </message>
    <message>
        <source>Glockenspiel</source>
        <translation>Glockenspiel</translation>
    </message>
    <message>
        <source>Music Box</source>
        <translation>Spieluhr</translation>
    </message>
    <message>
        <source>Vibraphone</source>
        <translation>Vibraphon</translation>
    </message>
    <message>
        <source>Marimba</source>
        <translation>Marimba</translation>
    </message>
    <message>
        <source>Xylophone</source>
        <translation>Xylophon</translation>
    </message>
    <message>
        <source>Tubular Bells</source>
        <translation>Röhrenglocken</translation>
    </message>
    <message>
        <source>Dulcimer</source>
        <translation>Hackbrett</translation>
    </message>
    <message>
        <source>Drawbar Organ</source>
        <translation>Zugriegelorgel</translation>
    </message>
    <message>
        <source>Percussive Organ</source>
        <translation>Percussive Orgel</translation>
    </message>
    <message>
        <source>Rock Organ</source>
        <translation>Rockorgel</translation>
    </message>
    <message>
        <source>Church Organ</source>
        <translation>Kirchenorgel</translation>
    </message>
    <message>
        <source>Reed Organ</source>
        <translation>Harmonium</translation>
    </message>
    <message>
        <source>Accordion</source>
        <translation>Akkordeon</translation>
    </message>
    <message>
        <source>Harmonica</source>
        <translation>Mundharmonika</translation>
    </message>
    <message>
        <source>Tango Accordion</source>
        <translation>Tango-Akkordeon</translation>
    </message>
    <message>
        <source>Acoustic Guitar (nylon)</source>
        <translation>Akustikgitarre (Nylon)</translation>
    </message>
    <message>
        <source>Acoustic Guitar (steel)</source>
        <translation>Akustikgitarre (Stahl)</translation>
    </message>
    <message>
        <source>Electric Guitar (jazz)</source>
        <translation>E-Gitarre (Jazz)</translation>
    </message>
    <message>
        <source>Electric Guitar (clean)</source>
        <translation>E-Gitarre (clean)</translation>
    </message>
    <message>
        <source>Electric Guitar (muted)</source>
        <translation>E-Gitarre (gedämpft)</translation>
    </message>
    <message>
        <source>Overdriven Guitar</source>
        <translation>Overdrive-Gitarre</translation>
    </message>
    <message>
        <source>Distortion Guitar</source>
        <translation>Verzerrte Gitarre</translation>
    </message>
    <message>
        <source>Guitar harmonics</source>
        <translation>Gitarren-Flageoletttöne</translation>
    </message>
    <message>
        <source>Acoustic Bass</source>
        <translation>Akustikbass</translation>
    </message>
    <message>
        <source>Electric Bass (finger)</source>
        <translation>E-Bass (Finger)</translation>
    </message>
    <message>
        <source>Electric Bass (pick)</source>
        <translation>E-Bass (Plektrum)</translation>
    </message>
    <message>
        <source>Fretless Bass</source>
        <translation>Bundloser Bass</translation>
    </message>
    <message>
        <source>Slap Bass 1</source>
        <translation>Slap-Bass 1</translation>
    </message>
    <message>
        <source>Slap Bass 2</source>
        <translation>Slap-Bass 2</translation>
    </message>
    <message>
        <source>Synth Bass 1</source>
        <translation>Synthbass 1</translation>
    </message>
    <message>
        <source>Synth Bass 2</source>
        <translation>Synthbass 2</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violine</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Bratsche</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Cello</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Kontrabass</translation>
    </message>
    <message>
        <source>Tremolo Strings</source>
        <translation>Tremolo-Streicher</translation>
    </message>
    <message>
        <source>Pizzicato Strings</source>
        <translation>Pizzicato-Streicher</translation>
    </message>
    <message>
        <source>Orchestral Harp</source>
        <translation>Orchesterharfe</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Pauken</translation>
    </message>
    <message>
        <source>String Ensemble 1</source>
        <translation>Streicherensemble 1</translation>
    </message>
    <message>
        <source>String Ensemble 2</source>
        <translation>Streicherensemble 2</translation>
    </message>
    <message>
        <source>Synth Strings 1</source>
        <translation>Synth-Streicher 1</translation>
    </message>
    <message>
        <source>Synth Strings 2</source>
        <translation>Synth-Streicher 2</translation>
    </message>
    <message>
        <source>Choir Aahs</source>
        <translation>Chor „Aah“</translation>
    </message>
    <message>
        <source>Voice Oohs</source>
        <translation>Stimmen „Ooh“</translation>
    </message>
    <message>
        <source>Synth Choir</source>
        <translation>Synth-Chor</translation>
    </message>
    <message>
        <source>Orchestra Hit</source>
        <translation>Orchesterschlag</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompete</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Posaune</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>Muted Trumpet</source>
        <translation>Gedämpfte Trompete</translation>
    </message>
    <message>
        <source>French Horn</source>
        <translation>Waldhorn</translation>
    </message>
    <message>
        <source>Brass Section</source>
        <translation>Blechbläsersatz</translation>
    </message>
    <message>
        <source>Synth Brass 1</source>
        <translation>Synth-Blech 1</translation>
    </message>
    <message>
        <source>Synth Brass 2</source>
        <translation>Synth-Blech 2</translation>
    </message>
    <message>
        <source>Soprano Sax</source>
        <translation>Sopransaxophon</translation>
    </message>
    <message>
        <source>Alto Sax</source>
        <translation>Altsaxophon</translation>
    </message>
    <message>
        <source>Tenor Sax</source>
        <translation>Tenorsaxophon</translation>
    </message>
    <message>
        <source>Baritone Sax</source>
        <translation>Baritonsaxophon</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Oboe</translation>
    </message>
    <message>
        <source>English Horn</source>
        <translation>Englischhorn</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Fagott</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Klarinette</translation>
    </message>
    <message>
        <source>Piccolo</source>
        <translation>Piccolo</translation>
    </message>
    <message>
        <source>Flute</source>
        <translation>Flöte</translation>
    </message>
    <message>
        <source>Recorder</source>
        <translation>Blockflöte</translation>
    </message>
    <message>
        <source>Pan Flute</source>
        <translation>Panflöte</translation>
    </message>
    <message>
        <source>Blown Bottle</source>
        <translation>Blasflasche</translation>
    </message>
    <message>
        <source>Shakuhachi</source>
        <translation>Shakuhachi</translation>
    </message>
    <message>
        <source>Whistle</source>
        <translation>Pfeifen</translation>
    </message>
    <message>
        <source>Ocarina</source>
        <translation>Okarina</translation>
    </message>
    <message>
        <source>Lead 1 (square)</source>
        <translation>Lead 1 (Rechteck)</translation>
    </message>
    <message>
        <source>Lead 2 (sawtooth)</source>
        <translation>Lead 2 (Sägezahn)</translation>
    </message>
    <message>
        <source>Lead 3 (calliope)</source>
        <translation>Lead 3 (Calliope)</translation>
    </message>
    <message>
        <source>Lead 4 (chiff)</source>
        <translation>Lead 4 (Chiff)</translation>
    </message>
    <message>
        <source>Lead 5 (charang)</source>
        <translation>Lead 5 (Charang)</translation>
    </message>
    <message>
        <source>Lead 6 (voice)</source>
        <translation>Lead 6 (Stimme)</translation>
    </message>
    <message>
        <source>Lead 7 (fifths)</source>
        <translation>Lead 7 (Quinten)</translation>
    </message>
    <message>
        <source>Lead 8 (bass + lead)</source>
        <translation>Lead 8 (Bass + Lead)</translation>
    </message>
    <message>
        <source>Pad 1 (new age)</source>
        <translation>Pad 1 (New Age)</translation>
    </message>
    <message>
        <source>Pad 2 (warm)</source>
        <translation>Pad 2 (warm)</translation>
    </message>
    <message>
        <source>Pad 3 (polysynth)</source>
        <translation>Pad 3 (Polysynth)</translation>
    </message>
    <message>
        <source>Pad 4 (choir)</source>
        <translation>Pad 4 (Chor)</translation>
    </message>
    <message>
        <source>Pad 5 (bowed)</source>
        <translation>Pad 5 (gestrichen)</translation>
    </message>
    <message>
        <source>Pad 6 (metallic)</source>
        <translation>Pad 6 (metallisch)</translation>
    </message>
    <message>
        <source>Pad 7 (halo)</source>
        <translation>Pad 7 (Halo)</translation>
    </message>
    <message>
        <source>Pad 8 (sweep)</source>
        <translation>Pad 8 (Sweep)</translation>
    </message>
    <message>
        <source>FX 1 (rain)</source>
        <translation>FX 1 (Regen)</translation>
    </message>
    <message>
        <source>FX 2 (soundtrack)</source>
        <translation>FX 2 (Soundtrack)</translation>
    </message>
    <message>
        <source>FX 3 (crystal)</source>
        <translation>FX 3 (Kristall)</translation>
    </message>
    <message>
        <source>FX 4 (atmosphere)</source>
        <translation>FX 4 (Atmosphäre)</translation>
    </message>
    <message>
        <source>FX 5 (brightness)</source>
        <translation>FX 5 (Helligkeit)</translation>
    </message>
    <message>
        <source>FX 6 (goblins)</source>
        <translation>FX 6 (Kobolde)</translation>
    </message>
    <message>
        <source>FX 7 (echoes)</source>
        <translation>FX 7 (Echos)</translation>
    </message>
    <message>
        <source>FX 8 (sci-fi)</source>
        <translation>FX 8 (Sci-Fi)</translation>
    </message>
    <message>
        <source>Sitar</source>
        <translation>Sitar</translation>
    </message>
    <message>
        <source>Banjo</source>
        <translation>Banjo</translation>
    </message>
    <message>
        <source>Shamisen</source>
        <translation>Shamisen</translation>
    </message>
    <message>
        <source>Koto</source>
        <translation>Koto</translation>
    </message>
    <message>
        <source>Kalimba</source>
        <translation>Kalimba</translation>
    </message>
    <message>
        <source>Bag pipe</source>
        <translation>Dudelsack</translation>
    </message>
    <message>
        <source>Fiddle</source>
        <translation>Fiedel</translation>
    </message>
    <message>
        <source>Shanai</source>
        <translation>Shehnai</translation>
    </message>
    <message>
        <source>Tinkle Bell</source>
        <translation>Glöckchen</translation>
    </message>
    <message>
        <source>Agogo</source>
        <translation>Agogo</translation>
    </message>
    <message>
        <source>Steel Drums</source>
        <translation>Steeldrums</translation>
    </message>
    <message>
        <source>Woodblock</source>
        <translation>Woodblock</translation>
    </message>
    <message>
        <source>Taiko Drum</source>
        <translation>Taiko-Trommel</translation>
    </message>
    <message>
        <source>Melodic Tom</source>
        <translation>Melodisches Tom</translation>
    </message>
    <message>
        <source>Synth Drum</source>
        <translation>Synth-Trommel</translation>
    </message>
    <message>
        <source>Reverse Cymbal</source>
        <translation>Rückwärts-Becken</translation>
    </message>
    <message>
        <source>Guitar Fret Noise</source>
        <translation>Gitarren-Bundgeräusch</translation>
    </message>
    <message>
        <source>Breath Noise</source>
        <translation>Atemgeräusch</translation>
    </message>
    <message>
        <source>Seashore</source>
        <translation>Meeresrauschen</translation>
    </message>
    <message>
        <source>Bird Tweet</source>
        <translation>Vogelgezwitscher</translation>
    </message>
    <message>
        <source>Telephone Ring</source>
        <translation>Telefonklingeln</translation>
    </message>
    <message>
        <source>Helicopter</source>
        <translation>Hubschrauber</translation>
    </message>
    <message>
        <source>Applause</source>
        <translation>Applaus</translation>
    </message>
    <message>
        <source>Gunshot</source>
        <translation>Schuss</translation>
    </message>
    <message>
        <source>out of range</source>
        <translation>außerhalb des Bereichs</translation>
    </message>
    <message>
        <source>Bank Select (MSB)</source>
        <translation>Bank Select (MSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (MSB)</source>
        <translation>Modulationsrad (MSB)</translation>
    </message>
    <message>
        <source>Breath Controller (MSB)</source>
        <translation>Atemcontroller (MSB)</translation>
    </message>
    <message>
        <source>Foot Controller (MSB)</source>
        <translation>Fußcontroller (MSB)</translation>
    </message>
    <message>
        <source>Portamento Time (MSB)</source>
        <translation>Portamentozeit (MSB)</translation>
    </message>
    <message>
        <source>Data Entry (MSB)</source>
        <translation>Dateneingabe (MSB)</translation>
    </message>
    <message>
        <source>Channel Volume (MSB)</source>
        <translation>Kanallautstärke (MSB)</translation>
    </message>
    <message>
        <source>Balance (MSB)</source>
        <translation>Balance (MSB)</translation>
    </message>
    <message>
        <source>Pan (MSB)</source>
        <translation>Panorama (MSB)</translation>
    </message>
    <message>
        <source>Expression (MSB)</source>
        <translation>Expression (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (MSB)</source>
        <translation>Effektcontroller 1 (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (MSB)</source>
        <translation>Effektcontroller 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (MSB)</source>
        <translation>Universalcontroller 1 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (MSB)</source>
        <translation>Universalcontroller 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (MSB)</source>
        <translation>Universalcontroller 3 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (MSB)</source>
        <translation>Universalcontroller 4 (MSB)</translation>
    </message>
    <message>
        <source>Bank Select (LSB)</source>
        <translation>Bank Select (LSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (LSB)</source>
        <translation>Modulationsrad (LSB)</translation>
    </message>
    <message>
        <source>Breath Controller (LSB)</source>
        <translation>Atemcontroller (LSB)</translation>
    </message>
    <message>
        <source>Foot Controller (LSB)</source>
        <translation>Fußcontroller (LSB)</translation>
    </message>
    <message>
        <source>Portamento Time (LSB)</source>
        <translation>Portamentozeit (LSB)</translation>
    </message>
    <message>
        <source>Channel Volume (LSB)</source>
        <translation>Kanallautstärke (LSB)</translation>
    </message>
    <message>
        <source>Balance (LSB)</source>
        <translation>Balance (LSB)</translation>
    </message>
    <message>
        <source>Pan (LSB)</source>
        <translation>Panorama (LSB)</translation>
    </message>
    <message>
        <source>Expression (LSB)</source>
        <translation>Expression (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (LSB)</source>
        <translation>Effektcontroller 1 (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (LSB)</source>
        <translation>Effektcontroller 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (LSB)</source>
        <translation>Universalcontroller 1 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (LSB)</source>
        <translation>Universalcontroller 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (LSB)</source>
        <translation>Universalcontroller 3 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (LSB)</source>
        <translation>Universalcontroller 4 (LSB)</translation>
    </message>
    <message>
        <source>Sustain Pedal</source>
        <translation>Haltepedal</translation>
    </message>
    <message>
        <source>Portamento On/Off</source>
        <translation>Portamento Ein/Aus</translation>
    </message>
    <message>
        <source>Sostenuto</source>
        <translation>Sostenuto</translation>
    </message>
    <message>
        <source>Soft Pedal</source>
        <translation>Leisepedal</translation>
    </message>
    <message>
        <source>Legato Footswitch</source>
        <translation>Legato-Fußschalter</translation>
    </message>
    <message>
        <source>Hold 2</source>
        <translation>Halten 2</translation>
    </message>
    <message>
        <source>Sound Controller 1</source>
        <translation>Klangcontroller 1</translation>
    </message>
    <message>
        <source>Sound Controller 2</source>
        <translation>Klangcontroller 2</translation>
    </message>
    <message>
        <source>Sound Controller 3</source>
        <translation>Klangcontroller 3</translation>
    </message>
    <message>
        <source>Sound Controller 4</source>
        <translation>Klangcontroller 4</translation>
    </message>
    <message>
        <source>Sound Controller 5</source>
        <translation>Klangcontroller 5</translation>
    </message>
    <message>
        <source>Sound Controller 6</source>
        <translation>Klangcontroller 6</translation>
    </message>
    <message>
        <source>Sound Controller 7</source>
        <translation>Klangcontroller 7</translation>
    </message>
    <message>
        <source>Sound Controller 8</source>
        <translation>Klangcontroller 8</translation>
    </message>
    <message>
        <source>Sound Controller 9</source>
        <translation>Klangcontroller 9</translation>
    </message>
    <message>
        <source>Sound Controller 10 (GM2 default: Undefined)</source>
        <translation>Klangcontroller 10 (GM2-Standard: undefiniert)</translation>
    </message>
    <message>
        <source>General Purpose Controller 5</source>
        <translation>Universalcontroller 5</translation>
    </message>
    <message>
        <source>General Purpose Controller 6</source>
        <translation>Universalcontroller 6</translation>
    </message>
    <message>
        <source>General Purpose Controller 7</source>
        <translation>Universalcontroller 7</translation>
    </message>
    <message>
        <source>General Purpose Controller 8</source>
        <translation>Universalcontroller 8</translation>
    </message>
    <message>
        <source>Portamento Control</source>
        <translation>Portamento-Steuerung</translation>
    </message>
    <message>
        <source>Effects 1 Depth (default: Reverb Send)</source>
        <translation>Effekttiefe 1 (Standard: Hallanteil)</translation>
    </message>
    <message>
        <source>Effects 2 Depth (default: Tremolo Depth)</source>
        <translation>Effekttiefe 2 (Standard: Tremolotiefe)</translation>
    </message>
    <message>
        <source>Effects 3 Depth (default: Chorus Send)</source>
        <translation>Effekttiefe 3 (Standard: Chorusanteil)</translation>
    </message>
    <message>
        <source>Effects 4 Depth (default: Celeste [Detune] Depth)</source>
        <translation>Effekttiefe 4 (Standard: Celeste-Tiefe [Verstimmung])</translation>
    </message>
    <message>
        <source>Effects 5 Depth (default: Phaser Depth)</source>
        <translation>Effekttiefe 5 (Standard: Phasertiefe)</translation>
    </message>
    <message>
        <source>Data Increment</source>
        <translation>Daten erhöhen</translation>
    </message>
    <message>
        <source>Data Decrement</source>
        <translation>Daten verringern</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (LSB)</source>
        <translation>Nicht registrierte Parameternummer (LSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (LSB)</source>
        <translation>Registrierte Parameternummer (LSB)</translation>
    </message>
    <message>
        <source>All Sound Off</source>
        <translation>Alle Klänge aus</translation>
    </message>
    <message>
        <source>Reset All Controllers</source>
        <translation>Alle Controller zurücksetzen</translation>
    </message>
    <message>
        <source>Local Control On/Off</source>
        <translation>Lokale Steuerung Ein/Aus</translation>
    </message>
    <message>
        <source>All Notes Off</source>
        <translation>Alle Noten aus</translation>
    </message>
    <message>
        <source>Omni Mode Off</source>
        <translation>Omni-Modus aus</translation>
    </message>
    <message>
        <source>Omni Mode On</source>
        <translation>Omni-Modus ein</translation>
    </message>
    <message>
        <source>Poly Mode Off</source>
        <translation>Poly-Modus aus</translation>
    </message>
    <message>
        <source>Poly Mode On</source>
        <translation>Poly-Modus ein</translation>
    </message>
    <message>
        <source>Acoustic Bass Drum</source>
        <translation>Bassdrum (akustisch)</translation>
    </message>
    <message>
        <source>Bass Drum 1</source>
        <translation>Bassdrum 1</translation>
    </message>
    <message>
        <source>Side Stick</source>
        <translation>Side Stick</translation>
    </message>
    <message>
        <source>Acoustic Snare</source>
        <translation>Snare (akustisch)</translation>
    </message>
    <message>
        <source>Hand Clap</source>
        <translation>Handklatschen</translation>
    </message>
    <message>
        <source>Electric Snare</source>
        <translation>Snare (elektrisch)</translation>
    </message>
    <message>
        <source>Low Floor Tom</source>
        <translation>Floor Tom tief</translation>
    </message>
    <message>
        <source>Closed Hi-Hat</source>
        <translation>Hi-Hat geschlossen</translation>
    </message>
    <message>
        <source>High Floor Tom</source>
        <translation>Floor Tom hoch</translation>
    </message>
    <message>
        <source>Pedal Hi-Hat</source>
        <translation>Hi-Hat (Pedal)</translation>
    </message>
    <message>
        <source>Low Tom</source>
        <translation>Tom tief</translation>
    </message>
    <message>
        <source>Open Hi-Hat</source>
        <translation>Hi-Hat offen</translation>
    </message>
    <message>
        <source>Low-Mid Tom</source>
        <translation>Tom mitteltief</translation>
    </message>
    <message>
        <source>Hi-Mid Tom</source>
        <translation>Tom mittelhoch</translation>
    </message>
    <message>
        <source>Crash Cymbal 1</source>
        <translation>Crash-Becken 1</translation>
    </message>
    <message>
        <source>High Tom</source>
        <translation>Tom hoch</translation>
    </message>
    <message>
        <source>Ride Cymbal 1</source>
        <translation>Ride-Becken 1</translation>
    </message>
    <message>
        <source>Chinese Cymbal</source>
        <translation>China-Becken</translation>
    </message>
    <message>
        <source>Ride Bell</source>
        <translation>Ride-Glocke</translation>
    </message>
    <message>
        <source>Tambourine</source>
        <translation>Tamburin</translation>
    </message>
    <message>
        <source>Splash Cymbal</source>
        <translation>Splash-Becken</translation>
    </message>
    <message>
        <source>Cowbell</source>
        <translation>Kuhglocke</translation>
    </message>
    <message>
        <source>Crash Cymbal 2</source>
        <translation>Crash-Becken 2</translation>
    </message>
    <message>
        <source>Vibraslap</source>
        <translation>Vibraslap</translation>
    </message>
    <message>
        <source>Ride Cymbal 2</source>
        <translation>Ride-Becken 2</translation>
    </message>
    <message>
        <source>Hi Bongo</source>
        <translation>Bongo hoch</translation>
    </message>
    <message>
        <source>Low Bongo</source>
        <translation>Bongo tief</translation>
    </message>
    <message>
        <source>Mute Hi Conga</source>
        <translation>Conga hoch gedämpft</translation>
    </message>
    <message>
        <source>Open Hi Conga</source>
        <translation>Conga hoch offen</translation>
    </message>
    <message>
        <source>Low Conga</source>
        <translation>Conga tief</translation>
    </message>
    <message>
        <source>High Timbale</source>
        <translation>Timbale hoch</translation>
    </message>
    <message>
        <source>Low Timbale</source>
        <translation>Timbale tief</translation>
    </message>
    <message>
        <source>High Agogo</source>
        <translation>Agogo hoch</translation>
    </message>
    <message>
        <source>Low Agogo</source>
        <translation>Agogo tief</translation>
    </message>
    <message>
        <source>Cabasa</source>
        <translation>Cabasa</translation>
    </message>
    <message>
        <source>Maracas</source>
        <translation>Maracas</translation>
    </message>
    <message>
        <source>Short Whistle</source>
        <translation>Pfeife kurz</translation>
    </message>
    <message>
        <source>Long Whistle</source>
        <translation>Pfeife lang</translation>
    </message>
    <message>
        <source>Short Guiro</source>
        <translation>Guiro kurz</translation>
    </message>
    <message>
        <source>Long Guiro</source>
        <translation>Guiro lang</translation>
    </message>
    <message>
        <source>Claves</source>
        <translation>Claves</translation>
    </message>
    <message>
        <source>Hi Wood Block</source>
        <translation>Woodblock hoch</translation>
    </message>
    <message>
        <source>Low Wood Block</source>
        <translation>Woodblock tief</translation>
    </message>
    <message>
        <source>Mute Cuica</source>
        <translation>Cuíca gedämpft</translation>
    </message>
    <message>
        <source>Open Cuica</source>
        <translation>Cuíca offen</translation>
    </message>
    <message>
        <source>Mute Triangle</source>
        <translation>Triangel gedämpft</translation>
    </message>
    <message>
        <source>Open Triangle</source>
        <translation>Triangel offen</translation>
    </message>
    <message>
        <source>Data Entry (LSB)</source>
        <translation>Dateneingabe (LSB)</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (MSB)</source>
        <translation>Nicht registrierte Parameternummer (MSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (MSB)</source>
        <translation>Registrierte Parameternummer (MSB)</translation>
    </message>
    <message>
        <source>New file</source>
        <translation>Neue Datei</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettings</name>
    <message>
        <source>processor (the graphics card is not available)</source>
        <translation>Prozessor (die Grafikkarte ist nicht verfügbar)</translation>
    </message>
    <message>
        <source>graphics card (%1)</source>
        <translation>Grafikkarte (%1)</translation>
    </message>
    <message>
        <source>Settings &gt; MIDI Models chooses between the processor and the graphics card.</source>
        <translation>In Einstellungen &gt; MIDI-Modelle wählst du zwischen Prozessor und Grafikkarte.</translation>
    </message>
    <message>
        <source>public Spaces</source>
        <translation>öffentliche Spaces</translation>
    </message>
    <message>
        <source>public Space</source>
        <translation>öffentlicher Space</translation>
    </message>
    <message>
        <source>%1 (midi-composer), %2 (Orpheus)</source>
        <translation>%1 (midi-composer), %2 (Orpheus)</translation>
    </message>
    <message>
        <source>anonymous</source>
        <translation>anonym</translation>
    </message>
    <message>
        <source>anonymous (profile &quot;%1&quot; has no usable token)</source>
        <translation>anonym (Profil „%1“ hat kein verwendbares Token)</translation>
    </message>
    <message>
        <source>profile &quot;%1&quot;</source>
        <translation>Profil „%1“</translation>
    </message>
    <message>
        <source>anonymous (%1 has no usable token)</source>
        <translation>anonym (%1 hat kein brauchbares Token)</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettingsWidget</name>
    <message>
        <source>%1: &quot;%2&quot; is not a server address.</source>
        <translation>%1: „%2“ ist keine Serveradresse.</translation>
    </message>
    <message>
        <source>%1: plain http works only for a server on this PC - a server on another machine needs an https address.</source>
        <translation>%1: Reines http funktioniert nur für einen Server auf diesem PC - ein Server auf einem anderen Rechner braucht eine https-Adresse.</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI-Modelle</translation>
    </message>
    <message>
        <source>What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every change here counts at once.</source>
        <translation>Was die Tabs MidiCreator, Song Plan und Transcribe bei jedem Lauf verwenden: wo die Modelle laufen, auf wessen Hugging-Face-Konto die Läufe auf Spaces angerechnet werden und ob MidiPilot und MCP-Clients die Modelle nutzen dürfen. Das Modell, der Modus und die Regler eines Laufs werden in den Tabs gewählt. Jede Änderung hier gilt sofort.</translation>
    </message>
    <message>
        <source>Hugging Face Spaces</source>
        <translation>Hugging Face Spaces</translation>
    </message>
    <message>
        <source>Models whose name does not end in &quot;(native)&quot; run on these servers: by default the public Hugging Face Spaces, or a local copy of a Space (for example http://127.0.0.1:7861). With such a model the prompt material - the selection or the bars - is sent to that server. A model running on this PC sends nothing anywhere.</source>
        <translation>Modelle, deren Name nicht auf „(native)“ endet, laufen auf diesen Servern: standardmäßig auf den öffentlichen Hugging-Face-Spaces oder auf einer lokalen Kopie eines Space (zum Beispiel http://127.0.0.1:7861). Bei einem solchen Modell wird das Prompt-Material - die Auswahl oder die Takte - an diesen Server gesendet. Ein Modell, das auf diesem PC läuft, sendet nichts irgendwohin.</translation>
    </message>
    <message>
        <source>midi-composer server:</source>
        <translation>midi-composer-Server:</translation>
    </message>
    <message>
        <source>Where the midi-composer models (skytnt) run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space.</source>
        <translation>Wo die midi-composer-Modelle (skytnt) laufen: auf dem Hugging-Face-Space oder auf einer lokalen Kopie davon (z. B. http://127.0.0.1:7860). Leer: der öffentliche Space.</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Standard</translation>
    </message>
    <message>
        <source>Back to the public Hugging Face Space</source>
        <translation>Zurück zum öffentlichen Hugging-Face-Space</translation>
    </message>
    <message>
        <source>Orpheus server:</source>
        <translation>Orpheus-Server:</translation>
    </message>
    <message>
        <source>Where the Orpheus models run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7861). Empty: the public Space.</source>
        <translation>Wo die Orpheus-Modelle laufen: auf dem Hugging-Face-Space oder auf einer lokalen Kopie davon (z. B. http://127.0.0.1:7861). Leer: der öffentliche Space.</translation>
    </message>
    <message>
        <source>Hugging Face account</source>
        <translation>Hugging-Face-Konto</translation>
    </message>
    <message>
        <source>Runs on a Space use the GPU quota of a Hugging Face account. Without a token they share a small anonymous quota; with one they count against your own account. The token comes from a provider profile of the MidiPilot AI page with the base URL https://router.huggingface.co/v1 and a token that starts with hf_.</source>
        <translation>Läufe auf einem Space verwenden das GPU-Kontingent eines Hugging-Face-Kontos. Ohne Token teilen sie sich ein kleines anonymes Kontingent; mit einem Token zählen sie gegen dein eigenes Konto. Das Token stammt aus einem Anbieterprofil der Seite MidiPilot AI mit der Basis-URL https://router.huggingface.co/v1 und einem Token, das mit hf_ beginnt.</translation>
    </message>
    <message>
        <source>Use the token of:</source>
        <translation>Token verwenden von:</translation>
    </message>
    <message>
        <source>The provider profile whose Hugging Face token goes with the runs on the Spaces, so they count against your account&apos;s GPU quota. The token is sent over https only, to the Spaces set above and to huggingface.co - never to another server. A Space is another author&apos;s program: a read-only token is enough and the recommended choice.
Nobody: no token is sent and the runs are anonymous.</source>
        <translation>Das Anbieterprofil, dessen Hugging-Face-Token die Läufe auf den Spaces begleitet, damit sie gegen das GPU-Kontingent deines Kontos zählen. Das Token wird nur über https gesendet, an die oben eingestellten Spaces und an huggingface.co - nie an einen anderen Server. Ein Space ist das Programm eines anderen Autors: Ein schreibgeschütztes Token genügt und ist die empfohlene Wahl.
Niemand: Es wird kein Token gesendet, und die Läufe sind anonym.</translation>
    </message>
    <message>
        <source>No provider profile with a Hugging Face token yet: save one on the &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; page.</source>
        <translation>Noch kein Anbieterprofil mit Hugging-Face-Token: Speichere eines auf der Seite &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt;.</translation>
    </message>
    <message>
        <source>AI tools</source>
        <translation>KI-Tools</translation>
    </message>
    <message>
        <source>Let MidiPilot and MCP clients use the generator and the transcriber</source>
        <translation>MidiPilot und MCP-Clients dürfen den Generator und die Transkription verwenden</translation>
    </message>
    <message>
        <source>Adds the tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (they use the Song Plan tab&apos;s language model) and build_song, and for recordings transcribe_audio, compare_with_recording and get_transcription_options, plus a steering guide for MidiPilot&apos;s agent mode and MCP clients.</source>
        <translation>Fügt die Tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (sie verwenden das Sprachmodell des Tabs Song Plan) und build_song hinzu, für Aufnahmen außerdem transcribe_audio, compare_with_recording und get_transcription_options, dazu eine Steuerungsanleitung für den Agent-Modus von MidiPilot und für MCP-Clients.</translation>
    </message>
    <message>
        <source>Every generation they start on a Space costs GPU quota; the guide tells them to ask before generating repeatedly. Transcribing and comparing run on this PC only.</source>
        <translation>Jede Generierung, die sie auf einem Space starten, kostet GPU-Kontingent; die Anleitung weist sie an, vor wiederholtem Erzeugen zu fragen. Transkribieren und Vergleichen laufen nur auf diesem PC.</translation>
    </message>
    <message>
        <source>Device</source>
        <translation>Gerät</translation>
    </message>
    <message>
        <source>Run local models on the graphics card when one can</source>
        <translation>Modelle auf diesem PC auf der Grafikkarte ausführen, wenn eine das kann</translation>
    </message>
    <message>
        <source>The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on an NVIDIA graphics card through CUDA instead of the processor. While the card cannot run them, because something is missing or there is no such card, they run on the processor.</source>
        <translation>Die Modelle auf diesem PC - in den Tabs MidiCreator, Song Plan und Transcribe - laufen über CUDA auf einer NVIDIA-Grafikkarte statt auf dem Prozessor. Solange die Karte sie nicht ausführen kann, weil etwas fehlt oder es keine solche Karte gibt, laufen sie auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>Erneut prüfen</translation>
    </message>
    <message>
        <source>Looks for the graphics card and its libraries again - after installing a driver, the CUDA Toolkit or cuDNN.</source>
        <translation>Sucht erneut nach der Grafikkarte und ihren Bibliotheken - nach der Installation eines Treibers, des CUDA Toolkits oder von cuDNN.</translation>
    </message>
    <message>
        <source>Models on this PC</source>
        <translation>Modelle auf diesem PC</translation>
    </message>
    <message>
        <source>The models that run inside the editor are stored in this folder. &quot;Models...&quot; downloads them, searches Hugging Face for more, or adds a folder of your own - nothing is downloaded unasked.</source>
        <translation>Die Modelle, die im Editor laufen, liegen in diesem Ordner. „Modelle...“ lädt sie herunter, durchsucht Hugging Face nach weiteren oder fügt einen eigenen Ordner hinzu - nichts wird ungefragt heruntergeladen.</translation>
    </message>
    <message>
        <source>Folder:</source>
        <translation>Ordner:</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ordner öffnen</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelle...</translation>
    </message>
    <message>
        <source>The model manager: download models and the runtime they run on, search Hugging Face, add your own folder</source>
        <translation>Der Modellmanager: Modelle und die Runtime, auf der sie laufen, herunterladen, Hugging Face durchsuchen, eigenen Ordner hinzufügen</translation>
    </message>
    <message>
        <source>Song building</source>
        <translation>Song-Erstellung</translation>
    </message>
    <message>
        <source>Fill sections to the end</source>
        <translation>Abschnitte bis zum Ende füllen</translation>
    </message>
    <message>
        <source>When one run of the model does not reach a section&apos;s end, a second run continues the missing bars.</source>
        <translation>Erreicht ein Lauf des Modells das Ende eines Abschnitts nicht, führt ein zweiter Lauf die fehlenden Takte weiter.</translation>
    </message>
    <message>
        <source>A generation is running and keeps its server - the addresses can be changed when it is done.</source>
        <translation>Eine Generierung läuft und behält ihren Server - die Adressen lassen sich ändern, wenn sie fertig ist.</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer-Server</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus-Server</translation>
    </message>
    <message>
        <source>Nobody (anonymous runs)</source>
        <translation>Niemand (anonyme Läufe)</translation>
    </message>
    <message>
        <source>%1 (no usable Hugging Face token)</source>
        <translation>%1 (kein verwendbares Hugging-Face-Token)</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen.</translation>
    </message>
    <message>
        <source>The graphics card is looked for when this page is shown.</source>
        <translation>Die Grafikkarte wird gesucht, wenn diese Seite angezeigt wird.</translation>
    </message>
    <message>
        <source>Models on this PC run on the graphics card: %1.</source>
        <translation>Modelle auf diesem PC laufen auf der Grafikkarte: %1.</translation>
    </message>
    <message>
        <source>Graphics card ready (%1). Models on this PC run on the processor.</source>
        <translation>Grafikkarte bereit (%1). Modelle auf diesem PC laufen auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Models on this PC run on the processor. %1</source>
        <translation>Modelle auf diesem PC laufen auf dem Prozessor. %1</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1 is not installed yet - &quot;Models...&quot; downloads it.</source>
        <translation>Runtime: ONNX Runtime %1 ist noch nicht installiert - „Modelle...“ lädt sie herunter.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime: ONNX Runtime %1, auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime: ONNX Runtime %1, auf dem Prozessor und der Grafikkarte.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Starte den Editor neu, um sie zu verwenden.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - &quot;Models...&quot; downloads it again.</source>
        <translation>Die Runtime in %1 hat ihre Prüfung nicht bestanden (%2) - „Modelle...“ lädt sie erneut herunter.</translation>
    </message>
    <message>
        <source>The token entered for the provider &quot;Hugging Face&quot; on that page can be used as well. It goes to a Space only after you choose it here.</source>
        <translation>Das Token, das dort für den Anbieter „Hugging Face“ eingegeben wurde, kann ebenfalls verwendet werden. Es geht erst an einen Space, nachdem du es hier auswählst.</translation>
    </message>
</context>
<context>
    <name>MidiPilotAuth</name>
    <message>
        <source>Using ChatGPT plan - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>ChatGPT-Abo wird verwendet - &lt;a href=&quot;%1&quot;&gt;Nutzung verwalten&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan limit reached - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Limit des ChatGPT-Abos erreicht - &lt;a href=&quot;%1&quot;&gt;Nutzung verwalten&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT sign-in needed - &lt;a href=&quot;%1&quot;&gt;Sign in&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>ChatGPT-Anmeldung nötig - &lt;a href=&quot;%1&quot;&gt;Anmelden&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan not available - &lt;a href=&quot;%1&quot;&gt;Settings&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>ChatGPT-Abo nicht verfügbar - &lt;a href=&quot;%1&quot;&gt;Einstellungen&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Using API key</source>
        <translation>API-Schlüssel wird verwendet</translation>
    </message>
    <message>
        <source>Local endpoint</source>
        <translation>Lokaler Endpunkt</translation>
    </message>
    <message>
        <source>Your ChatGPT plan&apos;s usage for MidiEditor AI is used up for now.</source>
        <translation>Die Nutzung deines ChatGPT-Abos für MidiEditor AI ist vorerst aufgebraucht.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin.</source>
        <translation>Dieses ChatGPT-Konto oder dieser Workspace kann sein Abo nicht in MidiEditor AI nutzen. Prüfe dein Abo oder frage den Admin deines Workspace.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again to keep using your plan.</source>
        <translation>Deine ChatGPT-Anmeldung ist abgelaufen. Melde dich erneut an, um dein Abo weiter zu nutzen.</translation>
    </message>
    <message>
        <source>MidiPilot now uses your OpenAI API key - requests are billed to your API account. This applies from your next request; nothing was resent.</source>
        <translation>MidiPilot verwendet jetzt deinen OpenAI-API-Schlüssel - Anfragen werden deinem API-Konto berechnet. Das gilt ab deiner nächsten Anfrage; nichts wurde erneut gesendet.</translation>
    </message>
</context>
<context>
    <name>MidiPilotWidget</name>
    <message>
        <source>The running request was stopped because you signed out of ChatGPT.</source>
        <translation>Die laufende Anfrage wurde gestoppt, weil du dich von ChatGPT abgemeldet hast.</translation>
    </message>
    <message>
        <source>Simple: single-shot edits
Agent: multi-step autonomous editing
Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you listen to the variants and keep one</source>
        <translation>Einfach: Einzelbearbeitungen in einem Schritt
Agent: mehrstufige autonome Bearbeitung
Creator: Takte beschreiben - das MIDI-Modell des Tabs MidiCreator schreibt sie, du hörst dir die Varianten an und behältst eine</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT-Abo</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>API-Schlüssel</translation>
    </message>
    <message>
        <source>How MidiPilot pays for OpenAI requests: your ChatGPT plan (sign in with ChatGPT in Settings) or your OpenAI API key.
Applies to your next request.</source>
        <translation>Wie MidiPilot OpenAI-Anfragen bezahlt: über dein ChatGPT-Abo (in den Einstellungen mit ChatGPT anmelden) oder über deinen OpenAI-API-Schlüssel.
Gilt für deine nächste Anfrage.</translation>
    </message>
    <message>
        <source>The ChatGPT plan is not available on this system.</source>
        <translation>Das ChatGPT-Abo ist auf diesem System nicht verfügbar.</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Modellliste vom Anbieter aktualisieren</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Prompt-Profile…</translation>
    </message>
    <message>
        <source>Save connection as provider profile…</source>
        <translation>Verbindung als Anbieterprofil speichern…</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Eine ChatGPT-Anmeldung kann nicht als Anbieterprofil gespeichert werden.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Anbieterprofil speichern</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model):</source>
        <translation>Name für diesen Endpunkt (Anbieter, Basis-URL, API-Schlüssel und Modell):</translation>
    </message>
    <message>
        <source>A provider profile named &quot;%1&quot; already exists. Overwrite it?</source>
        <translation>Ein Anbieterprofil namens „%1“ existiert bereits. Überschreiben?</translation>
    </message>
    <message>
        <source>Could not store the provider profile.</source>
        <translation>Das Anbieterprofil konnte nicht gespeichert werden.</translation>
    </message>
    <message>
        <source>Provider profile saved: %1</source>
        <translation>Anbieterprofil gespeichert: %1</translation>
    </message>
    <message>
        <source>Retry tool support for this model</source>
        <translation>Tool-Unterstützung für dieses Modell erneut versuchen</translation>
    </message>
    <message>
        <source>Tool support flag cleared</source>
        <translation>Markierung für Tool-Unterstützung gelöscht</translation>
    </message>
    <message>
        <source>Tool support will be retried for %1</source>
        <translation>Die Tool-Unterstützung wird für %1 erneut versucht</translation>
    </message>
    <message>
        <source>ChatGPT plan not available on this system</source>
        <translation>ChatGPT-Abo auf diesem System nicht verfügbar</translation>
    </message>
    <message>
        <source>The ChatGPT plan can&apos;t be used on this system.
Switch the OpenAI entry to &quot;API key&quot;, or pick another provider.</source>
        <translation>Das ChatGPT-Abo kann auf diesem System nicht verwendet werden.
Stelle den OpenAI-Eintrag auf „API-Schlüssel“ um oder wähle einen anderen Anbieter.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings</source>
        <translation>In den Einstellungen mit ChatGPT anmelden</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings to use your ChatGPT plan.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Melde dich in den Einstellungen mit ChatGPT an, um dein ChatGPT-Abo zu nutzen.
MidiPilot kann MIDI-Ereignisse analysieren, umwandeln und erzeugen.</translation>
    </message>
    <message>
        <source>Grant plan access in Settings</source>
        <translation>Abo-Zugriff in den Einstellungen erteilen</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in doesn&apos;t allow plan usage yet.
Open Settings and choose Grant access on the account card.</source>
        <translation>Deine ChatGPT-Anmeldung erlaubt noch keine Abo-Nutzung.
Öffne die Einstellungen und wähle auf der Kontokarte „Zugriff erteilen“.</translation>
    </message>
    <message>
        <source>ChatGPT plan not available for this account</source>
        <translation>ChatGPT-Abo für dieses Konto nicht verfügbar</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.
Switch the OpenAI entry to &quot;API key&quot;, or sign in with another account.</source>
        <translation>Dieses ChatGPT-Konto oder dieser Workspace kann sein Abo nicht in MidiEditor AI nutzen.
Stelle den OpenAI-Eintrag auf „API-Schlüssel“ um oder melde dich mit einem anderen Konto an.</translation>
    </message>
    <message>
        <source>Load your plan&apos;s models</source>
        <translation>Modelle deines Abos laden</translation>
    </message>
    <message>
        <source>Click the refresh button next to the model list to load the models of your ChatGPT plan, then pick one.</source>
        <translation>Klicke auf die Aktualisieren-Schaltfläche neben der Modellliste, um die Modelle deines ChatGPT-Abos zu laden, und wähle dann eines.</translation>
    </message>
    <message>
        <source>Enter your API key in Settings to get started.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Gib in den Einstellungen deinen API-Schlüssel ein, um loszulegen.
MidiPilot kann MIDI-Ereignisse analysieren, umwandeln und erzeugen.</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.</source>
        <translation>Das Live-Streaming ist für dieses Modell in dieser Sitzung sowohl im Einfach- als auch im Agent-Modus fehlgeschlagen. Öffne die MidiPilot-Einstellungen und klicke auf „Streaming erzwingen“, um es erneut zu versuchen.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>Das Live-Streaming ist in dieser Sitzung im Einfach-Modus fehlgeschlagen. Der Agent-Modus streamt weiterhin. Öffne die MidiPilot-Einstellungen und klicke auf „Streaming erzwingen“, um es erneut zu versuchen.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>Das Live-Streaming ist in dieser Sitzung im Agent-Modus fehlgeschlagen. Der Einfach-Modus streamt weiterhin. Öffne die MidiPilot-Einstellungen und klicke auf „Streaming erzwingen“, um es erneut zu versuchen.</translation>
    </message>
    <message>
        <source>(click ↻ to load installed models)</source>
        <translation>(auf ↻ klicken, um installierte Modelle zu laden)</translation>
    </message>
    <message>
        <source>(click ↻ to load your plan&apos;s models)</source>
        <translation>(auf ↻ klicken, um die Modelle deines Abos zu laden)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(anmelden, um die Modelle deines Abos zu laden)</translation>
    </message>
    <message>
        <source>(click ↻ to load this endpoint&apos;s models)</source>
        <translation>(auf ↻ klicken, um die Modelle dieses Endpunkts zu laden)</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings first.</source>
        <translation>Melde dich zuerst in den Einstellungen mit ChatGPT an.</translation>
    </message>
    <message>
        <source>Fetching your plan&apos;s models…</source>
        <translation>Die Modelle deines Abos werden abgerufen…</translation>
    </message>
    <message>
        <source>Set the endpoint&apos;s base URL in MidiPilot Settings first.</source>
        <translation>Lege zuerst die Basis-URL des Endpunkts in den MidiPilot-Einstellungen fest.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Modelle von %1 werden abgerufen…</translation>
    </message>
    <message>
        <source>Model refresh failed: %1</source>
        <translation>Modellaktualisierung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Gestoppt</translation>
    </message>
    <message>
        <source>MidiPilot request was stopped.</source>
        <translation>Die MidiPilot-Anfrage wurde gestoppt.</translation>
    </message>
    <message>
        <source>Show Mode: MidiPilot is locked. Ask the presenter to pass you the hat to drive the AI.</source>
        <translation>Präsentationsmodus: MidiPilot ist gesperrt. Bitte den Präsentator, dir das Bearbeitungsrecht zu übergeben, damit du die KI steuern kannst.</translation>
    </message>
    <message>
        <source>Stopped the running request — click New Chat again to clear</source>
        <translation>Die laufende Anfrage wurde gestoppt — klicke erneut auf „Neuer Chat“, um zu leeren</translation>
    </message>
    <message>
        <source>Attach files</source>
        <translation>Dateien anhängen</translation>
    </message>
    <message>
        <source>Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)</source>
        <translation>Bilder, PDFs und Text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Entfernen</translation>
    </message>
    <message>
        <source>Rough estimate for the attachments. In Agent mode the whole conversation, attachments included, is sent again with every step.</source>
        <translation>Grobe Schätzung für die Anhänge. Im Agent-Modus wird die ganze Unterhaltung samt Anhängen bei jedem Schritt erneut gesendet.</translation>
    </message>
    <message>
        <source>MidiPilot request failed: %1</source>
        <translation>MidiPilot-Anfrage fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Connection change applies to your next request.</source>
        <translation>Die Änderung der Verbindung gilt für deine nächste Anfrage.</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your ChatGPT plan</source>
        <translation>OpenAI: Deine nächste Anfrage nutzt dein ChatGPT-Abo</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your API key</source>
        <translation>OpenAI: Deine nächste Anfrage nutzt deinen API-Schlüssel</translation>
    </message>
    <message>
        <source>Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT&apos;s own settings page (Manage usage).</source>
        <translation>Anfragen nutzen dein ChatGPT-Abo. OpenAI zeigt die Abo-Nutzung nur auf der eigenen Einstellungsseite von ChatGPT (Nutzung verwalten).</translation>
    </message>
    <message>
        <source>The usage your ChatGPT plan allows MidiEditor AI is used up for now. MidiPilot does not switch to your API key on its own.</source>
        <translation>Die Nutzung, die dein ChatGPT-Abo MidiEditor AI erlaubt, ist vorerst aufgebraucht. MidiPilot wechselt nicht von selbst zu deinem API-Schlüssel.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings &gt; MidiPilot AI to use your plan.</source>
        <translation>Melde dich unter Einstellungen &gt; MidiPilot AI mit ChatGPT an, um dein Abo zu nutzen.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.</source>
        <translation>Dieses ChatGPT-Konto oder dieser Workspace kann sein Abo nicht in MidiEditor AI nutzen.</translation>
    </message>
    <message>
        <source>Requests are billed to the account of the API key set in Settings.</source>
        <translation>Anfragen werden dem Konto des in den Einstellungen gesetzten API-Schlüssels in Rechnung gestellt.</translation>
    </message>
    <message>
        <source>Requests go to a server that needs no API key.</source>
        <translation>Anfragen gehen an einen Server, der keinen API-Schlüssel braucht.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Nutzung verwalten</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Erneut anmelden</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Stattdessen API-Schlüssel nutzen</translation>
    </message>
    <message>
        <source>Switch MidiPilot to your OpenAI API key for your next request. Those requests are billed to your API account.</source>
        <translation>MidiPilot für deine nächste Anfrage auf deinen OpenAI-API-Schlüssel umstellen. Diese Anfragen werden deinem API-Konto in Rechnung gestellt.</translation>
    </message>
    <message>
        <source>Add an API key...</source>
        <translation>API-Schlüssel hinzufügen...</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Abo erneut versuchen</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan again from your next request.</source>
        <translation>Dein ChatGPT-Abo ab der nächsten Anfrage wieder verwenden.</translation>
    </message>
    <message>
        <source>MidiPilot will try your ChatGPT plan again with your next request.</source>
        <translation>MidiPilot versucht es mit deiner nächsten Anfrage erneut mit deinem ChatGPT-Abo.</translation>
    </message>
    <message>
        <source>Wait for the current request to finish, then switch.</source>
        <translation>Warte, bis die aktuelle Anfrage beendet ist, und wechsle dann.</translation>
    </message>
    <message>
        <source>Using your OpenAI API key</source>
        <translation>Dein OpenAI-API-Schlüssel wird verwendet</translation>
    </message>
    <message>
        <source>Saved endpoint &quot;%1&quot; (provider, base URL, API key and model).
Pick another entry to switch the connection in one step.</source>
        <translation>Endpunkt „%1“ gespeichert (Anbieter, Basis-URL, API-Schlüssel und Modell).
Wähle einen anderen Eintrag, um die Verbindung in einem Schritt zu wechseln.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider
profile appears as its own entry.</source>
        <translation>Wohin Anfragen gehen. Unter dem Trennstrich erscheint jedes gespeicherte Anbieterprofil
als eigener Eintrag.</translation>
    </message>
    <message>
        <source>Provider profile: %1 - this endpoint needs an API key</source>
        <translation>Anbieterprofil: %1 - dieser Endpunkt braucht einen API-Schlüssel</translation>
    </message>
    <message>
        <source>Provider profile: %1</source>
        <translation>Anbieterprofil: %1</translation>
    </message>
    <message>
        <source>Agent finished without making any MIDI changes — nothing to review.</source>
        <translation>Der Agent wurde beendet, ohne MIDI-Änderungen vorzunehmen — nichts zu prüfen.</translation>
    </message>
    <message>
        <source>Some attachments could not be saved with the conversation</source>
        <translation>Einige Anhänge konnten nicht mit der Unterhaltung gespeichert werden</translation>
    </message>
    <message>
        <source>Conversation history</source>
        <translation>Unterhaltungsverlauf</translation>
    </message>
    <message>
        <source>Search…</source>
        <translation>Suchen…</translation>
    </message>
    <message>
        <source>No saved conversations</source>
        <translation>Keine gespeicherten Unterhaltungen</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Öffnen</translation>
    </message>
    <message>
        <source>Delete conversation</source>
        <translation>Unterhaltung löschen</translation>
    </message>
    <message>
        <source>Clear all history</source>
        <translation>Gesamten Verlauf löschen</translation>
    </message>
    <message>
        <source>Clear History</source>
        <translation>Verlauf löschen</translation>
    </message>
    <message>
        <source>Delete all saved conversations?</source>
        <translation>Alle gespeicherten Unterhaltungen löschen?</translation>
    </message>
    <message>
        <source>This cannot be undone.</source>
        <translation>Das kann nicht rückgängig gemacht werden.</translation>
    </message>
    <message>
        <source>Stopped the running request — open the conversation again to load it</source>
        <translation>Die laufende Anfrage wurde gestoppt — öffne die Unterhaltung erneut, um sie zu laden</translation>
    </message>
    <message>
        <source>This file&apos;s preset names another provider - keeping your ChatGPT plan.</source>
        <translation>Die Voreinstellung dieser Datei nennt einen anderen Anbieter - dein ChatGPT-Abo bleibt erhalten.</translation>
    </message>
    <message>
        <source>📋 Provider profile &quot;%1&quot; applied from this file&apos;s preset.</source>
        <translation>📋 Anbieterprofil „%1“ aus der Voreinstellung dieser Datei angewendet.</translation>
    </message>
    <message>
        <source>📋 This file&apos;s preset asks for provider profile &quot;%1&quot;, which does not exist here - using the preset&apos;s provider and model instead.</source>
        <translation>📋 Die Voreinstellung dieser Datei verlangt das Anbieterprofil „%1“, das hier nicht existiert - stattdessen werden Anbieter und Modell der Voreinstellung verwendet.</translation>
    </message>
    <message>
        <source>Pass either bpm or microsecondsPerQuarter, not both.</source>
        <translation>Gib entweder bpm oder microsecondsPerQuarter an, nicht beides.</translation>
    </message>
    <message>
        <source>Invalid microsecondsPerQuarter (must be an integer 60060-16777215; 500000 = 120 BPM).</source>
        <translation>Ungültiger Wert für microsecondsPerQuarter (muss eine ganze Zahl von 60060-16777215 sein; 500000 = 120 BPM).</translation>
    </message>
    <message>
        <source>Invalid BPM value (must be 3.58-999).</source>
        <translation>Ungültiger BPM-Wert (muss 3.58-999 sein).</translation>
    </message>
    <message>
        <source>A tempo below 3.58 BPM cannot be stored in a MIDI file.</source>
        <translation>Ein Tempo unter 3.58 BPM kann nicht in einer MIDI-Datei gespeichert werden.</translation>
    </message>
    <message>
        <source>Give the tempo as bpm or as microsecondsPerQuarter.</source>
        <translation>Gib das Tempo als bpm oder als microsecondsPerQuarter an.</translation>
    </message>
    <message>
        <source>No events found in the specified range.</source>
        <translation>Im angegebenen Bereich wurden keine Ereignisse gefunden.</translation>
    </message>
    <message>
        <source>No events of the requested types found in the specified range.</source>
        <translation>Im angegebenen Bereich wurden keine Ereignisse der gewünschten Typen gefunden.</translation>
    </message>
    <message numerus="yes">
        <source>Models updated (%n entry(ies))</source>
        <translation>
            <numerusform>Modelle aktualisiert (%n Eintrag)</numerusform>
            <numerusform>Modelle aktualisiert (%n Einträge)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The selected model does not support tool calling and cannot be used in Agent mode.

Pick a different model in Settings → AI (look for tool/function-calling support), or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below - the check is also repeated automatically after %n day(s).</source>
        <translation>
            <numerusform>⚠ Das gewählte Modell unterstützt keine Tool-Aufrufe und kann im Agent-Modus nicht verwendet werden.

Wähle in Einstellungen → KI ein anderes Modell (achte auf Unterstützung für Tool- bzw. Funktionsaufrufe) oder wechsle diesen Chat in den Einfach-Modus.

Wenn du glaubst, dass dieses Modell Tools aufrufen kann, wähle unten im ⚙-Menü „Tool-Unterstützung für dieses Modell erneut versuchen“ - die Prüfung wird außerdem nach %n Tag automatisch wiederholt.</numerusform>
            <numerusform>⚠ Das gewählte Modell unterstützt keine Tool-Aufrufe und kann im Agent-Modus nicht verwendet werden.

Wähle in Einstellungen → KI ein anderes Modell (achte auf Unterstützung für Tool- bzw. Funktionsaufrufe) oder wechsle diesen Chat in den Einfach-Modus.

Wenn du glaubst, dass dieses Modell Tools aufrufen kann, wähle unten im ⚙-Menü „Tool-Unterstützung für dieses Modell erneut versuchen“ - die Prüfung wird außerdem nach %n Tagen automatisch wiederholt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n msg(s)</source>
        <translation>
            <numerusform>%n Nachricht</numerusform>
            <numerusform>%n Nachrichten</numerusform>
        </translation>
    </message>
    <message>
        <source>Today</source>
        <translation>Heute</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>Gestern</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Einfach+Agent)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Einfach)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agent)</translation>
    </message>
    <message>
        <source>No file loaded</source>
        <translation>Keine Datei geladen</translation>
    </message>
    <message>
        <source>Welcome to MidiPilot</source>
        <translation>Willkommen bei MidiPilot</translation>
    </message>
    <message>
        <source>Open Settings</source>
        <translation>Einstellungen öffnen</translation>
    </message>
    <message>
        <source>New Chat — clear current conversation</source>
        <translation>Neuer Chat — aktuelle Unterhaltung leeren</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Einfach</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>Agent</translation>
    </message>
    <message>
        <source>Creator</source>
        <translation>Creator</translation>
    </message>
    <message>
        <source>Agent (PR)</source>
        <translation>Agent (PR)</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Senden</translation>
    </message>
    <message>
        <source>Stop Agent</source>
        <translation>Agent stoppen</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>Bereit</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Einstellungen</translation>
    </message>
    <message>
        <source>Save AI Preset</source>
        <translation>KI-Voreinstellung speichern</translation>
    </message>
    <message>
        <source>No file is currently open.</source>
        <translation>Es ist derzeit keine Datei geöffnet.</translation>
    </message>
    <message>
        <source>%1 - waiting for your answer</source>
        <comment>agent step</comment>
        <translation>%1 - wartet auf deine Antwort</translation>
    </message>
    <message>
        <source>%1 - retrying</source>
        <comment>agent step</comment>
        <translation>%1 - neuer Versuch</translation>
    </message>
    <message>
        <source>%1 - failed</source>
        <comment>agent step</comment>
        <translation>%1 - fehlgeschlagen</translation>
    </message>
    <message>
        <source>Agent Steps</source>
        <translation>Agent-Schritte</translation>
    </message>
    <message>
        <source>Steps (%1/%2)</source>
        <extracomment>header of the Agent Steps pane: %1 steps done of %2</extracomment>
        <translation>Schritte (%1/%2)</translation>
    </message>
    <message>
        <source>Agent self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Agent-Selbstkorrektur-Versuch %1/%2: %3</translation>
    </message>
    <message>
        <source>Retrying (%1/%2)...</source>
        <translation>Neuer Versuch (%1/%2)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot... (Enter to send, Shift+Enter for newline)</source>
        <translation>MidiPilot fragen... (Eingabe zum Senden, Umschalt+Eingabe für neue Zeile)</translation>
    </message>
    <message>
        <source>Attach files - pictures, PDFs, text files and more
(you can also drop them on the panel or paste a screenshot)</source>
        <translation>Dateien anhängen - Bilder, PDFs, Textdateien und mehr
(du kannst sie auch auf den Bereich ziehen oder einen Screenshot einfügen)</translation>
    </message>
    <message>
        <source>Token usage: last request | session total
Scissors icon (✂) = output token limit active</source>
        <translation>Token-Verbrauch: letzte Anfrage | Sitzung gesamt
Scherensymbol (✂) = Token-Limit für die Ausgabe aktiv</translation>
    </message>
    <message>
        <source>Counting notes...</source>
        <translation>Noten werden gezählt...</translation>
    </message>
    <message>
        <source>Analyzing chord progressions...</source>
        <translation>Akkordfolgen werden analysiert...</translation>
    </message>
    <message>
        <source>Tuning virtual instruments...</source>
        <translation>Virtuelle Instrumente werden gestimmt...</translation>
    </message>
    <message>
        <source>Checking harmony...</source>
        <translation>Harmonie wird geprüft...</translation>
    </message>
    <message>
        <source>Crunching MIDI data...</source>
        <translation>MIDI-Daten werden durchgekaut...</translation>
    </message>
    <message>
        <source>Polishing melodies...</source>
        <translation>Melodien werden auf Hochglanz poliert...</translation>
    </message>
    <message>
        <source>Transposing stuff...</source>
        <translation>Zeug wird transponiert...</translation>
    </message>
    <message>
        <source>Quantizing to the grid...</source>
        <translation>Quantisierung auf das Raster...</translation>
    </message>
    <message>
        <source>Calculating optimal velocity...</source>
        <translation>Optimale Anschlagstärke wird berechnet...</translation>
    </message>
    <message>
        <source>Arranging voices...</source>
        <translation>Stimmen werden arrangiert...</translation>
    </message>
    <message>
        <source>Warming up the synths...</source>
        <translation>Die Synthesizer laufen warm...</translation>
    </message>
    <message>
        <source>Double-checking the time signature...</source>
        <translation>Die Taktart wird noch einmal geprüft...</translation>
    </message>
    <message>
        <source>Choosing the perfect octave...</source>
        <translation>Die perfekte Oktave wird ausgesucht...</translation>
    </message>
    <message>
        <source>Resolving dissonances...</source>
        <translation>Dissonanzen werden aufgelöst...</translation>
    </message>
    <message>
        <source>Fine-tuning dynamics...</source>
        <translation>Dynamik wird feinjustiert...</translation>
    </message>
    <message>
        <source>Mixing channels...</source>
        <translation>Kanäle werden gemischt...</translation>
    </message>
    <message>
        <source>Balancing frequencies...</source>
        <translation>Frequenzen werden ausbalanciert...</translation>
    </message>
    <message>
        <source>Aligning staccatos...</source>
        <translation>Staccati werden ausgerichtet...</translation>
    </message>
    <message>
        <source>Calibrating the sustain pedal...</source>
        <translation>Das Haltepedal wird kalibriert...</translation>
    </message>
    <message>
        <source>Stacking harmonics...</source>
        <translation>Obertöne werden gestapelt...</translation>
    </message>
    <message>
        <source>Adding musical rizz...</source>
        <translation>Musikalischer Charme wird aufgetragen...</translation>
    </message>
    <message>
        <source>Making it slap...</source>
        <translation>Es wird richtig fett...</translation>
    </message>
    <message>
        <source>Adding groove...</source>
        <translation>Groove wird hinzugefügt...</translation>
    </message>
    <message>
        <source>Vibing with the tempo...</source>
        <translation>Im Tempo wird mitgewippt...</translation>
    </message>
    <message>
        <source>Generating fresh bars...</source>
        <translation>Frische Takte werden erzeugt...</translation>
    </message>
    <message>
        <source>Dropping the beat...</source>
        <translation>Der Beat droppt gleich...</translation>
    </message>
    <message>
        <source>Cooking up a masterpiece...</source>
        <translation>Ein Meisterwerk wird zusammengebraut...</translation>
    </message>
    <message>
        <source>Sprinkling reverb...</source>
        <translation>Hall wird darübergestreut...</translation>
    </message>
    <message>
        <source>Rolling out the red carpet for notes...</source>
        <translation>Für die Noten wird der rote Teppich ausgerollt...</translation>
    </message>
    <message>
        <source>Turning it up to eleven...</source>
        <translation>Der Regler geht auf elf...</translation>
    </message>
    <message>
        <source>Making the bass go brrrr...</source>
        <translation>Der Bass macht brrrr...</translation>
    </message>
    <message>
        <source>Yeeting bad notes...</source>
        <translation>Schiefe Noten fliegen raus...</translation>
    </message>
    <message>
        <source>Adding extra sauce...</source>
        <translation>Eine Extraportion Soße kommt dazu...</translation>
    </message>
    <message>
        <source>Putting the lit in polyphonic literature...</source>
        <translation>Mehr Feuer in die Polyphonie...</translation>
    </message>
    <message>
        <source>Achieving maximum bop...</source>
        <translation>Maximaler Ohrwurm-Faktor wird angesteuert...</translation>
    </message>
    <message>
        <source>Composing like it&apos;s 1791...</source>
        <translation>Komponiert wird wie anno 1791...</translation>
    </message>
    <message>
        <source>Channeling inner Mozart...</source>
        <translation>Der innere Mozart wird kanalisiert...</translation>
    </message>
    <message>
        <source>Consulting the music theory gods...</source>
        <translation>Die Götter der Musiktheorie werden befragt...</translation>
    </message>
    <message>
        <source>Summoning the ghost of Beethoven...</source>
        <translation>Der Geist Beethovens wird beschworen...</translation>
    </message>
    <message>
        <source>Asking Bach for permission...</source>
        <translation>Bach wird um Erlaubnis gefragt...</translation>
    </message>
    <message>
        <source>Borrowing Chopin&apos;s left hand...</source>
        <translation>Chopins linke Hand wird ausgeliehen...</translation>
    </message>
    <message>
        <source>Debussy would be proud...</source>
        <translation>Debussy wäre stolz...</translation>
    </message>
    <message>
        <source>Vivaldi called, he wants his tempo back...</source>
        <translation>Vivaldi hat angerufen, er will sein Tempo zurück...</translation>
    </message>
    <message>
        <source>Defragmenting the MIDI bus...</source>
        <translation>Der MIDI-Bus wird defragmentiert...</translation>
    </message>
    <message>
        <source>Reticulating musical splines...</source>
        <translation>Musikalische Splines werden retikuliert...</translation>
    </message>
    <message>
        <source>Converting feelings to hex...</source>
        <translation>Gefühle werden in Hex umgewandelt...</translation>
    </message>
    <message>
        <source>Compiling emotions into bytecode...</source>
        <translation>Emotionen werden zu Bytecode kompiliert...</translation>
    </message>
    <message>
        <source>Running notes through the algorithm...</source>
        <translation>Noten werden durch den Algorithmus gejagt...</translation>
    </message>
    <message>
        <source>Optimizing semibreve throughput...</source>
        <translation>Der Durchsatz ganzer Noten wird optimiert...</translation>
    </message>
    <message>
        <source>Garbage-collecting unused rests...</source>
        <translation>Ungenutzte Pausen kommen in die Müllabfuhr...</translation>
    </message>
    <message>
        <source>Allocating memory for vibes...</source>
        <translation>Arbeitsspeicher für gute Stimmung wird reserviert...</translation>
    </message>
    <message>
        <source>Teaching the AI to feel rhythm...</source>
        <translation>Der KI wird Rhythmusgefühl beigebracht...</translation>
    </message>
    <message>
        <source>Bribing the metronome...</source>
        <translation>Das Metronom wird bestochen...</translation>
    </message>
    <message>
        <source>Negotiating with middle C...</source>
        <translation>Mit dem mittleren C wird verhandelt...</translation>
    </message>
    <message>
        <source>Convincing the sharps to be natural...</source>
        <translation>Den Kreuzen wird beigebracht, natürlich zu sein...</translation>
    </message>
    <message>
        <source>Apologizing to the neighbors...</source>
        <translation>Bei den Nachbarn wird sich entschuldigt...</translation>
    </message>
    <message>
        <source>Hiding the wrong notes...</source>
        <translation>Die falschen Töne werden versteckt...</translation>
    </message>
    <message>
        <source>Pretending to know music theory...</source>
        <translation>Es wird so getan, als hätte man Ahnung von Musiktheorie...</translation>
    </message>
    <message>
        <source>Googling what a fermata is...</source>
        <translation>Es wird gegoogelt, was eine Fermate ist...</translation>
    </message>
    <message>
        <source>Telling the rests to be patient...</source>
        <translation>Den Pausen wird gesagt, sie sollen sich gedulden...</translation>
    </message>
    <message>
        <source>Feeding the MIDI hamster...</source>
        <translation>Der MIDI-Hamster wird gefüttert...</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode — constrains output to game rules
(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)</source>
        <translation>FFXIV-Barden-Performance-Modus aktivieren — beschränkt die Ausgabe auf die Spielregeln
(Bereich C3-C6, monophon, max. 8 Spuren, FFXIV-Instrumentennamen)</translation>
    </message>
    <message>
        <source>off</source>
        <comment>reasoning effort, short</comment>
        <translation>aus</translation>
    </message>
    <message>
        <source>low</source>
        <comment>reasoning effort, short</comment>
        <translation>niedr.</translation>
    </message>
    <message>
        <source>med</source>
        <comment>reasoning effort, short for medium</comment>
        <translation>mittel</translation>
    </message>
    <message>
        <source>high</source>
        <comment>reasoning effort, short</comment>
        <translation>hoch</translation>
    </message>
    <message>
        <source>xhigh</source>
        <comment>reasoning effort, short for extra high</comment>
        <translation>s.hoch</translation>
    </message>
    <message>
        <source>max</source>
        <comment>reasoning effort, short for maximum</comment>
        <translation>max</translation>
    </message>
    <message>
        <source>MidiPilot Settings...</source>
        <translation>MidiPilot-Einstellungen...</translation>
    </message>
    <message>
        <source>Save AI preset for this file...</source>
        <translation>KI-Voreinstellung für diese Datei speichern...</translation>
    </message>
    <message>
        <source>Not configured</source>
        <translation>Nicht konfiguriert</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Spur %1</translation>
    </message>
    <message>
        <source>Ch %1</source>
        <comment>channel, short</comment>
        <translation>Kan %1</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Takt %1</translation>
    </message>
    <message numerus="yes">
        <source>%n selected</source>
        <extracomment>number of selected events</extracomment>
        <translation>
            <numerusform>%n ausgewählt</numerusform>
            <numerusform>%n ausgewählt</numerusform>
        </translation>
    </message>
    <message>
        <source>New Chat</source>
        <translation>Neuer Chat</translation>
    </message>
    <message>
        <source>Start a new conversation?</source>
        <translation>Neue Unterhaltung beginnen?</translation>
    </message>
    <message>
        <source>This will clear the current chat history and token counters.</source>
        <translation>Dadurch werden der aktuelle Chatverlauf und die Token-Zähler geleert.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is too large to attach.</source>
        <translation>„%1“ ist zu groß zum Anhängen.</translation>
    </message>
    <message numerus="yes">
        <source>≈ %Ln token(s)</source>
        <translation>
            <numerusform>≈ %Ln Token</numerusform>
            <numerusform>≈ %Ln Token</numerusform>
        </translation>
    </message>
    <message>
        <source>Processing...</source>
        <translation>Wird verarbeitet...</translation>
    </message>
    <message>
        <source>Agent running...</source>
        <translation>Agent läuft...</translation>
    </message>
    <message>
        <source>Model does not support tools</source>
        <translation>Das Modell unterstützt keine Tools</translation>
    </message>
    <message>
        <source>Not during a live session</source>
        <translation>Nicht während einer Live-Sitzung</translation>
    </message>
    <message>
        <source>Note: Sending %1 surrounding events (~%2 tokens). Consider reducing the context range in Settings if responses are slow.</source>
        <translation>Hinweis: %1 umgebende Ereignisse (ca. %2 Token) werden gesendet. Verkleinere bei langsamen Antworten ggf. den Kontextbereich in den Einstellungen.</translation>
    </message>
    <message>
        <source>Actions applied.</source>
        <translation>Aktionen angewendet.</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Fehler: %1</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Fertig.</translation>
    </message>
    <message>
        <source>Response was truncated (output too large for Simple mode). Switch to **Agent** mode for complex compositions — it handles multi-step work like creating 8-track FFXIV songs.</source>
        <translation>Die Antwort wurde abgeschnitten (Ausgabe zu groß für den Einfach-Modus). Wechsle für komplexe Kompositionen in den **Agent**-Modus — er erledigt mehrstufige Arbeiten wie das Erstellen von FFXIV-Songs mit 8 Spuren.</translation>
    </message>
    <message>
        <source>Composing actions…</source>
        <translation>Aktionen werden verfasst…</translation>
    </message>
    <message>
        <source>Self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Selbstkorrektur-Versuch %1/%2: %3</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Fehler</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (nach %n Wiederholungsversuch)</numerusform>
            <numerusform>%1 (nach %n Wiederholungsversuchen)</numerusform>
        </translation>
    </message>
    <message>
        <source>Switched to &apos;%1&apos; — the agent now reads and edits that tab. The view stays here; from now on its edits (and their undo steps) are in &apos;%1&apos;.</source>
        <extracomment>%1 = the title of the tab (twice)</extracomment>
        <translation>Zu ‚%1‘ gewechselt — der Agent liest und bearbeitet jetzt diesen Tab. Die Ansicht bleibt hier; ab jetzt liegen seine Bearbeitungen (und deren Rückgängig-Schritte) in ‚%1‘.</translation>
    </message>
    <message>
        <source>(closed document)</source>
        <translation>(geschlossenes Dokument)</translation>
    </message>
    <message>
        <source>Agent step %1: %2...</source>
        <translation>Agent-Schritt %1: %2...</translation>
    </message>
    <message>
        <source>Step %1: %2</source>
        <translation>Schritt %1: %2</translation>
    </message>
    <message>
        <source>waiting for your answer</source>
        <comment>agent step</comment>
        <translation>wartet auf deine Antwort</translation>
    </message>
    <message>
        <source>OK</source>
        <comment>agent step</comment>
        <translation>OK</translation>
    </message>
    <message>
        <source>retrying</source>
        <comment>agent step</comment>
        <translation>neuer Versuch</translation>
    </message>
    <message>
        <source>failed</source>
        <comment>agent step</comment>
        <translation>fehlgeschlagen</translation>
    </message>
    <message>
        <source>tool</source>
        <comment>a tool call without a name</comment>
        <translation>Tool</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3 - retrying with corrected instructions.</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Schritt %1 (%2): %3 - neuer Versuch mit korrigierten Anweisungen.</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Schritt %1 (%2): %3</translation>
    </message>
    <message>
        <source>Saved %1 — the file was overwritten, as you chose for this tab.</source>
        <translation>%1 gespeichert — die Datei wurde überschrieben, wie du es für diesen Tab gewählt hast.</translation>
    </message>
    <message>
        <source>Saved %1 — the tab continues on this file, the previous file is unchanged.</source>
        <translation>%1 gespeichert — der Tab arbeitet jetzt mit dieser Datei weiter, die vorherige Datei bleibt unverändert.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>%1 = the path of the saved file</extracomment>
        <translation>%1 gespeichert</translation>
    </message>
    <message>
        <source>Thinking…</source>
        <translation>Denkt nach…</translation>
    </message>
    <message numerus="yes">
        <source>This run worked on %n document(s): %1. Undo steps live in the document each edit was applied to - switch to that tab to undo its steps.</source>
        <extracomment>%1 = the list of tab titles</extracomment>
        <translation>
            <numerusform>Dieser Lauf hat %n Dokument bearbeitet: %1. Rückgängig-Schritte liegen in dem Dokument, auf das die jeweilige Bearbeitung angewendet wurde - wechsle zu diesem Tab, um sie rückgängig zu machen.</numerusform>
            <numerusform>Dieser Lauf hat %n Dokumente bearbeitet: %1. Rückgängig-Schritte liegen in dem Dokument, auf das die jeweilige Bearbeitung angewendet wurde - wechsle zu diesem Tab, um sie rückgängig zu machen.</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent error: %1</source>
        <translation>Agent-Fehler: %1</translation>
    </message>
    <message>
        <source>MidiPilot Agent</source>
        <translation>MidiPilot Agent</translation>
    </message>
    <message numerus="yes">
        <source>The agent has reached the step limit (%n step(s)).

The task may not be complete yet. Would you like to continue?</source>
        <translation>
            <numerusform>Der Agent hat das Schrittlimit erreicht (%n Schritt).

Die Aufgabe ist möglicherweise noch nicht abgeschlossen. Soll es weitergehen?</numerusform>
            <numerusform>Der Agent hat das Schrittlimit erreicht (%n Schritte).

Die Aufgabe ist möglicherweise noch nicht abgeschlossen. Soll es weitergehen?</numerusform>
        </translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Weiter</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message numerus="yes">
        <source>Step limit reached (%n step(s)). Continuing...</source>
        <translation>
            <numerusform>Schrittlimit erreicht (%n Schritt). Es geht weiter...</numerusform>
            <numerusform>Schrittlimit erreicht (%n Schritte). Es geht weiter...</numerusform>
        </translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Kopieren</translation>
    </message>
    <message>
        <source>Select All</source>
        <translation>Alles auswählen</translation>
    </message>
    <message>
        <source>Warning: Some events could not be applied.</source>
        <translation>Warnung: Einige Ereignisse konnten nicht angewendet werden.</translation>
    </message>
    <message>
        <source>Invalid track index or name for rename.</source>
        <translation>Ungültiger Spurindex oder Spurname zum Umbenennen.</translation>
    </message>
    <message>
        <source>Invalid track index for channel assignment.</source>
        <translation>Ungültiger Spurindex für die Kanalzuweisung.</translation>
    </message>
    <message>
        <source>Channel must be 0-15.</source>
        <translation>Der Kanal muss zwischen 0 und 15 liegen.</translation>
    </message>
    <message>
        <source>Invalid track index for remove.</source>
        <translation>Ungültiger Spurindex zum Entfernen.</translation>
    </message>
    <message>
        <source>Invalid target track index.</source>
        <translation>Ungültiger Index der Zielspur.</translation>
    </message>
    <message>
        <source>No events found to move.</source>
        <translation>Es wurden keine Ereignisse zum Verschieben gefunden.</translation>
    </message>
    <message>
        <source>Invalid numerator (must be 1-32).</source>
        <translation>Ungültiger Zähler (muss 1-32 sein).</translation>
    </message>
    <message>
        <source>Invalid denominator (must be 1, 2, 4, 8, 16, or 32).</source>
        <translation>Ungültiger Nenner (muss 1, 2, 4, 8, 16 oder 32 sein).</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_edit.</source>
        <translation>Ungültiger Spurindex für select_and_edit.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_edit.</source>
        <translation>Ungültiger Tick-Bereich für select_and_edit.</translation>
    </message>
    <message>
        <source>No events provided for select_and_edit.</source>
        <translation>Für select_and_edit wurden keine Ereignisse angegeben.</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_delete.</source>
        <translation>Ungültiger Spurindex für select_and_delete.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_delete.</source>
        <translation>Ungültiger Tick-Bereich für select_and_delete.</translation>
    </message>
    <message numerus="yes">
        <source>%n attachment(s) left the conversation, so the next message can be sent: %1. Attach them again for a model that reads them.</source>
        <extracomment>%1 = the file names</extracomment>
        <translation>
            <numerusform>%n Anhang wurde aus der Unterhaltung entfernt, damit die nächste Nachricht gesendet werden kann: %1. Hänge ihn erneut an, wenn du ein Modell verwendest, das ihn lesen kann.</numerusform>
            <numerusform>%n Anhänge wurden aus der Unterhaltung entfernt, damit die nächste Nachricht gesendet werden kann: %1. Hänge sie erneut an, wenn du ein Modell verwendest, das sie lesen kann.</numerusform>
        </translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step under a reloaded answer, %2 = the title of the tab it worked in</extracomment>
        <translation>%1 [in %2]</translation>
    </message>
    <message>
        <source>Steps: %1</source>
        <translation>Schritte: %1</translation>
    </message>
    <message>
        <source>Loaded AI preset for this file.</source>
        <translation>KI-Voreinstellung für diese Datei geladen.</translation>
    </message>
    <message>
        <source>Save AI Preset — choose MIDI file</source>
        <translation>KI-Voreinstellung speichern — MIDI-Datei wählen</translation>
    </message>
    <message>
        <source>MIDI Files (*.mid *.midi *.kar);;All Files (*)</source>
        <translation>MIDI-Dateien (*.mid *.midi *.kar);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>Custom instructions for this file (optional):</source>
        <translation>Eigene Anweisungen für diese Datei (optional):</translation>
    </message>
    <message>
        <source>Could not write preset file:
%1</source>
        <translation>Die Voreinstellungsdatei konnte nicht geschrieben werden:
%1</translation>
    </message>
    <message>
        <source>AI preset saved for this file.</source>
        <translation>KI-Voreinstellung für diese Datei gespeichert.</translation>
    </message>
    <message>
        <source>%1: Agent insert events - %2 (%3)</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events</extracomment>
        <translation>%1: Agent: Ereignisse einfügen - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events (%2)</source>
        <translation>%1: Agent: Ereignisse löschen (%2)</translation>
    </message>
    <message>
        <source>%1: Agent create track - %2</source>
        <translation>%1: Agent: Spur erstellen - %2</translation>
    </message>
    <message>
        <source>%1: Agent rename track %2 - %3</source>
        <translation>%1: Agent: Spur %2 umbenennen - %3</translation>
    </message>
    <message>
        <source>%1: Agent set channel - Track %2 - Ch %3</source>
        <translation>%1: Agent: Kanal setzen - Spur %2 - Kanal %3</translation>
    </message>
    <message>
        <source>%1: Agent remove track %2</source>
        <translation>%1: Agent: Spur %2 entfernen</translation>
    </message>
    <message>
        <source>%1: Agent move events - %2 (%3)</source>
        <translation>%1: Agent: Ereignisse verschieben - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent set tempo - %2 BPM</source>
        <translation>%1: Agent: Tempo setzen - %2 BPM</translation>
    </message>
    <message>
        <source>%1: Agent set time sig - %2/%3</source>
        <translation>%1: Agent: Taktart setzen - %2/%3</translation>
    </message>
    <message>
        <source>%1: Agent edit events - %2 (%3)</source>
        <translation>%1: Agent: Ereignisse bearbeiten - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events - %2</source>
        <translation>%1: Agent: Ereignisse löschen - %2</translation>
    </message>
    <message>
        <source>image</source>
        <comment>an attached picture without a name</comment>
        <translation>Bild</translation>
    </message>
    <message>
        <source>Task: None</source>
        <translation>Aufgabe: Keine</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>Task: instructions you write once for a recurring job. Choose one, and from then on
a short request is enough - MidiPilot and connected MCP clients know the rest.
Applies from the next message.</source>
        <translation>Aufgabe: Anweisungen, die du einmal für eine wiederkehrende Arbeit schreibst. Wähle eine, danach
genügt eine kurze Anfrage - MidiPilot und verbundene MCP-Clients kennen den Rest.
Gilt ab der nächsten Nachricht.</translation>
    </message>
    <message>
        <source>⚠ The Hugging Face model list reports no inference provider with tool calling for the selected model, so it cannot be used in Agent mode.

Pick a different model, or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below. The check is made again whenever the model list is refreshed.</source>
        <translation>⚠ Laut der Modellliste von Hugging Face bietet kein Inference-Anbieter Tool-Aufrufe für das gewählte Modell an, daher kann es im Agent-Modus nicht verwendet werden.

Wähle ein anderes Modell oder wechsle diesen Chat in den Einfach-Modus.

Wenn du glaubst, dass dieses Modell Tools aufrufen kann, wähle unten im ⚙-Menü „Tool-Unterstützung für dieses Modell erneut versuchen“. Die Prüfung wird bei jeder Aktualisierung der Modellliste wiederholt.</translation>
    </message>
</context>
<context>
    <name>MidiSettingsWidget</name>
    <message>
        <source>Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data.</source>
        <translation>Wähle die MIDI-Ports deines Rechners, mit denen sich MidiEditor zum Abspielen und Aufnehmen von MIDI-Daten verbindet.</translation>
    </message>
    <message>
        <source>Midi output: </source>
        <translation>MIDI-Ausgang: </translation>
    </message>
    <message>
        <source>Refresh port list</source>
        <translation>Portliste aktualisieren</translation>
    </message>
    <message>
        <source>Midi input: </source>
        <translation>MIDI-Eingang: </translation>
    </message>
    <message>
        <source>FluidSynth Settings</source>
        <translation>FluidSynth-Einstellungen</translation>
    </message>
    <message>
        <source>SoundFonts (top = highest priority):</source>
        <translation>SoundFonts (oben = höchste Priorität):</translation>
    </message>
    <message>
        <source>Add...</source>
        <translation>Hinzufügen...</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Entfernen</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Nach oben</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Nach unten</translation>
    </message>
    <message>
        <source>Download Default...</source>
        <translation>Standard herunterladen...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Audio exportieren...</translation>
    </message>
    <message>
        <source>Driver:</source>
        <translation>Treiber:</translation>
    </message>
    <message>
        <source>Rate:</source>
        <translation>Abtastrate:</translation>
    </message>
    <message>
        <source>Reverb Engine:</source>
        <translation>Hall-Engine:</translation>
    </message>
    <message>
        <source>FDN Reverb (Default)</source>
        <translation>FDN-Hall (Standard)</translation>
    </message>
    <message>
        <source>Freeverb (Pre-2.1.0)</source>
        <translation>Freeverb (vor 2.1.0)</translation>
    </message>
    <message>
        <source>LEXverb</source>
        <translation>LEXverb</translation>
    </message>
    <message>
        <source>Dattorro Reverb</source>
        <translation>Dattorro-Hall</translation>
    </message>
    <message>
        <source>Gain:</source>
        <translation>Verstärkung:</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Zurücksetzen</translation>
    </message>
    <message>
        <source>Reset gain to default (0.50)</source>
        <translation>Verstärkung auf Standard zurücksetzen (0.50)</translation>
    </message>
    <message>
        <source>Reverb</source>
        <translation>Hall</translation>
    </message>
    <message>
        <source>Chorus</source>
        <translation>Chorus</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV-SoundFont-Modus</translation>
    </message>
    <message>
        <source>Treats all 16 channels as melodic (bank 0) and injects
per-note program changes for percussion based on track names.
Enable when using FFXIV SoundFonts.</source>
        <translation>Behandelt alle 16 Kanäle als melodisch (Bank 0) und fügt
anhand der Spurnamen Programmwechsel pro Note für Percussion ein.
Aktivieren, wenn FFXIV-SoundFonts verwendet werden.</translation>
    </message>
    <message>
        <source>Open FFXIV SoundFont Equalizer...</source>
        <translation>FFXIV-SoundFont-Equalizer öffnen...</translation>
    </message>
    <message>
        <source>Per-instrument volume mixer for the FFXIV SoundFont.
Let you trim each instrument&apos;s loudness and save presets.</source>
        <translation>Mixer für die Lautstärke pro Instrument des FFXIV-SoundFonts.
Hier lässt sich die Lautstärke jedes Instruments anpassen und Voreinstellungen lassen sich speichern.</translation>
    </message>
    <message>
        <source>FFXIV Voice Limiter:</source>
        <translation>FFXIV-Stimmenbegrenzer:</translation>
    </message>
    <message>
        <source>Auto (follow FFXIV Mode)</source>
        <translation>Automatisch (folgt dem FFXIV-Modus)</translation>
    </message>
    <message>
        <source>Always On</source>
        <translation>Immer ein</translation>
    </message>
    <message>
        <source>Always Off</source>
        <translation>Immer aus</translation>
    </message>
    <message>
        <source>Controls the FFXIV voice-load gauge in the toolbar.
Auto: enabled while FFXIV SoundFont Mode is on.
Always On: always analyse, even with normal SoundFonts.
Always Off: hide the gauge entirely.</source>
        <translation>Steuert die FFXIV-Stimmenanzeige in der Symbolleiste.
Automatisch: aktiv, solange der FFXIV-SoundFont-Modus an ist.
Immer ein: immer analysieren, auch mit normalen SoundFonts.
Immer aus: die Anzeige ganz ausblenden.</translation>
    </message>
    <message>
        <source>Commodore 64 / SID</source>
        <translation>Commodore 64 / SID</translation>
    </message>
    <message>
        <source>C64 sound (what the C64 toolbar button activates):</source>
        <translation>C64-Klang (was die C64-Schaltfläche der Symbolleiste aktiviert):</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with C64 timbres</source>
        <translation>SoundFont — die konvertierte MIDI-Datei mit C64-Klangfarben abspielen</translation>
    </message>
    <message>
        <source>Emulation — play the original SID via libsidplayfp (authentic)</source>
        <translation>Emulation — das originale SID über libsidplayfp abspielen (authentisch)</translation>
    </message>
    <message>
        <source>Authentic playback: the C64 toolbar button plays the original .sid
through the libsidplayfp engine (instead of the converted MIDI).</source>
        <translation>Authentische Wiedergabe: Die C64-Schaltfläche der Symbolleiste spielt die originale .sid
über die libsidplayfp-Engine ab (statt der konvertierten MIDI-Datei).</translation>
    </message>
    <message>
        <source>Emulation needs an imported .sid file. Open a .sid first to play
the original tune; a plain MIDI can only use the SoundFont.</source>
        <translation>Die Emulation braucht eine importierte .sid-Datei. Öffne zuerst eine .sid,
um das Original abzuspielen; eine normale MIDI-Datei kann nur den SoundFont nutzen.</translation>
    </message>
    <message>
        <source>Default SID import length when no loop is detected:</source>
        <translation>Standardlänge für den SID-Import, wenn keine Schleife erkannt wird:</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>SID tunes loop forever; when automatic loop detection fails the
importer captures this many seconds (still overridable per import).</source>
        <translation>SID-Stücke laufen endlos; schlägt die automatische Schleifenerkennung fehl,
erfasst der Importer so viele Sekunden (pro Import weiterhin änderbar).</translation>
    </message>
    <message>
        <source>FluidSynth Error</source>
        <translation>FluidSynth-Fehler</translation>
    </message>
    <message>
        <source>Failed to initialize FluidSynth.

None of the available audio drivers could be loaded.
Please check your audio setup.</source>
        <translation>FluidSynth konnte nicht initialisiert werden.

Keiner der verfügbaren Audiotreiber konnte geladen werden.
Bitte prüfe deine Audio-Einrichtung.</translation>
    </message>
    <message>
        <source>Select SoundFont Files</source>
        <translation>SoundFont-Dateien auswählen</translation>
    </message>
    <message>
        <source>SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)</source>
        <translation>SoundFont-Dateien (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>SoundFont Error</source>
        <translation>SoundFont-Fehler</translation>
    </message>
    <message>
        <source>The following SoundFonts could not be loaded:

%1</source>
        <translation>Die folgenden SoundFonts konnten nicht geladen werden:

%1</translation>
    </message>
    <message>
        <source>FluidSynth (Built-in Synthesizer)</source>
        <translation>FluidSynth (eingebauter Synthesizer)</translation>
    </message>
    <message>
        <source>Midi I/O</source>
        <translation>MIDI-Ein-/Ausgabe</translation>
    </message>
</context>
<context>
    <name>MidiSnippet</name>
    <message>
        <source>No document is open.</source>
        <translation>Es ist kein Dokument geöffnet.</translation>
    </message>
    <message>
        <source>The prompt range is empty.</source>
        <translation>Der Prompt-Bereich ist leer.</translation>
    </message>
    <message>
        <source>The selection contains no notes.</source>
        <translation>Die Auswahl enthält keine Noten.</translation>
    </message>
    <message>
        <source>There are no audible notes in the prompt range.</source>
        <translation>Im Prompt-Bereich gibt es keine hörbaren Noten.</translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: the last bar alone has more than %n event(s).</source>
        <translation>
            <numerusform>Der Prompt ist zu dicht: Allein der letzte Takt hat mehr als %n Ereignis.</numerusform>
            <numerusform>Der Prompt ist zu dicht: Allein der letzte Takt hat mehr als %n Ereignisse.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: its bars with notes have more than %n event(s), and the bars after them are empty.</source>
        <translation>
            <numerusform>Der Prompt ist zu dicht: Seine Takte mit Noten haben mehr als %n Ereignis, und die Takte danach sind leer.</numerusform>
            <numerusform>Der Prompt ist zu dicht: Seine Takte mit Noten haben mehr als %n Ereignisse, und die Takte danach sind leer.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiTrack</name>
    <message>
        <source>Untitled track</source>
        <translation>Unbenannte Spur</translation>
    </message>
</context>
<context>
    <name>MiscWidget</name>
    <message>
        <source>Velocity</source>
        <translation>Anschlag</translation>
    </message>
    <message>
        <source>Control Change</source>
        <translation>Control Change</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>Pitch Bend</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>Poly-Aftertouch</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Kanal-Aftertouch</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Changed selection</source>
        <translation>Auswahl geändert</translation>
    </message>
    <message>
        <source>Cleared selection</source>
        <translation>Auswahl aufgehoben</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Anschlagstärke bearbeitet</translation>
    </message>
    <message>
        <source>Edited Control Change Events</source>
        <translation>Control-Change-Ereignisse bearbeitet</translation>
    </message>
    <message>
        <source>Edited Pitch Bend Events</source>
        <translation>Pitch-Bend-Ereignisse bearbeitet</translation>
    </message>
    <message>
        <source>Edited Key Pressure Events</source>
        <translation>Poly-Aftertouch-Ereignisse bearbeitet</translation>
    </message>
    <message>
        <source>Edited Channel Pressure Events</source>
        <translation>Kanal-Aftertouch-Ereignisse bearbeitet</translation>
    </message>
    <message>
        <source>Edited Tempo Change Events</source>
        <translation>Tempowechsel-Ereignisse bearbeitet</translation>
    </message>
    <message>
        <source>Inserted Control Change Event</source>
        <translation>Control-Change-Ereignis eingefügt</translation>
    </message>
    <message>
        <source>Inserted Pitch Bend Event</source>
        <translation>Pitch-Bend-Ereignis eingefügt</translation>
    </message>
    <message>
        <source>Inserted Key Pressure Event</source>
        <translation>Poly-Aftertouch-Ereignis eingefügt</translation>
    </message>
    <message>
        <source>Inserted Channel Pressure Event</source>
        <translation>Kanal-Aftertouch-Ereignis eingefügt</translation>
    </message>
    <message>
        <source>Inserted Tempo Change Event</source>
        <translation>Tempowechsel-Ereignis eingefügt</translation>
    </message>
    <message>
        <source>Changed velocity</source>
        <translation>Anschlagstärke geändert</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Unsichere Noten auswählen</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Mit der Aufnahme vergleichen...</translation>
    </message>
</context>
<context>
    <name>ModelChoice</name>
    <message>
        <source>&quot;%1&quot; runs on this PC, but new material and bars with drums only are written by a midi-composer model, and none is installed here. Install a midi-composer model for this PC in Models..., or choose a Space model.</source>
        <translation>„%1“ läuft auf diesem PC, aber neues Material und Takte nur mit Schlagzeug schreibt ein midi-composer-Modell, und hier ist keines installiert. Installiere unter „Modelle...“ ein midi-composer-Modell für diesen PC oder wähle ein Space-Modell.</translation>
    </message>
</context>
<context>
    <name>ModelFavoritesDialog</name>
    <message>
        <source>Model Favorites</source>
        <translation>Modellfavoriten</translation>
    </message>
    <message>
        <source>Pick the models you actually use per provider. If none are
selected for a provider, every chat-capable model in the cache
is shown. Image, audio, video and embedding models are always
filtered out.</source>
        <translation>Wähle die Modelle aus, die du pro Anbieter tatsächlich nutzt. Ist für einen Anbieter
keines ausgewählt, werden alle chatfähigen Modelle im Cache
angezeigt. Bild-, Audio-, Video- und Embedding-Modelle
werden immer herausgefiltert.</translation>
    </message>
    <message>
        <source>OpenAI</source>
        <translation>OpenAI</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (ChatGPT-Abo)</translation>
    </message>
    <message>
        <source>The models your ChatGPT plan offers MidiEditor AI.</source>
        <translation>Die Modelle, die dein ChatGPT-Abo MidiEditor AI anbietet.</translation>
    </message>
    <message>
        <source>OpenRouter</source>
        <translation>OpenRouter</translation>
    </message>
    <message>
        <source>Gemini</source>
        <translation>Gemini</translation>
    </message>
    <message>
        <source>Claude</source>
        <translation>Claude</translation>
    </message>
    <message>
        <source>Ollama</source>
        <translation>Ollama</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Benutzerdefiniert</translation>
    </message>
    <message>
        <source>The Custom provider configured by hand, without a provider profile.</source>
        <translation>Der von Hand konfigurierte benutzerdefinierte Anbieter, ohne Anbieterprofil.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot;
%2</source>
        <translation>Anbieterprofil „%1“
%2</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Alles auswählen</translation>
    </message>
    <message>
        <source>Clear current tab</source>
        <translation>Aktuellen Tab leeren</translation>
    </message>
    <message>
        <source>Refresh from endpoint</source>
        <translation>Vom Endpunkt aktualisieren</translation>
    </message>
    <message>
        <source>Fetches the model list from this profile&apos;s own endpoint.
The connection MidiPilot currently uses is not changed.</source>
        <translation>Ruft die Modellliste vom eigenen Endpunkt dieses Profils ab.
Die Verbindung, die MidiPilot gerade nutzt, wird nicht geändert.</translation>
    </message>
    <message>
        <source>No models loaded from your ChatGPT plan yet.
Sign in under Settings → MidiPilot AI (OpenAI, &quot;ChatGPT plan&quot;),
then click &quot;Refresh from endpoint&quot; here.</source>
        <translation>Aus deinem ChatGPT-Abo wurden noch keine Modelle geladen.
Melde dich unter Einstellungen → MidiPilot AI an (OpenAI, „ChatGPT-Abo“)
und klicke hier dann auf „Vom Endpunkt aktualisieren“.</translation>
    </message>
    <message>
        <source>No cached models for %1.
Open Settings → AI and click the refresh icon next to the
model dropdown to fetch the live list, then come back here.</source>
        <translation>Keine zwischengespeicherten Modelle für %1.
Öffne Einstellungen → KI und klicke auf das Aktualisieren-Symbol neben der
Modellauswahl, um die aktuelle Liste abzurufen, und komm dann hierher zurück.</translation>
    </message>
    <message>
        <source>No cached models for the provider profile &quot;%1&quot;.
Click &quot;Refresh from endpoint&quot; to fetch its model list.</source>
        <translation>Keine zwischengespeicherten Modelle für das Anbieterprofil „%1“.
Klicke auf „Vom Endpunkt aktualisieren“, um seine Modellliste abzurufen.</translation>
    </message>
    <message>
        <source>Loads the model list of your ChatGPT plan with the signed-in account.
Uses no plan usage. The connection MidiPilot uses is not changed.</source>
        <translation>Lädt die Modellliste deines ChatGPT-Abos mit dem angemeldeten Konto.
Verbraucht keine Abo-Nutzung. Die Verbindung, die MidiPilot nutzt, wird nicht geändert.</translation>
    </message>
    <message>
        <source>The provider profile &quot;%1&quot; no longer exists.</source>
        <translation>Das Anbieterprofil „%1“ existiert nicht mehr.</translation>
    </message>
    <message>
        <source>Fetching models for &quot;%1&quot;…</source>
        <translation>Modelle für „%1“ werden abgerufen…</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Aktualisierung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Sign in under Settings → MidiPilot AI first.</source>
        <translation>Nicht mit ChatGPT angemeldet. Melde dich zuerst unter Einstellungen → MidiPilot AI an.</translation>
    </message>
    <message>
        <source>Loading the models of your ChatGPT plan…</source>
        <translation>Die Modelle deines ChatGPT-Abos werden geladen…</translation>
    </message>
    <message>
        <source>your ChatGPT sign-in has expired - sign in again in Settings.</source>
        <translation>deine ChatGPT-Anmeldung ist abgelaufen - melde dich in den Einstellungen erneut an.</translation>
    </message>
    <message>
        <source>couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>der ChatGPT-Anmeldedienst war nicht erreichbar.</translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot;: %n chat model(s) cached.</source>
        <translation>
            <numerusform>„%1“: %n Chatmodell im Cache.</numerusform>
            <numerusform>„%1“: %n Chatmodelle im Cache.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1  — %L2 ctx</source>
        <comment>a model and its context window in tokens</comment>
        <translation>%1  — %L2 Kontext</translation>
    </message>
</context>
<context>
    <name>ModelListFetcher</name>
    <message>
        <source>Sign in with ChatGPT to load your plan&apos;s models</source>
        <translation>Melde dich mit ChatGPT an, um die Modelle deines Abos zu laden</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Deine ChatGPT-Anmeldung ist abgelaufen. Melde dich erneut an.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service</source>
        <translation>Der ChatGPT-Anmeldedienst war nicht erreichbar</translation>
    </message>
    <message>
        <source>No base URL configured for Custom provider</source>
        <translation>Keine Basis-URL für den benutzerdefinierten Anbieter konfiguriert</translation>
    </message>
    <message>
        <source>Network error: %1</source>
        <translation>Netzwerkfehler: %1</translation>
    </message>
    <message>
        <source>HTTP %1: %2</source>
        <translation>HTTP %1: %2</translation>
    </message>
    <message>
        <source>HTTP %1: unexpected redirect, not followed</source>
        <translation>HTTP %1: unerwartete Weiterleitung, ihr wurde nicht gefolgt</translation>
    </message>
    <message>
        <source>Invalid JSON response</source>
        <translation>Ungültige JSON-Antwort</translation>
    </message>
    <message>
        <source>No usable chat models in response</source>
        <translation>Keine verwendbaren Chatmodelle in der Antwort</translation>
    </message>
</context>
<context>
    <name>MuScriptorGenerator</name>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - die Transkription ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 muss eine positive Zahl sein</translation>
    </message>
    <message>
        <source>%1 leaves no room for the frames and the tokens</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 lässt keinen Platz für die Frames und die Token</translation>
    </message>
    <message>
        <source>No transcription model in &quot;%1&quot; (it needs frontend.onnx, decoder.onnx and muscriptor.json).</source>
        <translation>Kein Transkriptionsmodell in „%1“ (nötig sind frontend.onnx, decoder.onnx und muscriptor.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor.</source>
        <translation>„%1“ beschreibt keinen MuScriptor-Export für den Editor.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor: %2.</source>
        <extracomment>%1 the file muscriptor.json, %2 what is wrong in it (&quot;frames must be a positive number&quot;)</extracomment>
        <translation>„%1“ beschreibt keinen MuScriptor-Export für den Editor: %2.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a MuScriptor export for the editor.</source>
        <translation>Das Modell in „%1“ ist kein MuScriptor-Export für den Editor.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Kein Modell geladen.</translation>
    </message>
    <message>
        <source>The recording is empty.</source>
        <translation>Die Aufnahme ist leer.</translation>
    </message>
    <message>
        <source>None of the listed instruments is one the model knows.</source>
        <translation>Keines der aufgeführten Instrumente ist dem Modell bekannt.</translation>
    </message>
    <message>
        <source>Too many instruments for the model&apos;s context.</source>
        <translation>Zu viele Instrumente für den Kontext des Modells.</translation>
    </message>
    <message>
        <source>Too many notes sound at once for the model (%1 at %2 s).</source>
        <extracomment>%1 how many notes, %2 where in the recording (seconds)</extracomment>
        <translation>Zu viele Noten erklingen gleichzeitig für das Modell (%1 bei %2 s).</translation>
    </message>
    <message>
        <source>The model&apos;s front end gave %1 rows where %2 were expected: the export does not match its muscriptor.json.</source>
        <translation>Das Frontend des Modells lieferte %1 Zeilen statt der erwarteten %2: Der Export passt nicht zu seiner muscriptor.json.</translation>
    </message>
</context>
<context>
    <name>MuScriptorTokens</name>
    <message>
        <source>Acoustic piano</source>
        <translation>Akustikklavier</translation>
    </message>
    <message>
        <source>Electric piano</source>
        <translation>E-Piano</translation>
    </message>
    <message>
        <source>Chromatic percussion</source>
        <translation>Chromatische Percussion</translation>
    </message>
    <message>
        <source>Organ</source>
        <translation>Orgel</translation>
    </message>
    <message>
        <source>Acoustic guitar</source>
        <translation>Akustikgitarre</translation>
    </message>
    <message>
        <source>Clean electric guitar</source>
        <translation>E-Gitarre (clean)</translation>
    </message>
    <message>
        <source>Distorted electric guitar</source>
        <translation>E-Gitarre (verzerrt)</translation>
    </message>
    <message>
        <source>Acoustic bass</source>
        <translation>Akustikbass</translation>
    </message>
    <message>
        <source>Electric bass</source>
        <translation>E-Bass</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violine</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Bratsche</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Cello</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Kontrabass</translation>
    </message>
    <message>
        <source>Orchestral harp</source>
        <translation>Orchesterharfe</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Pauken</translation>
    </message>
    <message>
        <source>String ensemble</source>
        <translation>Streicherensemble</translation>
    </message>
    <message>
        <source>Synth strings</source>
        <translation>Synth-Streicher</translation>
    </message>
    <message>
        <source>Voice</source>
        <translation>Stimme</translation>
    </message>
    <message>
        <source>Orchestra hit</source>
        <translation>Orchesterschlag</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompete</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Posaune</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>French horn</source>
        <translation>Waldhorn</translation>
    </message>
    <message>
        <source>Brass section</source>
        <translation>Blechbläsersatz</translation>
    </message>
    <message>
        <source>Soprano and alto sax</source>
        <translation>Sopran- und Altsaxophon</translation>
    </message>
    <message>
        <source>Tenor sax</source>
        <translation>Tenorsaxophon</translation>
    </message>
    <message>
        <source>Baritone sax</source>
        <translation>Baritonsaxophon</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Oboe</translation>
    </message>
    <message>
        <source>English horn</source>
        <translation>Englischhorn</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Fagott</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Klarinette</translation>
    </message>
    <message>
        <source>Flutes</source>
        <translation>Flöten</translation>
    </message>
    <message>
        <source>Synth lead</source>
        <translation>Synth-Lead</translation>
    </message>
    <message>
        <source>Synth pad</source>
        <translation>Synth-Pad</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Schlagzeug</translation>
    </message>
</context>
<context>
    <name>NToleQuantizationDialog</name>
    <message>
        <source>Tuplet Quantization</source>
        <translation>Tuplet-Quantisierung</translation>
    </message>
    <message>
        <source>tuplet: </source>
        <translation>Tuplet: </translation>
    </message>
    <message>
        <source>instead of: </source>
        <translation>statt: </translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Ganze Note</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Halbe Note</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Viertelnote</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>%1tel-Note</translation>
    </message>
</context>
<context>
    <name>NativeBackend</name>
    <message>
        <source>A generation is already running.</source>
        <translation>Es läuft bereits eine Generierung.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - der native Generator ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it or add a folder with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>Das Modell „%1“ ist nicht installiert - lade es herunter oder füge im MidiCreator über „Modelle...“ einen Ordner hinzu.</translation>
    </message>
    <message>
        <source>The prompt is not a MIDI file.</source>
        <translation>Der Prompt ist keine MIDI-Datei.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Das Modell wird geladen...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>Es wird gewartet, bis der vorherige Lauf stoppt...</translation>
    </message>
    <message>
        <source>The native generator returned no variants.</source>
        <translation>Der native Generator hat keine Varianten geliefert.</translation>
    </message>
    <message numerus="yes">
        <source>Generating on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Generierung auf der Grafikkarte (%n Variante)...</numerusform>
            <numerusform>Generierung auf der Grafikkarte (%n Varianten)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Generating on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Generierung auf diesem PC (%n Variante)...</numerusform>
            <numerusform>Generierung auf diesem PC (%n Varianten)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%1 von %n Variante endete am Ende der angeforderten Takte, nach %2 (Obergrenze: %3).</numerusform>
            <numerusform>%1 von %n Varianten endeten am Ende der angeforderten Takte, nach %2 (Obergrenze: %3).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n Ereignis</numerusform>
            <numerusform>%n Ereignisse</numerusform>
        </translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; or the key &quot;%2&quot; - it chooses that itself.</source>
        <translation>Dem Modell können weder die Taktart „%1“ noch die Tonart „%2“ vorgegeben werden - es wählt sie selbst.</translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; - it chooses that itself.</source>
        <translation>Dem Modell kann die Taktart „%1“ nicht vorgegeben werden - es wählt sie selbst.</translation>
    </message>
    <message>
        <source>The model cannot be given the key &quot;%1&quot; - it chooses that itself.</source>
        <translation>Dem Modell kann die Tonart „%1“ nicht vorgegeben werden - es wählt sie selbst.</translation>
    </message>
</context>
<context>
    <name>NativeDevice</name>
    <message>
        <source>this build of the editor cannot run models on this PC</source>
        <translation>diese Version des Editors kann auf diesem PC keine Modelle ausführen</translation>
    </message>
    <message>
        <source>a restart of the editor (the runtime&apos;s graphics card support is installed; the processor runtime stays in use until then)</source>
        <translation>ein Neustart des Editors (die Grafikkartenunterstützung der Runtime ist installiert; bis dahin bleibt die Prozessor-Runtime in Benutzung)</translation>
    </message>
    <message>
        <source>the runtime&apos;s graphics card support (&quot;Models...&quot; downloads it)</source>
        <translation>die Grafikkartenunterstützung der Runtime („Modelle...“ lädt sie herunter)</translation>
    </message>
    <message>
        <source>no NVIDIA graphics card</source>
        <translation>keine NVIDIA-Grafikkarte</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1)</source>
        <translation>cuDNN 9 für CUDA 12 (%1)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1)</source>
        <translation>CUDA-12-Runtime (%1)</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)</source>
        <translation>cuDNN 9 für CUDA 12 (%1 lässt sich nicht laden - Windows-Fehler %2)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1 does not load - Windows error %2)</source>
        <translation>CUDA-12-Runtime (%1 lässt sich nicht laden - Windows-Fehler %2)</translation>
    </message>
    <message>
        <source>a CUDA device (the driver does not answer - update the NVIDIA driver)</source>
        <translation>ein CUDA-Gerät (der Treiber antwortet nicht - aktualisiere den NVIDIA-Treiber)</translation>
    </message>
    <message>
        <source>a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)</source>
        <translation>ein neuerer NVIDIA-Treiber (er unterstützt CUDA %1, benötigt wird CUDA 12)</translation>
    </message>
    <message>
        <source>the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer driver helps</source>
        <translation>der Treiber unterstützt CUDA %1, die Runtime ist %2 - sollte die Grafikkarte ausfallen, hilft ein neuerer Treiber</translation>
    </message>
    <message>
        <source>CUDA is only checked on Windows</source>
        <translation>CUDA wird nur unter Windows geprüft</translation>
    </message>
    <message>
        <source>graphics card (CUDA)</source>
        <translation>Grafikkarte (CUDA)</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>Prozessor</translation>
    </message>
    <message>
        <source>For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 (developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.</source>
        <translation>Für die Grafikkarte: eine NVIDIA-Karte mit aktuellem Treiber, das CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - Version 12, nicht 13) und cuDNN 9 für CUDA 12 (developer.nvidia.com/cudnn-downloads); der Editor findet sie in ihren Installationsordnern.</translation>
    </message>
    <message>
        <source>%1, CUDA %2</source>
        <translation>%1, CUDA %2</translation>
    </message>
    <message>
        <source>GPU not available - missing: %1</source>
        <translation>GPU nicht verfügbar - es fehlt: %1</translation>
    </message>
</context>
<context>
    <name>NativeGenerator</name>
    <message>
        <source>No model in &quot;%1&quot; (it needs model_base.onnx and model_token.onnx).</source>
        <translation>Kein Modell in „%1“ (nötig sind model_base.onnx und model_token.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a midi-composer (v2) export.</source>
        <translation>Das Modell in „%1“ ist kein midi-composer-(v2)-Export.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - der native Generator ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Kein Modell geladen.</translation>
    </message>
    <message>
        <source>The prompt is empty.</source>
        <translation>Der Prompt ist leer.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives hidden states of another size than a midi-composer (v2) export.</source>
        <translation>Das Modell in „%1“ liefert Hidden States in einer anderen Größe als ein midi-composer-(v2)-Export.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives logits of another size than a midi-composer (v2) export.</source>
        <translation>Das Modell in „%1“ liefert Logits in einer anderen Größe als ein midi-composer-(v2)-Export.</translation>
    </message>
</context>
<context>
    <name>NativeModels</name>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of the size and clearly faster, a little less accurate. For a PC whose processor or graphics card is too slow for medium. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Wandelt eine Aufnahme in MIDI um (der Tab Transcribe) - das leichtere Modell: ein Drittel der Größe und deutlich schneller, etwas weniger genau. Für einen PC, dessen Prozessor oder Grafikkarte für medium zu langsam ist. Die Gewichte der Autoren, für den Editor konvertiert - nur für nicht kommerzielle Nutzung.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the one to start with: more accurate than small, three times the size and slower; fastest on a graphics card. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Wandelt eine Aufnahme in MIDI um (der Tab Transcribe) - das Modell für den Einstieg: genauer als small, dreimal so groß und langsamer; am schnellsten auf einer Grafikkarte. Die Gewichte der Autoren, für den Editor konvertiert - nur für nicht kommerzielle Nutzung.</translation>
    </message>
    <message>
        <source>Finds tempo, bars and time signature for a transcription. The authors&apos; model converted for the editor.</source>
        <translation>Findet Tempo, Takte und Taktart für eine Transkription. Das Modell der Autoren, für den Editor konvertiert.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, compose, re-pitch.</source>
        <translation>Orpheus Music Transformer, das Basismodell, für den Editor konvertiert (4 Bit): weiterführen, komponieren, neue Tonhöhen.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the large quality fine-tune, converted for the editor (4 bit): more detail, slower.</source>
        <translation>Orpheus Music Transformer, die große Feinabstimmung auf Qualität, für den Editor konvertiert (4 Bit): mehr Details, langsamer.</translation>
    </message>
    <message>
        <source>The generic model - the Space&apos;s default. A good all-rounder.</source>
        <translation>Das generische Modell - der Standard des Space. Ein guter Allrounder.</translation>
    </message>
    <message>
        <source>A generic model of the same size with its own training.</source>
        <translation>Ein generisches Modell gleicher Größe mit eigenem Training.</translation>
    </message>
    <message>
        <source>The large one (24 layers): more detail, about twice as slow and twice the memory.</source>
        <translation>Das große Modell (24 Schichten): mehr Details, etwa doppelt so langsam und doppelt so viel Speicher.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on J-pop.</source>
        <translation>tv2o-medium, feinabgestimmt auf J-Pop.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on Touhou game music.</source>
        <translation>tv2o-medium, feinabgestimmt auf Touhou-Spielemusik.</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>keine Angabe</translation>
    </message>
    <message>
        <source>A community model built like tv2o-medium.</source>
        <translation>Ein Community-Modell, gebaut wie tv2o-medium.</translation>
    </message>
    <message>
        <source>Found on Hugging Face.</source>
        <translation>Auf Hugging Face gefunden.</translation>
    </message>
    <message>
        <source>No folder.</source>
        <translation>Kein Ordner.</translation>
    </message>
    <message>
        <source>The folder does not exist.</source>
        <translation>Der Ordner existiert nicht.</translation>
    </message>
    <message>
        <source>It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, beat_model.onnx and beat_this.json (the beat tracker).</source>
        <translation>Nötig sind model_base.onnx und model_token.onnx (ein midi-composer-ONNX-Export), orpheus.onnx (ein Orpheus-Export für den Editor), frontend.onnx, decoder.onnx und muscriptor.json (ein MuScriptor-Export für den Editor) oder beat_frontend.onnx, beat_model.onnx und beat_this.json (der Beat-Tracker).</translation>
    </message>
    <message>
        <source>Its tokenizer is %1 - only v2 models work (not the older midi-model).</source>
        <translation>Sein Tokenizer ist %1 - nur v2-Modelle funktionieren (nicht das ältere midi-model).</translation>
    </message>
    <message>
        <source>midi-composer (native, on this PC)</source>
        <translation>midi-composer (nativ, auf diesem PC)</translation>
    </message>
    <message>
        <source>%1 (native, own)</source>
        <extracomment>a model folder of the user&apos;s own that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (nativ, eigener Ordner)</translation>
    </message>
    <message>
        <source>%1 (native)</source>
        <extracomment>a model that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (nativ)</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 fehlt</translation>
    </message>
    <message>
        <source>%1 has %2 bytes instead of %3</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 hat %2 Bytes statt %3</translation>
    </message>
    <message>
        <source>%1 cannot be read</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 kann nicht gelesen werden</translation>
    </message>
    <message>
        <source>the check of %1 was stopped</source>
        <extracomment>a downloaded file&apos;s check, given up by Cancel; %1 is the file name</extracomment>
        <translation>die Prüfung von %1 wurde gestoppt</translation>
    </message>
    <message>
        <source>%1 is not the published file</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 ist nicht die veröffentlichte Datei</translation>
    </message>
</context>
<context>
    <name>NativeModelsDialog</name>
    <message>
        <source>Native models</source>
        <translation>Native Modelle</translation>
    </message>
    <message>
        <source>Downloaded once from Hugging Face into %1. After that everything runs on this PC.</source>
        <translation>Einmal von Hugging Face nach %1 heruntergeladen. Danach läuft alles auf diesem PC.</translation>
    </message>
    <message>
        <source>Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, no quota, nothing leaves the PC. You choose which: they come from their authors&apos; Hugging Face pages into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add a folder of your own.</source>
        <translation>Modelle, die im Editor auf diesem PC laufen (Prozessor oder Grafikkarte) - kein Python, kein Server, kein Kontingent, nichts verlässt den PC. Du entscheidest, welche: Sie kommen von den Hugging-Face-Seiten ihrer Autoren nach %1, nichts wird ungefragt heruntergeladen. Größen, Lizenzen und Verfügbarkeit werden live von Hugging Face gelesen. Jeder midi-composer-ONNX-Export funktioniert: Suche nach weiteren, gib eine Repo-ID ein oder füge einen eigenen Ordner hinzu.</translation>
    </message>
    <message>
        <source>Where to start</source>
        <translation>Wo anfangen</translation>
    </message>
    <message>
        <source>For the Transcribe tab: &quot;MuScriptor medium&quot; turns a recording into MIDI (small is the lighter one, for a slower PC), and &quot;Beat This!&quot; adds tempo, bars and time signature. The other models compose - they are for MidiCreator and Song Plan.</source>
        <translation>Für den Tab Transcribe: „MuScriptor medium“ wandelt eine Aufnahme in MIDI um (small ist das leichtere für einen langsameren PC), und „Beat This!“ ergänzt Tempo, Takte und Taktart. Die anderen Modelle komponieren - sie sind für MidiCreator und Song Plan.</translation>
    </message>
    <message>
        <source>For MidiCreator and Song Plan, to start with: &quot;midi-composer tv2o-medium&quot; composes and continues in both, and &quot;Orpheus medium&quot; adds its own continuations and re-pitching (in Song Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the Transcribe tab.</source>
        <translation>Für MidiCreator und Song Plan zum Einstieg: „midi-composer tv2o-medium“ komponiert und führt in beiden weiter, und „Orpheus medium“ bringt eigene Weiterführungen und neue Tonhöhen (in Song Plan arbeitet es mit einem midi-composer-Modell zusammen). MuScriptor und Beat This! sind für den Tab Transcribe.</translation>
    </message>
    <message>
        <source>The column &quot;For&quot; says what a model is used for, and &quot;recommended&quot; marks the ones to start with: &quot;Orpheus medium&quot; and &quot;midi-composer tv2o-medium&quot; for MidiCreator and Song Plan, &quot;MuScriptor medium&quot; and &quot;Beat This!&quot; for the Transcribe tab.</source>
        <translation>Die Spalte „Für“ sagt, wofür ein Modell verwendet wird, und „empfohlen“ markiert die Modelle für den Einstieg: „Orpheus medium“ und „midi-composer tv2o-medium“ für MidiCreator und Song Plan, „MuScriptor medium“ und „Beat This!“ für den Tab Transcribe.</translation>
    </message>
    <message>
        <source>On the project&apos;s Hugging Face account &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, converted for the editor: %2. The midi-composer models come from their authors&apos; own pages.</source>
        <translation>Auf dem Hugging-Face-Konto des Projekts &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, für den Editor konvertiert: %2. Die midi-composer-Modelle kommen von den eigenen Seiten ihrer Autoren.</translation>
    </message>
    <message>
        <source>For an NVIDIA graphics card: the runtime&apos;s GPU build with its CUDA provider. The card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings &gt; MIDI Models &gt; Device says what is missing.</source>
        <translation>Für eine NVIDIA-Grafikkarte: die GPU-Version der Runtime mit ihrem CUDA-Provider. Die Karte braucht außerdem einen aktuellen Treiber, das CUDA Toolkit 12.x und cuDNN 9 - Einstellungen &gt; MIDI-Modelle &gt; Gerät sagt, was fehlt.</translation>
    </message>
    <message>
        <source>Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)</source>
        <translation>Hugging Face durchsuchen (z. B. midi-model) oder eine Repo-ID eingeben (user/name)</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>Suchen</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Aktualisieren</translation>
    </message>
    <message>
        <source>Asks Hugging Face again about the models it could not reach</source>
        <translation>Fragt Hugging Face erneut nach den Modellen, die nicht erreicht werden konnten</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modell</translation>
    </message>
    <message>
        <source>For</source>
        <translation>Für</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Autor</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Größe</translation>
    </message>
    <message>
        <source>License</source>
        <translation>Lizenz</translation>
    </message>
    <message>
        <source>Also as Space</source>
        <translation>Auch als Space</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>Status</translation>
    </message>
    <message>
        <source>What the model is used for - the tab that lists it once it is downloaded. &quot;recommended&quot; marks the one to start with.</source>
        <translation>Wofür das Modell verwendet wird - der Tab, der es nach dem Herunterladen auflistet. „empfohlen“ markiert das Modell für den Einstieg.</translation>
    </message>
    <message>
        <source>Every model in this list runs on this PC once it is downloaded. Some also run online on a Hugging Face Space - without a download, but the bars of the prompt are sent there and the Space&apos;s GPU quota applies.</source>
        <translation>Jedes Modell in dieser Liste läuft nach dem Herunterladen auf diesem PC. Einige laufen auch online auf einem Hugging Face Space - ohne Download, aber die Takte des Prompts werden dorthin gesendet, und das GPU-Kontingent des Space gilt.</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>Weitere Informationen</translation>
    </message>
    <message>
        <source>All models...</source>
        <translation>Alle Modelle...</translation>
    </message>
    <message>
        <source>Shows the whole model manager - the downloads go on</source>
        <translation>Zeigt die gesamte Modellverwaltung - die Downloads laufen weiter</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Herunterladen</translation>
    </message>
    <message>
        <source>Cancel download</source>
        <translation>Download abbrechen</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Hugging Face page</source>
        <translation>Hugging-Face-Seite</translation>
    </message>
    <message>
        <source>Add folder...</source>
        <translation>Ordner hinzufügen...</translation>
    </message>
    <message>
        <source>A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</source>
        <translation>Ein Ordner mit einem ONNX-Modellexport: midi-composer (model_base.onnx, model_token.onnx, config.json - z. B. eine kleinere quantisierte Kopie), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) oder der Beat-Tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</translation>
    </message>
    <message>
        <source>Remove from list</source>
        <translation>Aus der Liste entfernen</translation>
    </message>
    <message>
        <source>Your own folder or a model you added - files on disk stay (a partial download is offered for deletion)</source>
        <translation>Dein eigener Ordner oder ein hinzugefügtes Modell - Dateien auf dem Datenträger bleiben (ein teilweiser Download wird zum Löschen angeboten)</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ordner öffnen</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>abgebrochen</translation>
    </message>
    <message>
        <source>Download running</source>
        <translation>Download läuft</translation>
    </message>
    <message>
        <source>Stop the download? What has arrived stays - the next Download continues there.</source>
        <translation>Den Download stoppen? Was angekommen ist, bleibt - beim nächsten Herunterladen geht es dort weiter.</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>installiert</translation>
    </message>
    <message>
        <source>not usable: %1</source>
        <translation>nicht verwendbar: %1</translation>
    </message>
    <message>
        <source>downloading...</source>
        <translation>wird heruntergeladen...</translation>
    </message>
    <message>
        <source>being downloaded in another window</source>
        <translation>wird in einem anderen Fenster heruntergeladen</translation>
    </message>
    <message>
        <source>installed (no longer on Hugging Face)</source>
        <translation>installiert (nicht mehr auf Hugging Face)</translation>
    </message>
    <message>
        <source>installed (Hugging Face not reachable)</source>
        <translation>installiert (Hugging Face nicht erreichbar)</translation>
    </message>
    <message>
        <source>Hugging Face not reachable (%1) - Refresh asks again</source>
        <translation>Hugging Face nicht erreichbar (%1) - Aktualisieren fragt erneut</translation>
    </message>
    <message>
        <source>checking...</source>
        <translation>wird geprüft...</translation>
    </message>
    <message>
        <source>gated - needs a Hugging Face account, which downloads here do not use</source>
        <translation>gesperrt (gated) - braucht ein Hugging-Face-Konto, das Downloads hier nicht verwenden</translation>
    </message>
    <message>
        <source>no ONNX export</source>
        <translation>kein ONNX-Export</translation>
    </message>
    <message>
        <source>not complete on Hugging Face</source>
        <translation>auf Hugging Face nicht vollständig</translation>
    </message>
    <message>
        <source>Hugging Face names no size for its files</source>
        <translation>Hugging Face nennt keine Größe für seine Dateien</translation>
    </message>
    <message>
        <source>partly downloaded - Download continues</source>
        <translation>teilweise heruntergeladen - Herunterladen macht weiter</translation>
    </message>
    <message>
        <source>found - Download adds it</source>
        <translation>gefunden - Herunterladen fügt es hinzu</translation>
    </message>
    <message>
        <source>available</source>
        <translation>verfügbar</translation>
    </message>
    <message>
        <source>your folder</source>
        <translation>dein Ordner</translation>
    </message>
    <message>
        <source>%1 - recommended</source>
        <translation>%1 - empfohlen</translation>
    </message>
    <message>
        <source>The one to start with for this use.</source>
        <translation>Das Modell für den Einstieg bei diesem Zweck.</translation>
    </message>
    <message>
        <source>Downloaded from huggingface.co/%1</source>
        <translation>Von huggingface.co/%1 heruntergeladen</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>keine Angabe</translation>
    </message>
    <message>
        <source>Only on this PC - no Space runs this model.</source>
        <translation>Nur auf diesem PC - kein Space führt dieses Modell aus.</translation>
    </message>
    <message>
        <source>%1 Space</source>
        <translation>%1 Space</translation>
    </message>
    <message>
        <source>Also runs online on the %1 Space as &quot;%2&quot; - choose it in the model list without downloading.</source>
        <translation>Läuft auch online auf dem Space %1 als „%2“ - wähle es in der Modellliste ohne Download.</translation>
    </message>
    <message>
        <source>the transcription model (%1, non-commercial use only)</source>
        <translation>das Transkriptionsmodell (%1, nur nichtkommerzielle Nutzung)</translation>
    </message>
    <message>
        <source>finds tempo, bars and time signature</source>
        <translation>findet Tempo, Takte und Taktart</translation>
    </message>
    <message>
        <source>composes and continues</source>
        <translation>komponiert und führt weiter</translation>
    </message>
    <message>
        <source>%1 - %2 (%3)</source>
        <translation>%1 - %2 (%3)</translation>
    </message>
    <message>
        <source>ONNX Runtime %1 - what the models run on (%2)</source>
        <translation>ONNX Runtime %1 - worauf die Modelle laufen (%2)</translation>
    </message>
    <message>
        <source>ONNX Runtime - what the models run on</source>
        <translation>ONNX Runtime - worauf die Modelle laufen</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>%1 could not be downloaded: %2 &quot;Refresh&quot; asks Hugging Face again.</source>
        <translation>%1 konnte nicht heruntergeladen werden: %2 „Aktualisieren“ fragt Hugging Face erneut.</translation>
    </message>
    <message>
        <source>Asking Hugging Face about %1...</source>
        <translation>Hugging Face wird nach %1 gefragt...</translation>
    </message>
    <message>
        <source>Everything is installed.</source>
        <translation>Alles ist installiert.</translation>
    </message>
    <message>
        <source>not on Hugging Face anymore</source>
        <translation>nicht mehr auf Hugging Face</translation>
    </message>
    <message>
        <source>no readable answer from Hugging Face</source>
        <translation>keine lesbare Antwort von Hugging Face</translation>
    </message>
    <message>
        <source>Checking %1...</source>
        <translation>%1 wird geprüft...</translation>
    </message>
    <message>
        <source>Searching Hugging Face for &quot;%1&quot;...</source>
        <translation>Hugging Face wird nach „%1“ durchsucht...</translation>
    </message>
    <message>
        <source>Search failed: %1</source>
        <translation>Suche fehlgeschlagen: %1</translation>
    </message>
    <message numerus="yes">
        <source>No other models for &quot;%1&quot; that can be downloaded (%n gated one(s) left out - they need a Hugging Face account).</source>
        <translation>
            <numerusform>Keine weiteren Modelle für „%1“, die heruntergeladen werden können (%n gesperrtes Modell ausgelassen - es braucht ein Hugging-Face-Konto).</numerusform>
            <numerusform>Keine weiteren Modelle für „%1“, die heruntergeladen werden können (%n gesperrte Modelle ausgelassen - sie brauchen ein Hugging-Face-Konto).</numerusform>
        </translation>
    </message>
    <message>
        <source>No other models for &quot;%1&quot;.</source>
        <translation>Keine weiteren Modelle für „%1“.</translation>
    </message>
    <message numerus="yes">
        <source>Checking %n model(s) for an ONNX export...</source>
        <translation>
            <numerusform>%n Modell wird auf einen ONNX-Export geprüft...</numerusform>
            <numerusform>%n Modelle werden auf einen ONNX-Export geprüft...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n compatible model(s) found - select one to download.</source>
        <translation>
            <numerusform>%n kompatibles Modell gefunden - wähle es zum Herunterladen aus.</numerusform>
            <numerusform>%n kompatible Modelle gefunden - wähle eines zum Herunterladen aus.</numerusform>
        </translation>
    </message>
    <message>
        <source>No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 tokenizer).</source>
        <translation>Kein kompatibles Modell gefunden (es braucht onnx/model_base.onnx, onnx/model_token.onnx und den v2-Tokenizer).</translation>
    </message>
    <message numerus="yes">
        <source>%n gated one(s) left out - they need a Hugging Face account.</source>
        <translation>
            <numerusform>%n gesperrtes Modell ausgelassen - es braucht ein Hugging-Face-Konto.</numerusform>
            <numerusform>%n gesperrte Modelle ausgelassen - sie brauchen ein Hugging-Face-Konto.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n could not be checked (%1).</source>
        <translation>
            <numerusform>%n konnte nicht geprüft werden (%1).</numerusform>
            <numerusform>%n konnten nicht geprüft werden (%1).</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 could not be checked: %2</source>
        <translation>%1 konnte nicht geprüft werden: %2</translation>
    </message>
    <message>
        <source>%1 has no ONNX export (onnx/model_base.onnx and onnx/model_token.onnx).</source>
        <translation>%1 hat keinen ONNX-Export (onnx/model_base.onnx und onnx/model_token.onnx).</translation>
    </message>
    <message>
        <source>%1 was not found on Hugging Face.</source>
        <translation>%1 wurde auf Hugging Face nicht gefunden.</translation>
    </message>
    <message>
        <source>Not usable</source>
        <translation>Nicht verwendbar</translation>
    </message>
    <message>
        <source>%1 is gated: it needs a Hugging Face account with access, which downloads here do not use.</source>
        <translation>%1 ist gesperrt (gated): Es braucht ein Hugging-Face-Konto mit Zugriff, das Downloads hier nicht verwenden.</translation>
    </message>
    <message>
        <source>%1 is in the list - select it to download.</source>
        <translation>%1 steht in der Liste - wähle es zum Herunterladen aus.</translation>
    </message>
    <message>
        <source>%1 added - Download fetches it.</source>
        <translation>%1 hinzugefügt - Herunterladen holt es.</translation>
    </message>
    <message>
        <source>%1 uses tokenizer %2 - only v2 models run natively.</source>
        <translation>%1 verwendet den Tokenizer %2 - nur v2-Modelle laufen nativ.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen.</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.</source>
        <translation>Modelle auf diesem PC laufen auf ONNX Runtime %1. Sie ist noch nicht installiert - einmalig ein Download von %2.</translation>
    </message>
    <message>
        <source>Models on this PC need ONNX Runtime %1 next to the editor.</source>
        <translation>Modelle auf diesem PC brauchen ONNX Runtime %1 neben dem Editor.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime: ONNX Runtime %1, auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime: ONNX Runtime %1, auf dem Prozessor und der Grafikkarte.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Starte den Editor neu, um sie zu verwenden.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - download it again.</source>
        <translation>Die Runtime in %1 hat ihre Prüfung nicht bestanden (%2) - lade sie erneut herunter.</translation>
    </message>
    <message>
        <source>Another editor window is downloading the runtime.</source>
        <translation>Ein anderes Editorfenster lädt die Runtime herunter.</translation>
    </message>
    <message>
        <source>Download runtime again (%1)</source>
        <translation>Runtime erneut herunterladen (%1)</translation>
    </message>
    <message>
        <source>Download runtime (%1)</source>
        <translation>Runtime herunterladen (%1)</translation>
    </message>
    <message>
        <source>Download graphics card support again (%1)</source>
        <translation>Grafikkartenunterstützung erneut herunterladen (%1)</translation>
    </message>
    <message>
        <source>With graphics card support (%1)</source>
        <translation>Mit Grafikkartenunterstützung (%1)</translation>
    </message>
    <message>
        <source>Add graphics card support (%1)</source>
        <translation>Grafikkartenunterstützung hinzufügen (%1)</translation>
    </message>
    <message>
        <source>The runtime is installed already.</source>
        <translation>Die Runtime ist bereits installiert.</translation>
    </message>
    <message>
        <source>Could not create %1.</source>
        <translation>%1 konnte nicht erstellt werden.</translation>
    </message>
    <message>
        <source>ONNX Runtime with graphics card support</source>
        <translation>ONNX Runtime mit Grafikkartenunterstützung</translation>
    </message>
    <message>
        <source>ONNX Runtime</source>
        <translation>ONNX Runtime</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>%1 wird heruntergeladen...</translation>
    </message>
    <message>
        <source>Another MidiEditor AI window (process %1) is downloading into %2. Wait until it is done - the list shows the result when this window opens again.</source>
        <translation>Ein anderes MidiEditor-AI-Fenster (Prozess %1) lädt nach %2 herunter. Warte, bis es fertig ist - die Liste zeigt das Ergebnis, wenn dieses Fenster erneut geöffnet wird.</translation>
    </message>
    <message>
        <source>%1 cannot be locked for the download.</source>
        <translation>%1 kann für den Download nicht gesperrt werden.</translation>
    </message>
    <message>
        <source>Not enough disk space: %1 needed, %2 free.</source>
        <translation>Nicht genug Speicherplatz: %1 nötig, %2 frei.</translation>
    </message>
    <message>
        <source>Deletes the partly downloaded files of this model</source>
        <translation>Löscht die teilweise heruntergeladenen Dateien dieses Modells</translation>
    </message>
    <message>
        <source>Your folder: %1</source>
        <translation>Dein Ordner: %1</translation>
    </message>
    <message>
        <source>Source: huggingface.co/%1.</source>
        <translation>Quelle: huggingface.co/%1.</translation>
    </message>
    <message>
        <source>Also on the %1 Space as &quot;%2&quot; (online, no download).</source>
        <translation>Auch auf dem Space %1 als „%2“ (online, kein Download).</translation>
    </message>
    <message>
        <source>Its authors&apos; conditions of use are shown before the download.</source>
        <translation>Die Nutzungsbedingungen der Autoren werden vor dem Download angezeigt.</translation>
    </message>
    <message>
        <source>Updated %1.</source>
        <translation>%1 aktualisiert.</translation>
    </message>
    <message>
        <source>Folder: %1</source>
        <translation>Ordner: %1</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it downloads none.</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen und lädt daher keine herunter.</translation>
    </message>
    <message>
        <source>%1 was not downloaded.</source>
        <translation>%1 wurde nicht heruntergeladen.</translation>
    </message>
    <message>
        <source>Runtime</source>
        <translation>Runtime</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the editor&apos;s data folder). Download it now, before %3?</source>
        <translation>Modelle auf diesem PC laufen auf ONNX Runtime %1, die noch nicht installiert ist (%2, einmalig in den Datenordner des Editors heruntergeladen). Jetzt herunterladen, vor dem Download von %3?</translation>
    </message>
    <message>
        <source>%1 was not downloaded: Hugging Face does not offer its files right now.</source>
        <translation>%1 wurde nicht heruntergeladen: Hugging Face bietet seine Dateien gerade nicht an.</translation>
    </message>
    <message>
        <source>%1 was not downloaded: its folder would lie outside the models folder.</source>
        <translation>%1 wurde nicht heruntergeladen: Sein Ordner läge außerhalb des Modellordners.</translation>
    </message>
    <message>
        <source>Downloading %1 from huggingface.co/%2...</source>
        <translation>%1 wird von huggingface.co/%2 heruntergeladen...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Transcribe: tempo, bars</source>
        <translation>Transcribe: Tempo, Takte</translation>
    </message>
    <message>
        <source>MidiCreator, Song Plan</source>
        <translation>MidiCreator, Song Plan</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Im Tab Transcribe heißt es „%1“.</translation>
    </message>
    <message>
        <source>The Transcribe tab uses it to find tempo and bars.</source>
        <translation>Der Tab Transcribe verwendet es, um Tempo und Takte zu finden.</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the model lists.</source>
        <translation>In den Modelllisten heißt es „%1“.</translation>
    </message>
    <message>
        <source>Conditions of use - %1</source>
        <translation>Nutzungsbedingungen - %1</translation>
    </message>
    <message>
        <source>%1 is the work of %2. Its weights are licensed %3 - &lt;b&gt;non-commercial use only&lt;/b&gt; - and its authors add the conditions below. What you download is a copy converted for the editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); the same license and conditions apply to it. The authors&apos; own page: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</source>
        <translation>%1 ist das Werk von %2. Seine Gewichte sind unter %3 lizenziert - &lt;b&gt;nur nichtkommerzielle Nutzung&lt;/b&gt; - und seine Autoren fügen die folgenden Bedingungen hinzu. Was du herunterlädst, ist eine für den Editor konvertierte Kopie (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); dieselbe Lizenz und dieselben Bedingungen gelten dafür. Die eigene Seite der Autoren: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</translation>
    </message>
    <message>
        <source>The license: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</source>
        <translation>Die Lizenz: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</translation>
    </message>
    <message>
        <source>I have read the license and these conditions and accept them.</source>
        <translation>Ich habe die Lizenz und diese Bedingungen gelesen und akzeptiere sie.</translation>
    </message>
    <message>
        <source>Could not write %1: %2</source>
        <translation>%1 konnte nicht geschrieben werden: %2</translation>
    </message>
    <message>
        <source>Downloading %1: %2 of %3</source>
        <translation>%1 wird heruntergeladen: %2 von %3</translation>
    </message>
    <message>
        <source>the window was closed</source>
        <translation>das Fenster wurde geschlossen</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>konnte nicht auf den Datenträger schreiben</translation>
    </message>
    <message>
        <source>the server did not send the file</source>
        <translation>der Server hat die Datei nicht gesendet</translation>
    </message>
    <message>
        <source>The connection broke off (%1) - trying again in %2 s (%3 of %4)...</source>
        <translation>Die Verbindung ist abgebrochen (%1) - neuer Versuch in %2 s (%3 von %4)...</translation>
    </message>
    <message>
        <source>%1 was left out: %2</source>
        <translation>%1 wurde ausgelassen: %2</translation>
    </message>
    <message>
        <source>not the expected file (%1) - it was removed, the checked files stay</source>
        <translation>nicht die erwartete Datei (%1) - sie wurde entfernt, die geprüften Dateien bleiben</translation>
    </message>
    <message>
        <source>could not rename %1</source>
        <translation>%1 konnte nicht umbenannt werden</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2. Download continues where it stopped.</source>
        <translation>Der Download von %1 wurde gestoppt: %2. Herunterladen macht dort weiter, wo es gestoppt hat.</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2</source>
        <translation>Der Download von %1 wurde gestoppt: %2</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 ist installiert.</translation>
    </message>
    <message>
        <source>Not downloaded (not needed to run): %1.</source>
        <translation>Nicht heruntergeladen (zum Ausführen nicht nötig): %1.</translation>
    </message>
    <message>
        <source>Stopping...</source>
        <translation>Wird gestoppt...</translation>
    </message>
    <message>
        <source>A generation or a transcription is running and may be reading the model&apos;s files - try again when it is done.</source>
        <translation>Eine Generierung oder eine Transkription läuft und liest möglicherweise die Dateien des Modells - versuche es erneut, wenn sie fertig ist.</translation>
    </message>
    <message>
        <source>Delete model</source>
        <translation>Modell löschen</translation>
    </message>
    <message>
        <source>Delete %1 (%2) from this PC? You can download it again later.</source>
        <translation>%1 (%2) von diesem PC löschen? Du kannst es später erneut herunterladen.</translation>
    </message>
    <message>
        <source>%1 deleted.</source>
        <translation>%1 gelöscht.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1 - is the model still in use (another editor window)?</source>
        <translation>Es konnte nicht alles in %1 gelöscht werden - ist das Modell noch in Benutzung (anderes Editorfenster)?</translation>
    </message>
    <message>
        <source>Delete partial download</source>
        <translation>Teilweisen Download löschen</translation>
    </message>
    <message>
        <source>Delete the partly downloaded files of %1 (%2)? A later Download starts from the beginning.</source>
        <translation>Die teilweise heruntergeladenen Dateien von %1 (%2) löschen? Ein späteres Herunterladen beginnt von vorn.</translation>
    </message>
    <message>
        <source>%1 is being downloaded by another window - nothing was deleted.</source>
        <translation>%1 wird von einem anderen Fenster heruntergeladen - nichts wurde gelöscht.</translation>
    </message>
    <message>
        <source>The partial download of %1 was deleted.</source>
        <translation>Der teilweise Download von %1 wurde gelöscht.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1.</source>
        <translation>Es konnte nicht alles in %1 gelöscht werden.</translation>
    </message>
    <message>
        <source>Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)</source>
        <translation>Ordner eines ONNX-Modells (midi-composer, Orpheus, MuScriptor, Beat This!)</translation>
    </message>
    <message>
        <source>Not a usable model</source>
        <translation>Kein verwendbares Modell</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Hinzugefügt - im Tab Transcribe heißt es „%1“.</translation>
    </message>
    <message>
        <source>Added - the Transcribe tab uses it to find tempo and bars.</source>
        <translation>Hinzugefügt - der Tab Transcribe verwendet es, um Tempo und Takte zu finden.</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the model lists.</source>
        <translation>Hinzugefügt - in den Modelllisten heißt es „%1“.</translation>
    </message>
    <message>
        <source>%1 has a partial download (%2). Delete those files as well?</source>
        <translation>%1 hat einen teilweisen Download (%2). Diese Dateien ebenfalls löschen?</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Native models on the graphics card (CUDA) instead of the processor.</source>
        <translation>Native Modelle auf der Grafikkarte (CUDA) statt auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Graphics card</source>
        <translation>Grafikkarte</translation>
    </message>
    <message>
        <source>Native models on the graphics card: %1.
Off: on the processor.</source>
        <translation>Native Modelle auf der Grafikkarte: %1.
Aus: auf dem Prozessor.</translation>
    </message>
    <message>
        <source>&lt; %1</source>
        <comment>less than a size</comment>
        <translation>&lt; %1</translation>
    </message>
</context>
<context>
    <name>NativeRuntime</name>
    <message>
        <source>it is not ONNX Runtime</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation>sie ist keine ONNX Runtime</translation>
    </message>
    <message>
        <source>it does not answer</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation>sie antwortet nicht</translation>
    </message>
    <message>
        <source>it is version %1, the editor needs %2</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed</extracomment>
        <translation>sie hat Version %1, der Editor braucht %2</translation>
    </message>
    <message>
        <source>no package</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against</extracomment>
        <translation>kein Paket</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 fehlt</translation>
    </message>
    <message>
        <source>%1 has the wrong size</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 hat die falsche Größe</translation>
    </message>
    <message>
        <source>%1 is not the expected file</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 ist nicht die erwartete Datei</translation>
    </message>
    <message>
        <source>Close other programs, or choose a smaller model.</source>
        <translation>Schließe andere Programme oder wähle ein kleineres Modell.</translation>
    </message>
    <message>
        <source>Close what else uses the graphics card - a game, a video or stream, another model or another MidiEditor AI window (the %1 tab shows who holds video memory; %2 there releases what a window holds) - or run on the processor (%3 &gt; %4 &gt; %5).</source>
        <extracomment>%1 the resource monitor&apos;s tab, %2 its button that releases the models, %3 &gt; %4 &gt; %5 the settings page and section of the device</extracomment>
        <translation>Schließe, was sonst die Grafikkarte nutzt - ein Spiel, ein Video oder Stream, ein anderes Modell oder ein anderes MidiEditor-AI-Fenster (der Tab %1 zeigt, wer Grafikspeicher belegt; %2 gibt dort frei, was ein Fenster hält) - oder lass alles auf dem Prozessor laufen (%3 &gt; %4 &gt; %5).</translation>
    </message>
    <message>
        <source>Generation failed: %1</source>
        <translation>Generierung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Re-pitching failed: %1</source>
        <translation>Neue Tonhöhen fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Transcription failed: %1</source>
        <translation>Transkription fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Tempo detection failed: %1</source>
        <translation>Tempoerkennung fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Loading the model failed: %1</source>
        <translation>Laden des Modells fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Generation stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Generierung gestoppt: Der Grafikkarte ist der Speicher ausgegangen. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Generation stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Generierung gestoppt: Es ist nicht genug freier Arbeitsspeicher vorhanden. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Neue Tonhöhen gestoppt: Der Grafikkarte ist der Speicher ausgegangen. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Neue Tonhöhen gestoppt: Es ist nicht genug freier Arbeitsspeicher vorhanden. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transkription gestoppt: Der Grafikkarte ist der Speicher ausgegangen. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transkription gestoppt: Es ist nicht genug freier Arbeitsspeicher vorhanden. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Tempoerkennung gestoppt: Der Grafikkarte ist der Speicher ausgegangen. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Tempoerkennung gestoppt: Es ist nicht genug freier Arbeitsspeicher vorhanden. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Laden des Modells gestoppt: Der Grafikkarte ist der Speicher ausgegangen. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Laden des Modells gestoppt: Es ist nicht genug freier Arbeitsspeicher vorhanden. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - models on this PC are not available.</source>
        <translation>Diese Version hat keine ONNX Runtime - Modelle auf diesem PC sind nicht verfügbar.</translation>
    </message>
    <message>
        <source>Another ONNX Runtime is already loaded in the editor (%1): %2. Restart the editor - if this comes back, remove that onnxruntime.dll or the program that puts it into other programs.</source>
        <extracomment>%1 a folder, %2 why that DLL cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>Im Editor ist bereits eine andere ONNX Runtime geladen (%1): %2. Starte den Editor neu - wenn das wiederkommt, entferne diese onnxruntime.dll oder das Programm, das sie in andere Programme einschleust.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: the runtime in %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 a folder, %2 why its files failed the check (&quot;onnxruntime.dll is missing&quot;)</extracomment>
        <translation>Die Runtime für Modelle auf diesem PC konnte nicht geladen werden: Die Runtime in %1 ist nicht verwendbar (%2). „Modelle...“ lädt sie erneut herunter.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 does not load (Windows error %2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 the number of the Windows error</extracomment>
        <translation>Die Runtime für Modelle auf diesem PC konnte nicht geladen werden: %1 lässt sich nicht laden (Windows-Fehler %2). „Modelle...“ lädt sie erneut herunter.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 why it cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>Die Runtime für Modelle auf diesem PC konnte nicht geladen werden: %1 ist nicht verwendbar (%2). „Modelle...“ lädt sie erneut herunter.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC is not installed - &quot;Models...&quot; downloads it.</source>
        <translation>Die Runtime für Modelle auf diesem PC ist nicht installiert - „Modelle...“ lädt sie herunter.</translation>
    </message>
</context>
<context>
    <name>NewNoteTool</name>
    <message>
        <source>Create note</source>
        <translation>Note erstellen</translation>
    </message>
    <message>
        <source>Create Program Change Event</source>
        <translation>Programmwechsel-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Time Signature Event</source>
        <translation>Taktart-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Tempo Change Event</source>
        <translation>Tempowechsel-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Key Signature Event</source>
        <translation>Tonart-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Control Change Event</source>
        <translation>Control-Change-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Key Pressure Event</source>
        <translation>Poly-Aftertouch-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Channel Pressure Event</source>
        <translation>Kanal-Aftertouch-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Text Event</source>
        <translation>Textereignis erstellen</translation>
    </message>
    <message>
        <source>Create Unknown Event</source>
        <translation>Unbekanntes Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create SysEx Event</source>
        <translation>SysEx-Ereignis erstellen</translation>
    </message>
    <message>
        <source>Create Pitch Bend Event</source>
        <translation>Pitch-Bend-Ereignis erstellen</translation>
    </message>
</context>
<context>
    <name>OrpheusBackend</name>
    <message>
        <source>The Space does not offer the expected handlers (update_state_from_dropdown, generate_music_and_state) - it may have changed.</source>
        <translation>Der Space bietet die erwarteten Handler (update_state_from_dropdown, generate_music_and_state) nicht an - er hat sich möglicherweise geändert.</translation>
    </message>
    <message>
        <source>generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.</source>
        <translation>generate_music_and_state nimmt %1 Eingaben, erwartet waren %2 - der Space hat sich geändert.</translation>
    </message>
    <message>
        <source>Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.</source>
        <translation>Eingabe %1 von generate_music_and_state ist ein %2, erwartet war ein %3 - der Space hat sich geändert.</translation>
    </message>
    <message>
        <source>generate_music_and_state returns no MIDI files - the Space has changed.</source>
        <translation>generate_music_and_state liefert keine MIDI-Dateien zurück - der Space hat sich geändert.</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>Der Space listet keine Modelle auf.</translation>
    </message>
    <message>
        <source>Could not read the Orpheus Space&apos;s configuration: %1</source>
        <translation>Die Konfiguration des Orpheus-Space konnte nicht gelesen werden: %1</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model only (MidiCreator &gt; Models...: download one).</source>
        <translation>Neue Tonhöhen gibt es nur mit einem nativen Orpheus-Modell (MidiCreator &gt; Modelle...: eines herunterladen).</translation>
    </message>
    <message>
        <source>Reading the Orpheus Space&apos;s configuration...</source>
        <translation>Die Konfiguration des Orpheus-Space wird gelesen...</translation>
    </message>
    <message>
        <source>Orpheus composes from instruments: choose at least one pitched instrument (drums alone are not enough).</source>
        <translation>Orpheus komponiert aus Instrumenten: Wähle mindestens ein Instrument mit Tonhöhe (Schlagzeug allein reicht nicht).</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>Es gibt kein Prompt-Material zum Weiterführen.</translation>
    </message>
    <message>
        <source>Orpheus continues from pitched instruments - the prompt has drums only. Use midi-composer for it, or include an instrument.</source>
        <translation>Orpheus führt von Instrumenten mit Tonhöhe aus weiter - der Prompt enthält nur Schlagzeug. Nimm dafür midi-composer oder beziehe ein Instrument ein.</translation>
    </message>
    <message>
        <source>Unknown Orpheus model &quot;%1&quot;. Models: %2.</source>
        <translation>Unbekanntes Orpheus-Modell „%1“. Modelle: %2.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Der Prompt wird hochgeladen...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Hochladen fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Choosing the model %1...</source>
        <translation>Das Modell %1 wird gewählt...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>Warten auf die GPU...</translation>
    </message>
    <message>
        <source>Waiting for the GPU... %1</source>
        <translation>Warten auf die GPU... %1</translation>
    </message>
    <message>
        <source>The Orpheus Space returned no MIDI files.</source>
        <translation>Der Orpheus-Space hat keine MIDI-Dateien zurückgegeben.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>In der Warteschlange: Position %1 von %2...</translation>
    </message>
    <message>
        <source>Orpheus is composing (10 variants)...</source>
        <translation>Orpheus komponiert (10 Varianten)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Download fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>A variant has no new notes.</source>
        <translation>Eine Variante enthält keine neuen Noten.</translation>
    </message>
    <message>
        <source>No variant could be placed on the song&apos;s grid: %1</source>
        <translation>Keine Variante ließ sich auf das Raster des Songs legen: %1</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - native models are not available.</source>
        <translation>Diese Version hat keine ONNX Runtime - native Modelle sind nicht verfügbar.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it (or add its folder) with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>Das Modell „%1“ ist nicht installiert - lade es (oder füge seinen Ordner hinzu) mit „Modelle...“ im MidiCreator herunter.</translation>
    </message>
    <message>
        <source>Loading the Orpheus model...</source>
        <translation>Das Orpheus-Modell wird geladen...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>Es wird gewartet, bis der vorherige Lauf stoppt...</translation>
    </message>
    <message>
        <source>The native Orpheus model returned no variants.</source>
        <translation>Das native Orpheus-Modell hat keine Varianten zurückgegeben.</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on the graphics card...</source>
        <translation>Orpheus wählt neue Tonhöhen auf der Grafikkarte...</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on this PC...</source>
        <translation>Orpheus wählt neue Tonhöhen auf diesem PC...</translation>
    </message>
    <message>
        <source>None of the chosen notes reached the model (muted, or outside the prompt).</source>
        <translation>Keine der gewählten Noten hat das Modell erreicht (stummgeschaltet oder außerhalb des Prompts).</translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %n note(s) at most - %1 were asked for, the rest is left out.</source>
        <translation>
            <numerusform>Ein Lauf schreibt höchstens etwa %n Note - %1 wurden verlangt, der Rest entfällt.</numerusform>
            <numerusform>Ein Lauf schreibt höchstens etwa %n Noten - %1 wurden verlangt, der Rest entfällt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>%n Variante wird heruntergeladen...</numerusform>
            <numerusform>%n Varianten werden heruntergeladen...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%1 von %n Variante konnte nicht heruntergeladen werden (%2) - die übrigen %3 bleiben erhalten.</numerusform>
            <numerusform>%1 von %n Varianten konnten nicht heruntergeladen werden (%2) - die übrigen %3 bleiben erhalten.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus komponiert auf der Grafikkarte (%n Variante)...</numerusform>
            <numerusform>Orpheus komponiert auf der Grafikkarte (%n Varianten)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus komponiert auf diesem PC (%n Variante)...</numerusform>
            <numerusform>Orpheus komponiert auf diesem PC (%n Varianten)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%1 von %n Variante endete am Ende der angeforderten Takte, nach %2 (Obergrenze: %3).</numerusform>
            <numerusform>%1 von %n Varianten endeten am Ende der angeforderten Takte, nach %2 (Obergrenze: %3).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n Token</numerusform>
            <numerusform>%n Token</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>OrpheusConvert</name>
    <message>
        <source>Not a MIDI file.</source>
        <translation>Keine MIDI-Datei.</translation>
    </message>
    <message>
        <source>SMPTE timing is not supported.</source>
        <translation>SMPTE-Zeitangaben werden nicht unterstützt.</translation>
    </message>
    <message>
        <source>The variant does not repeat the end of the prompt - it cannot be placed.</source>
        <translation>Die Variante wiederholt das Ende des Prompts nicht - sie lässt sich nicht einordnen.</translation>
    </message>
    <message>
        <source>The variant does not repeat the seed - it cannot be placed.</source>
        <translation>Die Variante wiederholt den Seed nicht - sie lässt sich nicht einordnen.</translation>
    </message>
</context>
<context>
    <name>OrpheusGenerator</name>
    <message>
        <source>Not enough graphics card memory: the cache of %1 variants takes %2 MB, and the run needs about %3 MB beside it, but only %4 MB are left. A shorter prompt would fit. %5</source>
        <extracomment>%1 the variants, %2-%4 sizes in MB, %5 what to do (a whole sentence)</extracomment>
        <translation>Nicht genug Grafikkartenspeicher: Der Cache von %1 Varianten belegt %2 MB, und der Lauf braucht daneben etwa %3 MB, aber nur %4 MB sind frei. Ein kürzerer Prompt würde passen. %5</translation>
    </message>
    <message>
        <source>No Orpheus model in &quot;%1&quot; (it needs orpheus.onnx).</source>
        <translation>Kein Orpheus-Modell in „%1“ (es braucht orpheus.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not an Orpheus export for the editor (GroupQueryAttention with a cache buffer).</source>
        <translation>Das Modell in „%1“ ist kein Orpheus-Export für den Editor (GroupQueryAttention mit Cache-Puffer).</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - der native Generator ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Kein Modell geladen.</translation>
    </message>
    <message>
        <source>The passage is too long for the model (%1 tokens, at most %2).</source>
        <translation>Die Passage ist zu lang für das Modell (%1 Token, höchstens %2).</translation>
    </message>
</context>
<context>
    <name>OrtShared</name>
    <message>
        <source>The graphics card could not be used (%1) - running on the processor.</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>Die Grafikkarte konnte nicht verwendet werden (%1) - es läuft auf dem Prozessor.</translation>
    </message>
    <message>
        <source>The graphics card has not enough memory for the model&apos;s cache (%1 MB) - running on the processor.</source>
        <translation>Die Grafikkarte hat nicht genug Speicher für den Cache des Modells (%1 MB) - es läuft auf dem Prozessor.</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Abgebrochen.</translation>
    </message>
    <message>
        <source>ONNX Runtime does not start: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>ONNX Runtime startet nicht: %1</translation>
    </message>
    <message>
        <source>The beat tracker could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>Der Beat-Tracker konnte nicht geladen werden: %1</translation>
    </message>
    <message>
        <source>The model could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>Das Modell konnte nicht geladen werden: %1</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Nicht genug Grafikkartenspeicher für den Cache des Modells (%1 MB) - ein kürzerer Prompt würde passen. %2</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Nicht genug Grafikkartenspeicher für den Cache des Modells (%1 MB). %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Nicht genug Arbeitsspeicher für den Cache des Modells (%1 MB) - ein kürzerer Prompt würde passen. %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Nicht genug Arbeitsspeicher für den Cache des Modells (%1 MB). %2</translation>
    </message>
</context>
<context>
    <name>PasteSpecialDialog</name>
    <message>
        <source>Paste Special</source>
        <translation>Inhalte einfügen</translation>
    </message>
    <message>
        <source>Where should the pasted events go?</source>
        <translation>Wohin sollen die eingefügten Ereignisse?</translation>
    </message>
    <message>
        <source>Create new tracks for pasted events  (recommended)</source>
        <translation>Neue Spuren für eingefügte Ereignisse erstellen  (empfohlen)</translation>
    </message>
    <message>
        <source>Adds one new track per source track. Channels are preserved. Best for cross-instance pastes — you can audition the pasted material in isolation before merging.</source>
        <translation>Fügt pro Quellspur eine neue Spur hinzu. Die Kanäle bleiben erhalten. Am besten für Einfügungen zwischen Instanzen — du kannst das eingefügte Material einzeln anhören, bevor du es zusammenführst.</translation>
    </message>
    <message>
        <source>Preserve source track + channel mapping (1:1)</source>
        <translation>Quellspur und Kanalzuordnung beibehalten (1:1)</translation>
    </message>
    <message>
        <source>Reuses an existing target track when its name matches a source track. Otherwise creates a new track with the source&apos;s name. Channels are preserved.</source>
        <translation>Verwendet eine vorhandene Zielspur weiter, wenn ihr Name zu einer Quellspur passt. Andernfalls wird eine neue Spur mit dem Namen der Quelle erstellt. Die Kanäle bleiben erhalten.</translation>
    </message>
    <message>
        <source>Paste to current edit track + channel  (legacy)</source>
        <translation>In aktuelle Bearbeitungsspur und aktuellen Kanal einfügen  (veraltet)</translation>
    </message>
    <message>
        <source>Collapses every regular event onto the current edit target. Meta events keep their dedicated channels (16/17/18).</source>
        <translation>Legt jedes normale Ereignis auf das aktuelle Bearbeitungsziel zusammen. Meta-Ereignisse behalten ihre eigenen Kanäle (16/17/18).</translation>
    </message>
    <message>
        <source>Skip notes already present at the target (avoid duplicates)</source>
        <translation>Noten überspringen, die am Ziel schon vorhanden sind (keine Duplikate)</translation>
    </message>
    <message>
        <source>When checked, note events that would land exactly on an identical existing note (same channel, position and pitch) are not pasted, so a repeated paste doesn&apos;t create invisible stacked duplicates.</source>
        <translation>Wenn aktiviert, werden Noten-Ereignisse, die genau auf eine identische vorhandene Note fallen würden (gleicher Kanal, gleiche Position und Tonhöhe), nicht eingefügt, damit ein wiederholtes Einfügen keine unsichtbar übereinanderliegenden Duplikate erzeugt.</translation>
    </message>
    <message>
        <source>Don&apos;t ask again — use this for the rest of the session</source>
        <translation>Nicht mehr fragen — dies für den Rest der Sitzung verwenden</translation>
    </message>
    <message>
        <source>Make this the new default (persists across launches)</source>
        <translation>Als neuen Standard festlegen (bleibt über Programmstarts hinweg erhalten)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Spur %1</translation>
    </message>
    <message numerus="yes">
        <source>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</source>
        <translation>
            <numerusform>Zwischenablage: %n Ereignis, %1 (%2), %3 (%4), %5 Musik.</numerusform>
            <numerusform>Zwischenablage: %n Ereignisse, %1 (%2), %3 (%4), %5 Musik.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n source track(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n Quellspur</numerusform>
            <numerusform>%n Quellspuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n Kanal</numerusform>
            <numerusform>%n Kanäle</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠  %n of these notes are already present here (they were pasted to this spot before). Paste again anyway?</source>
        <translation>
            <numerusform>⚠  %n dieser Noten ist hier bereits vorhanden (sie wurde schon einmal an diese Stelle eingefügt). Trotzdem erneut einfügen?</numerusform>
            <numerusform>⚠  %n dieser Noten sind hier bereits vorhanden (sie wurden schon einmal an diese Stelle eingefügt). Trotzdem erneut einfügen?</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PerformanceSettingsWidget</name>
    <message>
        <source>System &amp; Performance</source>
        <translation>System und Leistung</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>Updates</translation>
    </message>
    <message>
        <source>Check for updates at startup</source>
        <translation>Beim Start nach Updates suchen</translation>
    </message>
    <message>
        <source>Automatically check for new versions when the application starts.</source>
        <translation>Sucht beim Start der Anwendung automatisch nach neuen Versionen.</translation>
    </message>
    <message>
        <source>If unchecked, MidiEditor AI will not contact the GitHub release API on startup.</source>
        <translation>Wenn die Option deaktiviert ist, kontaktiert MidiEditor AI beim Start nicht die GitHub-Release-API.</translation>
    </message>
    <message>
        <source>High DPI Scaling</source>
        <translation>High-DPI-Skalierung</translation>
    </message>
    <message>
        <source>Ignore system UI scaling</source>
        <translation>Skalierung der Oberfläche durch das System ignorieren</translation>
    </message>
    <message>
        <source>Disable high DPI scaling for UI elements</source>
        <translation>High-DPI-Skalierung für Oberflächenelemente deaktivieren</translation>
    </message>
    <message>
        <source>Provides smallest UI but may be hard to read on high DPI displays.
Changes apply on restart.</source>
        <translation>Ergibt die kleinste Oberfläche, kann auf High-DPI-Anzeigen aber schwer lesbar sein.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Ignore system font scaling</source>
        <translation>Skalierung der Schrift durch das System ignorieren</translation>
    </message>
    <message>
        <source>Keep fonts at their original sizes regardless of system DPI.</source>
        <translation>Schriften bleiben unabhängig vom System-DPI in ihrer ursprünglichen Größe.</translation>
    </message>
    <message>
        <source>Prevents fonts from scaling with system DPI.
Changes apply on restart.</source>
        <translation>Verhindert, dass Schriften mit dem System-DPI skalieren.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Use rounded scaling behavior</source>
        <translation>Gerundetes Skalierungsverhalten verwenden</translation>
    </message>
    <message>
        <source>Use integer scaling instead of fractional.</source>
        <translation>Ganzzahlige statt gebrochene Skalierung verwenden.</translation>
    </message>
    <message>
        <source>Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.
Changes apply on restart.</source>
        <translation>Ganzzahlige Skalierung (100%, 200%) liefert möglicherweise schärferen Text als gebrochene Skalierung (125%, 150%), ergibt aber eine größere Oberfläche.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Unlock widget minimum sizes</source>
        <translation>Mindestgrößen von Elementen aufheben</translation>
    </message>
    <message>
        <source>When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts.</source>
        <translation>Wenn aktiviert, lassen sich Element-Tabs auf sehr kleine Größen ziehen, ohne zuzuklappen. Nützlich für kompakte Layouts.</translation>
    </message>
    <message>
        <source>Allows resizing widgets smaller than their normal minimum size.
Changes apply on restart.</source>
        <translation>Erlaubt, Elemente kleiner als ihre normale Mindestgröße zu ziehen.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Rendering Quality</source>
        <translation>Darstellungsqualität</translation>
    </message>
    <message>
        <source>Enable software anti-aliasing</source>
        <translation>Software-Kantenglättung aktivieren</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing. Smoother edges but reduces performance.</source>
        <translation>CPU-basierte Kantenglättung. Glattere Kanten, aber geringere Leistung.</translation>
    </message>
    <message>
        <source>Enable software smooth pixmap transforms</source>
        <translation>Weiche Pixmap-Transformationen per Software aktivieren</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms. Smoother scaling but reduces performance.</source>
        <translation>CPU-basierte weiche Pixmap-Transformationen. Glatteres Skalieren, aber geringere Leistung.</translation>
    </message>
    <message>
        <source>Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application.</source>
        <translation>Hinweis: Tearing bei Software-Rendering wird von den Grafiktreibern bzw. den Compositor-Einstellungen gesteuert, nicht von dieser Anwendung.</translation>
    </message>
    <message>
        <source>Hardware Acceleration</source>
        <translation>Hardwarebeschleunigung</translation>
    </message>
    <message>
        <source>Enable GPU acceleration for MIDI events</source>
        <translation>GPU-Beschleunigung für MIDI-Ereignisse aktivieren</translation>
    </message>
    <message>
        <source>Use OpenGL for GPU-accelerated MIDI rendering.</source>
        <translation>OpenGL für GPU-beschleunigtes MIDI-Rendering verwenden.</translation>
    </message>
    <message>
        <source>GPU acceleration uses direct OpenGL widgets for maximum performance.
Changes apply on restart.</source>
        <translation>Die GPU-Beschleunigung nutzt direkte OpenGL-Widgets für maximale Leistung.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Hardware anti-aliasing (MSAA):</source>
        <translation>Hardware-Kantenglättung (MSAA):</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>Deaktiviert</translation>
    </message>
    <message>
        <source>2x MSAA</source>
        <translation>2x MSAA</translation>
    </message>
    <message>
        <source>4x MSAA</source>
        <translation>4x MSAA</translation>
    </message>
    <message>
        <source>8x MSAA</source>
        <translation>8x MSAA</translation>
    </message>
    <message>
        <source>GPU-based anti-aliasing. Higher values provide smoother edges but reduces performance.
Changes apply on restart.</source>
        <translation>GPU-basierte Kantenglättung. Höhere Werte ergeben glattere Kanten, verringern aber die Leistung.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Changes apply on restart.</source>
        <translation>Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Enable hardware smooth transforms</source>
        <translation>Weiche Transformationen per Hardware aktivieren</translation>
    </message>
    <message>
        <source>GPU-based texture filtering for smoother scaling but reduces performance.</source>
        <translation>GPU-basierte Texturfilterung für glatteres Skalieren, verringert aber die Leistung.</translation>
    </message>
    <message>
        <source>Enable VSync</source>
        <translation>VSync aktivieren</translation>
    </message>
    <message>
        <source>Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.
Changes apply on restart.</source>
        <translation>Synchronisiert das OpenGL-Rendering mit der Bildwiederholrate der Anzeige. Verhindert Tearing, kann aber die Reaktionsfähigkeit verringern.
Änderungen gelten nach einem Neustart.</translation>
    </message>
    <message>
        <source>Auto-Save</source>
        <translation>Autospeicherung</translation>
    </message>
    <message>
        <source>Enable auto-save</source>
        <translation>Autospeicherung aktivieren</translation>
    </message>
    <message>
        <source>Automatically save a backup copy after a period of inactivity.</source>
        <translation>Speichert nach einer Zeit ohne Aktivität automatisch eine Sicherungskopie.</translation>
    </message>
    <message>
        <source>Saves a backup copy (.autosave) alongside your file; documents without a file name are backed up in the editor&apos;s data folder.
Your original file is never overwritten. The backup is deleted on normal save/exit.</source>
        <translation>Speichert eine Sicherungskopie (.autosave) neben deiner Datei; Dokumente ohne Dateinamen werden im Datenordner des Editors gesichert.
Deine Originaldatei wird nie überschrieben. Die Sicherung wird beim normalen Speichern/Beenden gelöscht.</translation>
    </message>
    <message>
        <source>Save after idle (seconds):</source>
        <translation>Speichern nach Leerlauf (Sekunden):</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Auto-save triggers after this many seconds of no editing activity - and after twice that time at the latest while the editing never pauses.</source>
        <translation>Die Autospeicherung startet nach so vielen Sekunden ohne Bearbeitung - und spätestens nach der doppelten Zeit, wenn die Bearbeitung nie pausiert.</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Wiedergabe</translation>
    </message>
    <message>
        <source>Lock side panels during playback</source>
        <translation>Seitenbereiche während der Wiedergabe sperren</translation>
    </message>
    <message>
        <source>When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live.</source>
        <translation>Wenn aktiviert, sind die Bereiche Spuren, Kanäle, Ereignis und Protokoll deaktiviert, solange eine MIDI-Datei abgespielt wird (altes Verhalten). Deaktiviere die Option, damit sie bedienbar bleiben und du Spuren und Kanäle live ein- und ausblenden kannst.</translation>
    </message>
    <message>
        <source>Off (default): you can show/hide tracks and channels while the song is playing.
On: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier).</source>
        <translation>Aus (Standard): Du kannst Spuren und Kanäle ein- und ausblenden, während der Song abgespielt wird.
Ein: Die Bereiche sind während der Wiedergabe schreibgeschützt (wie in MidiEditor 1.4.1 und früher).</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Auf Standard zurücksetzen</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>CPU-basierte Kantenglättung für das Notenraster. Glattere Kanten, aber geringere Leistung. Gilt mit und ohne GPU-Beschleunigung.</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>CPU-basierte weiche Pixmap-Transformationen für das Notenraster. Glatteres Skalieren, aber geringere Leistung. Gilt mit und ohne GPU-Beschleunigung.</translation>
    </message>
    <message>
        <source>Active now: OpenGL (GPU acceleration).</source>
        <translation>Derzeit aktiv: OpenGL (GPU-Beschleunigung).</translation>
    </message>
    <message>
        <source>Software rendering takes effect after a restart.</source>
        <translation>Software-Rendering gilt nach einem Neustart.</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration is ignored at %1% display scaling. Enable &apos;Ignore system UI scaling&apos; above to use it (restart required).</source>
        <translation>Derzeit aktiv: Software-Rendering - die GPU-Beschleunigung wird bei %1% Anzeigeskalierung ignoriert. Aktiviere oben „Skalierung der Oberfläche durch das System ignorieren“, um sie zu nutzen (Neustart erforderlich).</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration takes effect after a restart.</source>
        <translation>Derzeit aktiv: Software-Rendering - die GPU-Beschleunigung gilt nach einem Neustart.</translation>
    </message>
    <message>
        <source>Active now: software rendering.</source>
        <translation>Derzeit aktiv: Software-Rendering.</translation>
    </message>
</context>
<context>
    <name>PostUpdateDialog</name>
    <message>
        <source>Update Successful</source>
        <translation>Update erfolgreich</translation>
    </message>
    <message>
        <source>&lt;h2&gt;%1 Update Successful&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;%1 Update erfolgreich&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>MidiEditor AI has been updated to &lt;b&gt;version %1&lt;/b&gt;.</source>
        <translation>MidiEditor AI wurde auf &lt;b&gt;Version %1&lt;/b&gt; aktualisiert.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading patch notes...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Neuerungen werden geladen...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>&lt;i&gt;No patch notes available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Für diese Version sind keine Neuerungen verfügbar.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Vollständiges Änderungsprotokoll&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load patch notes. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Die Neuerungen konnten nicht geladen werden. Details findest du auf der &lt;a href=&apos;%1&apos;&gt;Website&lt;/a&gt;.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>PrApply</name>
    <message>
        <source>Merge PR: %1</source>
        <translation>PR zusammenführen: %1</translation>
    </message>
    <message>
        <source>Merge PR from %1: %2</source>
        <translation>PR von %1 zusammenführen: %2</translation>
    </message>
    <message>
        <source>Revert: %1</source>
        <translation>Zurücknehmen: %1</translation>
    </message>
    <message>
        <source>Revert from %1: %2</source>
        <translation>Zurücknehmen von %1: %2</translation>
    </message>
</context>
<context>
    <name>PrCreateDialog</name>
    <message>
        <source>Create PR</source>
        <translation>PR erstellen</translation>
    </message>
    <message>
        <source>Describe what changed (visible to peers)</source>
        <translation>Beschreibe, was sich geändert hat (für Teilnehmer sichtbar)</translation>
    </message>
    <message>
        <source>Message:</source>
        <translation>Nachricht:</translation>
    </message>
    <message>
        <source>Copy token</source>
        <translation>Token kopieren</translation>
    </message>
    <message>
        <source>Save bundle...</source>
        <translation>Bundle speichern...</translation>
    </message>
    <message>
        <source>Post to Discord</source>
        <translation>An Discord senden</translation>
    </message>
    <message>
        <source>POST a Discord embed with the smart-paste token + bundle attachment.</source>
        <translation>Sendet (POST) ein Discord-Embed mit dem Smart-Paste-Token und dem Bundle als Anhang.</translation>
    </message>
    <message>
        <source>Configure a webhook URL in Settings → Collaboration first.</source>
        <translation>Richte zuerst unter Einstellungen → Zusammenarbeit eine Webhook-URL ein.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Nothing to share — no new commits since your last PR. Save some changes first, then come back here.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Nichts zu teilen — seit deinem letzten PR gibt es keine neuen Commits. Speichere zuerst einige Änderungen und komm dann hierher zurück.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Last-shared anchor not found in history — showing all commits (sidecar may have been restored or edited).&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Der zuletzt geteilte Anker wurde im Verlauf nicht gefunden — alle Commits werden angezeigt (die Sidecar-Datei wurde möglicherweise wiederhergestellt oder bearbeitet).&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Token size: %1 — fits in a Discord embed code block. Recipient pastes with Ctrl+V.</source>
        <translation>Token-Größe: %1 — passt in einen Discord-Embed-Codeblock. Der Empfänger fügt ihn mit Strg+V ein.</translation>
    </message>
    <message>
        <source>Token size: %1 — too large for inline chat. Use Save bundle… and share the file, or Post to Discord (the bundle is uploaded as an attachment).</source>
        <translation>Token-Größe: %1 — zu groß für einen Inline-Chat. Nutze „Bundle speichern…“ und teile die Datei, oder „An Discord senden“ (das Bundle wird als Anhang hochgeladen).</translation>
    </message>
    <message>
        <source>Token size: %1 — very large. Discord attachment limit is 25 MB; sharing should still work, but consider splitting the work into multiple smaller PRs.</source>
        <translation>Token-Größe: %1 — sehr groß. Das Discord-Anhangslimit beträgt 25 MB; das Teilen sollte trotzdem funktionieren, aber überlege, die Arbeit auf mehrere kleinere PRs aufzuteilen.</translation>
    </message>
    <message>
        <source>✓ Token copied to clipboard (%1). Paste it anywhere — Discord, DM, email, …</source>
        <translation>✓ Token in die Zwischenablage kopiert (%1). Füge es überall ein — Discord, DM, E-Mail, …</translation>
    </message>
    <message>
        <source>Save PR bundle</source>
        <translation>PR-Bundle speichern</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json)</source>
        <translation>MidiEditor-PR-Bundle (*.midiedit-pr.json)</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>Speichern fehlgeschlagen</translation>
    </message>
    <message>
        <source>Could not write the bundle file. Check directory permissions.</source>
        <translation>Die Bundle-Datei konnte nicht geschrieben werden. Prüfe die Ordnerberechtigungen.</translation>
    </message>
    <message>
        <source>✓ Bundle saved to %1</source>
        <translation>✓ Bundle gespeichert unter %1</translation>
    </message>
    <message>
        <source>Posting to Discord webhook… (size: %1)</source>
        <translation>Senden an den Discord-Webhook… (Größe: %1)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;From session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Author:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit(s) since last share &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 added &amp;nbsp; ⋅%5 removed &amp;nbsp; ~%6 modified</source>
        <translation>
            <numerusform>&lt;b&gt;Von Sitzung&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Autor:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n Commit seit dem letzten Teilen &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 hinzugefügt &amp;nbsp; ⋅%5 entfernt &amp;nbsp; ~%6 geändert</numerusform>
            <numerusform>&lt;b&gt;Von Sitzung&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Autor:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n Commits seit dem letzten Teilen &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 hinzugefügt &amp;nbsp; ⋅%5 entfernt &amp;nbsp; ~%6 geändert</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n hunk(s)</source>
        <comment>%n commit(s) since last share - %3:</comment>
        <translation>
            <numerusform>%n Hunk</numerusform>
            <numerusform>%n Hunks</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrReviewDialog</name>
    <message>
        <source>Review AI changes — %1</source>
        <translation>KI-Änderungen prüfen — %1</translation>
    </message>
    <message>
        <source>Review PR — %1</source>
        <translation>PR prüfen — %1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>T. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>T. %1–%2</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>(unbekannt)</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your file ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;stimmt mit deiner Datei überein ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different session ⚠&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;andere Sitzung ⚠&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: gray;&apos;&gt;(initial commit)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: gray;&apos;&gt;(erster Commit)&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your current head ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;entspricht deinem aktuellen Stand ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different from your current head ⚠ — bundle is from an older or diverged version&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;weicht von deinem aktuellen Stand ab ⚠ — das Bundle stammt von einer älteren oder abgezweigten Version&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;From:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Created:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message:&lt;/b&gt; %8</source>
        <translation>&lt;b&gt;Von:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Erstellt:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Sitzung:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Vorgänger:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Nachricht:&lt;/b&gt; %8</translation>
    </message>
    <message>
        <source>&lt;i&gt;Some hunks may not apply cleanly because the file has changed since this PR was created. Hunks marked &lt;b&gt;⚠ N/M found&lt;/b&gt; reference events that no longer exist; the rest will still apply.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Manche Hunks lassen sich möglicherweise nicht sauber anwenden, weil sich die Datei seit der Erstellung dieses PR geändert hat. Mit &lt;b&gt;⚠ N/M gefunden&lt;/b&gt; markierte Hunks verweisen auf Ereignisse, die nicht mehr existieren; der Rest wird trotzdem angewendet.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR was created in a different collaboration session than your current file. Applying it will mix events from another session into this file. Proceed only if you know what you&apos;re doing.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Dieser PR wurde in einer anderen Zusammenarbeitssitzung erstellt als deine aktuelle Datei. Beim Anwenden werden Ereignisse aus einer anderen Sitzung in diese Datei gemischt. Fahre nur fort, wenn du weißt, was du tust.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR contains no hunks (initial commit or no event-level changes).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Dieser PR enthält keine Hunks (erster Commit oder keine Änderungen auf Ereignisebene).&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Alles auswählen</translation>
    </message>
    <message>
        <source>Select none</source>
        <translation>Keine auswählen</translation>
    </message>
    <message>
        <source>Invert</source>
        <translation>Umkehren</translation>
    </message>
    <message>
        <source>Keep selected (revert rest)</source>
        <translation>Ausgewählte behalten (Rest zurücknehmen)</translation>
    </message>
    <message>
        <source>Apply selected hunks</source>
        <translation>Ausgewählte Hunks anwenden</translation>
    </message>
    <message>
        <source>Revert all</source>
        <translation>Alles zurücknehmen</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Nothing selected</source>
        <translation>Nichts ausgewählt</translation>
    </message>
    <message>
        <source>Select at least one hunk to apply, or click Cancel.</source>
        <translation>Wähle mindestens einen Hunk zum Anwenden aus oder klicke auf Abbrechen.</translation>
    </message>
    <message>
        <source>Apply failed</source>
        <translation>Anwenden fehlgeschlagen</translation>
    </message>
    <message>
        <source>The PR could not be applied. %1</source>
        <translation>Der PR konnte nicht angewendet werden. %1</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified</source>
        <translation>Zusammengeführt: +%1 hinzugefügt, ⋅%2 entfernt, ~%3 geändert</translation>
    </message>
    <message>
        <source>PR merged</source>
        <translation>PR zusammengeführt</translation>
    </message>
    <message>
        <source>All changes kept</source>
        <translation>Alle Änderungen behalten</translation>
    </message>
    <message>
        <source>Revert failed</source>
        <translation>Zurücknehmen fehlgeschlagen</translation>
    </message>
    <message>
        <source>Some hunks could not be reverted. %1</source>
        <translation>Einige Hunks konnten nicht zurückgenommen werden. %1</translation>
    </message>
    <message>
        <source>AI changes reviewed</source>
        <translation>KI-Änderungen geprüft</translation>
    </message>
    <message>
        <source>revert all AI changes</source>
        <translation>alle KI-Änderungen zurücknehmen</translation>
    </message>
    <message numerus="yes">
        <source>Kept all %n hunk(s). The AI&apos;s changes remain in the file.</source>
        <translation>
            <numerusform>Alle %n Hunk behalten. Die Änderungen der KI bleiben in der Datei.</numerusform>
            <numerusform>Alle %n Hunks behalten. Die Änderungen der KI bleiben in der Datei.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>rejected %1 of %n hunk(s)</source>
        <translation>
            <numerusform>%1 von %n Hunk abgelehnt</numerusform>
            <numerusform>%1 von %n Hunks abgelehnt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Kept %1 of %n hunk(s).</source>
        <translation>
            <numerusform>%1 von %n Hunk behalten.</numerusform>
            <numerusform>%1 von %n Hunks behalten.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified (%5 skipped)</source>
        <translation>%1 Zurückgenommen: -%2 hinzugefügt, +%3 entfernt, ~%4 geändert (%5 übersprungen)</translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified</source>
        <translation>%1 Zurückgenommen: -%2 hinzugefügt, +%3 entfernt, ~%4 geändert</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified (%4 skipped — see details below)</source>
        <translation>Zusammengeführt: +%1 hinzugefügt, ⋅%2 entfernt, ~%3 geändert (%4 übersprungen — Details siehe unten)</translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>Kan %1  Spur %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
    <message>
        <source>⚠ %1/%2 found</source>
        <comment>PR review: of the events the change expects, this many are in the file</comment>
        <translation>⚠ %1/%2 gefunden</translation>
    </message>
</context>
<context>
    <name>PromptProfilesDialog</name>
    <message>
        <source>Prompt Profiles</source>
        <translation>Prompt-Profile</translation>
    </message>
    <message>
        <source>Bind a system prompt override to one or more models. The
&apos;GPT-5.5 Decisive&apos; built-in adds a short &apos;commit-after-one-
paragraph&apos; rule for the GPT-5.5 family without affecting any
other model. Built-in profiles are read-only — duplicate to
edit. Use &quot;name*&quot; patterns to bind to a model family.</source>
        <translation>Binde einen Systemprompt-Override an ein oder mehrere Modelle. Das
integrierte Profil ‚GPT-5.5 Decisive‘ ergänzt für die GPT-5.5-Familie eine kurze Regel
‚nach einem Absatz festlegen‘, ohne andere
Modelle zu beeinflussen. Integrierte Profile sind schreibgeschützt — zum
Bearbeiten duplizieren. Mit Mustern wie „name*“ bindest du an eine Modellfamilie.</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>Hinzufügen</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <translation>Duplizieren</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Löschen</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>Name:</translation>
    </message>
    <message>
        <source>Append to default prompt (instead of replacing)</source>
        <translation>An den Standardprompt anhängen (statt ihn zu ersetzen)</translation>
    </message>
    <message>
        <source>Checked: the editor&apos;s default system prompt is sent first, then
this profile&apos;s text is appended. Unchecked: this profile fully
replaces the default — use with care.</source>
        <translation>Aktiviert: Der Standard-Systemprompt des Editors wird zuerst gesendet,
danach der Text dieses Profils angehängt. Deaktiviert: Dieses Profil ersetzt
den Standard vollständig — mit Vorsicht verwenden.</translation>
    </message>
    <message>
        <source>Hide pitch-bend events from this model (schema-level)</source>
        <translation>Pitch-Bend-Ereignisse vor diesem Modell verbergen (auf Schema-Ebene)</translation>
    </message>
    <message>
        <source>Removes the pitch_bend event type from the tool schema in Agent
mode for the models this profile is bound to, so a model that
writes a placeholder bend instead of the notes it planned cannot
do so any more.
Has no effect in Simple mode (there is no tool schema there) and
no effect on MCP clients, which always receive the full schema.
Turn it off if you want this model to write real pitch bends or
vibrato.</source>
        <translation>Entfernt im Agent-Modus den Ereignistyp pitch_bend aus dem Tool-Schema
für die Modelle, an die dieses Profil gebunden ist, sodass ein Modell, das
statt der geplanten Noten einen Platzhalter-Bend schreibt,
das nicht mehr tun kann.
Hat keine Wirkung im Einfach-Modus (dort gibt es kein Tool-Schema) und
keine Wirkung auf MCP-Clients, die immer das vollständige Schema erhalten.
Schalte es aus, wenn dieses Modell echte Pitch Bends oder
Vibrato schreiben soll.</translation>
    </message>
    <message>
        <source>System prompt body...
Tip: keep it short and rule-based. The AI sees this on every turn.</source>
        <translation>Text des Systemprompts...
Tipp: kurz und regelbasiert halten. Die KI sieht ihn bei jedem Schritt.</translation>
    </message>
    <message>
        <source>Bind to models:</source>
        <translation>An Modelle binden:</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modell</translation>
    </message>
    <message>
        <source>Provider:Model pattern</source>
        <translation>Muster Anbieter:Modell</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>(All models)</source>
        <translation>(Alle Modelle)</translation>
    </message>
    <message>
        <source>New Profile</source>
        <translation>Neues Profil</translation>
    </message>
    <message numerus="yes">
        <source>%n char(s) / ~%1</source>
        <translation>
            <numerusform>%n Zeichen / ~%1</numerusform>
            <numerusform>%n Zeichen / ~%1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>%n char(s) / ~%1</comment>
        <translation>
            <numerusform>%n Token</numerusform>
            <numerusform>%n Token</numerusform>
        </translation>
    </message>
    <message>
        <source>Built-in profile bindings are read-only. Duplicate the profile to edit them.</source>
        <translation>Die Bindungen integrierter Profile sind schreibgeschützt. Dupliziere das Profil, um sie zu bearbeiten.</translation>
    </message>
    <message>
        <source>%1  (custom)</source>
        <translation>%1  (benutzerdefiniert)</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (Kopie)</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (ChatGPT-Abo)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Benutzerdefiniert</translation>
    </message>
    <message>
        <source>A profile can also be a task: instructions for a job that comes up again and again. Choose the task in the MidiPilot panel, and from then on a short request is enough. The text may tell the AI to ask you something first.</source>
        <translation>Ein Profil kann auch eine Aufgabe sein: Anweisungen für eine Arbeit, die immer wieder anfällt. Wähle die Aufgabe im MidiPilot-Panel, danach genügt eine kurze Anfrage. Der Text kann die KI anweisen, dich zuerst etwas zu fragen.</translation>
    </message>
    <message>
        <source>Applies:</source>
        <translation>Gilt:</translation>
    </message>
    <message>
        <source>For the chosen models</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>Für die gewählten Modelle</translation>
    </message>
    <message>
        <source>When I choose it as the task</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>Wenn ich es als Aufgabe wähle</translation>
    </message>
    <message>
        <source>For the chosen models: added on its own whenever one of them is used.
When I choose it as the task: added while it is the chosen task, whatever
the model - for MidiPilot and for connected MCP clients.</source>
        <translation>Für die gewählten Modelle: wird von selbst hinzugefügt, sobald eines davon verwendet wird.
Wenn ich es als Aufgabe wähle: wird hinzugefügt, solange es die gewählte Aufgabe ist,
unabhängig vom Modell - für MidiPilot und für verbundene MCP-Clients.</translation>
    </message>
    <message>
        <source>Turn on FFXIV mode when this task is chosen</source>
        <translation>FFXIV-Modus einschalten, wenn diese Aufgabe gewählt wird</translation>
    </message>
    <message>
        <source>Leaving the task does not turn FFXIV mode off again.</source>
        <translation>Das Abwählen der Aufgabe schaltet den FFXIV-Modus nicht wieder aus.</translation>
    </message>
    <message>
        <source>(task)</source>
        <comment>mark behind a prompt profile&apos;s name</comment>
        <translation>(Aufgabe)</translation>
    </message>
</context>
<context>
    <name>RecordDialog</name>
    <message>
        <source>Add to track: </source>
        <translation>Zur Spur hinzufügen: </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Wie für neue Ereignisse ausgewählt</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Kanal beibehalten</translation>
    </message>
    <message>
        <source>Select events to add:</source>
        <translation>Hinzuzufügende Ereignisse auswählen:</translation>
    </message>
    <message>
        <source>Note on/off Events</source>
        <translation>Note-On/Off-Ereignisse</translation>
    </message>
    <message>
        <source>Control Change Events</source>
        <translation>Control-Change-Ereignisse</translation>
    </message>
    <message>
        <source>Pitch Bend Events</source>
        <translation>Pitch-Bend-Ereignisse</translation>
    </message>
    <message>
        <source>Channel Pressure Events</source>
        <translation>Kanal-Aftertouch-Ereignisse</translation>
    </message>
    <message>
        <source>Key Pressure Events</source>
        <translation>Poly-Aftertouch-Ereignisse</translation>
    </message>
    <message>
        <source>Program Change Events</source>
        <translation>Programmwechsel-Ereignisse</translation>
    </message>
    <message>
        <source>System Exclusive Events</source>
        <translation>System-Exclusive-Ereignisse</translation>
    </message>
    <message>
        <source>Tempo Change Events</source>
        <translation>Tempowechsel-Ereignisse</translation>
    </message>
    <message>
        <source>Time Signature Events</source>
        <translation>Taktart-Ereignisse</translation>
    </message>
    <message>
        <source>Key Signature Events</source>
        <translation>Tonart-Ereignisse</translation>
    </message>
    <message>
        <source>Text Events</source>
        <translation>Textereignisse</translation>
    </message>
    <message>
        <source>Unknown Events</source>
        <translation>Unbekannte Ereignisse</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Added recorded events</source>
        <translation>Aufgenommene Ereignisse hinzugefügt</translation>
    </message>
    <message>
        <source>Cancel?</source>
        <translation>Abbrechen?</translation>
    </message>
    <message>
        <source>Do you really want to cancel? The recorded events will be lost.</source>
        <translation>Möchtest du wirklich abbrechen? Die aufgenommenen Ereignisse gehen verloren.</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>Ja</translation>
    </message>
    <message>
        <source>No</source>
        <translation>Nein</translation>
    </message>
    <message numerus="yes">
        <source>Add %n recorded event(s)</source>
        <translation>
            <numerusform>%n aufgenommenes Ereignis hinzufügen</numerusform>
            <numerusform>%n aufgenommene Ereignisse hinzufügen</numerusform>
        </translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Add to channel: </source>
        <translation>Zum Kanal hinzufügen: </translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Kanal %1</translation>
    </message>
</context>
<context>
    <name>ResourceMonitorWidget</name>
    <message>
        <source>A task manager for local models. Light area: the whole machine - strong area: the local models (the servers below, and the editor itself while one of its models is loaded or running).</source>
        <translation>Ein Task-Manager für lokale Modelle. Heller Bereich: der ganze Rechner - kräftiger Bereich: die lokalen Modelle (die Server unten und der Editor selbst, solange eines seiner Modelle geladen ist oder läuft).</translation>
    </message>
    <message>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
    <message>
        <source>Memory</source>
        <translation>Arbeitsspeicher</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Dedicated GPU memory</source>
        <translation>Dedizierter GPU-Speicher</translation>
    </message>
    <message>
        <source>Shared GPU memory</source>
        <translation>Gemeinsamer GPU-Speicher</translation>
    </message>
    <message>
        <source>The busiest GPU engine, like the Task Manager counts it. Depending on the driver, CUDA work (the models) shows up as &quot;3D&quot;, &quot;Compute&quot; or &quot;CUDA&quot;.</source>
        <translation>Die am stärksten ausgelastete GPU-Engine, so wie der Task-Manager sie zählt. Je nach Treiber erscheint CUDA-Arbeit (die Modelle) als „3D“, „Compute“ oder „CUDA“.</translation>
    </message>
    <message>
        <source>Video memory on the graphics card (VRAM). Models that do not fit spill into shared GPU memory, which is much slower.</source>
        <translation>Grafikspeicher der Grafikkarte (VRAM). Modelle, die nicht hineinpassen, laufen in den gemeinsamen GPU-Speicher über, der viel langsamer ist.</translation>
    </message>
    <message>
        <source>System memory the GPU borrows when its own memory is full.</source>
        <translation>Arbeitsspeicher, den sich die GPU borgt, wenn ihr eigener Speicher voll ist.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Model servers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Modellserver&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Free Model Memory</source>
        <translation>Modellspeicher freigeben</translation>
    </message>
    <message>
        <source>The models that run inside the editor (MidiCreator, Song Plan) keep their memory for the next run. This lets go of it - the graphics card&apos;s too, apart from a small part the driver keeps until the editor is closed. The next run loads the model again. The transcriber gives its memory back after every job by itself.</source>
        <translation>Die Modelle, die im Editor laufen (MidiCreator, Song Plan), behalten ihren Speicher für den nächsten Lauf. Das hier gibt ihn frei - auch den der Grafikkarte, bis auf einen kleinen Teil, den der Treiber bis zum Schließen des Editors behält. Der nächste Lauf lädt das Modell neu. Die Transkription gibt ihren Speicher nach jedem Auftrag von selbst zurück.</translation>
    </message>
    <message>
        <source>A generation is running - its model lets go of the memory when it ends.</source>
        <translation>Eine Generierung läuft - ihr Modell gibt den Speicher frei, wenn sie endet.</translation>
    </message>
    <message>
        <source>The models let go of their memory. The next run loads them again.</source>
        <translation>Die Modelle geben ihren Speicher frei. Der nächste Lauf lädt sie neu.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Video memory by process&lt;/b&gt;</source>
        <translation>&lt;b&gt;Grafikspeicher pro Prozess&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Resource monitoring is only available on Windows for now.</source>
        <translation>Die Ressourcenüberwachung gibt es vorerst nur unter Windows.</translation>
    </message>
    <message>
        <source>Starts when this tab is shown.</source>
        <translation>Startet, wenn dieser Tab angezeigt wird.</translation>
    </message>
    <message>
        <source>Paused while this tab is not shown.</source>
        <translation>Pausiert, solange dieser Tab nicht angezeigt wird.</translation>
    </message>
    <message>
        <source>Updated every second while this tab is shown - the graphs show the last two minutes.</source>
        <translation>Wird jede Sekunde aktualisiert, solange dieser Tab angezeigt wird - die Diagramme zeigen die letzten zwei Minuten.</translation>
    </message>
    <message>
        <source>midi-composer</source>
        <translation>midi-composer</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer-Server</translation>
    </message>
    <message>
        <source>Orpheus</source>
        <translation>Orpheus</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus-Server</translation>
    </message>
    <message>
        <source>its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC</source>
        <translation>seine Space-Modelle nutzen den Hugging-Face-Space (%1 = %2) - sie laufen dort, nicht auf diesem PC</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Standard</translation>
    </message>
    <message>
        <source>its Space models use %1 - a server on another machine</source>
        <translation>seine Space-Modelle nutzen %1 - einen Server auf einem anderen Rechner</translation>
    </message>
    <message>
        <source>%1 (local, not in use)</source>
        <translation>%1 (lokal, nicht in Verwendung)</translation>
    </message>
    <message>
        <source>To use it: Settings &gt; MIDI Models &gt; %1 = http://127.0.0.1:%2</source>
        <translation>Zum Verwenden: Einstellungen &gt; MIDI-Modelle &gt; %1 = http://127.0.0.1:%2</translation>
    </message>
    <message>
        <source>MidiPilot (%1)</source>
        <translation>MidiPilot (%1)</translation>
    </message>
    <message>
        <source>a remote service</source>
        <extracomment>shown after MidiPilot&apos;s name when its AI provider is not on this machine: &quot;MidiPilot (OpenAI) - a remote service&quot;</extracomment>
        <translation>ein Online-Dienst</translation>
    </message>
    <message>
        <source>Ollama (profile &quot;%1&quot;)</source>
        <translation>Ollama (Profil „%1“)</translation>
    </message>
    <message>
        <source>transcribing</source>
        <translation>transkribiert</translation>
    </message>
    <message>
        <source>generating with %1</source>
        <translation>generiert mit %1</translation>
    </message>
    <message>
        <source>a model stays loaded for the next run (Free Model Memory lets go of it)</source>
        <translation>ein Modell bleibt für den nächsten Lauf geladen (Modellspeicher freigeben gibt es frei)</translation>
    </message>
    <message>
        <source>no model loaded - the models marked (native) and the transcriber run here while they are used</source>
        <translation>kein Modell geladen - die mit (native) markierten Modelle und die Transkription laufen hier, solange sie benutzt werden</translation>
    </message>
    <message>
        <source>%1 (models %2)</source>
        <translation>%1 (Modelle %2)</translation>
    </message>
    <message>
        <source>%1%2 (models %3)</source>
        <translation>%1%2 (Modelle %3)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory</source>
        <translation>Grafikkarte: %1, %2 Grafikspeicher</translation>
    </message>
    <message>
        <source>No GPU counters on this system (Windows 10 1709 or later reports them).</source>
        <translation>Keine GPU-Zähler auf diesem System (ab Windows 10 1709 werden sie gemeldet).</translation>
    </message>
    <message>
        <source>%1, PID %2</source>
        <translation>%1, PID %2</translation>
    </message>
    <message>
        <source>process</source>
        <translation>Prozess</translation>
    </message>
    <message>
        <source>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</source>
        <translation>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</translation>
    </message>
    <message>
        <source>Inside the editor</source>
        <translation>Im Editor</translation>
    </message>
    <message>
        <source>this window</source>
        <translation>dieses Fenster</translation>
    </message>
    <message>
        <source>A local copy runs on %1:%2 but is not in use</source>
        <translation>Eine lokale Kopie läuft auf %1:%2, wird aber nicht verwendet</translation>
    </message>
    <message>
        <source>on this PC</source>
        <extracomment>after a local server&apos;s address: &quot;127.0.0.1:7860 - on this PC&quot;</extracomment>
        <translation>auf diesem PC</translation>
    </message>
    <message>
        <source>not running - start the local server</source>
        <translation>läuft nicht - lokalen Server starten</translation>
    </message>
    <message>
        <source>no model loaded</source>
        <translation>kein Modell geladen</translation>
    </message>
    <message>
        <source>%1% on the GPU</source>
        <translation>%1% auf der GPU</translation>
    </message>
    <message>
        <source>No process reports video memory.</source>
        <translation>Kein Prozess meldet Grafikspeicher.</translation>
    </message>
    <message>
        <source>another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)</source>
        <translation>ein anderes MidiEditor-AI-Fenster (Modellspeicher freigeben in seinem Monitor-Tab gibt seine Modelle frei)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every card; the graphs show the card that holds most of the models&apos; memory)</source>
        <translation>Grafikkarte: %1, %2 Grafikspeicher (außerdem: %3 - der Grafikspeicher pro Prozess zählt jede Karte; die Diagramme zeigen die Karte, die den meisten Speicher der Modelle belegt)</translation>
    </message>
    <message numerus="yes">
        <source>%1, PID %2 + %n child process(es)</source>
        <translation>
            <numerusform>%1, PID %2 + %n Kindprozess</numerusform>
            <numerusform>%1, PID %2 + %n Kindprozesse</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ReturningPeerDialog</name>
    <message>
        <source>Returning peer</source>
        <translation>Zurückkehrender Teilnehmer</translation>
    </message>
    <message>
        <source>&lt;i&gt;Latest commit:&lt;/i&gt; %1</source>
        <translation>&lt;i&gt;Letzter Commit:&lt;/i&gt; %1</translation>
    </message>
    <message>
        <source>• &lt;b&gt;Accept all&lt;/b&gt; merges every hunk and broadcasts the result to the peer.&lt;br&gt;• &lt;b&gt;Review…&lt;/b&gt; lets you cherry-pick which hunks to keep (rejected ones are reverted on the peer side).&lt;br&gt;• &lt;b&gt;Reject&lt;/b&gt; disconnects %1 — their changes stay on their machine only.</source>
        <translation>• &lt;b&gt;Alle übernehmen&lt;/b&gt; führt jeden Hunk zusammen und sendet das Ergebnis an den Teilnehmer.&lt;br&gt;• &lt;b&gt;Prüfen…&lt;/b&gt; lässt dich auswählen, welche Hunks bleiben (abgelehnte werden beim Teilnehmer zurückgenommen).&lt;br&gt;• &lt;b&gt;Ablehnen&lt;/b&gt; trennt die Verbindung zu %1 — die Änderungen bleiben nur auf dessen Rechner.</translation>
    </message>
    <message>
        <source>Reject</source>
        <translation>Ablehnen</translation>
    </message>
    <message>
        <source>Review…</source>
        <translation>Prüfen…</translation>
    </message>
    <message>
        <source>Accept all</source>
        <translation>Alle übernehmen</translation>
    </message>
    <message>
        <source>Reject merge</source>
        <translation>Zusammenführung ablehnen</translation>
    </message>
    <message>
        <source>Reason (optional, shown to %1):</source>
        <translation>Grund (optional, wird %1 angezeigt):</translation>
    </message>
    <message>
        <source>Host dismissed the merge prompt.</source>
        <translation>Der Host hat die Zusammenführungsabfrage verworfen.</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1 wants to merge their changes into your session.&lt;/b&gt;&lt;br&gt;While they were away they made changes that you don&apos;t have:&lt;br&gt;&lt;b&gt;%n hunk(s)&lt;/b&gt; across the file.</source>
        <translation>
            <numerusform>&lt;b&gt;%1 möchte die eigenen Änderungen in deine Sitzung zusammenführen.&lt;/b&gt;&lt;br&gt;Während der Abwesenheit sind Änderungen entstanden, die du nicht hast:&lt;br&gt;&lt;b&gt;%n Hunk&lt;/b&gt; in der gesamten Datei.</numerusform>
            <numerusform>&lt;b&gt;%1 möchte die eigenen Änderungen in deine Sitzung zusammenführen.&lt;/b&gt;&lt;br&gt;Während der Abwesenheit sind Änderungen entstanden, die du nicht hast:&lt;br&gt;&lt;b&gt;%n Hunks&lt;/b&gt; in der gesamten Datei.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RtcRendezvousClient</name>
    <message>
        <source>Unsupported HTTP method: %1</source>
        <translation>Nicht unterstützte HTTP-Methode: %1</translation>
    </message>
    <message>
        <source>invalid JSON response from rendezvous</source>
        <translation>ungültige JSON-Antwort vom Rendezvous</translation>
    </message>
    <message>
        <source>rendezvous returned no code</source>
        <translation>Rendezvous hat keinen Code geliefert</translation>
    </message>
    <message>
        <source>session record expired on rendezvous</source>
        <translation>Sitzungseintrag auf dem Rendezvous abgelaufen</translation>
    </message>
    <message>
        <source>session expired on rendezvous</source>
        <translation>Sitzung auf dem Rendezvous abgelaufen</translation>
    </message>
    <message>
        <source>code expired or not found</source>
        <translation>Code abgelaufen oder nicht gefunden</translation>
    </message>
    <message>
        <source>code not found / session expired</source>
        <translation>Code nicht gefunden / Sitzung abgelaufen</translation>
    </message>
    <message>
        <source>joinerId collision (retry with a fresh ID)</source>
        <translation>joinerId-Kollision (mit neuer ID erneut versuchen)</translation>
    </message>
    <message>
        <source>session is full — host has reached the peer cap</source>
        <translation>Sitzung ist voll — der Host hat die Teilnehmergrenze erreicht</translation>
    </message>
    <message>
        <source>timeout waiting for host answer (code %1)</source>
        <translation>Zeitüberschreitung beim Warten auf die Antwort des Hosts (Code %1)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms (no response)</source>
        <translation>Zeitüberschreitung nach %1 ms (keine Antwort)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms — %2</source>
        <translation>Zeitüberschreitung nach %1 ms — %2</translation>
    </message>
    <message>
        <source>Aborted</source>
        <translation>Abgebrochen</translation>
    </message>
    <message>
        <source>Rendezvous returned HTTP %1</source>
        <translation>Rendezvous hat HTTP %1 geliefert</translation>
    </message>
</context>
<context>
    <name>ScissorsTool</name>
    <message>
        <source>Split notes</source>
        <translation>Noten teilen</translation>
    </message>
</context>
<context>
    <name>SelectTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Auswahl geändert</translation>
    </message>
</context>
<context>
    <name>SelectionNavigator</name>
    <message>
        <source>Tweak selection</source>
        <translation>Auswahl feinjustieren</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
</context>
<context>
    <name>SidImporter</name>
    <message>
        <source>SID Import - No Loop Detected</source>
        <translation>SID-Import - keine Schleife erkannt</translation>
    </message>
    <message>
        <source>No loop was detected in this tune, so it has no natural end (a SID plays forever).

How many seconds should be imported?
Tip: you can read the length from your SID player.</source>
        <translation>In diesem Stück wurde keine Schleife erkannt, es hat also kein natürliches Ende (ein SID spielt ewig).

Wie viele Sekunden sollen importiert werden?
Tipp: Die Länge lässt sich in deinem SID-Player ablesen.</translation>
    </message>
</context>
<context>
    <name>SizeChangeTool</name>
    <message>
        <source>Change Event Duration</source>
        <translation>Ereignisdauer ändern</translation>
    </message>
</context>
<context>
    <name>SongBuilder</name>
    <message>
        <source>a second run</source>
        <extracomment>the run that fills a section&apos;s empty end (after the section&apos;s own run); inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;, as %3 into &quot;%1 - filled %2 with %3&quot;, as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>ein zweiter Lauf</translation>
    </message>
    <message>
        <source>a third run</source>
        <extracomment>the second run that fills a section&apos;s empty end; inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;</extracomment>
        <translation>ein dritter Lauf</translation>
    </message>
    <message>
        <source>The run that filled a section&apos;s end was cancelled - the section stays as it is; Resume continues with the next one.</source>
        <translation>Der Lauf, der das Ende eines Abschnitts auffüllte, wurde abgebrochen - der Abschnitt bleibt, wie er ist; Fortsetzen macht mit dem nächsten weiter.</translation>
    </message>
    <message>
        <source>The generation was cancelled - Resume builds the section again.</source>
        <translation>Die Generierung wurde abgebrochen - Fortsetzen erstellt den Abschnitt erneut.</translation>
    </message>
    <message>
        <source>A song is being built - its next section needs the MIDI model. Wait until it is done, or stop it in the Song Plan tab.</source>
        <translation>Ein Song wird gerade erstellt - sein nächster Abschnitt braucht das MIDI-Modell. Warte, bis er fertig ist, oder stoppe ihn im Tab Song Plan.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.</source>
        <translation>Der Planer ist mit einer Anfrage aus dem Tab Song Plan beschäftigt - warte darauf oder brich sie dort ab.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.</source>
        <translation>Der Planer ist mit einer Anfrage von %1 beschäftigt - warte darauf oder brich sie im Tab Song Plan ab.</translation>
    </message>
    <message>
        <source>Describe the style or the song first.</source>
        <translation>Beschreibe zuerst den Stil oder den Song.</translation>
    </message>
    <message>
        <source>No language model - choose one in the Song Plan tab or set up MidiPilot&apos;s provider in the Settings.</source>
        <translation>Kein Sprachmodell - wähle im Tab Song Plan eines aus oder richte in den Einstellungen den Anbieter von MidiPilot ein.</translation>
    </message>
    <message>
        <source>Planning the song with %1...</source>
        <translation>Der Song wird mit %1 geplant...</translation>
    </message>
    <message>
        <source>Say what should change.</source>
        <translation>Sag, was sich ändern soll.</translation>
    </message>
    <message>
        <source>Changing the plan with %1...</source>
        <translation>Der Plan wird mit %1 geändert...</translation>
    </message>
    <message>
        <source>A song is already being built.</source>
        <translation>Ein Song wird bereits erstellt.</translation>
    </message>
    <message>
        <source>The plan is not valid.</source>
        <translation>Der Plan ist nicht gültig.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Hauptfenster nicht verfügbar.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Eine Generierung läuft - warte zuerst darauf.</translation>
    </message>
    <message>
        <source>Song: %1</source>
        <translation>Song: %1</translation>
    </message>
    <message>
        <source>you pick the variants, the language model suggests</source>
        <translation>du wählst die Varianten, das Sprachmodell schlägt vor</translation>
    </message>
    <message>
        <source>you pick the variants</source>
        <translation>du wählst die Varianten</translation>
    </message>
    <message>
        <source>the language model picks the variants</source>
        <translation>das Sprachmodell wählt die Varianten</translation>
    </message>
    <message>
        <source>the score picks the variants</source>
        <translation>die Bewertung wählt die Varianten</translation>
    </message>
    <message>
        <source>the Song Builder</source>
        <translation>Song Builder</translation>
    </message>
    <message>
        <source>MIDI model: %1.</source>
        <translation>MIDI-Modell: %1.</translation>
    </message>
    <message>
        <source>MIDI model: %1; new material and bars with drums only: %2.</source>
        <translation>MIDI-Modell: %1; neues Material und Takte nur mit Schlagzeug: %2.</translation>
    </message>
    <message>
        <source>There is no stopped song to continue.</source>
        <translation>Es gibt keinen gestoppten Song zum Fortsetzen.</translation>
    </message>
    <message>
        <source>Resumed with another MIDI model: %1.</source>
        <translation>Mit einem anderen MIDI-Modell fortgesetzt: %1.</translation>
    </message>
    <message>
        <source>score %1: %2</source>
        <translation>Bewertung %1: %2</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>Der Tab des Songs wurde geschlossen.</translation>
    </message>
    <message>
        <source>A band track of the song was removed - the build cannot continue.</source>
        <translation>Eine Bandspur des Songs wurde entfernt - die Erstellung kann nicht weitergehen.</translation>
    </message>
    <message>
        <source>Song: %1 (repeat of %2)</source>
        <translation>Song: %1 (Wiederholung von %2)</translation>
    </message>
    <message>
        <source>repeat of %1</source>
        <translation>Wiederholung von %1</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1: %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 with %5...</source>
        <translation>Abschnitt %1/%2: %3 - %4 mit %5...</translation>
    </message>
    <message>
        <source>new material</source>
        <translation>neues Material</translation>
    </message>
    <message>
        <source>continued</source>
        <translation>weitergeführt</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - waits until this PC&apos;s processor or graphics card is free (%4)</source>
        <translation>Abschnitt %1/%2: %3 - wartet, bis der Prozessor oder die Grafikkarte dieses PCs frei ist (%4)</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the run for its last bars could not start (%4).</source>
        <translation>Abschnitt %1/%2: %3 - der Lauf für die letzten Takte konnte nicht gestartet werden (%4).</translation>
    </message>
    <message>
        <source>no variants</source>
        <translation>keine Varianten</translation>
    </message>
    <message>
        <source>score %1 (the only variant that fills the section): %2</source>
        <translation>Bewertung %1 (die einzige Variante, die den Abschnitt füllt): %2</translation>
    </message>
    <message>
        <source>score %1 (no AI pick - no language model): %2</source>
        <translation>Bewertung %1 (keine KI-Wahl - kein Sprachmodell): %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the language model picks a variant...</source>
        <translation>Abschnitt %1/%2: %3 - das Sprachmodell wählt eine Variante...</translation>
    </message>
    <message>
        <source>The plan could not be read: %1</source>
        <translation>Der Plan konnte nicht gelesen werden: %1</translation>
    </message>
    <message>
        <source>The language model&apos;s answer could not be read - no suggestion.</source>
        <translation>Die Antwort des Sprachmodells konnte nicht gelesen werden - kein Vorschlag.</translation>
    </message>
    <message>
        <source>AI: %1</source>
        <translation>KI: %1</translation>
    </message>
    <message>
        <source>score %1 (AI answer unusable): %2</source>
        <translation>Bewertung %1 (KI-Antwort unbrauchbar): %2</translation>
    </message>
    <message>
        <source>The language model could not suggest a variant: %1</source>
        <translation>Das Sprachmodell konnte keine Variante vorschlagen: %1</translation>
    </message>
    <message>
        <source>score %1 (AI error: %2)</source>
        <translation>Bewertung %1 (KI-Fehler: %2)</translation>
    </message>
    <message>
        <source>score %1 (v%2 had nothing to place): %3</source>
        <translation>Bewertung %1 (v%2 hatte nichts zu platzieren): %3</translation>
    </message>
    <message>
        <source>%1: no variant had notes for the section - Resume generates it again.</source>
        <translation>%1: Keine Variante hatte Noten für den Abschnitt - Fortsetzen erzeugt ihn erneut.</translation>
    </message>
    <message>
        <source>Song: %1 (start of %2)</source>
        <translation>Song: %1 (Anfang von %2)</translation>
    </message>
    <message>
        <source>Song: %1 (marker)</source>
        <translation>Song: %1 (Marker)</translation>
    </message>
    <message>
        <source>Song: %1 (v%2)</source>
        <translation>Song: %1 (v%2)</translation>
    </message>
    <message>
        <source>another generation is running</source>
        <translation>eine andere Generierung läuft</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - no run for its empty end: %4</source>
        <translation>Abschnitt %1/%2: %3 - kein Lauf für das leere Ende: %4</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.</source>
        <translation>Abschnitt %1/%2: %3 - %4 für die letzten Takte fehlgeschlagen (%5); der Abschnitt bleibt, wie er ist.</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 had nothing for its last bars.</source>
        <translation>Abschnitt %1/%2: %3 - %4 hatte nichts für die letzten Takte.</translation>
    </message>
    <message>
        <source>filled %1 with %2</source>
        <translation>%2: %1 aufgefüllt</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4</source>
        <translation>Abschnitt %1/%2: %3 - %4</translation>
    </message>
    <message>
        <source>Song: %1 (end, v%2)</source>
        <translation>Song: %1 (Ende, v%2)</translation>
    </message>
    <message>
        <source>two more runs</source>
        <extracomment>inserted as %3 into &quot;%1 - filled %2 with %3&quot; and as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>zwei weitere Läufe</translation>
    </message>
    <message>
        <source>a variation of %1</source>
        <translation>eine Variation von %1</translation>
    </message>
    <message>
        <source>continues the song</source>
        <translation>führt den Song weiter</translation>
    </message>
    <message>
        <source>Keeps the selected variant for this section - the next section is built on it.</source>
        <translation>Behält die gewählte Variante für diesen Abschnitt - der nächste Abschnitt baut darauf auf.</translation>
    </message>
    <message>
        <source>Let the Language Model Pick the Rest</source>
        <translation>Rest vom Sprachmodell wählen lassen</translation>
    </message>
    <message>
        <source>Let the Score Pick the Rest</source>
        <translation>Rest von der Bewertung wählen lassen</translation>
    </message>
    <message>
        <source>The language model picks this section and the remaining ones - the build no longer waits.</source>
        <translation>Das Sprachmodell wählt diesen und die übrigen Abschnitte - die Erstellung wartet nicht mehr.</translation>
    </message>
    <message>
        <source>The score picks this section and the remaining ones - the build no longer waits.</source>
        <translation>Die Bewertung wählt diesen und die übrigen Abschnitte - die Erstellung wartet nicht mehr.</translation>
    </message>
    <message>
        <source>No section waits for a pick.</source>
        <translation>Kein Abschnitt wartet auf eine Wahl.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>Es gibt keine Variante %1.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the section&apos;s instruments - pick another one.</source>
        <translation>v%1 hat nichts für die Instrumente des Abschnitts - wähle eine andere.</translation>
    </message>
    <message>
        <source>your pick</source>
        <extracomment>why a variant was kept: the user chose it; inserted as the last argument into &quot;compose (%1) v%2 - %3&quot;, &quot;variation of %1 (%2) v%3 - %4&quot; and &quot;continue (%1) v%2 - %3&quot;</extracomment>
        <translation>deine Wahl</translation>
    </message>
    <message>
        <source>New variants could not be made (%1); the earlier ones wait for your pick again.</source>
        <translation>Neue Varianten konnten nicht erzeugt werden (%1); die bisherigen warten wieder auf deine Wahl.</translation>
    </message>
    <message>
        <source>The language model picks the remaining sections.</source>
        <translation>Das Sprachmodell wählt die übrigen Abschnitte.</translation>
    </message>
    <message>
        <source>The score picks the remaining sections.</source>
        <translation>Die Bewertung wählt die übrigen Abschnitte.</translation>
    </message>
    <message numerus="yes">
        <source>the last %n bar(s)</source>
        <translation>
            <numerusform>den letzten %n Takt</numerusform>
            <numerusform>die letzten %n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Building &quot;%1&quot; for %2: %n section(s), %3 (weirdness %4%, accuracy %5%, %6).</source>
        <translation>
            <numerusform>„%1“ wird für %2 erstellt: %n Abschnitt, %3 (Eigenwilligkeit %4%, Genauigkeit %5%, %6).</numerusform>
            <numerusform>„%1“ wird für %2 erstellt: %n Abschnitte, %3 (Eigenwilligkeit %4%, Genauigkeit %5%, %6).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Building &quot;%1&quot; for %2: %n section(s), %3</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 (%n bar(s))...</source>
        <translation>
            <numerusform>Abschnitt %1/%2: %3 (%n Takt)...</numerusform>
            <numerusform>Abschnitt %1/%2: %3 (%n Takte)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; more runs continue it to the end.</source>
        <translation>
            <numerusform>Abschnitt %1/%2: %3 - ein Lauf des Modells schreibt etwa %4 von %n Takt für %5; weitere Läufe führen ihn bis zum Ende weiter.</numerusform>
            <numerusform>Abschnitt %1/%2: %3 - ein Lauf des Modells schreibt etwa %4 von %n Takten für %5; weitere Läufe führen ihn bis zum Ende weiter.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>one run of the model writes about %4 of its %n bar(s) for %5</comment>
        <translation>
            <numerusform>%n Stimme</numerusform>
            <numerusform>%n Stimmen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; the last bars may stay empty (shorter sections or fewer instruments fill them).</source>
        <translation>
            <numerusform>Abschnitt %1/%2: %3 - ein Lauf des Modells schreibt etwa %4 von %n Takt für %5; die letzten Takte können leer bleiben (kürzere Abschnitte oder weniger Instrumente füllen sie).</numerusform>
            <numerusform>Abschnitt %1/%2: %3 - ein Lauf des Modells schreibt etwa %4 von %n Takten für %5; die letzten Takte können leer bleiben (kürzere Abschnitte oder weniger Instrumente füllen sie).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it from bar %5 with %6...</source>
        <translation>
            <numerusform>Abschnitt %1/%2: %3 - %n Takt am Ende blieb leer; %4 führt ihn ab Takt %5 mit %6 weiter...</numerusform>
            <numerusform>Abschnitt %1/%2: %3 - %n Takte am Ende blieben leer; %4 führt ihn ab Takt %5 mit %6 weiter...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 filled %2 of its %n empty bar(s) at the end</source>
        <translation>
            <numerusform>%1 füllte %2 von %n leerem Takt am Ende</numerusform>
            <numerusform>%1 füllte %2 von %n leeren Takten am Ende</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - %n variant(s) wait for your pick (listen to them in the pick window).</source>
        <translation>
            <numerusform>Abschnitt %1/%2: %3 - %n Variante wartet auf deine Wahl (im Auswahlfenster kannst du sie anhören).</numerusform>
            <numerusform>Abschnitt %1/%2: %3 - %n Varianten warten auf deine Wahl (im Auswahlfenster kannst du sie anhören).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Section %1/%2: %3&lt;/b&gt; - %n bar(s) from bar %4, %5. Listen to the variants, then use one.</source>
        <translation>
            <numerusform>&lt;b&gt;Abschnitt %1/%2: %3&lt;/b&gt; - %n Takt ab Takt %4, %5. Höre dir die Varianten an und verwende dann eine.</numerusform>
            <numerusform>&lt;b&gt;Abschnitt %1/%2: %3&lt;/b&gt; - %n Takte ab Takt %4, %5. Höre dir die Varianten an und verwende dann eine.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1. %2 (bars %3-%4, %n note(s)): %5</source>
        <translation>
            <numerusform>%1. %2 (Takte %3-%4, %n Note): %5</numerusform>
            <numerusform>%1. %2 (Takte %3-%4, %n Noten): %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot; is done: %n section(s), %2, about %3:%4.</source>
        <translation>
            <numerusform>„%1“ ist fertig: %n Abschnitt, %2, etwa %3:%4.</numerusform>
            <numerusform>„%1“ ist fertig: %n Abschnitte, %2, etwa %3:%4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>&quot;%1&quot; is done: %n section(s), %2</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>ab Takt %1 (Vorzähler übersprungen), %2</translation>
    </message>
    <message>
        <source>compose (%1) v%2 - %3</source>
        <translation>komponieren (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>variation of %1 (%2) v%3 - %4</source>
        <translation>Variation von %1 (%2) v%3 - %4</translation>
    </message>
    <message>
        <source>continue (%1) v%2 - %3</source>
        <translation>weiterführen (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>%1 - left out (no track of the band for it): %2</source>
        <translation>%1 - ausgelassen (keine Spur der Band dafür): %2</translation>
    </message>
    <message>
        <source>%1 (an undo step of its own: the song was edited meanwhile)</source>
        <translation>%1 (eigener Rückgängig-Schritt: der Song wurde zwischenzeitlich bearbeitet)</translation>
    </message>
    <message>
        <source>%1 - filled %2 with %3</source>
        <translation>%1 - %2 aufgefüllt (%3)</translation>
    </message>
    <message numerus="yes">
        <source>%1 - %2 filled %n more bar(s)</source>
        <translation>
            <numerusform>%1 - %n weiterer Takt aufgefüllt (%2)</numerusform>
            <numerusform>%1 - %n weitere Takte aufgefüllt (%2)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty: one run of the model writes about %3 for this band</source>
        <translation>
            <numerusform>%1 - die letzten %2 von %n Takt sind leer: ein Lauf des Modells schreibt für diese Band etwa %3</numerusform>
            <numerusform>%1 - die letzten %2 von %n Takten sind leer: ein Lauf des Modells schreibt für diese Band etwa %3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>one run of the model writes about %3 for this band</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty</source>
        <translation>
            <numerusform>%1 - die letzten %2 von %n Takt sind leer</numerusform>
            <numerusform>%1 - die letzten %2 von %n Takten sind leer</numerusform>
        </translation>
    </message>
    <message>
        <source>your pick - the language model&apos;s too: %1</source>
        <translation>deine Wahl - auch die des Sprachmodells: %1</translation>
    </message>
    <message>
        <source>your pick (the language model suggested v%1: %2)</source>
        <translation>deine Wahl (das Sprachmodell schlug v%1 vor: %2)</translation>
    </message>
    <message>
        <source>your pick (the score&apos;s: v%1)</source>
        <translation>deine Wahl (die der Bewertung: v%1)</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) were filled to their end by more runs.</source>
        <translation>
            <numerusform>%n Abschnitt wurde durch weitere Läufe bis zum Ende aufgefüllt.</numerusform>
            <numerusform>%n Abschnitte wurden durch weitere Läufe bis zum Ende aufgefüllt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) end with empty bars - the list says which.</source>
        <translation>
            <numerusform>%n Abschnitt endet mit leeren Takten - die Liste zeigt, welcher.</numerusform>
            <numerusform>%n Abschnitte enden mit leeren Takten - die Liste zeigt, welche.</numerusform>
        </translation>
    </message>
    <message>
        <source>repeat of %1 (%2)</source>
        <translation>Wiederholung von %1 (%2)</translation>
    </message>
</context>
<context>
    <name>SongPlan</name>
    <message>
        <source>no notes</source>
        <translation>keine Noten</translation>
    </message>
    <message>
        <source>no notes for the section&apos;s instruments</source>
        <translation>keine Noten für die Instrumente des Abschnitts</translation>
    </message>
    <message>
        <source>drums no</source>
        <translation>Schlagzeug nein</translation>
    </message>
    <message>
        <source>no kick</source>
        <extracomment>one thing the drums of a variant lack; these items form the list in &quot;drums %1&quot;</extracomment>
        <translation>keine Kick</translation>
    </message>
    <message>
        <source>no snare</source>
        <translation>keine Snare</translation>
    </message>
    <message>
        <source>no hats/cymbals</source>
        <translation>keine Hi-Hats/Becken</translation>
    </message>
    <message>
        <source>drums yes</source>
        <translation>Schlagzeug ja</translation>
    </message>
    <message>
        <source>drums %1</source>
        <comment>what the drums of a variant lack: a list</comment>
        <translation>Schlagzeug: %1</translation>
    </message>
    <message>
        <source>channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message>
        <source>%1 doubles %2 %3%</source>
        <translation>%1 verdoppelt %2 %3%</translation>
    </message>
    <message>
        <source>lead missing</source>
        <extracomment>the requested lead instrument plays nothing; one item of a variant&apos;s score summary (the list that starts with &quot;covers %1/%2 bars, %3/%4 instruments&quot;)</extracomment>
        <translation>Lead fehlt</translation>
    </message>
    <message>
        <source>no lead</source>
        <translation>kein Lead</translation>
    </message>
    <message>
        <source>lead plays chords, in %1/%2 bars</source>
        <translation>Lead spielt Akkorde, in %1/%2 Takten</translation>
    </message>
    <message>
        <source>lead plays chords</source>
        <translation>Lead spielt Akkorde</translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure, in %3/%4 bars)</source>
        <translation>
            <numerusform>Lead-Melodie %1% (%n Tonhöhe, wiederholt eine Figur aus %2 Noten, in %3/%4 Takten)</numerusform>
            <numerusform>Lead-Melodie %1% (%n Tonhöhen, wiederholt eine Figur aus %2 Noten, in %3/%4 Takten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure)</source>
        <translation>
            <numerusform>Lead-Melodie %1% (%n Tonhöhe, wiederholt eine Figur aus %2 Noten)</numerusform>
            <numerusform>Lead-Melodie %1% (%n Tonhöhen, wiederholt eine Figur aus %2 Noten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), in %2/%3 bars)</source>
        <translation>
            <numerusform>Lead-Melodie %1% (%n Tonhöhe, in %2/%3 Takten)</numerusform>
            <numerusform>Lead-Melodie %1% (%n Tonhöhen, in %2/%3 Takten)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es))</source>
        <translation>
            <numerusform>Lead-Melodie %1% (%n Tonhöhe)</numerusform>
            <numerusform>Lead-Melodie %1% (%n Tonhöhen)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive, loops a %1-note figure</source>
        <translation>
            <numerusform>Lead %n Tonhöhe, repetitiv, wiederholt eine Figur aus %1 Noten</numerusform>
            <numerusform>Lead %n Tonhöhen, repetitiv, wiederholt eine Figur aus %1 Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive</source>
        <translation>
            <numerusform>Lead %n Tonhöhe, repetitiv</numerusform>
            <numerusform>Lead %n Tonhöhen, repetitiv</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), loops a %1-note figure</source>
        <translation>
            <numerusform>Lead %n Tonhöhe, wiederholt eine Figur aus %1 Noten</numerusform>
            <numerusform>Lead %n Tonhöhen, wiederholt eine Figur aus %1 Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es)</source>
        <translation>
            <numerusform>Lead %n Tonhöhe</numerusform>
            <numerusform>Lead %n Tonhöhen</numerusform>
        </translation>
    </message>
    <message>
        <source>first section: the lead is missing</source>
        <translation>erster Abschnitt: der Lead fehlt</translation>
    </message>
    <message>
        <source>first section: the lead plays chords</source>
        <translation>erster Abschnitt: der Lead spielt Akkorde</translation>
    </message>
    <message numerus="yes">
        <source>first section: the lead has only %n pitch(es)</source>
        <translation>
            <numerusform>erster Abschnitt: der Lead hat nur %n Tonhöhe</numerusform>
            <numerusform>erster Abschnitt: der Lead hat nur %n Tonhöhen</numerusform>
        </translation>
    </message>
    <message>
        <source>covers %1/%2 bars, %3/%4 instruments</source>
        <translation>deckt %1/%2 Takte, %3/%4 Instrumente ab</translation>
    </message>
    <message>
        <source>%1% in key</source>
        <translation>%1% in der Tonart</translation>
    </message>
    <message>
        <source>fits the song %1%</source>
        <translation>passt zum Song %1%</translation>
    </message>
    <message>
        <source>%1% off the grid</source>
        <translation>%1% neben dem Raster</translation>
    </message>
    <message>
        <source>a list</source>
        <extracomment>a value of the plan that was a list (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>eine Liste</translation>
    </message>
    <message>
        <source>an object</source>
        <extracomment>a value of the plan that was an object (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>ein Objekt</translation>
    </message>
    <message>
        <source>%1 %2 is not a number - %3</source>
        <translation>%1: %2 ist keine Zahl - %3</translation>
    </message>
    <message>
        <source>%1 %2 read as %3</source>
        <translation>%1: %2 als %3 gelesen</translation>
    </message>
    <message>
        <source>%1 %2 is not true or false - %3</source>
        <translation>%1: %2 ist weder true noch false - %3</translation>
    </message>
    <message>
        <source>%1 %2 clamped to %3</source>
        <translation>%1: %2 auf %3 begrenzt</translation>
    </message>
    <message>
        <source>No JSON object found in the plan.</source>
        <translation>Im Plan wurde kein JSON-Objekt gefunden.</translation>
    </message>
    <message>
        <source>The plan is not valid JSON: %1</source>
        <translation>Der Plan ist kein gültiges JSON: %1</translation>
    </message>
    <message>
        <source>time signature &quot;%1&quot; not available - 4/4</source>
        <translation>Taktart „%1“ nicht verfügbar - 4/4</translation>
    </message>
    <message>
        <source>key &quot;%1&quot; not understood - auto</source>
        <translation>Tonart „%1“ nicht verstanden - automatisch</translation>
    </message>
    <message>
        <source>band entry %1 is not a GM program 0-127 - dropped</source>
        <translation>Band-Eintrag %1 ist kein GM-Programm 0-127 - entfernt</translation>
    </message>
    <message>
        <source>instrument %1 listed twice - once is kept</source>
        <translation>Instrument %1 doppelt aufgeführt - einmal wird behalten</translation>
    </message>
    <message>
        <source>more than %1 band instruments - the rest dropped</source>
        <translation>mehr als %1 Band-Instrumente - der Rest entfernt</translation>
    </message>
    <message>
        <source>The plan needs a band: &quot;band&quot;: [GM program numbers].</source>
        <translation>Der Plan braucht eine Band: &quot;band&quot;: [GM-Programmnummern].</translation>
    </message>
    <message>
        <source>lead %1 is not a GM program 0-127 - no lead</source>
        <translation>Lead %1 ist kein GM-Programm 0-127 - kein Lead</translation>
    </message>
    <message>
        <source>lead %1 was not in the band - added</source>
        <translation>Lead %1 war nicht in der Band - hinzugefügt</translation>
    </message>
    <message>
        <source>lead %1 is not in the full band - no lead</source>
        <translation>Lead %1 ist nicht in der vollen Band - kein Lead</translation>
    </message>
    <message>
        <source>drum kit &quot;%1&quot; not available - Standard</source>
        <translation>Drumkit „%1“ nicht verfügbar - Standard</translation>
    </message>
    <message>
        <source>The plan has no sections.</source>
        <translation>Der Plan hat keine Abschnitte.</translation>
    </message>
    <message>
        <source>more than %1 sections - the rest dropped</source>
        <translation>mehr als %1 Abschnitte - der Rest entfernt</translation>
    </message>
    <message>
        <source>%1: source &quot;%2&quot; unknown - compose</source>
        <translation>%1: Quelle „%2“ unbekannt - komponieren</translation>
    </message>
    <message>
        <source>%1: instrument %2 is not in the band - dropped</source>
        <translation>%1: Instrument %2 ist nicht in der Band - entfernt</translation>
    </message>
    <message>
        <source>%1 repeats &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 wiederholt „%2“, das kein früherer Abschnitt ist - weiterführen</translation>
    </message>
    <message>
        <source>%1 varies &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 variiert „%2“, das kein früherer Abschnitt ist - weiterführen</translation>
    </message>
    <message>
        <source>%1 is the first section - compose (nothing to continue yet)</source>
        <translation>%1 ist der erste Abschnitt - komponieren (noch nichts zum Weiterführen)</translation>
    </message>
    <message numerus="yes">
        <source>the plan has %1 bars - at most %2: the last %n section(s) dropped</source>
        <translation>
            <numerusform>der Plan hat %1 Takte - höchstens %2: %n letzter Abschnitt entfernt</numerusform>
            <numerusform>der Plan hat %1 Takte - höchstens %2: die letzten %n Abschnitte entfernt</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SongPlanWidget</name>
    <message>
        <source>The fields show what %1 asked for. &lt;a href=&quot;restore&quot;&gt;Restore your description&lt;/a&gt;</source>
        <translation>Die Felder zeigen, was %1 verlangt hat. &lt;a href=&quot;restore&quot;&gt;Deine Beschreibung wiederherstellen&lt;/a&gt;</translation>
    </message>
    <message>
        <source>A song is being built from the plan on screen - the new plan waits in &lt;b&gt;Recent plans&lt;/b&gt;; load it from there after the build.</source>
        <translation>Aus dem Plan auf dem Bildschirm wird gerade ein Song erstellt - der neue Plan wartet unter &lt;b&gt;Letzte Pläne&lt;/b&gt;; lade ihn nach der Erstellung von dort.</translation>
    </message>
    <message>
        <source>Plan ready. Check it, change it in the chat line or the JSON, then build.</source>
        <translation>Plan fertig. Prüfe ihn, ändere ihn in der Chatzeile oder im JSON und erstelle dann den Song.</translation>
    </message>
    <message>
        <source>Planner failed: %1</source>
        <translation>Planer fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Planner: the plan request was cancelled.</source>
        <translation>Planer: Die Plananfrage wurde abgebrochen.</translation>
    </message>
    <message>
        <source>The plan request was cancelled - the plan on screen is unchanged.</source>
        <translation>Die Plananfrage wurde abgebrochen - der Plan auf dem Bildschirm ist unverändert.</translation>
    </message>
    <message>
        <source>the Song Plan tab</source>
        <translation>Tab Song Plan</translation>
    </message>
    <message>
        <source>Stopped: %1</source>
        <translation>Gestoppt: %1</translation>
    </message>
    <message>
        <source>Build stopped: %1</source>
        <translation>Erstellung gestoppt: %1</translation>
    </message>
    <message>
        <source>
For your own GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models, then Resume - or choose a model on this PC as MIDI model and Resume.</source>
        <translation>
Für dein eigenes GPU-Kontingent füge in Einstellungen &gt; MidiPilot AI ein Hugging-Face-Profil hinzu (Basis-URL https://router.huggingface.co/v1) und wähle es in Einstellungen &gt; MIDI-Modelle, dann Fortsetzen - oder wähle ein Modell auf diesem PC als MIDI-Modell und Fortsetzen.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now. Resume goes on once it is back, or at once with a model on this PC chosen as MIDI model - while the song&apos;s tab stays open (a build cannot be resumed after the editor restarts).</source>
        <translation>
Das GPU-Kontingent deines Hugging-Face-Kontos ist vorerst aufgebraucht. Fortsetzen geht weiter, sobald es wieder da ist, oder sofort mit einem Modell auf diesem PC als MIDI-Modell - solange der Tab des Songs geöffnet bleibt (eine Erstellung lässt sich nach einem Neustart des Editors nicht fortsetzen).</translation>
    </message>
    <message>
        <source>Stopped by you.</source>
        <translation>Von dir gestoppt.</translation>
    </message>
    <message>
        <source>Stopped. Resume goes on from there: a section that was being generated is generated again, a waiting pick offers the same variants again.</source>
        <translation>Gestoppt. Fortsetzen macht dort weiter: Ein Abschnitt, der gerade erzeugt wurde, wird erneut erzeugt, eine wartende Auswahl bietet dieselben Varianten erneut an.</translation>
    </message>
    <message>
        <source>Describe a song: a language model plans it, the MIDI model composes it section by section.</source>
        <translation>Beschreibe einen Song: Ein Sprachmodell plant ihn, das MIDI-Modell komponiert ihn Abschnitt für Abschnitt.</translation>
    </message>
    <message>
        <source>Song</source>
        <translation>Song</translation>
    </message>
    <message>
        <source>The language model that plans the song, changes the plan and picks the variants - independent of MidiPilot&apos;s. The list shows the provider profiles of Settings &gt; MidiPilot AI with their model and favourites; the keys stay there.</source>
        <translation>Das Sprachmodell, das den Song plant, den Plan ändert und die Varianten wählt - unabhängig vom Sprachmodell von MidiPilot. Die Liste zeigt die Anbieterprofile aus Einstellungen &gt; MidiPilot AI mit ihrem Modell und ihren Favoriten; die Schlüssel bleiben dort.</translation>
    </message>
    <message>
        <source>Language model:</source>
        <translation>Sprachmodell:</translation>
    </message>
    <message>
        <source>pirate metal, accordion and fiddle, fast shanty feel</source>
        <translation>Piraten-Metal, Akkordeon und Fiedel, schnelles Shanty-Feeling</translation>
    </message>
    <message>
        <source>Style:</source>
        <translation>Stil:</translation>
    </message>
    <message>
        <source>An upbeat anthem about a storm at sea: a lonely accordion intro, a big singalong chorus, a heavy breakdown before the last chorus.</source>
        <translation>Eine mitreißende Hymne über einen Sturm auf See: ein einsames Akkordeon-Intro, ein großer Mitsing-Refrain, ein schwerer Breakdown vor dem letzten Refrain.</translation>
    </message>
    <message>
        <source>Song:</source>
        <translation>Song:</translation>
    </message>
    <message>
        <source>no synths, no slow ballad parts</source>
        <translation>keine Synthesizer, keine langsamen Balladenteile</translation>
    </message>
    <message>
        <source>The planner leaves these out, and the variant picker avoids them. The MIDI model itself reads no text.</source>
        <translation>Der Planer lässt diese weg, und die Variantenauswahl meidet sie. Das MIDI-Modell selbst liest keinen Text.</translation>
    </message>
    <message>
        <source>Exclude:</source>
        <translation>Ausschließen:</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Länge</translation>
    </message>
    <message>
        <source> min</source>
        <translation> Min.</translation>
    </message>
    <message>
        <source>About how long the song should be.</source>
        <translation>Etwa wie lang der Song sein soll.</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>Weirdness</source>
        <translation>Eigenwilligkeit</translation>
    </message>
    <message>
        <source>How adventurous the generator is: its temperature, top-p and top-k per section (and how unusual the planner may get).</source>
        <translation>Wie abenteuerlustig der Generator ist: seine Temperatur, Top-p und Top-k pro Abschnitt (und wie ungewöhnlich der Planer werden darf).</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Genauigkeit</translation>
    </message>
    <message>
        <source>How strictly each section must have the wanted instruments, stay in key and fit the style when one of its variants is picked.</source>
        <translation>Wie streng jeder Abschnitt die gewünschten Instrumente haben, in der Tonart bleiben und zum Stil passen muss, wenn eine seiner Varianten gewählt wird.</translation>
    </message>
    <message>
        <source>Create plan</source>
        <translation>Plan erstellen</translation>
    </message>
    <message>
        <source>Planner</source>
        <translation>Planer</translation>
    </message>
    <message>
        <source>What the language model is asked and what it answers: your request, its thinking (when the provider sends a summary) and every section as soon as it is written</source>
        <translation>Was das Sprachmodell gefragt wird und was es antwortet: deine Anfrage, sein Denken (wenn der Anbieter eine Zusammenfassung schickt) und jeder Abschnitt, sobald er geschrieben ist</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Leeren</translation>
    </message>
    <message>
        <source>Empties the planner&apos;s conversation (the plan stays) - not while the planner writes</source>
        <translation>Leert die Unterhaltung des Planers (der Plan bleibt) - nicht, während der Planer schreibt</translation>
    </message>
    <message>
        <source>Plan</source>
        <translation>Plan</translation>
    </message>
    <message>
        <source>#</source>
        <translation>#</translation>
    </message>
    <message>
        <source>Section</source>
        <translation>Abschnitt</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>Takte</translation>
    </message>
    <message>
        <source>Result</source>
        <extracomment>column header: what a built section came out as (its bars and notes)</extracomment>
        <translation>Ergebnis</translation>
    </message>
    <message>
        <source>How</source>
        <extracomment>column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)</extracomment>
        <translation>Wie</translation>
    </message>
    <message>
        <source>Change the plan, e.g. &quot;longer chorus, add a breakdown after chorus 2&quot;</source>
        <translation>Ändere den Plan, z. B. „längerer Refrain, Breakdown nach Refrain 2 hinzufügen“</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Senden</translation>
    </message>
    <message>
        <source>Plan as JSON (editable)</source>
        <translation>Plan als JSON (bearbeitbar)</translation>
    </message>
    <message>
        <source>The last plans - created, changed, built here or by MidiPilot or an MCP client. Picking one loads it; the plan on screen is kept in the list, also an edit that is not finished.</source>
        <translation>Die letzten Pläne - erstellt, geändert, hier oder von MidiPilot oder einem MCP-Client gebaut. Ein Klick lädt den Plan; der Plan auf dem Bildschirm bleibt in der Liste, auch eine unfertige Bearbeitung.</translation>
    </message>
    <message>
        <source>Loaded the plan &quot;%1&quot; from the recent plans.</source>
        <translation>Plan „%1“ aus den letzten Plänen geladen.</translation>
    </message>
    <message>
        <source>Loaded an unfinished edit from the recent plans.</source>
        <translation>Eine unfertige Bearbeitung aus den letzten Plänen geladen.</translation>
    </message>
    <message>
        <source>Build</source>
        <translation>Erstellen</translation>
    </message>
    <message>
        <source>Variant pick:</source>
        <translation>Variantenauswahl:</translation>
    </message>
    <message>
        <source>The score picks</source>
        <translation>Die Bewertung wählt</translation>
    </message>
    <message>
        <source>The language model picks</source>
        <translation>Das Sprachmodell wählt</translation>
    </message>
    <message>
        <source>You pick - listen first</source>
        <translation>Du wählst - erst anhören</translation>
    </message>
    <message>
        <source>You pick - the language model suggests</source>
        <translation>Du wählst - das Sprachmodell schlägt vor</translation>
    </message>
    <message>
        <source>Who picks each section&apos;s variant from the ones the MIDI model wrote:
- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - fast, no language-model calls;
- the language model: from the variants&apos; summaries and the section&apos;s intent;
- you: the build waits after every section and a window lists the variants - each one goes into the song for listening, on its own or with the song before it. The next section is built on the one you use. With &quot;the language model suggests&quot; its pick is marked.</source>
        <translation>Wer die Variante jedes Abschnitts aus denen wählt, die das MIDI-Modell geschrieben hat:
- die Bewertung: eine Heuristik (abgedeckte Takte, Instrumente, Schlagzeug, melodische Lead-Stimme, Tonart) - schnell, ohne Aufrufe des Sprachmodells;
- das Sprachmodell: anhand der Zusammenfassungen der Varianten und der Absicht des Abschnitts;
- du: Die Erstellung wartet nach jedem Abschnitt, und ein Fenster listet die Varianten auf - jede kommt zum Anhören in den Song, allein oder mit dem Song davor. Der nächste Abschnitt baut auf der auf, die du verwendest. Bei „Du wählst - das Sprachmodell schlägt vor“ ist seine Wahl markiert.</translation>
    </message>
    <message>
        <source>Pick Variant...</source>
        <translation>Variante wählen...</translation>
    </message>
    <message>
        <source>Opens the pick window again - a section waits for your pick.</source>
        <translation>Öffnet das Auswahlfenster erneut - ein Abschnitt wartet auf deine Wahl.</translation>
    </message>
    <message>
        <source>MIDI model:</source>
        <translation>MIDI-Modell:</translation>
    </message>
    <message>
        <source>The model that writes the notes. With Orpheus (asigalov61) every continue and variation comes from Orpheus (10 variants, the strongest continuation) while new material (compose) comes from midi-composer (skytnt), which takes tempo, meter, key and instruments natively. &quot;As in the plan&quot; uses the plan&apos;s &quot;model&quot; field. Models marked &quot;(native)&quot; run inside the editor - choose them with &quot;Models...&quot;. An Orpheus model on this PC composes with a midi-composer model on this PC: install one too. The build&apos;s first line names the models and where they run.</source>
        <translation>Das Modell, das die Noten schreibt. Mit Orpheus (asigalov61) stammt jede Fortsetzung und Variation von Orpheus (10 Varianten, die stärkste Fortsetzung), während neues Material (Komposition) von midi-composer (skytnt) kommt, das Tempo, Taktart, Tonart und Instrumente nativ übernimmt. „Wie im Plan“ verwendet das Feld „model“ des Plans. Modelle mit „(native)“ laufen im Editor - wähle sie mit „Modelle...“. Ein Orpheus-Modell auf diesem PC komponiert mit einem midi-composer-Modell auf diesem PC: Installiere auch eines. Die erste Zeile der Erstellung nennt die Modelle und wo sie laufen.</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelle...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modelle, die im Editor laufen: herunterladen, Hugging Face durchsuchen, eigenen Ordner hinzufügen</translation>
    </message>
    <message>
        <source>Build song</source>
        <translation>Song erstellen</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Ends the build at once: the section being generated is dropped (a run on a Space still counts against its GPU quota). A section whose end is being filled keeps what it has. With no build running it ends a plan request that is being written.</source>
        <translation>Beendet die Erstellung sofort: Der Abschnitt, der gerade erzeugt wird, wird verworfen (ein Lauf auf einem Space zählt weiter gegen sein GPU-Kontingent). Ein Abschnitt, dessen Ende gerade aufgefüllt wird, behält, was er hat. Läuft keine Erstellung, beendet es eine Plananfrage, die gerade geschrieben wird.</translation>
    </message>
    <message>
        <source>Resume</source>
        <translation>Fortsetzen</translation>
    </message>
    <message>
        <source>Goes on where the build stopped, with the build&apos;s own plan and the MIDI model, variant pick, weirdness and accuracy shown now: the section that was being generated is generated again; a waiting pick offers the same variants again. Works while the song&apos;s tab stays open - a build cannot be resumed after the editor restarts.</source>
        <translation>Macht dort weiter, wo die Erstellung gestoppt wurde, mit dem eigenen Plan der Erstellung und dem jetzt angezeigten MIDI-Modell, der Variantenauswahl, Eigenwilligkeit und Genauigkeit: Der Abschnitt, der gerade erzeugt wurde, wird erneut erzeugt; eine wartende Auswahl bietet dieselben Varianten erneut an. Funktioniert, solange der Tab des Songs geöffnet bleibt - eine Erstellung lässt sich nach einem Neustart des Editors nicht fortsetzen.</translation>
    </message>
    <message>
        <source>Unfinished edit (not a valid plan): %1</source>
        <translation>Unfertige Bearbeitung (kein gültiger Plan): %1</translation>
    </message>
    <message>
        <source>Recent plans (%1)</source>
        <translation>Letzte Pläne (%1)</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>As in the plan (midi-composer by default)</source>
        <translation>Wie im Plan (standardmäßig midi-composer)</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s connection (%1)</source>
        <translation>Verbindung von MidiPilot (%1)</translation>
    </message>
    <message>
        <source>Your description is back in the fields.</source>
        <translation>Deine Beschreibung steht wieder in den Feldern.</translation>
    </message>
    <message>
        <source>Restored your description.</source>
        <translation>Deine Beschreibung wurde wiederhergestellt.</translation>
    </message>
    <message>
        <source>Planner (%1): planning &quot;%2&quot;...</source>
        <translation>Planer (%1): plant „%2“...</translation>
    </message>
    <message>
        <source>You: %1</source>
        <translation>Du: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Not sent:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Nicht gesendet:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Planner: %1</source>
        <translation>Planer: %1</translation>
    </message>
    <message>
        <source>No plan yet - describe the song and click Create plan (or write the JSON).</source>
        <translation>Noch kein Plan - beschreibe den Song und klicke auf Plan erstellen (oder schreibe das JSON).</translation>
    </message>
    <message>
        <source>&lt;b&gt;The plan has an error:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Der Plan hat einen Fehler:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Corrected: %1</source>
        <translation>Korrigiert: %1</translation>
    </message>
    <message>
        <source>repeat %1</source>
        <translation>Wiederholung von %1</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>weiterführen</translation>
    </message>
    <message>
        <source>Create plan sends your description to the language model - its answer shows here while it is written.</source>
        <translation>Plan erstellen sendet deine Beschreibung an das Sprachmodell - seine Antwort erscheint hier, während sie geschrieben wird.</translation>
    </message>
    <message>
        <source>You</source>
        <translation>Du</translation>
    </message>
    <message>
        <source>%1 %2 %3</source>
        <translation>%1 %2 %3</translation>
    </message>
    <message>
        <source>Thinking</source>
        <translation>Denken</translation>
    </message>
    <message>
        <source>Nothing changed.</source>
        <translation>Nichts geändert.</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) changed or new.</source>
        <translation>
            <numerusform>%n Abschnitt geändert oder neu.</numerusform>
            <numerusform>%n Abschnitte geändert oder neu.</numerusform>
        </translation>
    </message>
    <message>
        <source>Removed: %1.</source>
        <translation>Entfernt: %1.</translation>
    </message>
    <message>
        <source>Writing the plan... %1 s</source>
        <translation>Der Plan wird geschrieben... %1 s</translation>
    </message>
    <message>
        <source>Thinking... %1 s</source>
        <translation>Denkt nach... %1 s</translation>
    </message>
    <message>
        <source>Waiting for the language model... %1 s (it may think a while before it writes)</source>
        <translation>Warten auf das Sprachmodell... %1 s (es denkt möglicherweise eine Weile, bevor es schreibt)</translation>
    </message>
    <message>
        <source>The plan is not valid: %1</source>
        <translation>Der Plan ist nicht gültig: %1</translation>
    </message>
    <message>
        <source>Pick a Variant - Song Plan</source>
        <translation>Variante wählen - Song Plan</translation>
    </message>
    <message>
        <source>Resume continues the plan the build started with - the plan that was on screen is kept in Recent plans.</source>
        <translation>Fortsetzen setzt den Plan fort, mit dem die Erstellung begann - der Plan auf dem Bildschirm bleibt in den letzten Plänen.</translation>
    </message>
    <message>
        <source>Resumed.</source>
        <translation>Fortgesetzt.</translation>
    </message>
    <message>
        <source>Cancel plan</source>
        <translation>Plan abbrechen</translation>
    </message>
    <message>
        <source>Ends the plan request that is being written - the plan on screen stays.</source>
        <translation>Beendet die Plananfrage, die gerade geschrieben wird - der Plan auf dem Bildschirm bleibt.</translation>
    </message>
    <message>
        <source>Sends the description to the language model.</source>
        <translation>Sendet die Beschreibung an das Sprachmodell.</translation>
    </message>
    <message>
        <source>Models on this PC run on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>Modelle auf diesem PC laufen auf: %1. &lt;a href=&quot;settings&quot;&gt;Einstellungen...&lt;/a&gt;</translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.</source>
        <translation>
            <numerusform>Planer: Plan fertig - %n Abschnitt, %1; bleibt in den letzten Plänen, solange die Erstellung läuft.</numerusform>
            <numerusform>Planer: Plan fertig - %n Abschnitte, %1; bleibt in den letzten Plänen, solange die Erstellung läuft.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Planner: plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1.</source>
        <translation>
            <numerusform>Planer: Plan fertig - %n Abschnitt, %1.</numerusform>
            <numerusform>Planer: Plan fertig - %n Abschnitte, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MIDI model: %n variant(s) in %1 s (seed %2).</source>
        <translation>
            <numerusform>MIDI-Modell: %n Variante in %1 s (Seed %2).</numerusform>
            <numerusform>MIDI-Modell: %n Varianten in %1 s (Seed %2).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - %n section(s), %2</source>
        <translation>
            <numerusform>%1 - %n Abschnitt, %2</numerusform>
            <numerusform>%1 - %n Abschnitte, %2</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>%1 - %n section(s), %2</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>bars %1-%2, %n note(s)</source>
        <translation>
            <numerusform>Takte %1-%2, %n Note</numerusform>
            <numerusform>Takte %1-%2, %n Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n generator run(s) (one per compose, continue and vary section) - repeats are copied.</source>
        <translation>
            <numerusform>%n Generatorlauf (einer pro Abschnitt zum Komponieren, Weiterführen und Variieren) - Wiederholungen werden kopiert.</numerusform>
            <numerusform>%n Generatorläufe (einer pro Abschnitt zum Komponieren, Weiterführen und Variieren) - Wiederholungen werden kopiert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s))</source>
        <translation>
            <numerusform>%1 variieren (erster %n Takt)</numerusform>
            <numerusform>%1 variieren (erste %n Takte)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Writing the plan...&lt;/b&gt; %1 - %2 BPM, %3, key %4, %n section(s) so far&lt;br&gt;Band: %5</source>
        <translation>
            <numerusform>&lt;b&gt;Der Plan wird geschrieben...&lt;/b&gt; %1 - %2 BPM, %3, Tonart %4, bisher %n Abschnitt&lt;br&gt;Band: %5</numerusform>
            <numerusform>&lt;b&gt;Der Plan wird geschrieben...&lt;/b&gt; %1 - %2 BPM, %3, Tonart %4, bisher %n Abschnitte&lt;br&gt;Band: %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4, %n bar(s), about %5:%6&lt;br&gt;Band: %7</source>
        <translation>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, Tonart %4, %n Takt, etwa %5:%6&lt;br&gt;Band: %7</numerusform>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, Tonart %4, %n Takte, etwa %5:%6&lt;br&gt;Band: %7</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n Takt</numerusform>
            <numerusform>%n Takte</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the changed plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Der geänderte Plan wird geschrieben - bisher %n Abschnitt... %1 s</numerusform>
            <numerusform>Der geänderte Plan wird geschrieben - bisher %n Abschnitte... %1 s</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Der Plan wird geschrieben - bisher %n Abschnitt... %1 s</numerusform>
            <numerusform>Der Plan wird geschrieben - bisher %n Abschnitte... %1 s</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 + drums (%2) - lead: %3</source>
        <translation>%1 + Schlagzeug (%2) - Lead: %3</translation>
    </message>
    <message>
        <source>%1 + drums (%2)</source>
        <translation>%1 + Schlagzeug (%2)</translation>
    </message>
    <message>
        <source>%1 - lead: %2</source>
        <translation>%1 - Lead: %2</translation>
    </message>
    <message>
        <source>%1 Play it - every section is one undo step.</source>
        <comment>%1: what was built</comment>
        <translation>%1 Spiel ihn ab - jeder Abschnitt ist ein eigener Rückgängig-Schritt.</translation>
    </message>
    <message>
        <source>repeat %1 (%2)</source>
        <translation>Wiederholung von %1 (%2)</translation>
    </message>
    <message>
        <source>continue: %1 + drums</source>
        <translation>weiterführen: %1 + Schlagzeug</translation>
    </message>
    <message>
        <source>continue: %1</source>
        <translation>weiterführen: %1</translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2 + drums</source>
        <translation>
            <numerusform>%1 variieren (erster %n Takt): %2 + Schlagzeug</numerusform>
            <numerusform>%1 variieren (erste %n Takte): %2 + Schlagzeug</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2</source>
        <translation>
            <numerusform>%1 variieren (erster %n Takt): %2</numerusform>
            <numerusform>%1 variieren (erste %n Takte): %2</numerusform>
        </translation>
    </message>
    <message>
        <source>compose: %1 + drums</source>
        <translation>komponieren: %1 + Schlagzeug</translation>
    </message>
    <message>
        <source>compose: %1</source>
        <translation>komponieren: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4&lt;br&gt;Band: %5</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, Tonart %4&lt;br&gt;Band: %5</translation>
    </message>
    <message numerus="yes">
        <source>%1. &lt;b&gt;%2&lt;/b&gt; - %n bar(s), %3</source>
        <translation>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n Takt, %3</numerusform>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n Takte, %3</numerusform>
        </translation>
    </message>
    <message>
        <source>changed: %1</source>
        <comment>a section of the plan</comment>
        <translation>geändert: %1</translation>
    </message>
    <message>
        <source>new: %1</source>
        <comment>a section of the plan</comment>
        <translation>neu: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt; (%1 s)</source>
        <translation>&lt;b&gt;Abgebrochen&lt;/b&gt; (%1 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt;</source>
        <translation>&lt;b&gt;Abgebrochen&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1 (%2 s)</source>
        <translation>&lt;b&gt;Fehlgeschlagen:&lt;/b&gt; %1 (%2 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Fehlgeschlagen:&lt;/b&gt; %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3 (%4 s).</source>
        <translation>
            <numerusform>&lt;b&gt;Plan fertig&lt;/b&gt; - %n Abschnitt, %1, etwa %2:%3 (%4 s).</numerusform>
            <numerusform>&lt;b&gt;Plan fertig&lt;/b&gt; - %n Abschnitte, %1, etwa %2:%3 (%4 s).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3.</source>
        <translation>
            <numerusform>&lt;b&gt;Plan fertig&lt;/b&gt; - %n Abschnitt, %1, etwa %2:%3.</numerusform>
            <numerusform>&lt;b&gt;Plan fertig&lt;/b&gt; - %n Abschnitte, %1, etwa %2:%3.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SplitChannelsDialog</name>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Kanäle auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>This will create a separate track for each MIDI channel.
Track names are derived from GM Program Change events.</source>
        <translation>Dadurch wird für jeden MIDI-Kanal eine eigene Spur erstellt.
Spurnamen werden aus den GM-Programmwechsel-Ereignissen abgeleitet.</translation>
    </message>
    <message>
        <source>Channels found</source>
        <translation>Gefundene Kanäle</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Kanal</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programm</translation>
    </message>
    <message>
        <source>Track Name</source>
        <translation>Spurname</translation>
    </message>
    <message>
        <source>Notes</source>
        <extracomment>column header: the number of notes in the channel</extracomment>
        <translation>Noten</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Schlagzeug</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Optionen</translation>
    </message>
    <message>
        <source>Keep Channel 9 (Drums) on original track</source>
        <translation>Kanal 9 (Schlagzeug) auf der ursprünglichen Spur lassen</translation>
    </message>
    <message>
        <source>When checked, drum events stay on the source track instead of getting their own track</source>
        <translation>Wenn aktiviert, bleiben Schlagzeug-Ereignisse auf der Quellspur, statt eine eigene Spur zu bekommen</translation>
    </message>
    <message>
        <source>Remove empty source track after split</source>
        <translation>Leere Quellspur nach dem Aufteilen entfernen</translation>
    </message>
    <message>
        <source>Deletes the original track if no events remain on it</source>
        <translation>Löscht die ursprüngliche Spur, wenn keine Ereignisse mehr darauf liegen</translation>
    </message>
    <message>
        <source>New track position</source>
        <translation>Position der neuen Spuren</translation>
    </message>
    <message>
        <source>Insert after source track</source>
        <translation>Nach der Quellspur einfügen</translation>
    </message>
    <message>
        <source>Insert at end of track list</source>
        <translation>Am Ende der Spurliste einfügen</translation>
    </message>
    <message>
        <source>None (single drum track)</source>
        <translation>Keine (einzelne Schlagzeugspur)</translation>
    </message>
    <message>
        <source>Drum Kit Preset</source>
        <translation>Drumkit-Voreinstellung</translation>
    </message>
    <message>
        <source>Split Channel 9 (Drums) into separate tracks by instrument group:</source>
        <translation>Kanal 9 (Schlagzeug) nach Instrumentengruppe in einzelne Spuren aufteilen:</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Aufteilen</translation>
    </message>
</context>
<context>
    <name>StandardTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Auswahl geändert</translation>
    </message>
</context>
<context>
    <name>StrummerDialog</name>
    <message>
        <source>Strummer</source>
        <translation>Strummer</translation>
    </message>
    <message>
        <source>Start (Timing)</source>
        <translation>Anfang (Timing)</translation>
    </message>
    <message>
        <source>Strength (ms):</source>
        <translation>Stärke (ms):</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the start of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Versatz in Millisekunden, der auf den Anfang der Noten angewendet wird.
Positive Werte strummen von der tiefen zur hohen Tonhöhe.
Negative Werte strummen von der hohen zur tiefen Tonhöhe.</translation>
    </message>
    <message>
        <source>Tension (-1.0 to 1.0):</source>
        <translation>Spannung (-1,0 bis 1,0):</translation>
    </message>
    <message>
        <source>Controls the acceleration of the strum.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Steuert die Beschleunigung des Strums.
0 ist linear.
Positive Werte beschleunigen (beginnt langsam, endet schnell).
Negative Werte verlangsamen (beginnt schnell, endet langsam).</translation>
    </message>
    <message>
        <source>End (Timing)</source>
        <translation>Ende (Timing)</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the end of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Versatz in Millisekunden, der auf das Ende der Noten angewendet wird.
Positive Werte strummen von der tiefen zur hohen Tonhöhe.
Negative Werte strummen von der hohen zur tiefen Tonhöhe.</translation>
    </message>
    <message>
        <source>Controls the acceleration of the end offset.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Steuert die Beschleunigung des Endversatzes.
0 ist linear.
Positive Werte beschleunigen (beginnt langsam, endet schnell).
Negative Werte verlangsamen (beginnt schnell, endet langsam).</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Anschlagstärke</translation>
    </message>
    <message>
        <source>Strength:</source>
        <translation>Stärke:</translation>
    </message>
    <message>
        <source>Velocity change applied across the strum.
Positive: increases velocity (crescendo).
Negative: decreases velocity (diminuendo).</source>
        <translation>Änderung der Anschlagstärke über den Strum hinweg.
Positiv: erhöht die Anschlagstärke (Crescendo).
Negativ: verringert die Anschlagstärke (Diminuendo).</translation>
    </message>
    <message>
        <source>Tension:</source>
        <translation>Spannung:</translation>
    </message>
    <message>
        <source>Controls the curve of velocity change.</source>
        <translation>Steuert den Verlauf der Anschlagstärken-Änderung.</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Optionen</translation>
    </message>
    <message>
        <source>Preserve end</source>
        <translation>Ende beibehalten</translation>
    </message>
    <message>
        <source>If checked, note endings are fixed, so changing start time changes note duration.
If unchecked, note duration is preserved (end moves with start).</source>
        <translation>Wenn angehakt, bleiben die Notenenden fest; eine Änderung des Anfangs ändert dann die Notendauer.
Wenn nicht angehakt, bleibt die Notendauer erhalten (das Ende wandert mit dem Anfang).</translation>
    </message>
    <message>
        <source>Alternate direction</source>
        <translation>Richtung wechseln</translation>
    </message>
    <message>
        <source>If checked, strum direction alternates (Up, Down, Up...) for consecutive chords.</source>
        <translation>Wenn angehakt, wechselt die Strum-Richtung bei aufeinanderfolgenden Akkorden (Auf, Ab, Auf...).</translation>
    </message>
    <message>
        <source>Relative strength (per note)</source>
        <translation>Relative Stärke (pro Note)</translation>
    </message>
    <message>
        <source>If checked, the strength value is applied per note step (e.g. 0, 1s, 2s...).
If unchecked, strength is the total range (e.g. 0, 0.33s, 0.66s, 1s).</source>
        <translation>Wenn angehakt, gilt der Stärke-Wert pro Notenschritt (z. B. 0, 1s, 2s...).
Wenn nicht angehakt, ist die Stärke der Gesamtbereich (z. B. 0, 0,33s, 0,66s, 1s).</translation>
    </message>
    <message>
        <source>Strum across tracks</source>
        <translation>Über Spuren hinweg strummen</translation>
    </message>
    <message>
        <source>If checked, selected notes from different tracks are treated as a single chord.
Notes keep their original track assignment.</source>
        <translation>Wenn angehakt, werden ausgewählte Noten verschiedener Spuren als ein einziger Akkord behandelt.
Die Noten behalten ihre ursprüngliche Spur.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
</context>
<context>
    <name>StrummerTool</name>
    <message>
        <source>Strum notes</source>
        <translation>Noten strummen</translation>
    </message>
</context>
<context>
    <name>SystemPromptDialog</name>
    <message>
        <source>Load Default</source>
        <translation>Standard laden</translation>
    </message>
    <message>
        <source>Restore the hardcoded default for the current tab</source>
        <translation>Den fest eingebauten Standard für den aktuellen Tab wiederherstellen</translation>
    </message>
    <message>
        <source>Export to JSON</source>
        <translation>Als JSON exportieren</translation>
    </message>
    <message>
        <source>Save all prompts to a JSON file</source>
        <translation>Alle Prompts in einer JSON-Datei speichern</translation>
    </message>
    <message>
        <source>Import from JSON</source>
        <translation>Aus JSON importieren</translation>
    </message>
    <message>
        <source>Load prompts from a JSON file</source>
        <translation>Prompts aus einer JSON-Datei laden</translation>
    </message>
    <message>
        <source>Reset All to Defaults</source>
        <translation>Alle auf Standard zurücksetzen</translation>
    </message>
    <message>
        <source>Restore all prompts to hardcoded defaults and delete the JSON file</source>
        <translation>Alle Prompts auf die fest eingebauten Standards zurücksetzen und die JSON-Datei löschen</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Speichern</translation>
    </message>
    <message>
        <source>Reset to Defaults</source>
        <translation>Auf Standard zurücksetzen</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Export fehlgeschlagen</translation>
    </message>
    <message>
        <source>Import Failed</source>
        <translation>Import fehlgeschlagen</translation>
    </message>
    <message>
        <source>Validation Error</source>
        <translation>Validierungsfehler</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Speichern fehlgeschlagen</translation>
    </message>
    <message>
        <source>System Prompt Editor</source>
        <translation>Systemprompt-Editor</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Einfach</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>Agent</translation>
    </message>
    <message>
        <source>FFXIV Compact</source>
        <translation>FFXIV kompakt</translation>
    </message>
    <message>
        <source>Custom prompts active from: %1</source>
        <translation>Eigene Prompts aktiv aus: %1</translation>
    </message>
    <message>
        <source>Using hardcoded default prompts. Edit and save to create a custom system_prompts.json.</source>
        <translation>Es werden die fest eingebauten Standard-Prompts verwendet. Bearbeite sie und speichere, um eine eigene system_prompts.json zu erstellen.</translation>
    </message>
    <message>
        <source>This will restore all prompts to hardcoded defaults and delete the custom JSON file.

Continue?</source>
        <translation>Dadurch werden alle Prompts auf die fest eingebauten Standards zurückgesetzt und die eigene JSON-Datei wird gelöscht.

Fortfahren?</translation>
    </message>
    <message>
        <source>Reset to defaults. Custom prompts file removed.</source>
        <translation>Auf Standard zurückgesetzt. Datei mit eigenen Prompts entfernt.</translation>
    </message>
    <message>
        <source>Export System Prompts</source>
        <translation>Systemprompts exportieren</translation>
    </message>
    <message>
        <source>JSON Files (*.json)</source>
        <translation>JSON-Dateien (*.json)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>Schreiben nicht möglich in:
%1</translation>
    </message>
    <message>
        <source>Exported to: %1</source>
        <translation>Exportiert nach: %1</translation>
    </message>
    <message>
        <source>Import System Prompts</source>
        <translation>Systemprompts importieren</translation>
    </message>
    <message>
        <source>Imported from: %1</source>
        <translation>Importiert aus: %1</translation>
    </message>
    <message>
        <source>Could not load the JSON file. Make sure it has:
- Valid JSON syntax
- &quot;version&quot;: 1
- &quot;prompts&quot; object with prompt keys</source>
        <translation>Die JSON-Datei konnte nicht geladen werden. Sie muss enthalten:
- Gültige JSON-Syntax
- &quot;version&quot;: 1
- Ein Objekt &quot;prompts&quot; mit Prompt-Schlüsseln</translation>
    </message>
    <message>
        <source>All prompts must be non-empty. Use &apos;Load Default&apos; to restore a default prompt.</source>
        <extracomment>&apos;Load Default&apos; is the button of this dialog</extracomment>
        <translation>Alle Prompts müssen einen Inhalt haben. Mit „Standard laden“ stellst du einen Standard-Prompt wieder her.</translation>
    </message>
    <message>
        <source>Could not write to:
%1

Check file permissions.</source>
        <translation>Schreiben nicht möglich in:
%1

Prüfe die Dateiberechtigungen.</translation>
    </message>
</context>
<context>
    <name>TempoConversionDialog</name>
    <message>
        <source>Convert Tempo (Preserve Duration)</source>
        <translation>Tempo umrechnen (Dauer beibehalten)</translation>
    </message>
    <message>
        <source>Source BPM (detected):</source>
        <translation>Quell-BPM (erkannt):</translation>
    </message>
    <message>
        <source>Target BPM:</source>
        <translation>Ziel-BPM:</translation>
    </message>
    <message>
        <source>Whole project</source>
        <translation>Ganzes Projekt</translation>
    </message>
    <message>
        <source>Selected tracks</source>
        <translation>Ausgewählte Spuren</translation>
    </message>
    <message>
        <source>Selected channels</source>
        <translation>Ausgewählte Kanäle</translation>
    </message>
    <message>
        <source>Selected events</source>
        <translation>Ausgewählte Ereignisse</translation>
    </message>
    <message>
        <source>Open this dialog from a track, channel or selection context menu to use this scope.</source>
        <translation>Öffne diesen Dialog über das Kontextmenü einer Spur, eines Kanals oder einer Auswahl, um diesen Bereich zu nutzen.</translation>
    </message>
    <message>
        <source>Apply to:</source>
        <translation>Anwenden auf:</translation>
    </message>
    <message>
        <source>Pre-filled tracks: %1</source>
        <translation>Vorbelegte Spuren: %1</translation>
    </message>
    <message>
        <source>Pre-filled channels: %1</source>
        <translation>Vorbelegte Kanäle: %1</translation>
    </message>
    <message>
        <source>Tempo map handling</source>
        <translation>Umgang mit der Tempokarte</translation>
    </message>
    <message>
        <source>Replace with single fixed tempo at tick 0</source>
        <translation>Durch ein einziges festes Tempo bei Tick 0 ersetzen</translation>
    </message>
    <message>
        <source>Scale existing tempo map (preserve curves)</source>
        <translation>Vorhandene Tempokarte skalieren (Kurven erhalten)</translation>
    </message>
    <message>
        <source>Scale events only (leave tempo map untouched)</source>
        <translation>Nur Ereignisse skalieren (Tempokarte unverändert lassen)</translation>
    </message>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope.</source>
        <translation>Die Tempokarte wird gemeinsam genutzt: Sie bei einem Teilbereich zu ändern, würde alles außerhalb des Bereichs zeitlich verschieben.</translation>
    </message>
    <message>
        <source>(preview)</source>
        <translation>(Vorschau)</translation>
    </message>
    <message>
        <source>Convert</source>
        <translation>Umrechnen</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Fehler: %1</translation>
    </message>
    <message>
        <source>
Tempo events: −%1 / +%2</source>
        <translation>
Tempoereignisse: −%1 / +%2</translation>
    </message>
    <message numerus="yes">
        <source>Pre-filled with %n selected event(s).</source>
        <translation>
            <numerusform>Mit %n ausgewähltem Ereignis vorbelegt.</numerusform>
            <numerusform>Mit %n ausgewählten Ereignissen vorbelegt.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Scale: %1× — %n event(s) affected
Duration: %2 → %3</source>
        <translation>
            <numerusform>Skalierung: %1× — %n Ereignis betroffen
Dauer: %2 → %3</numerusform>
            <numerusform>Skalierung: %1× — %n Ereignisse betroffen
Dauer: %2 → %3</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoConversionService</name>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope. Use &quot;%1&quot; for partial scopes.</source>
        <translation>Die Tempokarte wird gemeinsam genutzt: Sie bei einem Teilbereich zu ändern, würde alles außerhalb des Bereichs zeitlich verschieben. Verwende für Teilbereiche „%1“.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>Source and target BPM must be &gt; 0.</source>
        <translation>Quell- und Ziel-BPM müssen größer als 0 sein.</translation>
    </message>
    <message>
        <source>Source and target BPM must be between 1 and 999.</source>
        <translation>Quell- und Ziel-BPM müssen zwischen 1 und 999 liegen.</translation>
    </message>
    <message>
        <source>Source and target BPM are identical — nothing to convert.</source>
        <translation>Quell- und Ziel-BPM sind gleich — es gibt nichts umzurechnen.</translation>
    </message>
    <message>
        <source>The scaled tick positions would leave the representable range. Use a smaller target BPM.</source>
        <translation>Die skalierten Tick-Positionen würden den darstellbaren Bereich verlassen. Wähle ein kleineres Ziel-BPM.</translation>
    </message>
    <message>
        <source>The tempo map stores whole BPM values: converting to %1 BPM instead of %2.</source>
        <translation>Die Tempokarte speichert ganze BPM-Werte: Es wird auf %1 BPM statt auf %2 umgerechnet.</translation>
    </message>
    <message>
        <source>Convert tempo (preserve duration): %1 → %2 BPM</source>
        <translation>Tempo umrechnen (Dauer beibehalten): %1 → %2 BPM</translation>
    </message>
    <message numerus="yes">
        <source>%n tempo event(s) would scale beyond the 1-999 BPM range and are clamped, so those passages do NOT keep their duration.</source>
        <translation>
            <numerusform>%n Tempoereignis würde über den Bereich von 1-999 BPM hinaus skaliert und wird begrenzt, sodass diese Passage ihre Dauer NICHT behält.</numerusform>
            <numerusform>%n Tempoereignisse würden über den Bereich von 1-999 BPM hinaus skaliert und werden begrenzt, sodass diese Passagen ihre Dauer NICHT behalten.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoDialog</name>
    <message>
        <source>Edit Tempo</source>
        <translation>Tempo bearbeiten</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Tempo&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Tempo bearbeiten&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Smooth Transition</source>
        <translation>Sanfter Übergang</translation>
    </message>
    <message>
        <source>Beats (Quarters) per Minute:</source>
        <translation>Schläge (Viertel) pro Minute:</translation>
    </message>
    <message>
        <source>Starting From:</source>
        <translation>Beginnend ab:</translation>
    </message>
    <message>
        <source>New Tempo:</source>
        <translation>Neues Tempo:</translation>
    </message>
    <message>
        <source>Curve:</source>
        <translation>Kurve:</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>Linear</translation>
    </message>
    <message>
        <source>Ease-in (gentle start)</source>
        <translation>Ease-in (sanfter Start)</translation>
    </message>
    <message>
        <source>Ease-out (gentle end)</source>
        <translation>Ease-out (sanftes Ende)</translation>
    </message>
    <message>
        <source>S-curve (gentle start and end)</source>
        <translation>S-Kurve (sanfter Start und sanftes Ende)</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Übernehmen</translation>
    </message>
</context>
<context>
    <name>TempoMapThinner</name>
    <message>
        <source>No file loaded.</source>
        <translation>Keine Datei geladen.</translation>
    </message>
    <message>
        <source>This file has no tempo channel.</source>
        <translation>Diese Datei hat keinen Tempokanal.</translation>
    </message>
    <message numerus="yes">
        <source>Thin tempo map: %1 -&gt; %2 event(s)</source>
        <translation>
            <numerusform>Tempokarte ausgedünnt: %1 -&gt; %2 Ereignis</numerusform>
            <numerusform>Tempokarte ausgedünnt: %1 -&gt; %2 Ereignisse</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TentativePlacement</name>
    <message>
        <source>%1 - taken back</source>
        <translation>%1 - zurückgenommen</translation>
    </message>
</context>
<context>
    <name>Terminal</name>
    <message>
        <source>Started process</source>
        <translation>Prozess gestartet</translation>
    </message>
    <message>
        <source>Trying to set Input Port to %1</source>
        <translation>Versuche, den Eingangsport auf %1 zu setzen</translation>
    </message>
    <message>
        <source>Found port %1</source>
        <translation>Port %1 gefunden</translation>
    </message>
    <message>
        <source>Trying to set Output Port to %1</source>
        <translation>Versuche, den Ausgangsport auf %1 zu setzen</translation>
    </message>
    <message>
        <source>Giving up: MIDI port not found</source>
        <translation>Abbruch: MIDI-Port nicht gefunden</translation>
    </message>
</context>
<context>
    <name>TextEvent</name>
    <message>
        <source>General text</source>
        <translation>Allgemeiner Text</translation>
    </message>
    <message>
        <source>Copyright</source>
        <translation>Copyright</translation>
    </message>
    <message>
        <source>Trackname</source>
        <translation>Spurname</translation>
    </message>
    <message>
        <source>Instrument name</source>
        <translation>Instrumentenname</translation>
    </message>
    <message>
        <source>Lyric</source>
        <translation>Liedtext</translation>
    </message>
    <message>
        <source>Marker</source>
        <translation>Marker</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>Kommentar</translation>
    </message>
</context>
<context>
    <name>TimeDisplay</name>
    <message>
        <source>POS</source>
        <extracomment>time display tag, at most 3-4 letters: the playback position</extracomment>
        <translation>POS</translation>
    </message>
    <message>
        <source>LEN</source>
        <extracomment>time display tag, at most 3-4 letters: the length of the song</extracomment>
        <translation>LÄNG</translation>
    </message>
    <message>
        <source>REM</source>
        <extracomment>time display tag, at most 3-4 letters: the time remaining</extracomment>
        <translation>REST</translation>
    </message>
    <message>
        <source>BPM</source>
        <extracomment>time display tag, at most 3-4 letters: beats per minute</extracomment>
        <translation>BPM</translation>
    </message>
    <message>
        <source>BAR</source>
        <extracomment>time display tag, at most 3-4 letters: the bar (measure) and beat</extracomment>
        <translation>TAKT</translation>
    </message>
</context>
<context>
    <name>TimeDisplayWidget</name>
    <message>
        <source>Cursor / playback time.
Left-click: cycle readout (position, length, remaining, BPM, bar).
Right-click: cycle colour theme.</source>
        <translation>Cursor-/Wiedergabezeit.
Linksklick: Anzeige wechseln (Position, Länge, Restzeit, BPM, Takt).
Rechtsklick: Farbschema wechseln.</translation>
    </message>
</context>
<context>
    <name>TimeSignatureDialog</name>
    <message>
        <source>Change Meter</source>
        <translation>Taktart ändern</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Time Signature&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Taktart bearbeiten&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Number of Beats:</source>
        <translation>Anzahl Schläge:</translation>
    </message>
    <message>
        <source>Beat Type:</source>
        <translation>Schlagwert:</translation>
    </message>
    <message>
        <source>Use new Time Signature...</source>
        <translation>Neue Taktart verwenden...</translation>
    </message>
    <message>
        <source>... Until End of Song</source>
        <translation>... bis zum Ende des Songs</translation>
    </message>
    <message>
        <source>... Until Next Time Signature</source>
        <translation>... bis zur nächsten Taktart</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Übernehmen</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Fehler</translation>
    </message>
    <message>
        <source>Cannot read input field for number of beats.</source>
        <translation>Das Eingabefeld für die Anzahl der Schläge kann nicht gelesen werden.</translation>
    </message>
    <message>
        <source>The next Time Signature Event would not be on Downbeat.</source>
        <translation>Das nächste Taktart-Ereignis läge nicht auf einem Taktanfang.</translation>
    </message>
    <message>
        <source>Change Time Signature</source>
        <translation>Taktart ändern</translation>
    </message>
</context>
<context>
    <name>ToolDefinitions</name>
    <message>
        <source>%1: Delete colliding notes</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client)</extracomment>
        <translation>%1: Kollidierende Noten löschen</translation>
    </message>
    <message>
        <source>%1: Agent setup channel pattern</source>
        <translation>%1: Agent richtet Kanalmuster ein</translation>
    </message>
    <message>
        <source>%1: Agent transpose notes - %2 semitones</source>
        <translation>%1: Agent transponiert Noten - %2 Halbtöne</translation>
    </message>
    <message>
        <source>%1: Agent split chords to tracks - Track %2</source>
        <translation>%1: Agent teilt Akkorde auf Spuren auf - Spur %2</translation>
    </message>
    <message>
        <source>%1: Agent copy notes to track - Track %2 to Track %3</source>
        <translation>%1: Agent kopiert Noten auf eine Spur - Spur %2 auf Spur %3</translation>
    </message>
</context>
<context>
    <name>ToolNames</name>
    <message>
        <source>Standard Tool</source>
        <translation>Standardwerkzeug</translation>
    </message>
    <message>
        <source>Create new Events</source>
        <translation>Neue Ereignisse erstellen</translation>
    </message>
    <message>
        <source>Eraser (remove Events)</source>
        <translation>Radierer (Ereignisse entfernen)</translation>
    </message>
    <message>
        <source>Select single Events</source>
        <translation>Einzelne Ereignisse auswählen</translation>
    </message>
    <message>
        <source>Select Events (Box)</source>
        <translation>Ereignisse auswählen (Rahmen)</translation>
    </message>
    <message>
        <source>Select all Events on the left side</source>
        <translation>Alle Ereignisse auf der linken Seite auswählen</translation>
    </message>
    <message>
        <source>Select all Events on the right side</source>
        <translation>Alle Ereignisse auf der rechten Seite auswählen</translation>
    </message>
    <message>
        <source>Move Events (all directions)</source>
        <translation>Ereignisse verschieben (alle Richtungen)</translation>
    </message>
    <message>
        <source>Move Events (up and down)</source>
        <translation>Ereignisse verschieben (auf und ab)</translation>
    </message>
    <message>
        <source>Move Events (left and right)</source>
        <translation>Ereignisse verschieben (links und rechts)</translation>
    </message>
    <message>
        <source>Change the duration of the selected event</source>
        <translation>Die Dauer des ausgewählten Ereignisses ändern</translation>
    </message>
    <message>
        <source>Insert or delete measures</source>
        <translation>Takte einfügen oder löschen</translation>
    </message>
    <message>
        <source>Edit time signatures</source>
        <translation>Taktarten bearbeiten</translation>
    </message>
    <message>
        <source>Edit tempo</source>
        <translation>Tempo bearbeiten</translation>
    </message>
    <message>
        <source>Glue notes</source>
        <translation>Noten verbinden</translation>
    </message>
    <message>
        <source>Split notes</source>
        <translation>Noten teilen</translation>
    </message>
    <message>
        <source>Delete overlapping notes</source>
        <translation>Überlappende Noten löschen</translation>
    </message>
    <message>
        <source>Strummer</source>
        <extracomment>the tool that spreads the notes of a chord like a strum on a guitar</extracomment>
        <translation>Strummer</translation>
    </message>
</context>
<context>
    <name>TrackListItem</name>
    <message>
        <source>New Track</source>
        <translation>Neue Spur</translation>
    </message>
    <message>
        <source>Track visible</source>
        <translation>Spur sichtbar</translation>
    </message>
    <message>
        <source>Track audible</source>
        <translation>Spur hörbar</translation>
    </message>
    <message>
        <source>Rename track</source>
        <translation>Spur umbenennen</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Spur entfernen</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Spur ausblenden</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Spur einblenden</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Spur stummschalten</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Spur %1</translation>
    </message>
</context>
<context>
    <name>TrackListWidget</name>
    <message>
        <source>Reorder tracks</source>
        <translation>Spuren neu anordnen</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Spur klonen</translation>
    </message>
    <message>
        <source>Merge Track Into</source>
        <translation>Spur zusammenführen in</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Spur %1: %2</translation>
    </message>
    <message>
        <source>Move Track</source>
        <translation>Spur verschieben</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Nach oben</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Nach unten</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Spur quantisieren</translation>
    </message>
    <message>
        <source>Transpose Track</source>
        <translation>Spur transponieren</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transponieren...</translation>
    </message>
    <message>
        <source>Octave Up</source>
        <translation>Oktave höher</translation>
    </message>
    <message>
        <source>Octave Down</source>
        <translation>Oktave tiefer</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Akkorde auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Kanäle auf Spuren aufteilen</translation>
    </message>
    <message>
        <source>Select All Events</source>
        <translation>Alle Ereignisse auswählen</translation>
    </message>
    <message>
        <source>Move Events to Channel</source>
        <translation>Ereignisse in Kanal verschieben</translation>
    </message>
    <message>
        <source>Channel %1 (Drums)</source>
        <translation>Kanal %1 (Schlagzeug)</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Kanal %1</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Ereignisse entfernen</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Tempo umrechnen, Dauer beibehalten...</translation>
    </message>
</context>
<context>
    <name>TranscribeCheck</name>
    <message>
        <source>No document is open.</source>
        <translation>Es ist kein Dokument geöffnet.</translation>
    </message>
    <message>
        <source>There is no reading of the recording to compare with.</source>
        <translation>Es gibt keinen Durchgang der Aufnahme, mit dem verglichen werden könnte.</translation>
    </message>
    <message>
        <source>The document has no notes.</source>
        <translation>Das Dokument hat keine Noten.</translation>
    </message>
    <message>
        <source>%1: Check against the recording - %2 removed, %3 added</source>
        <translation>%1: Vergleich mit der Aufnahme - %2 entfernt, %3 hinzugefügt</translation>
    </message>
    <message>
        <source>Nothing was changed: the document has no marker of its shift against the recording, and the shift that fits best (%1 s) fits hardly better than another one - music that repeats every beat or bar does that.</source>
        <translation>Nichts wurde geändert: Das Dokument hat keine Markierung für seine Verschiebung gegenüber der Aufnahme, und die am besten passende Verschiebung (%1 s) passt kaum besser als eine andere - Musik, die sich in jedem Schlag oder Takt wiederholt, bewirkt das.</translation>
    </message>
    <message>
        <source>Nothing was changed: none of the document&apos;s notes is of an instrument every reading could write, so nothing tells whether it lines up with the recording.</source>
        <translation>Nichts wurde geändert: Keine Note des Dokuments gehört zu einem Instrument, das jeder Durchgang hätte schreiben können, daher lässt sich nicht sagen, ob es zur Aufnahme passt.</translation>
    </message>
    <message numerus="yes">
        <source>Nothing was changed: %1 of this document&apos;s %n note(s) are in no reading, so it is not a transcription of this recording as it stands (the wrong document, or it does not line up).</source>
        <translation>
            <numerusform>Nichts wurde geändert: %1 der %n Note dieses Dokuments ist in keinem Durchgang enthalten, daher ist es in dieser Form keine Transkription dieser Aufnahme (falsches Dokument, oder es ist zeitlich nicht ausgerichtet).</numerusform>
            <numerusform>Nichts wurde geändert: %1 der %n Noten dieses Dokuments sind in keinem Durchgang enthalten, daher ist es in dieser Form keine Transkription dieser Aufnahme (falsches Dokument, oder es ist zeitlich nicht ausgerichtet).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeCheckDialog</name>
    <message>
        <source>Check Against the Recording</source>
        <translation>Mit der Aufnahme vergleichen</translation>
    </message>
    <message>
        <source>The recording the document is checked against. Empty: the one transcribed or checked last.</source>
        <translation>Die Aufnahme, gegen die das Dokument geprüft wird. Leer: die zuletzt transkribierte oder geprüfte.</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Durchsuchen...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Aufnahme:</translation>
    </message>
    <message>
        <source>How often the model reads the recording, cut at other places each time. Readings that exist from this session are used again; each new one takes as long as a transcription. One reading misses about half of the notes.</source>
        <translation>Wie oft das Modell die Aufnahme liest, jedes Mal an anderen Stellen geschnitten. Durchgänge aus dieser Sitzung werden wiederverwendet; jeder neue dauert so lange wie eine Transkription. Ein Durchgang verpasst etwa die Hälfte der Noten.</translation>
    </message>
    <message>
        <source>Readings:</source>
        <translation>Durchgänge:</translation>
    </message>
    <message>
        <source>start</source>
        <extracomment>the &quot;from&quot; measure field at its lowest value: from the start of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>Anfang</translation>
    </message>
    <message>
        <source>end</source>
        <extracomment>the &quot;to&quot; measure field at its lowest value: up to the end of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>Ende</translation>
    </message>
    <message>
        <source>Measures</source>
        <translation>Takte</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>between the two measure fields: &quot;Measures 3 to 8&quot;</extracomment>
        <translation>bis</translation>
    </message>
    <message>
        <source>Scope:</source>
        <translation>Bereich:</translation>
    </message>
    <message>
        <source>Track:</source>
        <translation>Spur:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far a note&apos;s start may be from where a reading heard it. A transcription snapped to the grid here gets the extra room by itself.</source>
        <translation>Wie weit der Anfang einer Note von der Stelle entfernt sein darf, an der ein Durchgang sie gehört hat. Eine hier am Raster eingerastete Transkription bekommt den zusätzlichen Spielraum automatisch.</translation>
    </message>
    <message>
        <source>Tolerance:</source>
        <translation>Toleranz:</translation>
    </message>
    <message>
        <source>A note counts in any octave (for arrangements that moved parts)</source>
        <translation>Eine Note zählt in jeder Oktave (für Arrangements, die Stimmen verschoben haben)</translation>
    </message>
    <message>
        <source>The document is later than the recording by</source>
        <translation>Das Dokument liegt später als die Aufnahme, und zwar um</translation>
    </message>
    <message>
        <source>Off: the shift a transcription made here notes in its file, or else the one that fits the notes best.</source>
        <translation>Aus: die Verschiebung, die eine hier erstellte Transkription in ihrer Datei vermerkt, sonst die, die am besten zu den Noten passt.</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Clean up (one undo step)</source>
        <translation>Aufräumen (ein Rückgängig-Schritt)</translation>
    </message>
    <message>
        <source>Remove the notes in scope that fewer readings have than</source>
        <translation>Die Noten im Bereich entfernen, die weniger Durchgänge haben als</translation>
    </message>
    <message>
        <source>1 = the notes no reading has</source>
        <translation>1 = die Noten, die kein Durchgang hat</translation>
    </message>
    <message>
        <source>Add the missing notes in scope that at least this many readings heard:</source>
        <translation>Die fehlenden Noten im Bereich hinzufügen, die mindestens so viele Durchgänge gehört haben:</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Prüfen</translation>
    </message>
    <message>
        <source>Cancel Listening</source>
        <translation>Zuhören abbrechen</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>Das Anhören der Aufnahme wurde abgebrochen.</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Das Dokument wurde geschlossen.</translation>
    </message>
    <message>
        <source>Every track</source>
        <translation>Jede Spur</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1: %2</translation>
    </message>
    <message>
        <source>Recording to Check Against</source>
        <translation>Aufnahme, mit der verglichen wird</translation>
    </message>
    <message>
        <source>Document: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Dokument: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;The document was closed.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Das Dokument wurde geschlossen.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Check and Clean Up</source>
        <translation>Prüfen und aufräumen</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>Die Datei „%1“ existiert nicht.</translation>
    </message>
    <message>
        <source>The scope ends before it starts.</source>
        <translation>Der Bereich endet, bevor er beginnt.</translation>
    </message>
    <message>
        <source>Checking...</source>
        <translation>Wird geprüft...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Done - the clean-up is one undo step (Edit &gt; Undo). The numbers describe the document before it.</source>
        <translation>Fertig - das Aufräumen ist ein Rückgängig-Schritt (Bearbeiten &gt; Rückgängig). Die Zahlen beschreiben das Dokument davor.</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Fertig.</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) removed</source>
        <translation>
            <numerusform>%n Note entfernt</numerusform>
            <numerusform>%n Noten entfernt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) added</source>
        <translation>
            <numerusform>%n Note hinzugefügt</numerusform>
            <numerusform>%n Noten hinzugefügt</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: no track plays their instrument.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n fehlende Note wurde nicht hinzugefügt: Keine Spur spielt ihr Instrument.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n fehlende Noten wurden nicht hinzugefügt: Keine Spur spielt ihr Instrument.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: a note of that pitch already starts there.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n fehlende Note wurde nicht hinzugefügt: Dort beginnt bereits eine Note dieser Tonhöhe.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n fehlende Noten wurden nicht hinzugefügt: Dort beginnt bereits eine Note dieser Tonhöhe.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n held note(s) now end where an added note of the same pitch starts.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n gehaltene Note endet jetzt dort, wo eine hinzugefügte Note gleicher Tonhöhe beginnt.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n gehaltene Noten enden jetzt dort, wo eine hinzugefügte Note gleicher Tonhöhe beginnt.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>Notes in scope: %1 - heard by every reading: %2 - by none: %3</source>
        <translation>Noten im Bereich: %1 - von jedem Durchgang gehört: %2 - von keinem: %3</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) not judged: some readings were limited to %1 and could not write their instrument.</source>
        <translation>
            <numerusform>%n Note nicht beurteilt: Einige Durchgänge waren auf %1 beschränkt und konnten ihr Instrument nicht schreiben.</numerusform>
            <numerusform>%n Noten nicht beurteilt: Einige Durchgänge waren auf %1 beschränkt und konnten ihr Instrument nicht schreiben.</numerusform>
        </translation>
    </message>
    <message>
        <source>Missing (heard, not written): %1</source>
        <translation>Fehlend (gehört, nicht geschrieben): %1</translation>
    </message>
    <message>
        <source>The document&apos;s shift against the recording is unclear: no shift was used. Give it above if you know it.</source>
        <translation>Die Verschiebung des Dokuments gegenüber der Aufnahme ist unklar: Es wurde keine Verschiebung verwendet. Gib sie oben an, wenn du sie kennst.</translation>
    </message>
    <message>
        <source>The document is %1 s later than the recording (%2).</source>
        <translation>Das Dokument liegt %1 s später als die Aufnahme (%2).</translation>
    </message>
    <message>
        <source>A snapped transcription: notes on the grid are compared with extra room.</source>
        <translation>Eine eingerastete Transkription: Noten auf dem Raster werden mit zusätzlichem Spielraum verglichen.</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Per track&lt;/b&gt; (notes / heard by none / heard by all)&lt;br&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Pro Spur&lt;/b&gt; (Noten / von keinem gehört / von allen gehört)&lt;br&gt;</translation>
    </message>
    <message>
        <source>%1 %2: %3 / %4 / %5</source>
        <translation>%1 %2: %3 / %4 / %5</translation>
    </message>
    <message>
        <source>%1 (%2 unheard, %3 missing)</source>
        <translation>%1 (%2 ungehört, %3 fehlen)</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Measures that fit worst:&lt;/b&gt; %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Takte, die am schlechtesten passen:&lt;/b&gt; %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>drum %1</source>
        <translation>Schlagzeug %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;One reading only misses about half of what is played: &quot;no reading has it&quot; means little.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Ein einzelner Durchgang verpasst etwa die Hälfte dessen, was gespielt wird: „Kein Durchgang hat sie“ sagt wenig.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;A note no reading has is probably not in the recording - but a reading misses notes too: keep one that the harmony, the rhythm or a repeat of the passage asks for.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Eine Note, die kein Durchgang hat, ist wahrscheinlich nicht in der Aufnahme - aber auch ein Durchgang verpasst Noten: Behalte eine, die die Harmonie, der Rhythmus oder eine Wiederholung der Passage verlangt.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>argument</source>
        <extracomment>where the shift of the document came from: given in the dialog (or by the AI)</extracomment>
        <translation>Angabe</translation>
    </message>
    <message>
        <source>the file&apos;s marker</source>
        <extracomment>where the shift of the document came from: a marker stored in the MIDI file</extracomment>
        <translation>Marker der Datei</translation>
    </message>
    <message>
        <source>estimated from the notes</source>
        <extracomment>where the shift of the document came from</extracomment>
        <translation>aus den Noten geschätzt</translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(unbenannt)</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>Programm %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s), used again.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; geprüft gegen &lt;b&gt;%2&lt;/b&gt; - %n Durchgang, wiederverwendet.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; geprüft gegen &lt;b&gt;%2&lt;/b&gt; - %n Durchgänge, wiederverwendet.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s).&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; geprüft gegen &lt;b&gt;%2&lt;/b&gt; - %n Durchgang.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; geprüft gegen &lt;b&gt;%2&lt;/b&gt; - %n Durchgänge.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>%1; %2</source>
        <comment>notes in a list: the ones so far, the next one</comment>
        <translation>%1; %2</translation>
    </message>
    <message>
        <source>measure %1, %2 (track %3)</source>
        <translation>Takt %1, %2 (Spur %3)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Noten, die kein Durchgang hat&lt;/b&gt; (die ersten): %1 - und %n weitere&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Noten, die kein Durchgang hat&lt;/b&gt; (die ersten): %1 - und %n weitere&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Noten, die kein Durchgang hat&lt;/b&gt; (die ersten): %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>measure %1, %2 (%3, heard by %4)</source>
        <translation>Takt %1, %2 (%3, von %4 gehört)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Fehlende Noten&lt;/b&gt; (zuerst die mit den meisten Durchgängen): %1 - und %n weitere&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Fehlende Noten&lt;/b&gt; (zuerst die mit den meisten Durchgängen): %1 - und %n weitere&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Fehlende Noten&lt;/b&gt; (zuerst die mit den meisten Durchgängen): %1&lt;/p&gt;</translation>
    </message>
</context>
<context>
    <name>TranscribeService</name>
    <message>
        <source>Audio files (%1);;All files (*)</source>
        <translation>Audiodateien (%1);;Alle Dateien (*)</translation>
    </message>
    <message>
        <source>The file&apos;s name does not say which audio format it is - this installation reads %1.</source>
        <translation>Der Dateiname verrät nicht, welches Audioformat die Datei hat - diese Installation liest %1.</translation>
    </message>
    <message>
        <source>.%1 is not an audio format this installation reads - it reads %2.</source>
        <translation>.%1 ist kein Audioformat, das diese Installation liest - sie liest %2.</translation>
    </message>
    <message>
        <source>A transcription is already running.</source>
        <translation>Es läuft bereits eine Transkription.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Diese Version enthält keine ONNX Runtime - die Transkription ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>No transcription model is installed - add a folder with a MuScriptor export with &quot;Models...&quot;.</source>
        <translation>Es ist kein Transkriptionsmodell installiert - füge mit „Modelle...“ einen Ordner mit einem MuScriptor-Export hinzu.</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>Die Datei „%1“ existiert nicht.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>Die abgebrochene Transkription beendet noch ihren letzten Schritt - versuche es gleich noch einmal.</translation>
    </message>
    <message>
        <source>Qt Multimedia has no audio decoder in this installation.</source>
        <translation>Qt Multimedia hat in dieser Installation keinen Audiodecoder.</translation>
    </message>
    <message>
        <source>The audio file could not be read: %1</source>
        <translation>Die Audiodatei konnte nicht gelesen werden: %1</translation>
    </message>
    <message>
        <source>A cover picture inside the file can be the reason: save the recording without it, or convert it to WAV.</source>
        <translation>Ein Titelbild in der Datei kann die Ursache sein: Speichere die Aufnahme ohne Titelbild oder wandle sie in WAV um.</translation>
    </message>
    <message>
        <source>Reading %1...</source>
        <translation>%1 wird gelesen...</translation>
    </message>
    <message>
        <source>The recording&apos;s sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the file may be damaged.</source>
        <translation>Die Abtastrate der Aufnahme von %1 Hz ist für eine Aufnahme nicht plausibel (%2 bis %3 Hz) - die Datei ist möglicherweise beschädigt.</translation>
    </message>
    <message>
        <source>Not enough memory for this recording.</source>
        <translation>Nicht genug Arbeitsspeicher für diese Aufnahme.</translation>
    </message>
    <message>
        <source>Reading %1... %2 %</source>
        <translation>%1 wird gelesen... %2 %</translation>
    </message>
    <message>
        <source>bar %1 (at %2:%3) in %4/4</source>
        <translation>Takt %1 (bei %2:%3) in %4/4</translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the bar lines follow them: %1.</source>
        <translation>
            <numerusform>%n Takt hat eine andere Länge bekommen, weil die Taktanfänge dort auf einen anderen Schlag des Takts gerückt sind und die Taktstriche ihnen folgen: %1.</numerusform>
            <numerusform>%n Takte haben eine andere Länge bekommen, weil die Taktanfänge dort auf einen anderen Schlag des Takts gerückt sind und die Taktstriche ihnen folgen: %1.</numerusform>
        </translation>
    </message>
    <message>
        <source>The file holds no audio that could be read.</source>
        <translation>Die Datei enthält kein lesbares Audio.</translation>
    </message>
    <message>
        <source>%1:%2 min</source>
        <translation>%1:%2 min</translation>
    </message>
    <message>
        <source>Preparing %1 of audio...</source>
        <translation>Audio von %1 wird vorbereitet...</translation>
    </message>
    <message>
        <source>Preparing %1 of audio... %2 %</source>
        <translation>Audio von %1 wird vorbereitet... %2 %</translation>
    </message>
    <message>
        <source>No beat tracker is installed (download it with &quot;Models...&quot;) - written at %1 BPM in the recording&apos;s own time.</source>
        <translation>Es ist kein Beat-Tracker installiert (lade ihn mit „Modelle...“ herunter) - geschrieben mit %1 BPM in der Eigenzeit der Aufnahme.</translation>
    </message>
    <message>
        <source>Finding the beat...</source>
        <translation>Schlag wird gesucht...</translation>
    </message>
    <message>
        <source>%1 Written at %2 BPM in the recording&apos;s own time.</source>
        <translation>%1 Geschrieben mit %2 BPM in der Eigenzeit der Aufnahme.</translation>
    </message>
    <message>
        <source>No beat was found.</source>
        <translation>Es wurde kein Schlag gefunden.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Das Modell wird geladen...</translation>
    </message>
    <message>
        <source>on the graphics card</source>
        <translation>auf der Grafikkarte</translation>
    </message>
    <message>
        <source>on the processor</source>
        <translation>auf dem Prozessor</translation>
    </message>
    <message>
        <source>The model found no notes in this recording.</source>
        <translation>Das Modell hat in dieser Aufnahme keine Noten gefunden.</translation>
    </message>
    <message>
        <source>The transcription failed: %1</source>
        <translation>Die Transkription ist fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>The transcription failed.</source>
        <translation>Die Transkription ist fehlgeschlagen.</translation>
    </message>
    <message numerus="yes">
        <source>The recording is longer than %n minute(s).</source>
        <translation>
            <numerusform>Die Aufnahme ist länger als %n Minute.</numerusform>
            <numerusform>Die Aufnahme ist länger als %n Minuten.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Transcribing %1: %2 of %3 s, %n note(s)</source>
        <translation>
            <numerusform>Transkription %1: %2 von %3 s, %n Note</numerusform>
            <numerusform>Transkription %1: %2 von %3 s, %n Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)</source>
        <translation>
            <numerusform>Durchgang %1 von %2 - Transkription %3: %4 von %5 s, %n Note</numerusform>
            <numerusform>Durchgang %1 von %2 - Transkription %3: %4 von %5 s, %n Noten</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 and %n more</source>
        <comment>bars in a list: the listed ones, how many are not listed</comment>
        <translation>
            <numerusform>%1 und %n weiterer</numerusform>
            <numerusform>%1 und %n weitere</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeTools</name>
    <message>
        <source>No recording was transcribed or compared in this session yet: choose the recording to compare with.</source>
        <translation>In dieser Sitzung wurde noch keine Aufnahme transkribiert oder verglichen: Wähle die Aufnahme, mit der verglichen werden soll.</translation>
    </message>
    <message>
        <source>The document was closed meanwhile.</source>
        <translation>Das Dokument wurde inzwischen geschlossen.</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>Das Anhören der Aufnahme wurde abgebrochen.</translation>
    </message>
</context>
<context>
    <name>TranscribeWidget</name>
    <message>
        <source>Cancelled.</source>
        <translation>Abgebrochen.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with the MuScriptor model, on this PC. The result opens as a new tab, one track per instrument.</source>
        <translation>Wandelt eine Aufnahme mit dem MuScriptor-Modell auf diesem PC in MIDI um. Das Ergebnis öffnet sich als neuer Tab, eine Spur pro Instrument.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC (it was built without ONNX Runtime): transcription is not available.</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen (sie wurde ohne ONNX Runtime gebaut): Die Transkription ist nicht verfügbar.</translation>
    </message>
    <message>
        <source>An audio file - or drop one here</source>
        <translation>Eine Audiodatei - oder hier ablegen</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Durchsuchen...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Aufnahme:</translation>
    </message>
    <message>
        <source>None installed yet - see &quot;Models...&quot;</source>
        <translation>Noch nichts installiert - siehe „Modelle...“</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelle...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download MuScriptor and the beat tracker, or add the folder of an export of your own</source>
        <translation>Modelle, die im Editor laufen: MuScriptor und den Beat-Tracker herunterladen oder den Ordner eines eigenen Exports hinzufügen</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modell:</translation>
    </message>
    <message>
        <source>No transcription model is installed yet. &lt;a href=&quot;setup&quot;&gt;Set it up for me&lt;/a&gt; downloads what a transcription needs: &quot;MuScriptor medium&quot; (about 600 MB; or the lighter &quot;MuScriptor small&quot;) and, for tempo and bars, &quot;Beat This!&quot; (80 MB). &quot;Models...&quot; shows every model, or adds the folder of an export of your own.</source>
        <translation>Es ist noch kein Transkriptionsmodell installiert. &lt;a href=&quot;setup&quot;&gt;Für mich einrichten&lt;/a&gt; lädt herunter, was eine Transkription braucht: „MuScriptor medium“ (etwa 600 MB; oder das leichtere „MuScriptor small“) und, für Tempo und Takte, „Beat This!“ (80 MB). „Modelle...“ zeigt alle Modelle oder fügt den Ordner eines eigenen Exports hinzu.</translation>
    </message>
    <message>
        <source>Tempo and bars</source>
        <translation>Tempo und Takte</translation>
    </message>
    <message>
        <source>Detect tempo, bars and time signature</source>
        <translation>Tempo, Takte und Taktart erkennen</translation>
    </message>
    <message>
        <source>A beat tracker listens for the beats: the file gets the song&apos;s tempo (a tempo map when the band speeds up or slows down), a time signature, and bar lines on the downbeats. For that the music is delayed by a part of a bar, and the notes are moved onto the beats by the few milliseconds they lag. Where the downbeats move to another beat of the bar later in the song, one bar gets another length so that the bar lines stay on them - the summary names these bars.</source>
        <translation>Ein Beat-Tracker hört die Schläge heraus: Die Datei erhält das Tempo des Songs (eine Tempokarte, wenn die Band schneller oder langsamer wird), eine Taktart und Taktstriche auf den Taktanfängen. Dafür wird die Musik um einen Teil eines Takts verschoben, und die Noten werden um die wenigen Millisekunden, die sie hinterherhängen, auf die Schläge gerückt. Wo die Taktanfänge später im Song auf einen anderen Schlag des Takts wandern, bekommt ein Takt eine andere Länge, damit die Taktstriche auf ihnen bleiben - die Zusammenfassung nennt diese Takte.</translation>
    </message>
    <message>
        <source>Tempo changes: automatic</source>
        <translation>Tempowechsel: automatisch</translation>
    </message>
    <message>
        <source>Follow the performance</source>
        <translation>Dem Spiel folgen</translation>
    </message>
    <message>
        <source>One tempo for the song</source>
        <translation>Ein Tempo für den ganzen Song</translation>
    </message>
    <message>
        <source>Automatic writes one tempo for a steady song and a tempo map for one that drifts.</source>
        <translation>Automatisch schreibt ein Tempo für einen gleichmäßigen Song und eine Tempokarte für einen, der schwankt.</translation>
    </message>
    <message>
        <source>Time signature: detect</source>
        <translation>Taktart: erkennen</translation>
    </message>
    <message>
        <source>%1/4</source>
        <translation>%1/4</translation>
    </message>
    <message>
        <source>Detected from where the downbeats fall. When the bars come out with the wrong length, give the number of quarter beats in a bar here and transcribe again.</source>
        <translation>Erkannt daran, wo die Taktanfänge liegen. Wenn die Takte eine falsche Länge haben, gib hier die Anzahl der Viertelschläge pro Takt an und transkribiere erneut.</translation>
    </message>
    <message>
        <source>Beat: as tracked</source>
        <translation>Schlag: wie erkannt</translation>
    </message>
    <message>
        <source>Beat: half as fast</source>
        <translation>Schlag: halb so schnell</translation>
    </message>
    <message>
        <source>Beat: twice as fast</source>
        <translation>Schlag: doppelt so schnell</translation>
    </message>
    <message>
        <source>A beat tracker can count a song at twice or at half the tempo it is felt in. &quot;Half as fast&quot; takes every other tracked beat as the beat, &quot;twice as fast&quot; puts a beat between every two. The notes stay where they are: the tempo, the beat lines and the bars change. Set it when the tempo in the summary is twice or half the song&apos;s, and transcribe again.</source>
        <translation>Ein Beat-Tracker kann einen Song mit doppeltem oder halbem Tempo zählen, als es empfunden wird. „Halb so schnell“ nimmt jeden zweiten erkannten Schlag als Schlag, „doppelt so schnell“ setzt zwischen je zwei Schläge einen weiteren. Die Noten bleiben, wo sie sind: Tempo, Schlaglinien und Takte ändern sich. Stelle es ein, wenn das Tempo in der Zusammenfassung doppelt oder halb so hoch wie das des Songs ist, und transkribiere erneut.</translation>
    </message>
    <message>
        <source>Bar lines: on the downbeats</source>
        <translation>Taktstriche: auf den Taktanfängen</translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) later</source>
        <translation>
            <numerusform>Taktstriche: %n Schlag später</numerusform>
            <numerusform>Taktstriche: %n Schläge später</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) earlier</source>
        <translation>
            <numerusform>Taktstriche: %n Schlag früher</numerusform>
            <numerusform>Taktstriche: %n Schläge früher</numerusform>
        </translation>
    </message>
    <message>
        <source>The bar lines go where the beat tracker hears the downbeats, through the whole song. When every bar starts on the wrong beat, move the bar lines by whole beats here and transcribe again.</source>
        <translation>Die Taktstriche liegen dort, wo der Beat-Tracker die Taktanfänge hört, im ganzen Song. Wenn jeder Takt auf dem falschen Schlag beginnt, verschiebe die Taktstriche hier um ganze Schläge und transkribiere erneut.</translation>
    </message>
    <message>
        <source>No beat tracker is installed: &quot;Models...&quot; downloads &quot;Beat This!&quot; (80 MB), or adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, beat_this.json).</source>
        <translation>Es ist kein Beat-Tracker installiert: „Modelle...“ lädt „Beat This!“ (80 MB) herunter oder fügt den Ordner eines eigenen Exports hinzu (beat_frontend.onnx, beat_model.onnx, beat_this.json).</translation>
    </message>
    <message>
        <source>The recording&apos;s own time at one tempo</source>
        <translation>Eigene Zeit der Aufnahme bei einem Tempo</translation>
    </message>
    <message>
        <source>Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the file. The tempo only decides where the bar lines fall.</source>
        <translation>Nichts wird verschoben: Eine Note bei Sekunde 12,34 der Aufnahme liegt bei Sekunde 12,34 der Datei. Das Tempo bestimmt nur, wo die Taktstriche liegen.</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source> BPM</source>
        <translation> BPM</translation>
    </message>
    <message>
        <source>Snap to grid</source>
        <translation>Am Raster einrasten</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>off</source>
        <translation>aus</translation>
    </message>
    <message>
        <source>Moves note starts and ends towards the subdivision of the beat they sit on (eighths, sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy for editing and notation, less of the performance&apos;s feel.</source>
        <translation>Rückt Notenanfänge und -enden zur Unterteilung des Schlags, auf dem sie liegen (Achtel, Sechzehntel, Triolen - aus den Noten gemessen): 100 % ganz, 50 % halb. Aufgeräumt für Bearbeitung und Notation, weniger vom Gefühl des Spiels.</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Genauigkeit</translation>
    </message>
    <message>
        <source>Readings</source>
        <translation>Durchgänge</translation>
    </message>
    <message>
        <source>How often the model reads the recording. Every reading cuts the music into its 5 s pieces at other places, so the readings miss and make up different notes - and a note most of them have is far more often right. On the test songs two readings (the first finding the instruments) found clearly more of the notes and far more of the drum hits; three and four free readings gave fewer wrong notes. Each reading takes as long as one transcription.</source>
        <translation>Wie oft das Modell die Aufnahme liest. Jeder Durchgang schneidet die Musik an anderen Stellen in ihre 5-s-Stücke, sodass die Durchgänge unterschiedliche Noten verpassen und erfinden - und eine Note, die die meisten haben, stimmt weit häufiger. Bei den Testsongs fanden zwei Durchgänge (der erste findet die Instrumente) deutlich mehr der Noten und weit mehr der Schlagzeugschläge; drei und vier freie Durchgänge ergaben weniger falsche Noten. Jeder Durchgang dauert so lange wie eine Transkription.</translation>
    </message>
    <message>
        <source>Keep: automatic</source>
        <translation>Behalten: automatisch</translation>
    </message>
    <message>
        <source>Keep what any reading heard</source>
        <translation>Behalten, was ein Durchgang gehört hat</translation>
    </message>
    <message>
        <source>Keep what two readings heard</source>
        <translation>Behalten, was zwei Durchgänge gehört haben</translation>
    </message>
    <message>
        <source>Keep what three readings heard</source>
        <translation>Behalten, was drei Durchgänge gehört haben</translation>
    </message>
    <message>
        <source>Keep what all four heard</source>
        <translation>Behalten, was alle vier gehört haben</translation>
    </message>
    <message>
        <source>Automatic keeps a note that two of three or four readings have (with two readings: that either has) and every drum hit any reading heard - drums are rarely made up and often missed. Fewer readings asked for = more notes, more wrong ones among them; more = fewer notes, nearly all of them right.</source>
        <translation>Automatisch behält eine Note, die zwei von drei oder vier Durchgängen haben (bei zwei Durchgängen: die einer von beiden hat) und jeden Schlagzeugschlag, den ein Durchgang gehört hat - Schlagzeug wird selten erfunden und oft verpasst. Weniger verlangte Durchgänge = mehr Noten, darunter mehr falsche; mehr = weniger Noten, fast alle richtig.</translation>
    </message>
    <message>
        <source>Unsure notes quieter</source>
        <translation>Unsichere Noten leiser</translation>
    </message>
    <message>
        <source>A note that not every reading had gets a lower velocity: the unsure ones show in the velocity lane and can be picked out there.</source>
        <translation>Eine Note, die nicht jeder Durchgang hatte, bekommt eine niedrigere Anschlagstärke: Die unsicheren zeigen sich in der Anschlagstärken-Leiste und lassen sich dort herauspicken.</translation>
    </message>
    <message>
        <source>First find the instruments</source>
        <translation>Zuerst die Instrumente finden</translation>
    </message>
    <message>
        <source>With two readings or more and &quot;Let the model decide&quot;: the first reading finds out which instruments play (those with at least 2 % of the notes), the others are limited to them. Without it the model spreads notes over instruments that are not there. On the test songs this was the strongest single lever - above all for the drums. Naming the instruments under &quot;Only these&quot; is more accurate still: an instrument the first reading missed cannot come back.</source>
        <translation>Bei zwei oder mehr Durchgängen und „Modell entscheiden lassen“: Der erste Durchgang findet heraus, welche Instrumente spielen (die mit mindestens 2 % der Noten), die anderen werden darauf beschränkt. Ohne das verteilt das Modell Noten auf Instrumente, die gar nicht da sind. Bei den Testsongs war das der stärkste Einzelhebel - vor allem beim Schlagzeug. Noch genauer ist es, die Instrumente unter „Nur diese:“ zu nennen: Ein Instrument, das der erste Durchgang verpasst hat, kann nicht zurückkommen.</translation>
    </message>
    <message>
        <source>Instruments</source>
        <translation>Instrumente</translation>
    </message>
    <message>
        <source>Let the model decide</source>
        <translation>Modell entscheiden lassen</translation>
    </message>
    <message>
        <source>Only these:</source>
        <translation>Nur diese:</translation>
    </message>
    <message>
        <source>A hard limit: no other instrument can come out. Naming the instruments that really play helps a lot when the model hears everything as piano.</source>
        <translation>Eine harte Grenze: Kein anderes Instrument kann herauskommen. Die wirklich spielenden Instrumente zu nennen hilft sehr, wenn das Modell alles als Klavier hört.</translation>
    </message>
    <message>
        <source>Use Found Instruments</source>
        <translation>Gefundene Instrumente verwenden</translation>
    </message>
    <message>
        <source>After a run in which the model chose the instruments: checks the ones it found under &quot;Only these&quot;. Add what it missed - it often hears wind and string melodies as organ - and transcribe again: a list that names what plays gives the most accurate result.</source>
        <translation>Nach einem Lauf, in dem das Modell die Instrumente gewählt hat: Hakt die gefundenen unter „Nur diese:“ an. Ergänze, was es verpasst hat - es hört Bläser- und Streichermelodien oft als Orgel - und transkribiere erneut: Eine Liste, die nennt, was spielt, ergibt das genaueste Ergebnis.</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transkribieren</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Open Again</source>
        <translation>Erneut öffnen</translation>
    </message>
    <message>
        <source>Opens the last transcription as a new tab once more</source>
        <translation>Öffnet die letzte Transkription noch einmal als neuen Tab</translation>
    </message>
    <message>
        <source>Select Unsure</source>
        <translation>Unsichere auswählen</translation>
    </message>
    <message>
        <source>Selects the notes of the transcription that not every reading heard (the quieter ones) - to listen to them, check them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;. Needs several readings and &quot;Unsure notes quieter&quot;.</source>
        <translation>Wählt die Noten der Transkription aus, die nicht jeder Durchgang gehört hat (die leiseren) - um sie anzuhören, in der Anschlagstärken-Leiste zu prüfen oder MidiPilot nach „den ausgewählten Noten“ zu fragen. Braucht mehrere Durchgänge und „Unsichere Noten leiser“.</translation>
    </message>
    <message>
        <source>Check...</source>
        <translation>Prüfen...</translation>
    </message>
    <message>
        <source>Checks the transcription (or, when its tab is closed, the document in front) against the recording: the notes no reading has and the notes several readings heard that are missing - and removes or adds them on request, one undo step. Needs no AI provider.</source>
        <translation>Vergleicht die Transkription (oder, wenn ihr Tab geschlossen ist, das vorderste Dokument) mit der Aufnahme: die Noten, die kein Durchgang hat, und die Noten, die mehrere Durchgänge gehört haben und die fehlen - und entfernt oder ergänzt sie auf Wunsch, als ein Rückgängig-Schritt. Braucht keinen KI-Anbieter.</translation>
    </message>
    <message>
        <source>MuScriptor&apos;s weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and Kyutai). Transcribe only recordings you have the rights to. The model hears no dynamics: the velocities say nothing about how loud a note was played.</source>
        <translation>Die Gewichte von MuScriptor sind für nichtkommerzielle Nutzung frei (CC BY-NC 4.0, Mirelo und Kyutai). Transkribiere nur Aufnahmen, an denen du die Rechte hast. Das Modell hört keine Dynamik: Die Anschlagstärken sagen nichts darüber, wie laut eine Note gespielt wurde.</translation>
    </message>
    <message>
        <source>Checked under &quot;Only these&quot;: %1. Add the instruments that play but are missing - the model often hears wind and string melodies as organ - and transcribe again.</source>
        <translation>Unter „Nur diese:“ angehakt: %1. Ergänze die Instrumente, die spielen, aber fehlen - das Modell hört Bläser- und Streichermelodien oft als Orgel - und transkribiere erneut.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Diese Version des Editors kann auf diesem PC keine Modelle ausführen.</translation>
    </message>
    <message>
        <source>Used only when no beat can be found.</source>
        <translation>Wird nur verwendet, wenn kein Schlag gefunden werden kann.</translation>
    </message>
    <message>
        <source>The tempo the notes are written at: with the song&apos;s real tempo they sit near the grid.</source>
        <translation>Das Tempo, in dem die Noten geschrieben werden: Mit dem echten Tempo des Songs liegen sie nahe am Raster.</translation>
    </message>
    <message>
        <source>Check at least one instrument, or let the model decide</source>
        <translation>Hake mindestens ein Instrument an oder lass das Modell entscheiden</translation>
    </message>
    <message>
        <source>Choose a Recording</source>
        <translation>Aufnahme wählen</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>graphics card</source>
        <translation>Grafikkarte</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>Prozessor</translation>
    </message>
    <message>
        <source>no clear time signature (give one under &quot;Time signature&quot; if the bars matter)</source>
        <translation>keine klare Taktart (gib unter „Taktart“ eine an, wenn die Takte wichtig sind)</translation>
    </message>
    <message>
        <source>%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)</source>
        <translation>%1/4 (wahrscheinlich: %2 % der Takte stimmen überein - stelle sie von Hand ein, wenn sie falsch ist)</translation>
    </message>
    <message>
        <source>%1 BPM, %2.</source>
        <translation>%1 BPM, %2.</translation>
    </message>
    <message>
        <source>Every other tracked beat is counted as a beat (half as fast).</source>
        <translation>Jeder zweite erkannte Schlag wird als Schlag gezählt (halb so schnell).</translation>
    </message>
    <message>
        <source>A beat is counted between every two tracked beats (twice as fast).</source>
        <translation>Zwischen je zwei erkannten Schlägen wird ein Schlag gezählt (doppelt so schnell).</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so bar lines fall on the downbeats.</source>
        <translation>Die Musik beginnt %1 s später als in der Aufnahme, damit die Taktstriche auf den Taktanfängen liegen.</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so beat lines fall on the beats.</source>
        <translation>Die Musik beginnt %1 s später als in der Aufnahme, damit die Schlaglinien auf den Schlägen liegen.</translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) later than the tracked downbeats.</source>
        <translation>
            <numerusform>Die Taktstriche liegen %n Schlag später als die erkannten Taktanfänge.</numerusform>
            <numerusform>Die Taktstriche liegen %n Schläge später als die erkannten Taktanfänge.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) earlier than the tracked downbeats.</source>
        <translation>
            <numerusform>Die Taktstriche liegen %n Schlag früher als die erkannten Taktanfänge.</numerusform>
            <numerusform>Die Taktstriche liegen %n Schläge früher als die erkannten Taktanfänge.</numerusform>
        </translation>
    </message>
    <message>
        <source>Snapped %1 % of the way to 1/%2 of a beat.</source>
        <translation>%1 % des Wegs zu 1/%2 eines Schlags eingerastet.</translation>
    </message>
    <message>
        <source>Not snapped: the notes sit on no clear subdivision.</source>
        <translation>Nicht eingerastet: Die Noten liegen auf keiner klaren Unterteilung.</translation>
    </message>
    <message numerus="yes">
        <source>Snapping put %n note(s) onto the next one of the same key: they are one note in the file.</source>
        <translation>
            <numerusform>Durch das Einrasten fiel %n Note mit der nächsten Note gleicher Tonhöhe zusammen: Beide sind in der Datei eine Note.</numerusform>
            <numerusform>Durch das Einrasten fielen %n Noten mit der jeweils nächsten Note gleicher Tonhöhe zusammen: Je zwei sind in der Datei eine Note.</numerusform>
        </translation>
    </message>
    <message>
        <source>The bars are %1/4, as asked.</source>
        <translation>Die Takte haben %1/4, wie verlangt.</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>Programm %1</translation>
    </message>
    <message>
        <source>More instruments than MIDI channels: %1 share the track &quot;%2&quot;, which plays them all with one sound.</source>
        <translation>Mehr Instrumente als MIDI-Kanäle: %1 teilen sich die Spur „%2“, die sie alle mit einem Klang spielt.</translation>
    </message>
    <message numerus="yes">
        <source>The first reading found %1; the other %n reading(s) were limited to them.</source>
        <translation>
            <numerusform>Der erste Durchgang fand %1; %n weiterer Durchgang wurde darauf beschränkt.</numerusform>
            <numerusform>Der erste Durchgang fand %1; %n weitere Durchgänge wurden darauf beschränkt.</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;Use Found Instruments&quot; checks them under &quot;Only these&quot; - add what is missing and transcribe again for a more accurate result.</source>
        <translation>„Gefundene Instrumente verwenden“ hakt sie unter „Nur diese:“ an - ergänze, was fehlt, und transkribiere erneut für ein genaueres Ergebnis.</translation>
    </message>
    <message>
        <source>%1 in all %2</source>
        <translation>%1 in allen %2</translation>
    </message>
    <message>
        <source>%1 in %2</source>
        <translation>%1 in %2</translation>
    </message>
    <message numerus="yes">
        <source>The %n note(s) not every reading had are quieter - &quot;Select Unsure&quot; picks them out.</source>
        <translation>
            <numerusform>Die %n Note, die nicht jeder Durchgang hatte, ist leiser - „Unsichere auswählen“ hebt sie hervor.</numerusform>
            <numerusform>Die %n Noten, die nicht jeder Durchgang hatte, sind leiser - „Unsichere auswählen“ hebt sie hervor.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) were too dense for the model to finish.</source>
        <translation>
            <numerusform>%n Passage war zu dicht, als dass das Modell sie hätte beenden können.</numerusform>
            <numerusform>%n Passagen waren zu dicht, als dass das Modell sie hätte beenden können.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) gave the model no usable numbers and have no notes - the audio file may be damaged there.</source>
        <translation>
            <numerusform>%n Passage gab dem Modell keine brauchbaren Zahlen und hat keine Noten - die Audiodatei ist dort vielleicht beschädigt.</numerusform>
            <numerusform>%n Passagen gaben dem Modell keine brauchbaren Zahlen und haben keine Noten - die Audiodatei ist dort vielleicht beschädigt.</numerusform>
        </translation>
    </message>
    <message>
        <source>Everything came out as piano. If other instruments play, check them under &quot;Only these&quot; and transcribe again.</source>
        <translation>Alles kam als Klavier heraus. Wenn andere Instrumente spielen, hake sie unter „Nur diese:“ an und transkribiere erneut.</translation>
    </message>
    <message>
        <source>The transcription is kept: &quot;Open Again&quot; opens it after the session.</source>
        <translation>Die Transkription bleibt erhalten: „Erneut öffnen“ öffnet sie nach der Sitzung.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab was closed - &quot;Open Again&quot; opens it once more.</source>
        <translation>Der Tab der Transkription wurde geschlossen - „Erneut öffnen“ öffnet ihn noch einmal.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab could not be brought to the front.</source>
        <translation>Der Tab der Transkription konnte nicht in den Vordergrund gebracht werden.</translation>
    </message>
    <message numerus="yes">
        <source>The %n unsure note(s) are on hidden channels or tracks - show them to select them.</source>
        <translation>
            <numerusform>Die %n unsichere Note liegt auf einem ausgeblendeten Kanal oder einer ausgeblendeten Spur - blende sie ein, um sie auszuwählen.</numerusform>
            <numerusform>Die %n unsicheren Noten liegen auf ausgeblendeten Kanälen oder Spuren - blende sie ein, um sie auszuwählen.</numerusform>
        </translation>
    </message>
    <message>
        <source>No note of the transcription is below full velocity (%1) any more.</source>
        <translation>Keine Note der Transkription liegt noch unter voller Anschlagstärke (%1).</translation>
    </message>
    <message>
        <source>Select unsure notes</source>
        <translation>Unsichere Noten auswählen</translation>
    </message>
    <message numerus="yes">
        <source>%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;.</source>
        <translation>
            <numerusform>%n unsichere Note ausgewählt (Anschlagstärke unter %1) - spiele sie ab, sieh sie dir in der Anschlagstärken-Leiste an oder frage MidiPilot nach „den ausgewählten Noten“.</numerusform>
            <numerusform>%n unsichere Noten ausgewählt (Anschlagstärke unter %1) - spiele sie ab, sieh sie dir in der Anschlagstärken-Leiste an oder frage MidiPilot nach „den ausgewählten Noten“.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n more on hidden channels or tracks were left out.</source>
        <translation>
            <numerusform>%n weitere auf ausgeblendeten Kanälen oder Spuren wurde ausgelassen.</numerusform>
            <numerusform>%n weitere auf ausgeblendeten Kanälen oder Spuren wurden ausgelassen.</numerusform>
        </translation>
    </message>
    <message>
        <source>Set up Transcribe</source>
        <translation>Transcribe einrichten</translation>
    </message>
    <message>
        <source>&lt;b&gt;Transcribe turns a recording into MIDI - with a model that runs on this PC.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Transcribe wandelt eine Aufnahme in MIDI um - mit einem Modell, das auf diesem PC läuft.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Take the smaller model instead (MuScriptor small) - for an older PC</source>
        <translation>Stattdessen das kleinere Modell nehmen (MuScriptor small) - für einen älteren PC</translation>
    </message>
    <message>
        <source>A third of the size and clearly faster, a little less accurate. The larger one can be added later with &quot;Models...&quot;.</source>
        <translation>Ein Drittel der Größe und deutlich schneller, etwas weniger genau. Das größere kann später mit „Modelle...“ hinzugefügt werden.</translation>
    </message>
    <message>
        <source>The editor can set it up for you now:&lt;ul&gt;%1&lt;/ul&gt;About %2 MB, downloaded once from Hugging Face. After that, transcribing needs no connection and no recording leaves this PC. Other models can be added or removed at any time with &quot;Models...&quot;.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;More information&lt;/a&gt;</source>
        <translation>Der Editor kann es jetzt für dich einrichten:&lt;ul&gt;%1&lt;/ul&gt;Etwa %2 MB, einmal von Hugging Face heruntergeladen. Danach braucht das Transkribieren keine Verbindung, und keine Aufnahme verlässt diesen PC. Weitere Modelle lassen sich jederzeit mit „Modelle...“ hinzufügen oder entfernen.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;Weitere Informationen&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Herunterladen</translation>
    </message>
    <message>
        <source>Not now</source>
        <translation>Nicht jetzt</translation>
    </message>
    <message>
        <source>Setting up Transcribe</source>
        <translation>Transcribe wird eingerichtet</translation>
    </message>
    <message>
        <source>Transcribe is ready: choose a recording - or drop one here - and press Transcribe.</source>
        <translation>Transcribe ist bereit: Wähle eine Aufnahme - oder lege eine hier ab - und klicke auf Transkribieren.</translation>
    </message>
    <message>
        <source>Runs on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>Läuft auf: %1. &lt;a href=&quot;settings&quot;&gt;Einstellungen...&lt;/a&gt;</translation>
    </message>
    <message>
        <source>%1 is not a recording - Transcribe takes audio files (%2).</source>
        <translation>%1 ist keine Aufnahme - Transcribe nimmt Audiodateien an (%2).</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>Diese Aufnahme kann nicht gelesen werden</translation>
    </message>
    <message>
        <source>Not a recording</source>
        <translation>Keine Aufnahme</translation>
    </message>
    <message>
        <source>A transcription is running - this recording is set for the next one.</source>
        <translation>Eine Transkription läuft - diese Aufnahme ist für die nächste vorgemerkt.</translation>
    </message>
    <message>
        <source>Release to set it as the recording, then click Transcribe.</source>
        <translation>Loslassen, um sie als Aufnahme zu setzen, dann auf Transkribieren klicken.</translation>
    </message>
    <message>
        <source>Drop the recording here</source>
        <translation>Aufnahme hier ablegen</translation>
    </message>
    <message numerus="yes">
        <source>Listened to %1 (%n reading(s)) for a comparison.</source>
        <translation>
            <numerusform>%1 wurde für einen Vergleich angehört (%n Durchgang).</numerusform>
            <numerusform>%1 wurde für einen Vergleich angehört (%n Durchgänge).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on %1 in %2 s (%3 s of audio, %4): %5</source>
        <translation>
            <numerusform>%n Note auf %1 in %2 s (%3 s Audio, %4): %5</numerusform>
            <numerusform>%n Noten auf %1 in %2 s (%3 s Audio, %4): %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n note(s) on %1 in %2 s</comment>
        <translation>
            <numerusform>%n Spur</numerusform>
            <numerusform>%n Spuren</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 BPM on average, %2; the tempo follows the performance (%n change(s)).</source>
        <translation>
            <numerusform>Durchschnittlich %1 BPM, %2; das Tempo folgt dem Spiel (%n Wechsel).</numerusform>
            <numerusform>Durchschnittlich %1 BPM, %2; das Tempo folgt dem Spiel (%n Wechsel).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard: %2.</source>
        <translation>
            <numerusform>%n Durchgang zusammengeführt, behalten wurde, was mindestens %1 davon gehört haben: %2.</numerusform>
            <numerusform>%n Durchgänge zusammengeführt, behalten wurde, was mindestens %1 davon gehört haben: %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.</source>
        <translation>
            <numerusform>%n Durchgang zusammengeführt, behalten wurde, was mindestens %1 davon gehört haben (Schlagzeugschläge: %2): %3.</numerusform>
            <numerusform>%n Durchgänge zusammengeführt, behalten wurde, was mindestens %1 davon gehört haben (Schlagzeugschläge: %2): %3.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - up to %n minute(s)</source>
        <translation>
            <numerusform>%1 - bis zu %n Minute</numerusform>
            <numerusform>%1 - bis zu %n Minuten</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TransposeDialog</name>
    <message>
        <source>Transpose Selection</source>
        <translation>Auswahl transponieren</translation>
    </message>
    <message>
        <source>Number of semitones: </source>
        <translation>Anzahl Halbtöne: </translation>
    </message>
    <message>
        <source>up</source>
        <translation>nach oben</translation>
    </message>
    <message>
        <source>down</source>
        <translation>nach unten</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Abbrechen</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Übernehmen</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Auswahl transponieren</translation>
    </message>
</context>
<context>
    <name>TweakTarget</name>
    <message>
        <source>Tweak</source>
        <comment>undo step: a value changed by the tweak keys</comment>
        <translation>Feinjustieren</translation>
    </message>
</context>
<context>
    <name>UiTextJoin</name>
    <message>
        <source>%1, %2</source>
        <comment>a list: the parts so far, the next part</comment>
        <translation>%1, %2</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>%1
%2</source>
        <comment>two messages on two lines</comment>
        <translation>%1
%2</translation>
    </message>
</context>
<context>
    <name>UpdateAvailableDialog</name>
    <message>
        <source>Update Available</source>
        <translation>Update verfügbar</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Update Available&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;Update verfügbar&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Version %1&lt;/b&gt; is available &amp;nbsp; (current: %2)</source>
        <translation>&lt;b&gt;Version %1&lt;/b&gt; ist verfügbar &amp;nbsp; (aktuell: %2)</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading changelog...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Änderungsprotokoll wird geladen...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>The app will save your work and restart automatically.</source>
        <translation>Die App speichert deine Arbeit und startet automatisch neu.</translation>
    </message>
    <message>
        <source>Update Now</source>
        <translation>Jetzt aktualisieren</translation>
    </message>
    <message>
        <source>After Exit</source>
        <translation>Nach dem Beenden</translation>
    </message>
    <message>
        <source>Download Manual</source>
        <translation>Handbuch herunterladen</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>Überspringen</translation>
    </message>
    <message>
        <source>&lt;i&gt;No changelog details available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Für diese Version sind keine Details im Änderungsprotokoll verfügbar.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Vollständiges Änderungsprotokoll&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load changelog. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Das Änderungsprotokoll konnte nicht geladen werden. Details stehen auf der &lt;a href=&apos;%1&apos;&gt;Website&lt;/a&gt;.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>UsageGraph</name>
    <message>
        <source>not available</source>
        <translation>nicht verfügbar</translation>
    </message>
</context>
<context>
    <name>VariantPickDialog</name>
    <message>
        <source>Pick a Variant</source>
        <translation>Variante wählen</translation>
    </message>
    <message>
        <source>Variant</source>
        <translation>Variante</translation>
    </message>
    <message>
        <source>Score</source>
        <extracomment>column header: the rating the editor gave a variant (a number, not sheet music)</extracomment>
        <translation>Bewertung</translation>
    </message>
    <message>
        <source>Notes</source>
        <translation>Noten</translation>
    </message>
    <message>
        <source>Pick</source>
        <extracomment>column header (a noun): who recommends the variant - the score, the language model or both</extracomment>
        <translation>Empfehlung</translation>
    </message>
    <message>
        <source>What the score says</source>
        <translation>Was die Bewertung sagt</translation>
    </message>
    <message>
        <source>The variants in the score&apos;s order (the ones that fill the range first). The selected one is in the document for listening, exactly as it would be used. Double-click plays it.</source>
        <translation>Die Varianten in der Reihenfolge der Bewertung (die, die den Bereich zuerst füllen). Die ausgewählte liegt zum Anhören im Dokument, genau so, wie sie verwendet würde. Doppelklick spielt sie ab.</translation>
    </message>
    <message>
        <source>Play Alone</source>
        <translation>Einzeln abspielen</translation>
    </message>
    <message>
        <source>Plays only the range with the selected variant. Space plays again (as the last Play) or stops.</source>
        <translation>Spielt nur den Bereich mit der ausgewählten Variante ab. Die Leertaste spielt erneut ab (wie das letzte Abspielen) oder stoppt.</translation>
    </message>
    <message>
        <source>Play in Context</source>
        <translation>Im Kontext abspielen</translation>
    </message>
    <message>
        <source>Plays bars of the piece before the range, the range, and - where the piece goes on - bars after it: to hear whether the transitions fit.</source>
        <translation>Spielt Takte des Stücks vor dem Bereich, den Bereich und - wo das Stück weitergeht - Takte danach ab: um zu hören, ob die Übergänge passen.</translation>
    </message>
    <message>
        <source>1 bar</source>
        <translation>1 Takt</translation>
    </message>
    <message>
        <source>2 bars</source>
        <translation>2 Takte</translation>
    </message>
    <message>
        <source>4 bars</source>
        <translation>4 Takte</translation>
    </message>
    <message>
        <source>8 bars</source>
        <translation>8 Takte</translation>
    </message>
    <message>
        <source>From the start</source>
        <translation>Von Anfang an</translation>
    </message>
    <message>
        <source>How much of the piece around the range &quot;Play in Context&quot; plays</source>
        <translation>Wie viel vom Stück um den Bereich herum „Im Kontext abspielen“ abspielt</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stopp</translation>
    </message>
    <message>
        <source>Play a variant when it is selected (compare them with the arrow keys)</source>
        <translation>Eine Variante abspielen, wenn sie ausgewählt wird (mit den Pfeiltasten vergleichen)</translation>
    </message>
    <message>
        <source>Use This Variant</source>
        <translation>Diese Variante verwenden</translation>
    </message>
    <message>
        <source>Generate Again</source>
        <translation>Erneut erzeugen</translation>
    </message>
    <message>
        <source>New variants for the same range</source>
        <translation>Neue Varianten für denselben Bereich</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Schließen</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting; the panel that asked opens it again.</source>
        <translation>Blendet dieses Fenster aus - die Varianten warten weiter; der Bereich, der sie angefordert hat, öffnet es wieder.</translation>
    </message>
    <message>
        <source>No variant is in the document right now - one that is only there for listening is not saved with it. Select or play a variant to put it in again.</source>
        <translation>Gerade liegt keine Variante im Dokument - eine, die nur zum Anhören dort liegt, wird nicht mit gespeichert. Wähle eine Variante aus oder spiele sie ab, um sie wieder einzusetzen.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Waiting for the next variants...&lt;/b&gt;</source>
        <translation>&lt;b&gt;Warten auf die nächsten Varianten...&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;No variants wait for a pick.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Keine Varianten warten auf eine Auswahl.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>The language model suggests v%1: %2</source>
        <translation>Das Sprachmodell schlägt v%1 vor: %2</translation>
    </message>
    <message>
        <source>score</source>
        <translation>Bewertung</translation>
    </message>
    <message>
        <source>language model</source>
        <translation>Sprachmodell</translation>
    </message>
    <message>
        <source>Keeps the selected variant.</source>
        <translation>Behält die ausgewählte Variante.</translation>
    </message>
    <message>
        <source>none</source>
        <translation>keine</translation>
    </message>
    <message>
        <source>Known once it was put into the document</source>
        <translation>Bekannt, sobald sie ins Dokument gelegt wurde</translation>
    </message>
    <message>
        <source>Nothing of it fits the range</source>
        <translation>Nichts davon passt in den Bereich</translation>
    </message>
    <message>
        <source>Notes it places in the range</source>
        <translation>Noten, die sie im Bereich platziert</translation>
    </message>
    <message>
        <source>v%1 has nothing that fits the range - pick another one.</source>
        <translation>v%1 hat nichts, was in den Bereich passt - wähle eine andere.</translation>
    </message>
    <message>
        <source>v%1 plays in context - Space or Stop ends it.</source>
        <translation>v%1 spielt im Kontext - Leertaste oder Stopp beendet es.</translation>
    </message>
    <message>
        <source>v%1 plays - Space or Stop ends it.</source>
        <translation>v%1 spielt - Leertaste oder Stopp beendet es.</translation>
    </message>
    <message>
        <source>New variants are being generated...</source>
        <translation>Neue Varianten werden erzeugt...</translation>
    </message>
    <message numerus="yes">
        <source>v%1 is in the document for listening: %n note(s). &quot;Use This Variant&quot; keeps it.</source>
        <translation>
            <numerusform>v%1 liegt zum Anhören im Dokument: %n Note. „Diese Variante verwenden“ behält sie.</numerusform>
            <numerusform>v%1 liegt zum Anhören im Dokument: %n Noten. „Diese Variante verwenden“ behält sie.</numerusform>
        </translation>
    </message>
    <message>
        <source>score + language model</source>
        <translation>Bewertung + Sprachmodell</translation>
    </message>
</context>
<context>
    <name>VariantPicker</name>
    <message>
        <source>Not available here.</source>
        <translation>Hier nicht verfügbar.</translation>
    </message>
</context>
<context>
    <name>VariantPreview</name>
    <message>
        <source>Nothing to play.</source>
        <translation>Nichts zum Abspielen.</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>Der Tab des Songs wurde geschlossen.</translation>
    </message>
    <message>
        <source>No MIDI output - choose one in the Settings (MIDI I/O).</source>
        <translation>Kein MIDI-Ausgang - wähle einen in den Einstellungen (MIDI-Ein-/Ausgabe).</translation>
    </message>
    <message>
        <source>The song&apos;s tab could not be brought to the front.</source>
        <translation>Der Tab des Songs konnte nicht in den Vordergrund gebracht werden.</translation>
    </message>
    <message>
        <source>The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen to the variants.</source>
        <translation>Die SID-Emulation ist aktiviert (C64-Schaltfläche): Abspielen spielt die Originalmelodie. Schalte sie aus, um die Varianten zu hören.</translation>
    </message>
    <message>
        <source>The comparison&apos;s sync lock plays the left document: unlock it, or show the song on the left.</source>
        <translation>Die Synchronsperre des Vergleichs spielt das linke Dokument ab: Hebe die Sperre auf oder zeige den Song links.</translation>
    </message>
    <message>
        <source>Playback did not start - is a MIDI output chosen (Settings &gt; MIDI I/O)?</source>
        <translation>Die Wiedergabe wurde nicht gestartet - ist ein MIDI-Ausgang gewählt (Einstellungen &gt; MIDI-Ein-/Ausgabe)?</translation>
    </message>
    <message>
        <source>The variant could not be read.</source>
        <translation>Die Variante konnte nicht gelesen werden.</translation>
    </message>
</context>
<context>
    <name>WanConnectionTest</name>
    <message>
        <source>Test exceeded the overall %1 s budget.</source>
        <translation>Der Test hat das Gesamtbudget von %1 s überschritten.</translation>
    </message>
    <message>
        <source>Probing rendezvous /health…</source>
        <translation>Rendezvous /health wird abgefragt…</translation>
    </message>
    <message>
        <source>Rendezvous /health failed: %1</source>
        <translation>Rendezvous /health fehlgeschlagen: %1</translation>
    </message>
    <message>
        <source>Posting session to rendezvous…</source>
        <translation>Sitzung wird an das Rendezvous gesendet…</translation>
    </message>
    <message>
        <source>Code %1 received — peer verifying…</source>
        <translation>Code %1 erhalten — Teilnehmer wird geprüft…</translation>
    </message>
    <message>
        <source>Generating answer for joiner…</source>
        <translation>Antwort für den Beitretenden wird erzeugt…</translation>
    </message>
    <message>
        <source>ICE + DTLS handshake in progress…</source>
        <translation>ICE- und DTLS-Handshake läuft…</translation>
    </message>
    <message>
        <source>Peer generating offer…</source>
        <translation>Teilnehmer erzeugt Angebot…</translation>
    </message>
    <message>
        <source>Connection up — measuring latency…</source>
        <translation>Verbindung steht — Latenz wird gemessen…</translation>
    </message>
    <message>
        <source>Starting host transport…</source>
        <translation>Host-Transport wird gestartet…</translation>
    </message>
    <message>
        <source>Test cancelled.</source>
        <translation>Test abgebrochen.</translation>
    </message>
    <message>
        <source>timeout</source>
        <translation>Zeitüberschreitung</translation>
    </message>
    <message>
        <source>rendezvous (health)</source>
        <translation>Rendezvous (health)</translation>
    </message>
    <message>
        <source>rendezvous (host %1)</source>
        <translation>Rendezvous (Host %1)</translation>
    </message>
    <message>
        <source>rendezvous (peer %1)</source>
        <translation>Rendezvous (Teilnehmer %1)</translation>
    </message>
    <message>
        <source>transport (host)</source>
        <translation>Transport (Host)</translation>
    </message>
    <message>
        <source>transport (peer)</source>
        <translation>Transport (Teilnehmer)</translation>
    </message>
    <message>
        <source>aborted</source>
        <translation>abgebrochen</translation>
    </message>
</context>
<context>
    <name>WebRtcJoinDialog</name>
    <message>
        <source>Join WAN Live Session</source>
        <translation>WAN-Live-Sitzung beitreten</translation>
    </message>
    <message>
        <source>Enter the 4-character code your peer shared with you. The connection runs directly between your machines once the rendezvous matches you up — your edits don&apos;t pass through any server.</source>
        <translation>Gib den 4-stelligen Code ein, den dein Teilnehmer mit dir geteilt hat. Die Verbindung läuft direkt zwischen euren Rechnern, sobald das Rendezvous euch zusammengebracht hat — deine Änderungen laufen über keinen Server.</translation>
    </message>
    <message>
        <source>Session code:</source>
        <translation>Kopplungscode:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Verbinden</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>Der Code muss genau 4 Zeichen lang sein.</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Code %1 wird gesucht…</translation>
    </message>
    <message>
        <source>remote peer</source>
        <translation>Teilnehmer</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Verbunden mit %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message numerus="yes">
        <source>⚠ Could not connect within %n second(s). Double-check the code, or have your peer click Start again to mint a fresh one.</source>
        <translation>
            <numerusform>⚠ Innerhalb von %n Sekunde konnte keine Verbindung hergestellt werden. Prüfe den Code oder bitte deinen Teilnehmer, die Sitzung erneut zu starten, damit ein neuer Code erzeugt wird.</numerusform>
            <numerusform>⚠ Innerhalb von %n Sekunden konnte keine Verbindung hergestellt werden. Prüfe den Code oder bitte deinen Teilnehmer, die Sitzung erneut zu starten, damit ein neuer Code erzeugt wird.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>WebRtcStartDialog</name>
    <message>
        <source>WAN Live Session</source>
        <translation>WAN-Live-Sitzung</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a WAN Live Session.&lt;/b&gt;&lt;br&gt;Send the code to one peer over chat or voice. They paste it into &lt;i&gt;Join WAN Live Session…&lt;/i&gt; and you&apos;re connected — edits flow directly between your machines, no server in the middle.</source>
        <translation>&lt;b&gt;Du bist Host einer WAN-Live-Sitzung.&lt;/b&gt;&lt;br&gt;Sende den Code per Chat oder Sprache an einen Teilnehmer. Dieser fügt ihn unter &lt;i&gt;WAN-Live-Sitzung beitreten…&lt;/i&gt; ein, und ihr seid verbunden — Änderungen laufen direkt zwischen euren Rechnern, ohne Server dazwischen.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Code kopieren</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Nur den 4-stelligen Code in die Zwischenablage kopieren.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Einladung kopieren</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Eine freundliche Einladungsnachricht kopieren, die du in Discord, Chat oder E-Mail einfügen kannst.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peer&lt;/b&gt;</source>
        <translation>&lt;b&gt;Verbundener Teilnehmer&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Sitzung stoppen</translation>
    </message>
    <message>
        <source>Contacting rendezvous…</source>
        <translation>Rendezvous wird kontaktiert…</translation>
    </message>
    <message>
        <source>Share this code with your peer — waiting for them to join…</source>
        <translation>Teile diesen Code mit deinem Teilnehmer — warte, bis er beitritt…</translation>
    </message>
    <message>
        <source>(waiting for peer…)</source>
        <translation>(wartet auf Teilnehmer…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Code %1 in die Zwischenablage kopiert.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI live session.

In MidiEditor: Collab → Join WAN Live Session…
Code: %1

(Code expires in 5 minutes.)</source>
        <translation>Tritt meiner MidiEditor-AI-Live-Sitzung bei.

In MidiEditor: Zusammenarbeit → WAN-Live-Sitzung beitreten…
Code: %1

(Der Code läuft in 5 Minuten ab.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Einladung kopiert — füge sie in Discord, Chat oder E-Mail ein.</translation>
    </message>
</context>
<context>
    <name>WebhookClient</name>
    <message>
        <source>Webhook URL is not a valid http(s) URL.</source>
        <translation>Die Webhook-URL ist keine gültige http(s)-URL.</translation>
    </message>
    <message>
        <source>Posted to Discord webhook (HTTP %1).</source>
        <translation>An den Discord-Webhook gesendet (HTTP %1).</translation>
    </message>
    <message>
        <source>Discord webhook returned HTTP %1.</source>
        <translation>Der Discord-Webhook hat HTTP %1 zurückgegeben.</translation>
    </message>
    <message>
        <source>Webhook error: %1 returned HTTP %2.</source>
        <translation>Webhook-Fehler: %1 hat HTTP %2 zurückgegeben.</translation>
    </message>
    <message>
        <source>Webhook error: could not reach %1 (network error %2).</source>
        <translation>Webhook-Fehler: %1 war nicht erreichbar (Netzwerkfehler %2).</translation>
    </message>
</context>
<context>
    <name>WelcomeBackDialog</name>
    <message>
        <source>Welcome back</source>
        <translation>Willkommen zurück</translation>
    </message>
    <message>
        <source>&lt;b&gt;Welcome back to the session hosted by %1.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Willkommen zurück in der Sitzung, die %1 hostet.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No host-side changes to apply.</source>
        <translation>Keine Host-Änderungen anzuwenden.</translation>
    </message>
    <message>
        <source>OK, got it</source>
        <translation>OK, verstanden</translation>
    </message>
    <message numerus="yes">
        <source>Applied &lt;b&gt;%n change(s)&lt;/b&gt; from the host into your file.</source>
        <translation>
            <numerusform>&lt;b&gt;%n Änderung&lt;/b&gt; vom Host in deine Datei angewendet.</numerusform>
            <numerusform>&lt;b&gt;%n Änderungen&lt;/b&gt; vom Host in deine Datei angewendet.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;span style=&apos;color:#c66;&apos;&gt;The host turned down %n of your commit(s).&lt;/span&gt; Your pre-merge state has been saved to the same folder so you can recover any rejected work manually:</source>
        <translation>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;Der Host hat %n deiner Commits abgelehnt.&lt;/span&gt; Dein Zustand vor dem Zusammenführen wurde im selben Ordner gespeichert, damit du abgelehnte Arbeit manuell wiederherstellen kannst:</numerusform>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;Der Host hat %n deiner Commits abgelehnt.&lt;/span&gt; Dein Zustand vor dem Zusammenführen wurde im selben Ordner gespeichert, damit du abgelehnte Arbeit manuell wiederherstellen kannst:</numerusform>
        </translation>
    </message>
</context>
</TS>
