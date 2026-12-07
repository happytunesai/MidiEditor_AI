<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="es" sourcelanguage="en">
<context>
    <name>AboutDialog</name>
    <message>
        <source>About</source>
        <translation>Acerca de</translation>
    </message>
    <message>
        <source>Version: %1 (%2-Bit)</source>
        <extracomment>%1 = version number, %2 = 32 or 64</extracomment>
        <translation>Versión: %1 (%2 bits)</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>MIT License - runs the models on this PC, downloaded on demand with its LICENSE.txt and ThirdPartyNotices.txt</source>
        <translation>Licencia MIT - ejecuta los modelos en este PC, se descargan bajo demanda con su LICENSE.txt y ThirdPartyNotices.txt</translation>
    </message>
    <message>
        <source>Models</source>
        <comment>About dialog: heading</comment>
        <translation>Modelos</translation>
    </message>
    <message>
        <source>The models for MidiCreator, Song Plan and Transcribe are downloaded on demand and are licensed by their authors. The Native models window (Models...) shows each model&apos;s license; its Hugging Face page button opens the model&apos;s page.</source>
        <translation>Los modelos de MidiCreator, Song Plan y Transcribe se descargan bajo demanda y están sujetos a las licencias de sus autores. La ventana Modelos nativos (Modelos...) muestra la licencia de cada modelo; su botón de la página de Hugging Face abre la página del modelo.</translation>
    </message>
    <message>
        <source>AI-powered fork by %1</source>
        <translation>Fork con IA de %1</translation>
    </message>
    <message>
        <source>the models converted for the editor and its ONNX Runtime</source>
        <translation>los modelos convertidos para el editor y su ONNX Runtime</translation>
    </message>
    <message>
        <source>Based on MidiEditor by %1</source>
        <translation>Basado en MidiEditor de %1</translation>
    </message>
    <message>
        <source>Original MidiEditor by</source>
        <comment>About dialog heading: the author&apos;s name follows</comment>
        <translation>MidiEditor original de</translation>
    </message>
    <message>
        <source>Website: %1</source>
        <translation>Sitio web: %1</translation>
    </message>
    <message>
        <source>Fork Heritage</source>
        <comment>About dialog heading: the projects this one comes from</comment>
        <translation>Origen del fork</translation>
    </message>
    <message>
        <source>Contributors</source>
        <comment>About dialog: heading</comment>
        <translation>Colaboradores</translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>About dialog: heading</comment>
        <translation>Créditos</translation>
    </message>
    <message>
        <source>3D icons by %1</source>
        <translation>Iconos 3D de %1</translation>
    </message>
    <message>
        <source>Flat icons designed by %1</source>
        <translation>Iconos planos diseñados por %1</translation>
    </message>
    <message>
        <source>Metronome sound by %1</source>
        <translation>Sonido del metrónomo de %1</translation>
    </message>
    <message>
        <source>Third party Libraries</source>
        <comment>About dialog: heading</comment>
        <translation>Bibliotecas de terceros</translation>
    </message>
</context>
<context>
    <name>AdditionalMidiSettingsWidget</name>
    <message>
        <source>Additional Midi Settings</source>
        <translation>Configuración MIDI adicional</translation>
    </message>
    <message>
        <source>Default ticks per quarter note:</source>
        <translation>Ticks por negra predeterminados:</translation>
    </message>
    <message>
        <source>Note: There aren&apos;t many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files.</source>
        <translation>Nota: hay pocos motivos para cambiar esto. Los archivos MIDI tienen una resolución que indica cuántos ticks caben en una negra. Valores más altos = más detalle. Pueden hacer falta valores más bajos por compatibilidad. Solo afecta a los archivos nuevos.</translation>
    </message>
    <message>
        <source>Manually stop notes</source>
        <translation>Detener las notas manualmente</translation>
    </message>
    <message>
        <source>Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly).</source>
        <translation>Nota: la opción anterior no debería activarse en general. Solo hace falta si el botón de detener no detiene la reproducción como se espera (por ejemplo, cuando algunas notas no se detienen correctamente).</translation>
    </message>
    <message>
        <source>Smooth playback scrolling</source>
        <translation>Desplazamiento suave durante la reproducción</translation>
    </message>
    <message>
        <source>Modern grid snap (snap to the nearest grid line)</source>
        <translation>Ajuste moderno a la cuadrícula (ajustar a la línea de cuadrícula más cercana)</translation>
    </message>
    <message>
        <source>With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line).</source>
        <translation>Con el Imán activado: el modo moderno ajusta las notas con firmeza a la línea de cuadrícula más cercana (como en un DAW), también al dibujar notas nuevas. Desactívalo para el comportamiento clásico (atracción magnética solo cerca de una línea de cuadrícula).</translation>
    </message>
    <message>
        <source>Metronome loudness:</source>
        <translation>Volumen del metrónomo:</translation>
    </message>
    <message>
        <source>Start command:</source>
        <translation>Comando de inicio:</translation>
    </message>
    <message>
        <source>The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below.</source>
        <translation>El comando de inicio sirve para iniciar componentes de software adicionales (por ejemplo, sintetizadores MIDI) cada vez que se inicia MidiEditor. Puedes ver la salida del software o script iniciado en el campo de abajo.</translation>
    </message>
</context>
<context>
    <name>AgentRunner</name>
    <message>
        <source>Model does not support tool calling — pick a different model in Settings → AI, or switch to Simple mode for this request. (Provider response: %1)</source>
        <translation>El modelo no admite llamadas a herramientas — elige otro modelo en Configuración → IA o cambia al modo simple para esta solicitud. (Respuesta del proveedor: %1)</translation>
    </message>
    <message>
        <source>Agent stopped because the model repeated the same write tool call without making progress. Try again with a shorter request or a different model.</source>
        <translation>El agente se detuvo porque el modelo repitió la misma llamada a una herramienta de escritura sin avanzar. Inténtalo de nuevo con una solicitud más corta o con otro modelo.</translation>
    </message>
    <message>
        <source>Agent stopped: setup steps were applied but the model did not produce musical notes after repeated attempts. Try a different model (Claude, Gemini, GPT-5.4) or refine the prompt.</source>
        <translation>El agente se detuvo: se aplicaron los pasos de preparación, pero el modelo no produjo notas musicales tras varios intentos. Prueba con otro modelo (Claude, Gemini, GPT-5.4) o ajusta el prompt.</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (tras %n reintento)</numerusform>
            <numerusform>%1 (tras %n reintentos)</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent is already running.</source>
        <translation>El agente ya está en ejecución.</translation>
    </message>
    <message>
        <source>Agent cancelled by user.</source>
        <translation>Agente cancelado por el usuario.</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step of the Agent Steps pane, %2 = the title of the tab the step works in</extracomment>
        <translation>%1 [en %2]</translation>
    </message>
    <message>
        <source>%1 (dry run)</source>
        <extracomment>a step label of a tool call that only reports what it would change</extracomment>
        <translation>%1 (simulacro)</translation>
    </message>
    <message>
        <source>New track</source>
        <translation>Nueva pista</translation>
    </message>
    <message>
        <source>New track — %1</source>
        <translation>Nueva pista — %1</translation>
    </message>
    <message>
        <source>Write — bars %1-%2 (pick a variant in the window)</source>
        <translation>Escribir — compases %1-%2 (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Write: %1 — bars %2-%3 (pick a variant in the window)</source>
        <translation>Escribir: %1 — compases %2-%3 (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Write — from bar %1 (pick a variant in the window)</source>
        <translation>Escribir — desde el compás %1 (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Write: %1 — from bar %2 (pick a variant in the window)</source>
        <translation>Escribir: %1 — desde el compás %2 (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Write (pick a variant in the window)</source>
        <translation>Escribir (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Write: %1 (pick a variant in the window)</source>
        <translation>Escribir: %1 (elige una variante en la ventana)</translation>
    </message>
    <message>
        <source>Create track</source>
        <translation>Crear pista</translation>
    </message>
    <message>
        <source>Create track — %1</source>
        <translation>Crear pista — %1</translation>
    </message>
    <message numerus="yes">
        <source>Insert events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Insertar eventos — Pista %1 (%n evento)</numerusform>
            <numerusform>Insertar eventos — Pista %1 (%n eventos)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Replace events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Reemplazar eventos — Pista %1 (%n evento)</numerusform>
            <numerusform>Reemplazar eventos — Pista %1 (%n eventos)</numerusform>
        </translation>
    </message>
    <message>
        <source>Delete events — Track %1</source>
        <translation>Eliminar eventos — Pista %1</translation>
    </message>
    <message numerus="yes">
        <source>Delete selected events — %n by index</source>
        <translation>
            <numerusform>Eliminar eventos seleccionados — %n por índice</numerusform>
            <numerusform>Eliminar eventos seleccionados — %n por índice</numerusform>
        </translation>
    </message>
    <message>
        <source>Rename track — Track %1 → %2</source>
        <translation>Cambiar nombre de pista — Pista %1 → %2</translation>
    </message>
    <message>
        <source>Set channel — Track %1 → Ch %2</source>
        <translation>Asignar canal — Pista %1 → Can. %2</translation>
    </message>
    <message>
        <source>Remove track — Track %1</source>
        <translation>Quitar pista — Pista %1</translation>
    </message>
    <message>
        <source>Read selection</source>
        <translation>Leer selección</translation>
    </message>
    <message>
        <source>Set tempo — %1 µs/quarter</source>
        <translation>Fijar tempo — %1 µs/negra</translation>
    </message>
    <message>
        <source>Set tempo — %1 BPM</source>
        <translation>Fijar tempo — %1 BPM</translation>
    </message>
    <message>
        <source>Set tempo</source>
        <translation>Fijar tempo</translation>
    </message>
    <message>
        <source>Read timing map</source>
        <translation>Leer mapa de tiempos</translation>
    </message>
    <message>
        <source>Set time signature — %1/%2</source>
        <translation>Fijar indicación de compás — %1/%2</translation>
    </message>
    <message>
        <source>Set time signature</source>
        <translation>Fijar indicación de compás</translation>
    </message>
    <message>
        <source>Move events — Track %1 → Track %2</source>
        <translation>Mover eventos — Pista %1 → Pista %2</translation>
    </message>
    <message>
        <source>Search manual</source>
        <translation>Buscar en el manual</translation>
    </message>
    <message>
        <source>Search manual — &quot;%1&quot;</source>
        <translation>Buscar en el manual — “%1”</translation>
    </message>
    <message>
        <source>Read manual — %1</source>
        <translation>Leer el manual — %1</translation>
    </message>
    <message>
        <source>Read MidiCreator guide — %1</source>
        <translation>Leer la guía de MidiCreator — %1</translation>
    </message>
    <message>
        <source>Transpose %1 st + fold to C3-C6</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transponer %1 st + ajustar a C3-C6</translation>
    </message>
    <message>
        <source>Transpose %1 st</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transponer %1 st</translation>
    </message>
    <message>
        <source>Split chords — Track %1 → voice tracks</source>
        <translation>Dividir acordes — Pista %1 → pistas de voces</translation>
    </message>
    <message>
        <source>Copy notes — Track %1 → Track %2</source>
        <translation>Copiar notas — Pista %1 → Pista %2</translation>
    </message>
    <message>
        <source>Convert tempo — %1 → %2 BPM</source>
        <translation>Convertir tempo — %1 → %2 BPM</translation>
    </message>
    <message>
        <source>Convert tempo — to %1 BPM</source>
        <translation>Convertir tempo — a %1 BPM</translation>
    </message>
    <message>
        <source>Convert tempo</source>
        <translation>Convertir tempo</translation>
    </message>
    <message>
        <source>Thin tempo map</source>
        <translation>Simplificar mapa de tempo</translation>
    </message>
    <message>
        <source>Query events — Track %1</source>
        <translation>Consultar eventos — Pista %1</translation>
    </message>
    <message>
        <source>Get track info</source>
        <translation>Obtener información de pista</translation>
    </message>
    <message>
        <source>Get editor state</source>
        <translation>Obtener estado del editor</translation>
    </message>
    <message>
        <source>List open documents</source>
        <translation>Listar documentos abiertos</translation>
    </message>
    <message>
        <source>Read document overview — #%1</source>
        <translation>Leer resumen del documento — #%1</translation>
    </message>
    <message numerus="yes">
        <source>Import %n track(s) — from document #%1</source>
        <translation>
            <numerusform>Importar %n pista — del documento #%1</numerusform>
            <numerusform>Importar %n pistas — del documento #%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Import tracks — from document #%1</source>
        <translation>Importar pistas — del documento #%1</translation>
    </message>
    <message>
        <source>Save document</source>
        <translation>Guardar documento</translation>
    </message>
    <message>
        <source>Save as new file</source>
        <translation>Guardar como archivo nuevo</translation>
    </message>
    <message>
        <source>Save as — %1</source>
        <translation>Guardar como — %1</translation>
    </message>
    <message>
        <source>New document</source>
        <translation>Nuevo documento</translation>
    </message>
    <message>
        <source>Open document</source>
        <translation>Abrir documento</translation>
    </message>
    <message>
        <source>Open document — %1</source>
        <translation>Abrir documento — %1</translation>
    </message>
    <message>
        <source>Close document — #%1</source>
        <translation>Cerrar documento — #%1</translation>
    </message>
    <message>
        <source>⇄ SWITCH DOCUMENT → #%1</source>
        <extracomment>written in capitals on purpose - it stands out among the other steps</extracomment>
        <translation>⇄ CAMBIAR DE DOCUMENTO → #%1</translation>
    </message>
    <message>
        <source>Validate FFXIV constraints</source>
        <translation>Validar restricciones de FFXIV</translation>
    </message>
    <message>
        <source>Delete colliding notes (FFXIV)</source>
        <translation>Eliminar notas que colisionan (FFXIV)</translation>
    </message>
    <message>
        <source>Setup channel pattern &amp; guitar switches</source>
        <translation>Configurar patrón de canales y cambios de guitarra</translation>
    </message>
    <message>
        <source>Convert GM drums — Track %1</source>
        <translation>Convertir batería GM — Pista %1</translation>
    </message>
    <message>
        <source>Clone document</source>
        <translation>Clonar documento</translation>
    </message>
    <message numerus="yes">
        <source>Agent stopped at step limit (%n step(s)).</source>
        <translation>
            <numerusform>El agente se detuvo en el límite de pasos (%n paso).</numerusform>
            <numerusform>El agente se detuvo en el límite de pasos (%n pasos).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiClient</name>
    <message>
        <source>No API key configured. Please set your API key in Settings.</source>
        <translation>No hay ninguna clave de API configurada. Introduce tu clave de API en Configuración.</translation>
    </message>
    <message>
        <source>A request is already in progress.</source>
        <translation>Ya hay una solicitud en curso.</translation>
    </message>
    <message>
        <source>No API key configured.</source>
        <translation>No hay ninguna clave de API configurada.</translation>
    </message>
    <message>
        <source>Connection test timed out. The server did not answer in time - with a local model this can simply mean it is still loading.</source>
        <translation>Tiempo de espera agotado en la prueba de conexión. El servidor no respondió a tiempo; con un modelo local puede significar simplemente que aún se está cargando.</translation>
    </message>
    <message>
        <source>Request timed out. The prompt may be too complex for this model, or the provider is slow. Try a simpler prompt or a different model.</source>
        <translation>Tiempo de espera agotado en la solicitud. Puede que el prompt sea demasiado complejo para este modelo o que el proveedor sea lento. Prueba con un prompt más sencillo o con otro modelo.</translation>
    </message>
    <message>
        <source>Invalid API key. Please check your key in Settings.</source>
        <translation>Clave de API no válida. Comprueba tu clave en Configuración.</translation>
    </message>
    <message>
        <source>You exceeded your current quota, please check your plan and billing details.</source>
        <translation>Has superado tu cuota actual; comprueba tu plan y los detalles de facturación.</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Please wait a moment and try again - if it keeps happening, check your provider quota or switch model.</source>
        <translation>Se alcanzó el límite de solicitudes de %1. Espera un momento y vuelve a intentarlo; si sigue ocurriendo, comprueba la cuota de tu proveedor o cambia de modelo.</translation>
    </message>
    <message>
        <source>The model produced a tool call that %1 could not parse - usually because one call tried to write too much and ran out of context. Ask for a smaller step (one track, a few bars at a time), or give the model a larger context window. Server said: %2</source>
        <translation>El modelo generó una llamada a herramienta que %1 no pudo interpretar, normalmente porque una sola llamada intentó escribir demasiado y se quedó sin contexto. Pide un paso más pequeño (una pista, unos pocos compases cada vez) o dale al modelo una ventana de contexto mayor. El servidor respondió: %2</translation>
    </message>
    <message>
        <source>%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.</source>
        <translation>%1 está ocupado o no disponible temporalmente (HTTP %2). Inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>Can&apos;t reach the Ollama server at %1. Is Ollama installed and running? Start it (run &quot;ollama serve&quot; or launch the Ollama app), then try again. See the manual for local-AI setup.</source>
        <translation>No se pudo conectar con el servidor de Ollama en %1. ¿Está Ollama instalado y en ejecución? Inícialo (ejecuta “ollama serve” o abre la aplicación Ollama) y vuelve a intentarlo. Consulta el manual para configurar la IA local.</translation>
    </message>
    <message>
        <source>Unable to connect to the API. Please check your internet connection.</source>
        <translation>No se pudo conectar con la API. Comprueba tu conexión a internet.</translation>
    </message>
    <message>
        <source>Network hiccup talking to %1. Please try again.</source>
        <translation>Fallo de red al comunicarse con %1. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>API error (HTTP %1): %2</source>
        <translation>Error de API (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Rate limited - retrying in %1 s (%2/%3)...</source>
        <translation>Límite de solicitudes alcanzado - reintentando en %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Service busy - retrying in %1 s (%2/%3)...</source>
        <translation>Servicio ocupado - reintentando en %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Try again in about %2 s - this is your provider account&apos;s limit, not a bug. Check your quota or switch model if it persists.</source>
        <translation>Se alcanzó el límite de solicitudes de %1. Inténtalo de nuevo en unos %2 s; es el límite de la cuenta de tu proveedor, no un error. Comprueba tu cuota o cambia de modelo si persiste.</translation>
    </message>
    <message>
        <source>Invalid response from API.</source>
        <translation>Respuesta no válida de la API.</translation>
    </message>
    <message>
        <source>Connection successful! Model: %1</source>
        <translation>¡Conexión correcta! Modelo: %1</translation>
    </message>
    <message>
        <source>Claude ended without output (stop_reason=%1) - the model returned no text and no tool call.</source>
        <translation>Claude terminó sin salida (stop_reason=%1): el modelo no devolvió texto ni llamada a herramienta.</translation>
    </message>
    <message>
        <source>Empty response from API.</source>
        <translation>Respuesta vacía de la API.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). Try a simpler request, reduce the number of tracks/measures, or increase the token limit in Settings.</source>
        <translation>La respuesta se truncó (se alcanzó el límite de tokens de salida). Prueba con una solicitud más sencilla, reduce el número de pistas o compases, o aumenta el límite de tokens en Configuración.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). This request may be too complex for Simple mode. Switch to Agent mode for large compositions.</source>
        <translation>La respuesta se truncó (se alcanzó el límite de tokens de salida). Puede que esta solicitud sea demasiado compleja para el modo simple. Cambia al modo agente para composiciones grandes.</translation>
    </message>
    <message>
        <source>Request timed out - no more data arrived from the server. With a local model the answer may simply need longer than the current limit; with a remote provider the connection dropped.</source>
        <translation>Tiempo de espera agotado en la solicitud: el servidor no envió más datos. Con un modelo local, la respuesta puede simplemente necesitar más tiempo que el límite actual; con un proveedor remoto, la conexión se interrumpió.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection changed to the ChatGPT plan meanwhile. Please send the request again.</source>
        <translation>Error de streaming (%1) y la conexión de IA cambió a la suscripción de ChatGPT mientras tanto. Envía la solicitud de nuevo.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection settings changed meanwhile. Please send the request again.</source>
        <translation>Error de streaming (%1) y la configuración de la conexión de IA cambió mientras tanto. Envía la solicitud de nuevo.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) — retrying without streaming…</source>
        <translation>Error de streaming (%1) — reintentando sin streaming…</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2 %3</source>
        <translation>Error de streaming (HTTP %1): %2 %3</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2</source>
        <translation>Error de streaming (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Gemini streaming error (HTTP %1): %2
%3</source>
        <translation>Error de streaming de Gemini (HTTP %1): %2
%3</translation>
    </message>
    <message>
        <source>The answer reached the output token limit before it was complete. Ask for less at once, raise or switch off the token limit in Settings, or use Agent mode for large compositions.</source>
        <translation>La respuesta alcanzó el límite de tokens de salida antes de completarse. Pide menos cosas a la vez, aumenta o desactiva el límite de tokens en Configuración, o usa el modo agente para composiciones grandes.</translation>
    </message>
    <message>
        <source>Streaming error: %1</source>
        <translation>Error de streaming: %1</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.</source>
        <translation>Claude se detuvo a mitad de la respuesta (%1, HTTP %2): %3 Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1): %2</source>
        <translation>Claude se detuvo a mitad de la respuesta (%1): %2</translation>
    </message>
    <message>
        <source>No model selected for the ChatGPT plan. Pick one of your plan&apos;s models in Settings &gt; MidiPilot AI.</source>
        <translation>No hay ningún modelo seleccionado para la suscripción de ChatGPT. Elige uno de los modelos de tu suscripción en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Please check your internet connection.</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT. Comprueba tu conexión a internet.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1). The request was not sent on.</source>
        <translation>La API de la suscripción de ChatGPT respondió con una redirección inesperada (HTTP %1). La solicitud no se reenvió.</translation>
    </message>
    <message>
        <source>Unable to connect to the ChatGPT plan API. Please check your internet connection.</source>
        <translation>No se pudo conectar con la API de la suscripción de ChatGPT. Comprueba tu conexión a internet.</translation>
    </message>
    <message>
        <source>Network error talking to the ChatGPT plan API: %1</source>
        <translation>Error de red al comunicarse con la API de la suscripción de ChatGPT: %1</translation>
    </message>
    <message>
        <source>The model stopped its answer (content filter).</source>
        <translation>El modelo detuvo su respuesta (filtro de contenido).</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended incomplete (%1).</source>
        <translation>La respuesta de la suscripción de ChatGPT terminó incompleta (%1).</translation>
    </message>
    <message>
        <source>no reason given</source>
        <translation>sin motivo indicado</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended without output - the model returned no text and no tool call.</source>
        <translation>La respuesta de la suscripción de ChatGPT terminó sin salida: el modelo no devolvió texto ni llamada a herramienta.</translation>
    </message>
    <message>
        <source>ChatGPT plan busy - retrying in %1 s (%2/%3)...</source>
        <translation>Suscripción de ChatGPT ocupada - reintentando en %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Signed out of ChatGPT - the test was stopped.</source>
        <translation>Sesión de ChatGPT cerrada - se detuvo la prueba.</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Use &quot;Continue with ChatGPT&quot; first.</source>
        <translation>No has iniciado sesión con ChatGPT. Usa primero “Continuar con ChatGPT”.</translation>
    </message>
    <message>
        <source>Signed in, but plan usage was not granted for MidiEditor AI. Grant access in the account card.</source>
        <translation>Sesión iniciada, pero no se concedió el uso de la suscripción para MidiEditor AI. Concede el acceso en la tarjeta de la cuenta.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Tu inicio de sesión de ChatGPT ha caducado. Inicia sesión de nuevo.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT.</translation>
    </message>
    <message>
        <source>Connection test timed out.</source>
        <translation>Tiempo de espera agotado en la prueba de conexión.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1).</source>
        <translation>La API de la suscripción de ChatGPT respondió con una redirección inesperada (HTTP %1).</translation>
    </message>
    <message>
        <source>Unable to reach the ChatGPT plan API: %1</source>
        <translation>No se pudo conectar con la API de la suscripción de ChatGPT: %1</translation>
    </message>
    <message>
        <source>Signed in, but your plan lists no models for MidiEditor AI.</source>
        <translation>Sesión iniciada, pero tu suscripción no incluye ningún modelo para MidiEditor AI.</translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>Sesión iniciada - %n modelo disponible en tu suscripción.</numerusform>
            <numerusform>Sesión iniciada - %n modelos disponibles en tu suscripción.</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - sin sesión iniciada. Inicia sesión con ChatGPT en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - plan usage was not granted for this sign-in. Grant access in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - no se concedió el uso de la suscripción para este inicio de sesión. Concede el acceso en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - tu inicio de sesión ha caducado. Inicia sesión de nuevo en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - the request was stopped because you signed out of ChatGPT.</source>
        <translation>Suscripción de ChatGPT - se detuvo la solicitud porque cerraste la sesión de ChatGPT.</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1)</source>
        <translation>Gemini terminó sin salida (finishReason=%1)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (Gemini produced an invalid function call — try a different model or simpler prompt)</source>
        <translation>Gemini terminó sin salida (finishReason=%1) (Gemini generó una llamada a función no válida — prueba con otro modelo o con un prompt más sencillo)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (response cut off — increase max tokens or reduce request size)</source>
        <translation>Gemini terminó sin salida (finishReason=%1) (respuesta cortada — aumenta el máximo de tokens o reduce el tamaño de la solicitud)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)</source>
        <translation>Gemini terminó sin salida (finishReason=%1) (bloqueado por el filtro de seguridad de Gemini)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (model spent its budget on hidden thinking — try disabling thinking or lowering reasoning effort)</source>
        <translation>Gemini terminó sin salida (finishReason=%1) (el modelo gastó su presupuesto en razonamiento oculto — prueba a desactivar el razonamiento o a bajar el esfuerzo de razonamiento)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (the model returned no text and no tool call — try rephrasing the prompt)</source>
        <translation>Gemini terminó sin salida (finishReason=%1) (el modelo no devolvió texto ni llamada a herramienta — prueba a reformular el prompt)</translation>
    </message>
    <message>
        <source>Your Hugging Face credits are used up (HTTP 402). Wait until the next month&apos;s free credits arrive, or add credits at %1</source>
        <translation>Tus créditos de Hugging Face se han agotado (HTTP 402). Espera a que lleguen los créditos gratuitos del mes siguiente o añade créditos en %1</translation>
    </message>
    <message>
        <source>Hugging Face refused the access token (HTTP 403). It needs the permission &quot;Make calls to Inference Providers&quot;. Edit the token at %1 and try again.</source>
        <translation>Hugging Face rechazó el token de acceso (HTTP 403). Necesita el permiso “Make calls to Inference Providers”. Edita el token en %1 e inténtalo de nuevo.</translation>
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
        <translation>Configuraciones de punto de conexión con nombre: proveedor, URL base, clave de API y modelo.
Al seleccionar una se rellenan los campos de abajo; no se guarda nada hasta que
pulses OK. Si editas un campo después, se vuelve a (Sin perfil).
No hay que confundirlos con los perfiles de prompt, que asocian prompts del sistema
a modelos.</translation>
    </message>
    <message>
        <source>Save as…</source>
        <translation>Guardar como…</translation>
    </message>
    <message>
        <source>Store the current provider, base URL, API key and model under a name.
This is also how a profile is edited: the name of the profile on
screen is pre-filled - keep it to update that profile (you are
asked first), or type a new one to save a copy or rename it.</source>
        <translation>Guarda con un nombre el proveedor, la URL base, la clave de API y el modelo actuales.
Así es también como se edita un perfil: el nombre del perfil que se ve en
pantalla ya está escrito; consérvalo para actualizar ese perfil (antes se te
pregunta) o escribe uno nuevo para guardar una copia o cambiarle el nombre.</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Delete the selected provider profile. The fields keep their values.</source>
        <translation>Elimina el perfil de proveedor seleccionado. Los campos conservan sus valores.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider profile
appears as its own entry - picking one fills base URL, API key and
model from that profile, exactly like picking it in the row above.
The plain &quot;Custom&quot; entry is the unsaved, ad-hoc endpoint.</source>
        <translation>Adónde van las solicitudes. Debajo del separador, cada perfil de proveedor guardado
aparece como una entrada propia; al elegir uno se rellenan la URL base, la clave de API y el
modelo con ese perfil, igual que al elegirlo en la fila de arriba.
La entrada simple “Personalizado” es el punto de conexión improvisado, sin guardar.</translation>
    </message>
    <message>
        <source>Use:</source>
        <extracomment>label before the choice how OpenAI is paid for: &quot;ChatGPT plan&quot; or &quot;API key&quot;</extracomment>
        <translation>Usar:</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>Clave de API</translation>
    </message>
    <message>
        <source>Sign in with your ChatGPT account. Eligible usage counts toward your
ChatGPT plan instead of being billed to an API key.</source>
        <translation>Inicia sesión con tu cuenta de ChatGPT. El uso admisible cuenta para tu
suscripción de ChatGPT en lugar de facturarse a una clave de API.</translation>
    </message>
    <message>
        <source>Use your OpenAI API key. Requests are billed to your OpenAI API account.</source>
        <translation>Usa tu clave de API de OpenAI. Las solicitudes se facturan a tu cuenta de la API de OpenAI.</translation>
    </message>
    <message>
        <source>Not available on this system: signing in with ChatGPT needs a
system signature check that this platform does not provide.</source>
        <translation>No disponible en este sistema: iniciar sesión con ChatGPT necesita una
comprobación de firma del sistema que esta plataforma no ofrece.</translation>
    </message>
    <message>
        <source>Account:</source>
        <translation>Cuenta:</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Actualizar la lista de modelos desde el proveedor</translation>
    </message>
    <message>
        <source>Streaming OK</source>
        <translation>Streaming correcto</translation>
    </message>
    <message>
        <source>Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request.</source>
        <translation>Borra el bloqueo temporal del streaming para el modelo seleccionado y vuelve a probar el streaming en directo en la siguiente solicitud.</translation>
    </message>
    <message>
        <source>Manage favourites…</source>
        <translation>Gestionar favoritos…</translation>
    </message>
    <message>
        <source>Pick the models that should appear in the dropdowns.
Image / audio / video / embedding models are filtered out automatically.</source>
        <translation>Elige los modelos que deben aparecer en las listas desplegables.
Los modelos de imagen, audio, vídeo y embeddings se filtran automáticamente.</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Perfiles de prompt…</translation>
    </message>
    <message>
        <source>Bind a custom system prompt to specific models.
Useful when one model needs different rules than others
(e.g. the shipped &apos;GPT-5.5 Decisive&apos; built-in).</source>
        <translation>Asocia un prompt del sistema personalizado a modelos concretos.
Sirve cuando un modelo necesita reglas distintas de las de otros
(por ejemplo, el perfil integrado “GPT-5.5 Decisive” incluido de serie).</translation>
    </message>
    <message>
        <source>Automatic (the model&apos;s maximum)</source>
        <translation>Automático (el máximo del modelo)</translation>
    </message>
    <message>
        <source>The most tokens one answer may use - thinking counts toward it.
Automatic lets the model use its full output capacity (recommended).
A step caps the cost of a single answer; a step above what the selected
model can write is lowered to the model&apos;s maximum.
Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic.</source>
        <translation>El máximo de tokens que puede usar una respuesta; el razonamiento cuenta dentro de él.
Automático deja que el modelo use toda su capacidad de salida (recomendado).
Un valor fijo limita el coste de una sola respuesta; si supera lo que el
modelo seleccionado puede escribir, se reduce al máximo del modelo.
El modo agente con los modelos GPT-5 y GPT-6 de OpenAI siempre usa Automático.</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Error al actualizar: %1</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Un inicio de sesión de ChatGPT no se puede guardar como perfil de proveedor.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT first (Continue with ChatGPT above).</source>
        <translation>Inicia sesión primero con ChatGPT (Continuar con ChatGPT, arriba).</translation>
    </message>
    <message>
        <source>Already loading your plan&apos;s models...</source>
        <translation>Ya se están cargando los modelos de tu suscripción...</translation>
    </message>
    <message>
        <source>Checking your ChatGPT sign-in (loads the model list, uses no plan usage)...</source>
        <translation>Comprobando tu inicio de sesión de ChatGPT (carga la lista de modelos, no consume uso de la suscripción)...</translation>
    </message>
    <message>
        <source>Loading your plan&apos;s models…</source>
        <translation>Cargando los modelos de tu suscripción…</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Tu inicio de sesión de ChatGPT ha caducado. Inicia sesión de nuevo.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT.</translation>
    </message>
    <message>
        <source>ChatGPT plan: %1</source>
        <translation>Suscripción de ChatGPT: %1</translation>
    </message>
    <message>
        <source>ChatGPT plan check failed: %1</source>
        <translation>Error al comprobar la suscripción de ChatGPT: %1</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.</source>
        <translation>El streaming en directo falló para este modelo en los modos simple y agente durante esta sesión. Selecciónalo y haz clic en Forzar streaming para volver a intentarlo.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.</source>
        <translation>El streaming en directo falló en el modo simple durante esta sesión. El modo agente sigue usando streaming. Selecciónalo y haz clic en Forzar streaming para reintentar el modo simple.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.</source>
        <translation>El streaming en directo falló en el modo agente durante esta sesión. El modo simple sigue usando streaming. Selecciónalo y haz clic en Forzar streaming para reintentar el modo agente.</translation>
    </message>
    <message>
        <source>(click refresh to load your plan&apos;s models)</source>
        <translation>(haz clic en actualizar para cargar los modelos de tu suscripción)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(inicia sesión para cargar los modelos de tu suscripción)</translation>
    </message>
    <message>
        <source>Force Streaming (Simple + Agent blocked)</source>
        <translation>Forzar streaming (modo simple y agente bloqueados)</translation>
    </message>
    <message>
        <source>Streaming was disabled for this model in both Simple and Agent mode this session.</source>
        <translation>El streaming se desactivó para este modelo en los modos simple y agente durante esta sesión.</translation>
    </message>
    <message>
        <source>Force Streaming (Simple Mode blocked)</source>
        <translation>Forzar streaming (modo simple bloqueado)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Simple Mode this session. Agent Mode still streams.</source>
        <translation>El streaming se desactivó para el modo simple durante esta sesión. El modo agente sigue usando streaming.</translation>
    </message>
    <message>
        <source>Force Streaming (Agent Mode blocked)</source>
        <translation>Forzar streaming (modo agente bloqueado)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Agent Mode this session. Simple Mode still streams.</source>
        <translation>El streaming se desactivó para el modo agente durante esta sesión. El modo simple sigue usando streaming.</translation>
    </message>
    <message>
        <source>Not used with the ChatGPT plan</source>
        <translation>No se usa con la suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>This model: up to %1 - used instead</source>
        <translation>Este modelo: hasta %1 - se usa en su lugar</translation>
    </message>
    <message>
        <source>This model: up to %1</source>
        <translation>Este modelo: hasta %1</translation>
    </message>
    <message>
        <source>Models: enter a base URL, then click 🔄 to fetch them</source>
        <translation>Modelos: introduce una URL base y haz clic en 🔄 para obtenerlos</translation>
    </message>
    <message>
        <source>Models: sign in, then click 🔄 to load your plan&apos;s models</source>
        <translation>Modelos: inicia sesión y haz clic en 🔄 para cargar los modelos de tu suscripción</translation>
    </message>
    <message>
        <source>Models: built-in list (click 🔄 to fetch from provider)</source>
        <translation>Modelos: lista integrada (haz clic en 🔄 para obtenerlos del proveedor)</translation>
    </message>
    <message>
        <source>today</source>
        <translation>hoy</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>ayer</translation>
    </message>
    <message>
        <source>Enter the endpoint&apos;s base URL first.</source>
        <translation>Introduce primero la URL base del punto de conexión.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Obteniendo modelos de %1…</translation>
    </message>
    <message>
        <source>(not used with the ChatGPT plan)</source>
        <translation>(no se usa con la suscripción de ChatGPT)</translation>
    </message>
    <message>
        <source>(not required for Ollama)</source>
        <translation>(no es necesaria para Ollama)</translation>
    </message>
    <message>
        <source>(not required for a local endpoint)</source>
        <translation>(no es necesaria para un punto de conexión local)</translation>
    </message>
    <message>
        <source>(No profile)</source>
        <translation>(Sin perfil)</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>Modelos MIDI</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile&apos;s token - chosen on the %1 page.</source>
        <translation>Los modelos MIDI (MidiCreator, Song Plan) se ejecutan en los Spaces con el token de este perfil, elegido en la página %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this profile&apos;s token: choose it on the %1 page.</source>
        <translation>Los modelos MIDI (MidiCreator, Song Plan) pueden ejecutarse en los Spaces con el token de este perfil: elígelo en la página %1.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; loaded into the fields.</source>
        <translation>Perfil de proveedor “%1” cargado en los campos.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Guardar perfil de proveedor</translation>
    </message>
    <message>
        <source>Save or update provider profile</source>
        <translation>Guardar o actualizar perfil de proveedor</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model).
Keep the name to update that profile, or type a new one to save a copy:</source>
        <translation>Nombre de este punto de conexión (proveedor, URL base, clave de API y modelo).
Conserva el nombre para actualizar ese perfil o escribe uno nuevo para guardar una copia:</translation>
    </message>
    <message>
        <source>Please enter a name for the profile.</source>
        <translation>Introduce un nombre para el perfil.</translation>
    </message>
    <message>
        <source>Update provider profile</source>
        <translation>Actualizar perfil de proveedor</translation>
    </message>
    <message>
        <source>Update the provider profile &quot;%1&quot;?

Its provider, base URL, API key and model are replaced by what the fields show now.</source>
        <translation>¿Actualizar el perfil de proveedor “%1”?

Su proveedor, URL base, clave de API y modelo se sustituyen por lo que muestran ahora los campos.</translation>
    </message>
    <message>
        <source>Could not store the profile.</source>
        <translation>No se pudo guardar el perfil.</translation>
    </message>
    <message>
        <source>Rename provider profile</source>
        <translation>Cambiar nombre de perfil de proveedor</translation>
    </message>
    <message>
        <source>&quot;%1&quot; was saved, and the profile &quot;%2&quot; still describes the same endpoint.

Delete &quot;%2&quot; as well, so &quot;%1&quot; simply replaces it? Answer No to keep both.</source>
        <translation>Se guardó “%1” y el perfil “%2” sigue describiendo el mismo punto de conexión.

¿Eliminar también “%2” para que “%1” lo reemplace sin más? Responde No para conservar ambos.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; saved.</source>
        <translation>Perfil de proveedor “%1” guardado.</translation>
    </message>
    <message>
        <source>Delete provider profile</source>
        <translation>Eliminar perfil de proveedor</translation>
    </message>
    <message>
        <source>Delete the provider profile &quot;%1&quot;? The fields keep their current values.</source>
        <translation>¿Eliminar el perfil de proveedor “%1”? Los campos conservan sus valores actuales.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; deleted.</source>
        <translation>Perfil de proveedor “%1” eliminado.</translation>
    </message>
    <message numerus="yes">
        <source>%Ln token(s)</source>
        <translation>
            <numerusform>%Ln token</numerusform>
            <numerusform>%Ln tokens</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>Sesión iniciada - %n modelo disponible en tu suscripción.</numerusform>
            <numerusform>Sesión iniciada - %n modelos disponibles en tu suscripción.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>hace %n día</numerusform>
            <numerusform>hace %n días</numerusform>
        </translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1 — refresh recommended</source>
        <translation>Modelos de tu suscripción de ChatGPT, actualizados %1 — se recomienda actualizar</translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1</source>
        <translation>Modelos de tu suscripción de ChatGPT, actualizados %1</translation>
    </message>
    <message>
        <source>Models updated %1 — refresh recommended</source>
        <translation>Modelos actualizados %1 — se recomienda actualizar</translation>
    </message>
    <message>
        <source>Models updated %1</source>
        <translation>Modelos actualizados %1</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Plan usage is not granted yet - use &quot;Grant access&quot; above.</source>
        <translation>Todavía no se ha concedido el uso de la suscripción; usa “Conceder acceso”, arriba.</translation>
    </message>
    <message>
        <source>The selected model &quot;%1&quot; is not on your plan&apos;s list.</source>
        <translation>El modelo seleccionado “%1” no está en la lista de tu suscripción.</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Simple+Agente)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Simple)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agente)</translation>
    </message>
    <message>
        <source>Ollama (local)</source>
        <translation>Ollama (local)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>Provider profile:</source>
        <translation>Perfil de proveedor:</translation>
    </message>
    <message>
        <source>Provider:</source>
        <translation>Proveedor:</translation>
    </message>
    <message>
        <source>Base URL:</source>
        <translation>URL base:</translation>
    </message>
    <message>
        <source>API Key:</source>
        <translation>Clave de API:</translation>
    </message>
    <message>
        <source>Show</source>
        <extracomment>button: show the API key in plain text</extracomment>
        <translation>Mostrar</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message>
        <source>Token Limit:</source>
        <translation>Límite de tokens:</translation>
    </message>
    <message>
        <source>Thinking:</source>
        <translation>Razonamiento:</translation>
    </message>
    <message>
        <source>Enable reasoning (for o-series and GPT-5.x models)</source>
        <translation>Activar el razonamiento (para los modelos de la serie o y GPT-5.x)</translation>
    </message>
    <message>
        <source>Reasoning Effort:</source>
        <translation>Esfuerzo de razonamiento:</translation>
    </message>
    <message>
        <source>None (no reasoning, fastest)</source>
        <translation>Ninguno (sin razonamiento, lo más rápido)</translation>
    </message>
    <message>
        <source>Low (fast, less thorough)</source>
        <translation>Bajo (rápido, menos minucioso)</translation>
    </message>
    <message>
        <source>Medium (balanced)</source>
        <translation>Medio (equilibrado)</translation>
    </message>
    <message>
        <source>High (thorough, slower)</source>
        <translation>Alto (minucioso, más lento)</translation>
    </message>
    <message>
        <source>Extra High (most thorough)</source>
        <translation>Muy alto (el más minucioso)</translation>
    </message>
    <message>
        <source>Max (GPT-6 Astra, Claude; other models use Extra High)</source>
        <translation>Máximo (GPT-6 Astra, Claude; los demás modelos usan Muy alto)</translation>
    </message>
    <message>
        <source>Live Streaming:</source>
        <translation>Streaming en directo:</translation>
    </message>
    <message>
        <source>Context Range:</source>
        <translation>Rango de contexto:</translation>
    </message>
    <message>
        <source>FFXIV Mode:</source>
        <translation>Modo FFXIV:</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode</source>
        <translation>Activar el modo Interpretación de bardo de FFXIV</translation>
    </message>
    <message>
        <source>System Prompts:</source>
        <translation>Prompts del sistema:</translation>
    </message>
    <message>
        <source>Edit System Prompts...</source>
        <translation>Editar prompts del sistema...</translation>
    </message>
    <message>
        <source>Open the system prompt editor to customize AI behavior</source>
        <translation>Abre el editor de prompts del sistema para personalizar el comportamiento de la IA</translation>
    </message>
    <message>
        <source>Agent Max Steps:</source>
        <translation>Máx. de pasos del agente:</translation>
    </message>
    <message>
        <source>Limit steps per request</source>
        <translation>Limitar pasos por solicitud</translation>
    </message>
    <message>
        <source>AI saves your file:</source>
        <translation>La IA guarda tu archivo:</translation>
    </message>
    <message>
        <source>Ask each time</source>
        <translation>Preguntar cada vez</translation>
    </message>
    <message>
        <source>Always save a copy</source>
        <translation>Guardar siempre una copia</translation>
    </message>
    <message>
        <source>Always overwrite</source>
        <translation>Sobrescribir siempre</translation>
    </message>
    <message>
        <source>No extra context</source>
        <translation>Sin contexto adicional</translation>
    </message>
    <message>
        <source>&lt;b&gt;MCP Server&lt;/b&gt;</source>
        <translation>&lt;b&gt;Servidor MCP&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Enable:</source>
        <translation>Activar:</translation>
    </message>
    <message>
        <source>Start MCP server on launch</source>
        <translation>Iniciar el servidor MCP al arrancar</translation>
    </message>
    <message>
        <source>Port:</source>
        <translation>Puerto:</translation>
    </message>
    <message>
        <source>TCP port for the MCP server (localhost only).</source>
        <translation>Puerto TCP del servidor MCP (solo localhost).</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Detenido</translation>
    </message>
    <message>
        <source>Auth Token:</source>
        <translation>Token de autenticación:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Generar</translation>
    </message>
    <message>
        <source>Client Config:</source>
        <translation>Configuración del cliente:</translation>
    </message>
    <message>
        <source>Copy MCP Config to Clipboard</source>
        <translation>Copiar la configuración MCP al portapapeles</translation>
    </message>
    <message>
        <source>Copied!</source>
        <translation>¡Copiado!</translation>
    </message>
    <message>
        <source>Test Connection</source>
        <translation>Probar conexión</translation>
    </message>
    <message>
        <source>Please enter an API key first.</source>
        <translation>Introduce primero una clave de API.</translation>
    </message>
    <message>
        <source>Testing connection...</source>
        <translation>Probando la conexión...</translation>
    </message>
    <message>
        <source>Hide</source>
        <extracomment>button: hide the API key again</extracomment>
        <translation>Ocultar</translation>
    </message>
    <message>
        <source>MidiPilot AI</source>
        <translation>MidiPilot AI</translation>
    </message>
    <message>
        <source>Configure the AI API connection for MidiPilot. Select your provider, enter an API key (if required), and choose a model.</source>
        <translation>Configura la conexión con la API de IA para MidiPilot. Elige tu proveedor, introduce una clave de API (si hace falta) y elige un modelo.</translation>
    </message>
    <message>
        <source>Stream agent responses live (text + tool-call arguments)</source>
        <translation>Mostrar en directo las respuestas del agente</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot streams the AI&apos;s response token-by-token instead of waiting for the full reply. Recommended; turn off only if your network is flaky or your provider&apos;s SSE implementation is buggy.
The ChatGPT plan always streams - OpenAI requires it for plan requests - whatever this setting says.</source>
        <translation>Si está activado, MidiPilot muestra la respuesta de la IA token a token en lugar de esperar a la respuesta completa. Recomendado; desactívalo solo si tu red es inestable o la implementación de SSE de tu proveedor tiene errores.
La suscripción de ChatGPT siempre usa streaming (OpenAI lo exige para sus solicitudes), sea cual sea este ajuste.</translation>
    </message>
    <message numerus="yes">
        <source> measure(s)</source>
        <comment>spin box suffix</comment>
        <extracomment>spin box suffix after the number of measures (with its leading space)</extracomment>
        <translation>
            <numerusform> compás</numerusform>
            <numerusform> compases</numerusform>
        </translation>
    </message>
    <message>
        <source>Off (no surrounding context)</source>
        <translation>Desactivado (sin contexto circundante)</translation>
    </message>
    <message>
        <source>Number of measures before and after the cursor to include as context.
Higher values give the AI more musical context but cost more tokens.
Set to 0 to disable surrounding context.</source>
        <translation>Número de compases antes y después del cursor que se incluyen como contexto.
Con valores más altos la IA recibe más contexto musical, pero cuesta más tokens.
Pon 0 para desactivar el contexto circundante.</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:
- All notes in C3-C6 (MIDI 48-84), player auto-transposes
- Monophonic per track (one note at a time)
- Track names must match valid instrument names
- Drums are separate tonal tracks (no GM drum kit)
- Each track needs its own channel with program_change at tick 0</source>
        <translation>Si está activado, MidiPilot ajusta la salida a las reglas de Interpretación de bardo de FFXIV:
- Todas las notas en C3-C6 (MIDI 48-84); el reproductor transpone automáticamente
- Monofónico por pista (una nota a la vez)
- Los nombres de pista deben coincidir con nombres de instrumento válidos
- La batería se reparte en pistas tonales separadas (sin kit de batería GM)
- Cada pista necesita su propio canal con program_change en el tick 0</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>system prompts: customised</comment>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>Default</source>
        <comment>system prompts: the built-in ones</comment>
        <translation>Predeterminado</translation>
    </message>
    <message>
        <source>Off: the Agent keeps working until the task is done - Stop in the panel
ends a run at any time. On: at the number set, the Agent asks whether
to continue.</source>
        <translation>Desactivado: el agente sigue trabajando hasta terminar la tarea; Detener en el panel
detiene una ejecución en cualquier momento. Activado: al llegar al número indicado, el agente pregunta si
debe continuar.</translation>
    </message>
    <message>
        <source>Steps (rounds of tool calls) per request before the Agent asks whether
to continue (1-999).</source>
        <translation>Pasos (rondas de llamadas a herramientas) por solicitud antes de que el agente pregunte si
debe continuar (1-999).</translation>
    </message>
    <message>
        <source>When MidiPilot or an MCP client saves a document you opened from a MIDI file:
- Ask each time: the AI asks you whether to overwrite the file or save a copy
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); your answer counts for that tab.
- Always save a copy: the file stays untouched, the tab continues on the copy.
- Always overwrite: the file itself is saved, like Ctrl+S.
Other files are never overwritten by the AI.</source>
        <extracomment>the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)</extracomment>
        <translation>Cuando MidiPilot o un cliente MCP guarda un documento que abriste desde un archivo MIDI:
- Preguntar cada vez: la IA te pregunta si quieres sobrescribir el archivo o guardar una copia
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); tu respuesta vale para esa pestaña.
- Guardar siempre una copia: el archivo no se toca y la pestaña continúa con la copia.
- Sobrescribir siempre: se guarda el propio archivo, como con Ctrl+S.
La IA nunca sobrescribe otros archivos.</translation>
    </message>
    <message numerus="yes">
        <source>±%n measure(s) around cursor</source>
        <translation>
            <numerusform>±%n compás alrededor del cursor</numerusform>
            <numerusform>±%n compases alrededor del cursor</numerusform>
        </translation>
    </message>
    <message>
        <source>When enabled, MidiEditor exposes its MIDI editing tools via the
Model Context Protocol (MCP). Any MCP-compatible AI client
(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect
and use the tools to edit MIDI files.</source>
        <translation>Si está activado, MidiEditor ofrece sus herramientas de edición MIDI mediante el
Model Context Protocol (MCP). Cualquier cliente de IA compatible con MCP
(Claude Desktop, VS Code Copilot, Cursor, etc.) puede conectarse
y usar las herramientas para editar archivos MIDI.</translation>
    </message>
    <message>
        <source>(optional - leave empty for no auth)</source>
        <translation>(opcional: déjalo vacío para no usar autenticación)</translation>
    </message>
    <message>
        <source>Optional Bearer token for authentication.
If set, MCP clients must include it in the Authorization header.</source>
        <translation>Token Bearer opcional para la autenticación.
Si se define, los clientes MCP deben incluirlo en la cabecera Authorization.</translation>
    </message>
    <message>
        <source>Copies the JSON config snippet that MCP clients need.
Paste it into your client&apos;s MCP configuration file.</source>
        <translation>Copia el fragmento de configuración JSON que necesitan los clientes MCP.
Pégalo en el archivo de configuración MCP de tu cliente.</translation>
    </message>
    <message>
        <source>Running on port %1</source>
        <translation>En ejecución en el puerto %1</translation>
    </message>
    <message>
        <source>(enter model name)</source>
        <translation>(introduce el nombre del modelo)</translation>
    </message>
    <message>
        <source>Enter a Hugging Face access token. Create one at %1 and give it the permission &quot;Make calls to Inference Providers&quot;.</source>
        <translation>Introduce un token de acceso de Hugging Face. Crea uno en %1 y dale el permiso “Make calls to Inference Providers”.</translation>
    </message>
    <message>
        <source>Task:</source>
        <translation>Tarea:</translation>
    </message>
    <message>
        <source>Instructions you write once for a recurring job. Choose a task, and from then on a
short request is enough - MidiPilot and connected MCP clients know the rest.
Tasks are written in the prompt profiles.</source>
        <translation>Instrucciones que escribes una sola vez para un trabajo recurrente. Elige una tarea y, a partir de
entonces, basta con una petición breve: MidiPilot y los clientes MCP conectados saben el resto.
Las tareas se escriben en los perfiles de prompt.</translation>
    </message>
    <message>
        <source>None</source>
        <comment>task</comment>
        <extracomment>no task chosen</extracomment>
        <translation>Ninguna</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered below - chosen on the %1 page.</source>
        <translation>Los modelos MIDI (MidiCreator, Song Plan) se ejecutan en los Spaces con el token introducido abajo, elegido en la página %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token entered below: choose it on the %1 page.</source>
        <translation>Los modelos MIDI (MidiCreator, Song Plan) pueden ejecutarse en los Spaces con el token introducido abajo: elígelo en la página %1.</translation>
    </message>
</context>
<context>
    <name>AnthropicMessages</name>
    <message>
        <source>Claude: %1 With the API credits of a Max or Team plan, the key must belong to the Console organization linked to the plan (platform.claude.com, Settings &gt; Billing).</source>
        <translation>Claude: %1 Con los créditos de API de un plan Max o Team, la clave debe pertenecer a la organización de Console vinculada al plan (platform.claude.com, Settings &gt; Billing).</translation>
    </message>
    <message>
        <source>Claude API error (HTTP 404): %1 - check the model name.</source>
        <translation>Error de la API de Claude (HTTP 404): %1 - comprueba el nombre del modelo.</translation>
    </message>
    <message>
        <source>Claude API error (HTTP %1): %2</source>
        <translation>Error de la API de Claude (HTTP %1): %2</translation>
    </message>
    <message>
        <source>Claude declined this request (refusal, category: %1). Rephrase the request or pick another model.</source>
        <translation>Claude rechazó esta solicitud (rechazo, categoría: %1). Reformula la solicitud o elige otro modelo.</translation>
    </message>
    <message>
        <source>The connection closed before the answer was complete.</source>
        <translation>La conexión se cerró antes de completarse la respuesta.</translation>
    </message>
    <message>
        <source>Claude produced a tool call with invalid JSON arguments (%1) - usually because one call tried to write too much at once.</source>
        <translation>Claude generó una llamada a herramienta con argumentos JSON no válidos (%1), normalmente porque una sola llamada intentó escribir demasiado de una vez.</translation>
    </message>
</context>
<context>
    <name>Appearance</name>
    <message>
        <source>Default</source>
        <comment>colour preset</comment>
        <translation>Predeterminado</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <comment>colour preset</comment>
        <translation>Arcoíris</translation>
    </message>
    <message>
        <source>Neon</source>
        <comment>colour preset</comment>
        <translation>Neon</translation>
    </message>
    <message>
        <source>Fire</source>
        <comment>colour preset</comment>
        <translation>Fuego</translation>
    </message>
    <message>
        <source>Ocean</source>
        <comment>colour preset</comment>
        <translation>Océano</translation>
    </message>
    <message>
        <source>Pastel</source>
        <comment>colour preset</comment>
        <translation>Pastel</translation>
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
        <translation>Desconocido</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsWidget</name>
    <message>
        <source>Theme Change</source>
        <translation>Cambio de tema</translation>
    </message>
    <message>
        <source>Changing the theme requires restarting the application.
Your current file will be saved and reopened automatically.</source>
        <translation>Cambiar el tema requiere reiniciar la aplicación.
Tu archivo actual se guardará y se volverá a abrir automáticamente.</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>Reiniciar</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>The language changes at the next start.</source>
        <translation>El idioma cambia en el próximo inicio.</translation>
    </message>
    <message>
        <source>Languages...</source>
        <translation>Idiomas...</translation>
    </message>
    <message>
        <source>Download or remove interface languages</source>
        <translation>Descargar o quitar idiomas de la interfaz</translation>
    </message>
    <message>
        <source>The interface changes to %1 when the editor restarts.</source>
        <translation>La interfaz cambiará a %1 cuando se reinicie el editor.</translation>
    </message>
    <message>
        <source>%1 is installed and chosen as the interface language. It is used when the editor restarts.</source>
        <translation>%1 está instalado y elegido como idioma de la interfaz. Se usará cuando se reinicie el editor.</translation>
    </message>
    <message>
        <source>The interface returns to English when the editor restarts.</source>
        <translation>La interfaz volverá al inglés cuando se reinicie el editor.</translation>
    </message>
    <message>
        <source>Restart now</source>
        <translation>Reiniciar ahora</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>Más tarde</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Apariencia</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>Tema</translation>
    </message>
    <message>
        <source>System (Auto)</source>
        <translation>Sistema (automático)</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>Oscuro</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>Claro</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>Clásico</translation>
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
        <translation>MidiEditor AI (predeterminado)</translation>
    </message>
    <message>
        <source>Application Style</source>
        <translation>Estilo de la aplicación</translation>
    </message>
    <message>
        <source>Color Preset</source>
        <translation>Esquema de color</translation>
    </message>
    <message>
        <source>Strip Style</source>
        <translation>Estilo de franjas</translation>
    </message>
    <message>
        <source>Highlight between octaves</source>
        <translation>Resaltar entre octavas</translation>
    </message>
    <message>
        <source>Highlight notes by keys</source>
        <translation>Resaltar notas por teclas</translation>
    </message>
    <message>
        <source>Highlight alternatively</source>
        <translation>Resaltar alternando</translation>
    </message>
    <message>
        <source>Event Opacity</source>
        <translation>Opacidad de eventos</translation>
    </message>
    <message>
        <source>Show C3/C6 Range Lines</source>
        <translation>Mostrar líneas de rango C3/C6</translation>
    </message>
    <message>
        <source>Smooth Playback Scrolling</source>
        <translation>Desplazamiento suave durante la reproducción</translation>
    </message>
    <message>
        <source>Show Program Change Markers</source>
        <translation>Mostrar marcadores de cambio de programa</translation>
    </message>
    <message>
        <source>Show Control Change Markers</source>
        <translation>Mostrar marcadores de Control Change</translation>
    </message>
    <message>
        <source>Show Text/Marker Events</source>
        <translation>Mostrar eventos de texto y marcadores</translation>
    </message>
    <message>
        <source>Auto-show Lyric Timeline</source>
        <translation>Mostrar automáticamente la línea de tiempo de letras</translation>
    </message>
    <message>
        <source>Lyric Color Mode</source>
        <translation>Modo de color de letras</translation>
    </message>
    <message>
        <source>Fixed Color</source>
        <translation>Color fijo</translation>
    </message>
    <message>
        <source>Track Color</source>
        <translation>Color de pista</translation>
    </message>
    <message>
        <source>Lyric Block Color</source>
        <translation>Color del bloque de letra</translation>
    </message>
    <message>
        <source>Marker Color Mode</source>
        <translation>Modo de color de marcadores</translation>
    </message>
    <message>
        <source>By Track</source>
        <translation>Por pista</translation>
    </message>
    <message>
        <source>By Channel</source>
        <translation>Por canal</translation>
    </message>
    <message>
        <source>Channel Colors</source>
        <translation>Colores de canal</translation>
    </message>
    <message>
        <source>Track Colors</source>
        <translation>Colores de pista</translation>
    </message>
    <message>
        <source>Reset Colors</source>
        <translation>Restablecer colores</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>General Events (affecting all channels)</source>
        <translation>Eventos generales (afectan a todos los canales)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Pista %1</translation>
    </message>
    <message>
        <source>%1 (cannot be loaded)</source>
        <extracomment>A language in the interface language list whose file is damaged; %1 = the language&apos;s name</extracomment>
        <translation>%1 (no se puede cargar)</translation>
    </message>
    <message>
        <source>The language file for %1 is damaged and cannot be loaded. Download it again under Languages...</source>
        <extracomment>%1 = the language&apos;s name; &quot;Languages...&quot; is the button next to the language list</extracomment>
        <translation>El archivo de idioma de %1 está dañado y no se puede cargar. Descárgalo de nuevo en Idiomas...</translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadDialog</name>
    <message>
        <source>Auto-Fit Voice Load</source>
        <translation>Carga de voces de Auto-Fit</translation>
    </message>
    <message>
        <source>Thin the selected range so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Simplifica el rango seleccionado para que se ajuste a los límites del mezclador de FFXIV. Las voces cuentan las notas que realmente suenan a la vez.</translation>
    </message>
    <message>
        <source>Thin the selected range where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Simplifica el rango seleccionado donde suenan demasiadas notas a la vez o los pasajes son demasiado densos. Las voces cuentan las notas que realmente suenan a la vez.</translation>
    </message>
    <message>
        <source>Thin the song so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Simplifica la canción para que se ajuste a los límites del mezclador de FFXIV. Las voces cuentan las notas que realmente suenan a la vez.</translation>
    </message>
    <message>
        <source>Thin the song where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Simplifica la canción donde suenan demasiadas notas a la vez o los pasajes son demasiado densos. Las voces cuentan las notas que realmente suenan a la vez.</translation>
    </message>
    <message>
        <source>Density desaturation (per track)</source>
        <translation>Desaturación por densidad (por pista)</translation>
    </message>
    <message>
        <source>Thin passages that are too dense for one FFXIV performer</source>
        <translation>Simplifica los pasajes demasiado densos para un intérprete de FFXIV</translation>
    </message>
    <message>
        <source>Thin passages where the note rate is too dense</source>
        <translation>Simplifica los pasajes con una frecuencia de notas demasiado densa</translation>
    </message>
    <message>
        <source>mild</source>
        <translation>suave</translation>
    </message>
    <message>
        <source>aggressive</source>
        <translation>agresivo</translation>
    </message>
    <message>
        <source>In dense runs skip:</source>
        <translation>En tramos densos, omitir:</translation>
    </message>
    <message>
        <source>The higher voice of each group survives (in two-voice passages the upper voice carries the melody).</source>
        <translation>Se conserva la voz más aguda de cada grupo (en pasajes a dos voces, la voz superior lleva la melodía).</translation>
    </message>
    <message>
        <source>Advanced</source>
        <translation>Avanzado</translation>
    </message>
    <message>
        <source>Voice ceiling:</source>
        <translation>Techo de voces:</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes. 16 is the documented in-game limit.</source>
        <translation>Máximo de notas que suenan a la vez. 16 es el límite documentado del juego.</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes.</source>
        <translation>Máximo de notas que suenan a la vez.</translation>
    </message>
    <message>
        <source>simultaneous voices</source>
        <translation>voces simultáneas</translation>
    </message>
    <message>
        <source>Limit chords to</source>
        <translation>Limitar acordes a</translation>
    </message>
    <message>
        <source>voices per channel (only in overflows)</source>
        <translation>voces por canal (solo en desbordamientos)</translation>
    </message>
    <message>
        <source>Prefer louder notes (accents) - for files WITHOUT normalized velocity</source>
        <translation>Preferir las notas más fuertes (acentos) - para archivos SIN velocity normalizada</translation>
    </message>
    <message>
        <source>After Fix X|V Channels all velocities are 100, so loudness carries no information and the higher voice wins. Enable this only for raw files where accents should survive the thinning.</source>
        <translation>Tras Corregir canales X|V, todas las velocity valen 100, así que el volumen no aporta información y gana la voz más aguda. Actívalo solo para archivos sin procesar en los que los acentos deban sobrevivir a la simplificación.</translation>
    </message>
    <message>
        <source>Live preview: highlight affected notes in the editor</source>
        <translation>Vista previa en vivo: resaltar las notas afectadas en el editor</translation>
    </message>
    <message>
        <source>Preview as selection</source>
        <translation>Vista previa como selección</translation>
    </message>
    <message>
        <source>Highlights the notes that would be removed. Only needed while &quot;Live preview&quot; is off - with it on the highlight already follows every change.</source>
        <translation>Resalta las notas que se eliminarían. Solo hace falta mientras “Vista previa en vivo” está desactivada; con ella activada, el resaltado ya sigue cada cambio.</translation>
    </message>
    <message>
        <source>Select in editor</source>
        <translation>Seleccionar en el editor</translation>
    </message>
    <message>
        <source>Closes the dialog and leaves these notes selected instead of removing them - then use any editor operation on them (transpose, move to another track, change velocity).</source>
        <translation>Cierra el cuadro de diálogo y deja estas notas seleccionadas en lugar de eliminarlas; después puedes aplicarles cualquier operación del editor (transponer, mover a otra pista, cambiar la velocity).</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Aplicar</translation>
    </message>
    <message>
        <source>Apply to tracks</source>
        <translation>Aplicar a las pistas</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Todas</translation>
    </message>
    <message>
        <source>Visible</source>
        <translation>Visibles</translation>
    </message>
    <message>
        <source>None</source>
        <translation>Ninguna</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Show/hide this track in the editor (undoable)</source>
        <translation>Muestra u oculta esta pista en el editor (se puede deshacer)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Mostrar pista</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Ocultar pista</translation>
    </message>
    <message>
        <source>Analysis failed: %1</source>
        <translation>Error en el análisis: %1</translation>
    </message>
    <message>
        <source>Target: thin about %1% of each selected track (densest passages first) - overall removes %2% of the notes</source>
        <translation>Objetivo: simplificar aproximadamente el %1% de cada pista seleccionada (primero los pasajes más densos) - en total se elimina el %2% de las notas</translation>
    </message>
    <message>
        <source>Nothing to remove - the range already fits.</source>
        <translation>Nada que eliminar - el rango ya encaja.</translation>
    </message>
    <message>
        <source>Peak afterwards: %1. One Ctrl+Z restores everything.</source>
        <translation>Pico resultante: %1. Un solo Ctrl+Z lo restaura todo.</translation>
    </message>
    <message>
        <source>not applied</source>
        <translation>no aplicado</translation>
    </message>
    <message>
        <source>no notes in range</source>
        <translation>no hay notas en el rango</translation>
    </message>
    <message>
        <source>Apply failed: %1</source>
        <translation>Error al aplicar: %1</translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) so they fit the FFXIV mixer limits - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>Simplifica SOLO %n nota seleccionada para que se ajuste a los límites del mezclador de FFXIV; todo lo que queda fuera de la selección no se toca. Las voces cuentan las notas que realmente suenan a la vez.</numerusform>
            <numerusform>Simplifica SOLO las %n notas seleccionadas para que se ajusten a los límites del mezclador de FFXIV; todo lo que queda fuera de la selección no se toca. Las voces cuentan las notas que realmente suenan a la vez.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>Simplifica SOLO %n nota seleccionada; todo lo que queda fuera de la selección no se toca. Las voces cuentan las notas que realmente suenan a la vez.</numerusform>
            <numerusform>Simplifica SOLO las %n notas seleccionadas; todo lo que queda fuera de la selección no se toca. Las voces cuentan las notas que realmente suenan a la vez.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Skips %1 of every %n note(s) in a dense run (about %2% of the run)</source>
        <translation>
            <numerusform>Omite %1 de cada %n nota en un tramo denso (aproximadamente el %2% del tramo)</numerusform>
            <numerusform>Omite %1 de cada %n notas en un tramo denso (aproximadamente el %2% del tramo)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Peak %1/%2 sounding voices, %n overflow range(s).</source>
        <translation>
            <numerusform>Pico de %1/%2 voces sonando, %n rango de desbordamiento.</numerusform>
            <numerusform>Pico de %1/%2 voces sonando, %n rangos de desbordamiento.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.</source>
        <translation>
            <numerusform>Se eliminarán %1 de %n nota (%2%): %3, %4 por límite de acordes, %5 por techo de voces, %6 por frecuencia de notas.</numerusform>
            <numerusform>Se eliminarán %1 de %n notas (%2%): %3, %4 por límite de acordes, %5 por techo de voces, %6 por frecuencia de notas.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n duplicate(s)</source>
        <comment>Will remove %1 of %n note(s) ...</comment>
        <extracomment>inserted as %3 into &quot;Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.&quot;</extracomment>
        <translation>
            <numerusform>%n duplicado</numerusform>
            <numerusform>%n duplicados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>not applied (%n note(s))</source>
        <translation>
            <numerusform>no aplicado (%n nota)</numerusform>
            <numerusform>no aplicado (%n notas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>no removals (%n note(s))</source>
        <translation>
            <numerusform>sin eliminaciones (%n nota)</numerusform>
            <numerusform>sin eliminaciones (%n notas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>target %1% - -%2 of %n note(s) (%3%)</source>
        <translation>
            <numerusform>objetivo %1% - -%2 de %n nota (%3%)</numerusform>
            <numerusform>objetivo %1% - -%2 de %n notas (%3%)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: %n note(s) selected - unchanged</source>
        <translation>
            <numerusform>Auto-Fit de carga de voces: %n nota seleccionada - sin cambios</numerusform>
            <numerusform>Auto-Fit de carga de voces: %n notas seleccionadas - sin cambios</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: removed %n note(s), peak %1 -&gt; %2 voices</source>
        <translation>
            <numerusform>Auto-Fit de carga de voces: se eliminó %n nota, pico %1 -&gt; %2 voces</numerusform>
            <numerusform>Auto-Fit de carga de voces: se eliminaron %n notas, pico %1 -&gt; %2 voces</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadService</name>
    <message>
        <source>No MIDI file.</source>
        <translation>No hay archivo MIDI.</translation>
    </message>
    <message>
        <source>Empty tick range.</source>
        <translation>Rango de ticks vacío.</translation>
    </message>
    <message>
        <source>Auto-fit voice load</source>
        <translation>Auto-Fit de carga de voces</translation>
    </message>
</context>
<context>
    <name>AutoUpdater</name>
    <message>
        <source>In-place updates are available on Windows only - the releases page has been opened in your browser.</source>
        <translation>Las actualizaciones in situ solo están disponibles en Windows; se abrió la página de versiones en tu navegador.</translation>
    </message>
    <message>
        <source>No download URL available for this release.</source>
        <translation>No hay URL de descarga disponible para esta versión.</translation>
    </message>
    <message>
        <source>Could not create temporary file for download:
%1</source>
        <translation>No se pudo crear el archivo temporal para la descarga:
%1</translation>
    </message>
    <message>
        <source>Downloading update...</source>
        <translation>Descargando actualización...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Actualización automática</translation>
    </message>
    <message>
        <source>Downloading update (%1 MB)...</source>
        <translation>Descargando actualización (%1 MB)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Error en la descarga: %1</translation>
    </message>
    <message>
        <source>Update Error</source>
        <translation>Error de actualización</translation>
    </message>
    <message>
        <source>Update file not found. Please try again.</source>
        <translation>No se encontró el archivo de actualización. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Could not rename the running application.

Make sure you have write permissions to:
%1</source>
        <translation>No se pudo cambiar el nombre de la aplicación en ejecución.

Asegúrate de tener permisos de escritura en:
%1</translation>
    </message>
    <message>
        <source>Failed to extract the update ZIP.

%1</source>
        <translation>No se pudo extraer el ZIP de la actualización.

%1</translation>
    </message>
    <message>
        <source>Could not start the extractor (PowerShell).</source>
        <translation>No se pudo iniciar el extractor (PowerShell).</translation>
    </message>
    <message>
        <source>The extractor timed out.</source>
        <translation>Se agotó el tiempo de espera del extractor.</translation>
    </message>
    <message>
        <source>The update package did not contain %1.

The previous version was restored.</source>
        <translation>El paquete de actualización no contenía %1.

Se restauró la versión anterior.</translation>
    </message>
    <message>
        <source>Update extracted successfully but failed to restart.

Please start %1 manually.</source>
        <translation>La actualización se extrajo correctamente, pero no se pudo reiniciar.

Inicia %1 manualmente.</translation>
    </message>
    <message numerus="yes">
        <source>Downloaded file is too small (%n byte(s)). The download may have failed.</source>
        <translation>
            <numerusform>El archivo descargado es demasiado pequeño (%n byte). Puede que la descarga haya fallado.</numerusform>
            <numerusform>El archivo descargado es demasiado pequeño (%n bytes). Puede que la descarga haya fallado.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatGrid</name>
    <message numerus="yes">
        <source>Only %n beat(s) were found - too few to tell a tempo.</source>
        <translation>
            <numerusform>Solo se encontró %n pulso: son demasiado pocos para determinar un tempo.</numerusform>
            <numerusform>Solo se encontraron %n pulsos: son demasiado pocos para determinar un tempo.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatTracker</name>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 debe ser un número positivo</translation>
    </message>
    <message>
        <source>%1 must be at least the hop</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)</extracomment>
        <translation>%1 debe ser como mínimo el hop</translation>
    </message>
    <message>
        <source>%1 must not be negative</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 no debe ser negativo</translation>
    </message>
    <message>
        <source>%1 must be longer than its two borders</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 debe ser más largo que sus dos bordes</translation>
    </message>
    <message>
        <source>No beat tracker in &quot;%1&quot; (it needs beat_frontend.onnx, beat_model.onnx and beat_this.json).</source>
        <translation>No hay detector de pulso en “%1” (necesita beat_frontend.onnx, beat_model.onnx y beat_this.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor.</source>
        <translation>“%1” no describe una exportación de beat-this para el editor.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor: %2.</source>
        <extracomment>%1 the file beat_this.json, %2 what is wrong in it (&quot;hop must be a positive number&quot;)</extracomment>
        <translation>“%1” no describe una exportación de beat-this para el editor: %2.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - tempo detection is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime: la detección de tempo no está disponible.</translation>
    </message>
    <message>
        <source>The graphics card failed during tempo detection - it ran on the processor.</source>
        <translation>La tarjeta gráfica falló durante la detección de tempo; se ejecutó en el procesador.</translation>
    </message>
    <message>
        <source>No beat tracker loaded.</source>
        <translation>No hay ningún detector de pulso cargado.</translation>
    </message>
    <message>
        <source>The recording is too short to tell a tempo.</source>
        <translation>La grabación es demasiado corta para determinar un tempo.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s front end returned an unexpected shape.</source>
        <translation>La parte frontal del detector de pulso devolvió una forma inesperada.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s model returned an unexpected shape.</source>
        <translation>El modelo del detector de pulso devolvió una forma inesperada.</translation>
    </message>
</context>
<context>
    <name>C64Mode</name>
    <message>
        <source>Commodore 64 Sound</source>
        <translation>Sonido de Commodore 64</translation>
    </message>
    <message>
        <source>How should Commodore 64 tunes play?</source>
        <translation>¿Cómo deben sonar las melodías de Commodore 64?</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with authentic C64 timbres.
Emulation — play the original .sid through the cycle-accurate engine.

You can switch anytime. The C64 SoundFont (~11 MB) is downloaded in the background so either choice works instantly later.</source>
        <translation>SoundFont — reproduce el MIDI convertido con timbres auténticos de C64.
Emulación — reproduce el .sid original con el motor preciso al ciclo.

Puedes cambiar en cualquier momento. El SoundFont de C64 (~11 MB) se descarga en segundo plano, así que cualquiera de las dos opciones funcionará al instante más adelante.</translation>
    </message>
    <message>
        <source>C64 SoundFont</source>
        <translation>SoundFont de C64</translation>
    </message>
    <message>
        <source>Emulation</source>
        <translation>Emulación</translation>
    </message>
</context>
<context>
    <name>C64ModeSwitchWidget</name>
    <message>
        <source>Emulation needs an imported .sid file — C64 stays on SoundFont (chiptune).</source>
        <translation>La emulación necesita un archivo .sid importado — C64 se queda en SoundFont (chiptune).</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Emulation is locked — it needs an imported .sid file.
Open a .sid to switch to authentic libsidplayfp playback.</source>
        <translation>Motor de C64: SoundFont (MIDI convertido con timbres de C64).
La emulación está bloqueada — necesita un archivo .sid importado.
Abre un .sid para cambiar a la reproducción auténtica con libsidplayfp.</translation>
    </message>
    <message>
        <source>C64 engine: Emulation (plays the original .sid).
Click to switch to SoundFont (converted MIDI with C64 timbres).
The C64 toolbar button still activates playback.</source>
        <translation>Motor de C64: Emulación (reproduce el .sid original).
Haz clic para cambiar a SoundFont (MIDI convertido con timbres de C64).
El botón C64 de la barra de herramientas sigue activando la reproducción.</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Click to switch to Emulation (plays the original .sid).
The C64 toolbar button still activates playback.</source>
        <translation>Motor de C64: SoundFont (MIDI convertido con timbres de C64).
Haz clic para cambiar a Emulación (reproduce el .sid original).
El botón C64 de la barra de herramientas sigue activando la reproducción.</translation>
    </message>
</context>
<context>
    <name>C64SoundFontHelper</name>
    <message>
        <source>Download C64 SoundFont</source>
        <translation>Descargar SoundFont de C64</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode needs a Commodore 64 SoundFont (Commodore_64.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>El modo SoundFont de C64 necesita un SoundFont de Commodore 64 (Commodore_64.sf2), que todavía no está instalado.

¿Abrir ahora el cuadro de descarga de SoundFonts?</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Modo SoundFont de C64</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the C64 SoundFont can be used.</source>
        <translation>Se cambió la salida MIDI a “%1” para poder usar el SoundFont de C64.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot;.</source>
        <translation>No hay SoundFonts cargados. Se cambió la salida MIDI a “%1”.</translation>
    </message>
</context>
<context>
    <name>C64ToggleWidget</name>
    <message>
        <source>Authentic SID mode: ARMED — click to disarm.
Use Play/Stop to play the original .sid (libsidplayfp) from
the cursor, instead of the converted MIDI.</source>
        <translation>Modo SID auténtico: ARMADO — haz clic para desarmar.
Usa Reproducir/Detener para reproducir el .sid original (libsidplayfp) desde
el cursor, en lugar del MIDI convertido.</translation>
    </message>
    <message>
        <source>Authentic SID mode: OFF — click to arm.
Then Play plays the original .sid via libsidplayfp.
(Mode set in Settings → MIDI I/O → Commodore 64 / SID.)</source>
        <translation>Modo SID auténtico: DESACTIVADO — haz clic para armar.
Después, Reproducir reproduce el .sid original con libsidplayfp.
(Modo definido en Configuración → Entrada/salida MIDI → Commodore 64 / SID.)</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: ON — click to disable.
Remaps to the C64 SoundFont&apos;s waveform presets. Load a C64 .sf2 in the SoundFont manager first.</source>
        <translation>Modo SoundFont de C64: ACTIVADO — haz clic para desactivarlo.
Reasigna a los preajustes de forma de onda del SoundFont de C64. Carga primero un .sf2 de C64 en el gestor de SoundFonts.</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: OFF — click to enable.
Plays imported SID tunes with real C64 timbres (needs a C64 .sf2 loaded).</source>
        <translation>Modo SoundFont de C64: DESACTIVADO — haz clic para activarlo.
Reproduce las melodías SID importadas con timbres reales de C64 (necesita un .sf2 de C64 cargado).</translation>
    </message>
</context>
<context>
    <name>ChannelListItem</name>
    <message>
        <source>General Events</source>
        <translation>Eventos generales</translation>
    </message>
    <message>
        <source>Percussion</source>
        <translation>Percusión</translation>
    </message>
    <message>
        <source>none</source>
        <translation>ninguno</translation>
    </message>
    <message>
        <source>Channel visible</source>
        <translation>Canal visible</translation>
    </message>
    <message>
        <source>Channel audible</source>
        <translation>Canal audible</translation>
    </message>
    <message>
        <source>Solo mode</source>
        <translation>Modo solo</translation>
    </message>
    <message>
        <source>Select instrument</source>
        <translation>Seleccionar instrumento</translation>
    </message>
    <message>
        <source>Hide channel</source>
        <translation>Ocultar canal</translation>
    </message>
    <message>
        <source>Show channel</source>
        <translation>Mostrar canal</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Silenciar canal</translation>
    </message>
    <message>
        <source>Events affecting all channels</source>
        <translation>Eventos que afectan a todos los canales</translation>
    </message>
    <message>
        <source>Drums and percussion events</source>
        <translation>Eventos de batería y percusión</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>Enter solo mode</source>
        <translation>Entrar en el modo solo</translation>
    </message>
    <message>
        <source>Exited solo mode</source>
        <translation>Se salió del modo solo</translation>
    </message>
</context>
<context>
    <name>ChannelListWidget</name>
    <message>
        <source>Select All Events</source>
        <translation>Seleccionar todos los eventos</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Quitar eventos</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir tempo conservando la duración...</translation>
    </message>
</context>
<context>
    <name>ChatGptAccountCard</name>
    <message>
        <source>&lt;b&gt;ChatGPT account&lt;/b&gt;</source>
        <translation>&lt;b&gt;Cuenta de ChatGPT&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Counted by MidiEditor AI on this computer only - not your plan&apos;s limit or what is left of it. On ChatGPT Plus, a five-hour limit is shared across all apps that use your plan.</source>
        <translation>Contado por MidiEditor AI solo en este equipo; no es el límite de tu suscripción ni lo que te queda de él. En ChatGPT Plus, un límite de cinco horas se comparte entre todas las aplicaciones que usan tu suscripción.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Gestionar el uso</translation>
    </message>
    <message>
        <source>Opens your ChatGPT usage settings in the browser.</source>
        <translation>Abre en el navegador la configuración de uso de ChatGPT.</translation>
    </message>
    <message>
        <source>Open the sign-in page again</source>
        <translation>Abrir de nuevo la página de inicio de sesión</translation>
    </message>
    <message>
        <source>Continue with ChatGPT</source>
        <translation>Continuar con ChatGPT</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Iniciar sesión de nuevo</translation>
    </message>
    <message>
        <source>Grant access</source>
        <translation>Conceder acceso</translation>
    </message>
    <message>
        <source>Sign in once more and allow MidiEditor AI to use your plan.</source>
        <translation>Inicia sesión una vez más y permite que MidiEditor AI use tu suscripción.</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Reintentar con la suscripción</translation>
    </message>
    <message>
        <source>MidiPilot paused plan requests when the usage limit was reached.
Resume them now - the next request tells whether usage is available again.</source>
        <translation>MidiPilot pausó las solicitudes a la suscripción cuando se alcanzó el límite de uso.
Reanúdalas ahora; la siguiente solicitud indicará si el uso vuelve a estar disponible.</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Usar la clave de API en su lugar</translation>
    </message>
    <message>
        <source>Switch the OpenAI entry to your API key. Requests are then billed to your
OpenAI API account. Takes effect when you press OK.</source>
        <translation>Cambia la entrada de OpenAI a tu clave de API. Las solicitudes se facturan entonces a tu
cuenta de la API de OpenAI. Se aplica al pulsar OK.</translation>
    </message>
    <message>
        <source>Use another account</source>
        <translation>Usar otra cuenta</translation>
    </message>
    <message>
        <source>Sign out</source>
        <translation>Cerrar sesión</translation>
    </message>
    <message>
        <source>On this system the sign-in is kept only in memory: you&apos;ll sign in again after restarting MidiEditor AI.</source>
        <translation>En este sistema el inicio de sesión se conserva solo en memoria: tendrás que iniciar sesión de nuevo tras reiniciar MidiEditor AI.</translation>
    </message>
    <message>
        <source>Sign-in cancelled.</source>
        <translation>Inicio de sesión cancelado.</translation>
    </message>
    <message>
        <source>Plan requests resumed.</source>
        <translation>Solicitudes a la suscripción reanudadas.</translation>
    </message>
    <message>
        <source>Sign-in did not complete.</source>
        <translation>El inicio de sesión no se completó.</translation>
    </message>
    <message>
        <source>Signed out.</source>
        <translation>Sesión cerrada.</translation>
    </message>
    <message>
        <source>Signed out on this computer. To be sure, disconnect MidiEditor AI in your ChatGPT settings.</source>
        <translation>Sesión cerrada en este equipo. Para mayor seguridad, desconecta MidiEditor AI en la configuración de ChatGPT.</translation>
    </message>
    <message>
        <source>%1, %2</source>
        <translation>%1, %2</translation>
    </message>
    <message>
        <source>Sign out of ChatGPT</source>
        <translation>Cerrar sesión de ChatGPT</translation>
    </message>
    <message>
        <source>Sign out of your ChatGPT account?

MidiPilot stops using your ChatGPT plan, the sign-in is revoked and removed from this computer. Your OpenAI API key is not affected.</source>
        <translation>¿Cerrar la sesión de tu cuenta de ChatGPT?

MidiPilot deja de usar tu suscripción de ChatGPT y el inicio de sesión se revoca y se elimina de este equipo. Tu clave de API de OpenAI no se ve afectada.</translation>
    </message>
    <message>
        <source>Signing out...</source>
        <translation>Cerrando sesión...</translation>
    </message>
    <message>
        <source>Signing in with ChatGPT is not available on this system: it needs the system&apos;s signature check for OpenAI&apos;s sign-in, which this platform does not provide. Use an OpenAI API key instead.</source>
        <translation>Iniciar sesión con ChatGPT no está disponible en este sistema: necesita la comprobación de firma del sistema para el inicio de sesión de OpenAI, que esta plataforma no ofrece. Usa una clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan instead of an API key. Eligible usage counts toward your plan.</source>
        <translation>Usa tu suscripción de ChatGPT en lugar de una clave de API. El uso admisible cuenta para tu suscripción.</translation>
    </message>
    <message>
        <source>Waiting for your browser... Finish signing in on the ChatGPT page, then return here.</source>
        <translation>Esperando al navegador... Termina de iniciar sesión en la página de ChatGPT y vuelve aquí.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired or was disconnected. Sign in again to keep using your plan, or use your OpenAI API key.</source>
        <translation>Tu inicio de sesión de ChatGPT ha caducado o se desconectó. Inicia sesión de nuevo para seguir usando tu suscripción, o usa tu clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin - or use your OpenAI API key instead.</source>
        <translation>Esta cuenta o espacio de trabajo de ChatGPT no puede usar su suscripción en MidiEditor AI. Comprueba tu suscripción o consulta con el administrador de tu espacio de trabajo, o usa tu clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>Signed in with ChatGPT. MidiPilot uses your ChatGPT plan.</source>
        <translation>Sesión iniciada con ChatGPT. MidiPilot usa tu suscripción de ChatGPT.</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>Signed-in ChatGPT account</source>
        <translation>Cuenta de ChatGPT con sesión iniciada</translation>
    </message>
    <message>
        <source>Plan usage: granted</source>
        <translation>Uso de la suscripción: concedido</translation>
    </message>
    <message>
        <source>Plan usage: not granted - MidiPilot can&apos;t use your plan until you allow it.</source>
        <translation>Uso de la suscripción: no concedido; MidiPilot no puede usar tu suscripción hasta que lo permitas.</translation>
    </message>
    <message>
        <source>The usage available to MidiEditor AI on your plan is used up for now. Manage usage in your ChatGPT settings, try the plan again later, or use your OpenAI API key.</source>
        <translation>El uso disponible para MidiEditor AI en tu suscripción se ha agotado por ahora. Gestiona el uso en la configuración de ChatGPT, vuelve a probar con la suscripción más tarde o usa tu clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>Models: not loaded yet - &lt;a href=&quot;refresh&quot;&gt;Load from your plan&lt;/a&gt;</source>
        <translation>Modelos: aún sin cargar - &lt;a href=&quot;refresh&quot;&gt;Cargar desde tu suscripción&lt;/a&gt;</translation>
    </message>
    <message>
        <source>today</source>
        <translation>hoy</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>ayer</translation>
    </message>
    <message>
        <source>Models: %1 from your ChatGPT plan, updated %2 - &lt;a href=&quot;refresh&quot;&gt;Refresh&lt;/a&gt;</source>
        <translation>Modelos: %1 de tu suscripción de ChatGPT, actualizados %2 - &lt;a href=&quot;refresh&quot;&gt;Actualizar&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Used by MidiEditor AI today: %1. This week: %2.</source>
        <translation>Usado por MidiEditor AI hoy: %1. Esta semana: %2.</translation>
    </message>
    <message numerus="yes">
        <source>%1 request(s)</source>
        <translation>
            <numerusform>%1 solicitud</numerusform>
            <numerusform>%1 solicitudes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 token(s)</source>
        <translation>
            <numerusform>%1 token</numerusform>
            <numerusform>%1 tokens</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>hace %n día</numerusform>
            <numerusform>hace %n días</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>You&apos;re using your ChatGPT plan</source>
        <translation>Estás usando tu suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>Eligible usage in this app uses your ChatGPT plan. Manage usage in your ChatGPT settings.</source>
        <translation>El uso admisible en esta aplicación consume tu suscripción de ChatGPT. Gestiona el uso en la configuración de ChatGPT.</translation>
    </message>
    <message>
        <source>Got it</source>
        <translation>Entendido</translation>
    </message>
</context>
<context>
    <name>ChatGptAuth</name>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - tu inicio de sesión ha caducado. Inicia sesión de nuevo en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - sin sesión iniciada. Inicia sesión con ChatGPT en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>Sign-in was cancelled.</source>
        <translation>Se canceló el inicio de sesión.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save your ChatGPT sign-in on this computer. You may need to sign in again after restarting MidiEditor AI.</source>
        <translation>No se pudo guardar tu inicio de sesión de ChatGPT en este equipo. Puede que tengas que iniciar sesión de nuevo tras reiniciar MidiEditor AI.</translation>
    </message>
    <message>
        <source>The ChatGPT sign-in service couldn&apos;t renew your session right now (HTTP %1). Your sign-in is kept; please try again in a moment.</source>
        <translation>El servicio de inicio de sesión de ChatGPT no pudo renovar tu sesión en este momento (HTTP %1). Tu inicio de sesión se conserva; inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT is not available on this system.</source>
        <translation>Iniciar sesión con ChatGPT no está disponible en este sistema.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Check your connection and try again.</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT. Comprueba tu conexión e inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Sign-in timed out. Please try again.</source>
        <translation>Se agotó el tiempo de espera del inicio de sesión. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Couldn&apos;t open your web browser for the sign-in.</source>
        <translation>No se pudo abrir tu navegador web para el inicio de sesión.</translation>
    </message>
    <message>
        <source>Sign-in did not complete (%1). Please try again.</source>
        <translation>El inicio de sesión no se completó (%1). Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed safely. Please try again.</source>
        <translation>No se pudo completar el inicio de sesión de forma segura. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed. Please try again.</source>
        <translation>No se pudo completar el inicio de sesión. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Sign-in did not return a lasting session. Please try again.</source>
        <translation>El inicio de sesión no devolvió una sesión duradera. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Sign-in could not be verified. Please try again.</source>
        <translation>No se pudo verificar el inicio de sesión. Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service (network error). Please try again.</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT (error de red). Inténtalo de nuevo.</translation>
    </message>
</context>
<context>
    <name>ChatGptResponses</name>
    <message>
        <source>ChatGPT plan usage is temporarily unavailable. Please try again in a moment.</source>
        <translation>El uso de la suscripción de ChatGPT no está disponible temporalmente. Inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>unknown capability</source>
        <translation>capacidad desconocida</translation>
    </message>
    <message>
        <source>Rate limit reached for the ChatGPT plan. Please wait a moment and try again.</source>
        <translation>Se alcanzó el límite de solicitudes de la suscripción de ChatGPT. Espera un momento y vuelve a intentarlo.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). Please try again in a moment.</source>
        <translation>El servicio de la suscripción de ChatGPT está ocupado o no disponible temporalmente (HTTP %1). Inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.</source>
        <translation>El servicio de la suscripción de ChatGPT falló a mitad de la respuesta (%1, HTTP 500). Inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1).</source>
        <translation>Error en la solicitud a la suscripción de ChatGPT (HTTP %1).</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1): %2</source>
        <translation>Error en la solicitud a la suscripción de ChatGPT (HTTP %1): %2</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed.</source>
        <translation>Error en la respuesta de la suscripción de ChatGPT.</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed: %1</source>
        <translation>Error en la respuesta de la suscripción de ChatGPT: %1</translation>
    </message>
    <message>
        <source>The ChatGPT plan stream was interrupted before it completed (connection closed).</source>
        <translation>El flujo de la suscripción de ChatGPT se interrumpió antes de completarse (conexión cerrada).</translation>
    </message>
    <message>
        <source>ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in your ChatGPT settings, or switch MidiPilot to your OpenAI API key.</source>
        <translation>Suscripción de ChatGPT - el uso disponible para MidiEditor AI se ha agotado por ahora. Gestiona el uso en la configuración de ChatGPT o cambia MidiPilot a tu clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - this account or workspace can&apos;t use its plan in MidiEditor AI (check your plan, or ask your workspace admin). You can switch to an OpenAI API key.</source>
        <translation>Suscripción de ChatGPT - esta cuenta o espacio de trabajo no puede usar su suscripción en MidiEditor AI (comprueba tu suscripción o consulta con el administrador de tu espacio de trabajo). Puedes cambiar a una clave de API de OpenAI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Remove the attachment and try again.</source>
        <translation>Suscripción de ChatGPT - no compatible con esta solicitud: %1. Quita el adjunto e inténtalo de nuevo.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Pick another model.</source>
        <translation>Suscripción de ChatGPT - no compatible con esta solicitud: %1. Elige otro modelo.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1.</source>
        <translation>Suscripción de ChatGPT - no compatible con esta solicitud: %1.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Suscripción de ChatGPT - tu inicio de sesión ha caducado. Inicia sesión de nuevo en Configuración &gt; MidiPilot AI.</translation>
    </message>
</context>
<context>
    <name>CollabChatWidget</name>
    <message>
        <source>No chat yet. Type a message to start the conversation.</source>
        <translation>Todavía no hay chat. Escribe un mensaje para iniciar la conversación.</translation>
    </message>
    <message>
        <source>Type a message — Enter to send</source>
        <translation>Escribe un mensaje — Intro para enviar</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <source>No live session. Start or join one to chat.</source>
        <translation>No hay ninguna sesión en vivo. Inicia una o únete a una para chatear.</translation>
    </message>
</context>
<context>
    <name>CollabHistoryWidget</name>
    <message>
        <source>just now</source>
        <translation>justo ahora</translation>
    </message>
    <message>
        <source>Show only my commits</source>
        <translation>Mostrar solo mis commits</translation>
    </message>
    <message>
        <source>Hide commits from other authors. Useful in busy sessions to focus on your own contributions.</source>
        <translation>Oculta los commits de otros autores. Útil en sesiones concurridas para centrarte en tus propias aportaciones.</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Autor</translation>
    </message>
    <message>
        <source>When</source>
        <extracomment>column header: when the entry was made (date and time)</extracomment>
        <translation>Cuándo</translation>
    </message>
    <message>
        <source>Message</source>
        <translation>Mensaje</translation>
    </message>
    <message>
        <source>Hash</source>
        <translation>Hash</translation>
    </message>
    <message>
        <source>Collaboration features are disabled.
Enable them in Settings → Collaboration.</source>
        <translation>Las funciones de colaboración están desactivadas.
Actívalas en Configuración → Colaboración.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>This file is not initialized for collaboration yet.

Use File → Collaboration → Initialize for this file…
to start tracking changes here.</source>
        <translation>Este archivo todavía no está inicializado para la colaboración.

Usa Archivo → Colaboración → Inicializar para este archivo…
para empezar a registrar los cambios aquí.</translation>
    </message>
    <message>
        <source>No commits yet.</source>
        <translation>Todavía no hay commits.</translation>
    </message>
    <message>
        <source>Machine ID: %1</source>
        <translation>ID de equipo: %1</translation>
    </message>
    <message>
        <source>Click to copy full hash:
%1</source>
        <translation>Haz clic para copiar el hash completo:
%1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>c. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>c. %1–%2</translation>
    </message>
    <message>
        <source>Tick range: %1–%2
Added: %3   Removed: %4   Modified: %5

Click to select these events on the piano roll.</source>
        <translation>Rango de ticks: %1–%2
Añadidos: %3   Quitados: %4   Modificados: %5

Haz clic para seleccionar estos eventos en el piano roll.</translation>
    </message>
    <message>
        <source>No commits by %1 in this file&apos;s history.

Uncheck &quot;Show only my commits&quot; to see contributions from other peers.</source>
        <translation>No hay commits de %1 en el historial de este archivo.

Desmarca “Mostrar solo mis commits” para ver las aportaciones de otros participantes.</translation>
    </message>
    <message numerus="yes">
        <source>%n min ago</source>
        <translation>
            <numerusform>hace %n min</numerusform>
            <numerusform>hace %n min</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n h ago</source>
        <translation>
            <numerusform>hace %n h</numerusform>
            <numerusform>hace %n h</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n d ago</source>
        <translation>
            <numerusform>hace %n d</numerusform>
            <numerusform>hace %n d</numerusform>
        </translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>can %1  pista %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
</context>
<context>
    <name>CollabSettingsWidget</name>
    <message>
        <source>Collaboration</source>
        <translation>Colaboración</translation>
    </message>
    <message>
        <source>Collaboration features let you exchange named change-sets (&quot;PRs&quot;) with other MidiEditor users — GitHub-style. Phase 1 ships as file-bundle exchange (no network required); transport over P2P is planned for a later phase.&lt;br&gt;&lt;br&gt;&lt;b&gt;This feature is fully opt-in.&lt;/b&gt; Enabling it here unlocks the menu entries; nothing is written next to your MIDI files until you explicitly click &quot;Initialize for collaboration&quot; on a specific file.</source>
        <translation>Las funciones de colaboración te permiten intercambiar conjuntos de cambios con nombre (“PR”) con otros usuarios de MidiEditor, al estilo de GitHub. La fase 1 se entrega como intercambio de bundles de archivos (no requiere red); el transporte P2P está previsto para una fase posterior.&lt;br&gt;&lt;br&gt;&lt;b&gt;Esta función es totalmente opcional.&lt;/b&gt; Al activarla aquí se desbloquean las entradas de menú; no se escribe nada junto a tus archivos MIDI hasta que hagas clic explícitamente en “Inicializar para la colaboración” en un archivo concreto.</translation>
    </message>
    <message>
        <source>Enable collaboration features</source>
        <translation>Activar las funciones de colaboración</translation>
    </message>
    <message>
        <source>When off, no collaboration menu items appear, no signals are connected, and no sidecar files are written.</source>
        <translation>Si está desactivado, no aparece ningún elemento de menú de colaboración, no se conecta ninguna señal y no se escribe ningún archivo auxiliar.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Your identity&lt;/b&gt;</source>
        <translation>&lt;b&gt;Tu identidad&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Your display name and a per-machine ID are attached to every PR you create. No keys, no certificates, no pairing phrase — same trust model as a Git patch.</source>
        <translation>Tu nombre visible y un ID por equipo se adjuntan a cada PR que creas. Sin claves, sin certificados, sin frase de emparejamiento: el mismo modelo de confianza que un parche de Git.</translation>
    </message>
    <message>
        <source>Display name:</source>
        <translation>Nombre visible:</translation>
    </message>
    <message>
        <source>Your display name</source>
        <translation>Tu nombre visible</translation>
    </message>
    <message>
        <source>Machine ID:</source>
        <translation>ID de equipo:</translation>
    </message>
    <message>
        <source>Regenerate</source>
        <translation>Regenerar</translation>
    </message>
    <message>
        <source>Generate a new machine ID. Existing PRs you already created keep their old ID; new PRs use the new one. Use only if you cloned a VM or want a fresh identity.</source>
        <translation>Genera un ID de equipo nuevo. Los PR que ya creaste conservan su ID anterior; los PR nuevos usan el nuevo. Úsalo solo si clonaste una máquina virtual o quieres una identidad nueva.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Discord webhook (optional)&lt;/b&gt;</source>
        <translation>&lt;b&gt;Webhook de Discord (opcional)&lt;/b&gt;</translation>
    </message>
    <message>
        <source>If set, every save will POST a Discord embed with the smart-paste token + bundle attachment to this URL. Peers in the channel can copy the token and paste it directly into MidiEditor (Ctrl+V).&lt;br&gt;Get one via Discord: &lt;i&gt;Server settings → Integrations → Webhooks&lt;/i&gt;.</source>
        <translation>Si se define, cada guardado enviará (POST) a esta URL un embed de Discord con el token de pegado inteligente y el bundle adjunto. Los participantes del canal pueden copiar el token y pegarlo directamente en MidiEditor (Ctrl+V).&lt;br&gt;Consíguelo en Discord: &lt;i&gt;Ajustes del servidor → Integraciones → Webhooks&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>Webhook URL:</source>
        <translation>URL del webhook:</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <source>Hide</source>
        <translation>Ocultar</translation>
    </message>
    <message>
        <source>&lt;b&gt;Hosting&lt;/b&gt;</source>
        <translation>&lt;b&gt;Alojamiento&lt;/b&gt;</translation>
    </message>
    <message>
        <source>When you start a Live Session as host, save your file as a copy under &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; first and edit the copy — your original stays untouched. Joining peers always work on a copy; this option gives the host the same safety net.</source>
        <translation>Cuando inicias una sesión en vivo como anfitrión, primero se guarda tu archivo como copia en &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; y editas esa copia; tu original no se toca. Los participantes que se unen siempre trabajan sobre una copia; esta opción le da al anfitrión la misma red de seguridad.</translation>
    </message>
    <message>
        <source>Work on a copy when hosting (keeps the original safe)</source>
        <translation>Trabajar sobre una copia al alojar (protege el original)</translation>
    </message>
    <message>
        <source>On by default. Turn off if you want hosting to edit your original file directly (matches the pre-2026-05-07 behaviour).</source>
        <translation>Activado de forma predeterminada. Desactívalo si quieres que al alojar se edite directamente tu archivo original (equivale al comportamiento anterior al 2026-05-07).</translation>
    </message>
    <message>
        <source>&lt;b&gt;WAN Live Session — rendezvous&lt;/b&gt;</source>
        <translation>&lt;b&gt;Sesión en vivo por WAN — rendezvous&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tiny stateless service that swaps a 4-character code for the WebRTC offer/answer. After the data channel opens it is no longer touched — your edits flow directly peer-to-peer over DTLS-encrypted WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;The bundled default URL is a shared Cloudflare Worker&lt;/b&gt; with the free-tier limit of ~250 sessions / day across all users of this build combined. Fine for casual use; for guilds / classrooms / heavy daily use deploy your own and paste its URL below. Setup walkthrough is in &lt;code&gt;cloudflare/README.md&lt;/code&gt; next to the source — Cloudflare&apos;s web UI deploy is ~5 minutes, no Node.js needed.</source>
        <translation>Un pequeño servicio sin estado que cambia un código de 4 caracteres por la oferta/respuesta de WebRTC. Una vez que se abre el canal de datos, ya no se vuelve a usar: tus ediciones fluyen directamente de participante a participante por WebRTC cifrado con DTLS.&lt;br&gt;&lt;br&gt;&lt;b&gt;La URL predeterminada incluida es un Cloudflare Worker compartido&lt;/b&gt; con el límite del plan gratuito de unas 250 sesiones al día entre todos los usuarios de esta versión juntos. Sirve para un uso ocasional; para grupos, aulas o un uso diario intenso, despliega el tuyo y pega su URL abajo. La guía de configuración está en &lt;code&gt;cloudflare/README.md&lt;/code&gt;, junto al código fuente; el despliegue desde la interfaz web de Cloudflare tarda unos 5 minutos y no necesita Node.js.</translation>
    </message>
    <message>
        <source>Rendezvous URL:</source>
        <translation>URL de rendezvous:</translation>
    </message>
    <message>
        <source>ICE timeout (ms):</source>
        <translation>Tiempo de espera de ICE (ms):</translation>
    </message>
    <message>
        <source>How long to wait for ICE candidate gathering before publishing the offer/answer. Default 8000 ms. Lower for faster connect on healthy networks; raise on slow / firewalled networks where STUN takes longer.</source>
        <translation>Cuánto esperar a la recopilación de candidatos ICE antes de publicar la oferta/respuesta. Predeterminado: 8000 ms. Redúcelo para conectar más rápido en redes sanas; auméntalo en redes lentas o con firewall donde STUN tarda más.</translation>
    </message>
    <message>
        <source>Auto-reconnect on transport failure</source>
        <translation>Reconectar automáticamente si falla el transporte</translation>
    </message>
    <message>
        <source>If enabled, the WAN session will automatically retry up to N times when the data channel fails (e.g. transient network blip). Host gets a NEW rendezvous code on each retry; peer reuses the old code (may need a fresh one).</source>
        <translation>Si está activado, la sesión WAN reintentará automáticamente hasta N veces cuando falle el canal de datos (por ejemplo, un corte breve de red). El anfitrión recibe un código de rendezvous NUEVO en cada reintento; el participante reutiliza el código anterior (puede que necesite uno nuevo).</translation>
    </message>
    <message>
        <source>Max retry attempts:</source>
        <translation>Máximo de reintentos:</translation>
    </message>
    <message>
        <source>Test connection</source>
        <translation>Probar conexión</translation>
    </message>
    <message>
        <source>Pairs two WebRTC transports in this process via the configured rendezvous, then connects them through local-network host candidates (no STUN required). Verifies rendezvous reachability and that the local WebRTC + DTLS stack is functional. It does NOT test STUN servers or your NAT — only an actual two-machine session can do that.</source>
        <translation>Empareja dos transportes WebRTC en este proceso mediante el rendezvous configurado y luego los conecta a través de candidatos de host de la red local (sin necesidad de STUN). Verifica que el rendezvous es accesible y que la pila local de WebRTC + DTLS funciona. NO prueba los servidores STUN ni tu NAT: eso solo puede hacerlo una sesión real entre dos equipos.</translation>
    </message>
    <message>
        <source>End your live session before running the connection test — the test would close the active data channel.</source>
        <translation>Termina tu sesión en vivo antes de ejecutar la prueba de conexión: la prueba cerraría el canal de datos activo.</translation>
    </message>
    <message>
        <source>Exercises the rendezvous + WebRTC stack with two transports paired in this process. Rendezvous reachability is meaningful here, but the in-process loopback can fail on routers without NAT hairpinning while real two-PC sessions still work — the test surfaces that as an Inconclusive result rather than Failed.</source>
        <translation>Ejercita el rendezvous y la pila WebRTC con dos transportes emparejados en este proceso. La accesibilidad del rendezvous es significativa aquí, pero el loopback dentro del proceso puede fallar en routers sin NAT hairpinning aunque las sesiones reales entre dos PC sigan funcionando; la prueba lo muestra como resultado No concluyente en lugar de Error.</translation>
    </message>
    <message>
        <source>Not run yet.</source>
        <translation>Aún no se ha ejecutado.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Collaboration logging&lt;/b&gt;</source>
        <translation>&lt;b&gt;Registro de la colaboración&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Turn this on while reproducing a session issue (sync gap, disconnect, rendezvous error). Logs go to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. The general log level (Qt internals, MIDI engine, AI runner) is configured separately under &lt;i&gt;Settings → Logging&lt;/i&gt;.</source>
        <translation>Actívalo mientras reproduces un problema de sesión (hueco de sincronización, desconexión, error de rendezvous). Los registros van a &lt;i&gt;midieditor_ai.log&lt;/i&gt;, junto al ejecutable. El nivel de registro general (componentes internos de Qt, motor MIDI, ejecutor de IA) se configura aparte en &lt;i&gt;Configuración → Registro&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>Enable verbose collaboration logging</source>
        <translation>Activar el registro detallado de la colaboración</translation>
    </message>
    <message>
        <source>Adds the `midieditor.collab.*=true` rule on top of your global logging level — every collab category logs at every severity, everything else stays at the level you picked in Settings → Logging.</source>
        <translation>Añade la regla `midieditor.collab.*=true` sobre tu nivel de registro global: todas las categorías de colaboración registran en todos los niveles de gravedad y todo lo demás se queda en el nivel que elegiste en Configuración → Registro.</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Abrir archivo de registro</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor or file viewer.</source>
        <translation>Abre midieditor_ai.log en tu editor de texto o visor de archivos predeterminado.</translation>
    </message>
    <message>
        <source>Regenerate machine ID?</source>
        <translation>¿Regenerar el ID de equipo?</translation>
    </message>
    <message>
        <source>This generates a new machine ID for any future PRs you create.

Existing PR bundles you&apos;ve already exported will keep their original ID. Other peers who recognize you by your old ID will see new PRs as coming from a new (untrusted) machine.

Continue?</source>
        <translation>Esto genera un ID de equipo nuevo para los PR que crees a partir de ahora.

Los paquetes de PR que ya exportaste conservarán su ID original. Los demás participantes que te reconozcan por tu ID anterior verán los PR nuevos como procedentes de un equipo nuevo (no de confianza).

¿Continuar?</translation>
    </message>
    <message>
        <source>Testing…</source>
        <translation>Probando…</translation>
    </message>
    <message>
        <source>Starting…</source>
        <translation>Iniciando…</translation>
    </message>
    <message>
        <source>Connection works.</source>
        <translation>La conexión funciona.</translation>
    </message>
    <message>
        <source>Connection works, slower than expected.</source>
        <translation>La conexión funciona, pero más lenta de lo esperado.</translation>
    </message>
    <message>
        <source>Test inconclusive — real two-PC sessions may still work.</source>
        <translation>Prueba no concluyente: las sesiones reales entre dos PC aún pueden funcionar.</translation>
    </message>
    <message>
        <source>Connection failed: %1</source>
        <translation>Error de conexión: %1</translation>
    </message>
    <message>
        <source>code:        %1</source>
        <translation>código:      %1</translation>
    </message>
    <message>
        <source>rendezvous:  %1 ms</source>
        <translation>rendezvous:  %1 ms</translation>
    </message>
    <message>
        <source>handshake:   %1 ms</source>
        <translation>handshake:   %1 ms</translation>
    </message>
    <message>
        <source>ping rtt:    %1 ms</source>
        <translation>ping rtt:    %1 ms</translation>
    </message>
    <message>
        <source>total:       %1 ms</source>
        <translation>total:       %1 ms</translation>
    </message>
    <message>
        <source>failed at:   %1</source>
        <translation>fallo en:    %1</translation>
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
El rendezvous funcionó, pero el loopback de WebRTC dentro
del proceso no se completó. La prueba ejecuta ambos
transportes en el mismo equipo y los conecta mediante
candidatos de host de la red local; la causa más común
es que el Firewall de Windows, un antivirus u otro
producto de protección del equipo bloquee el UDP de la
aplicación entre procesos.
→ Las sesiones WAN reales usan otra ruta de red, así que
  puede que sigan funcionando: compruébalo alojando en un PC y uniéndote
  desde otro. Si quieres que la prueba interna pase, permite el UDP de esta aplicación en tu firewall.</translation>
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
La URL de rendezvous es accesible desde tu navegador pero no
desde esta aplicación: es la típica señal de un “bloqueo silencioso
del firewall”: se descarta el HTTPS saliente sin el aviso
de “permitir esta aplicación”. Dos cosas que probar:
  1) Seguridad de Windows → Protección de firewall y red →
     “Permitir una aplicación a través del firewall” → añade MidiEditorAI.exe
     (privada y pública).
  2) Si tienes un antivirus de terceros (Bitdefender, Norton,
     Kaspersky, etc.), añade una excepción para el .exe.
Consejo: abre la URL de arriba en tu navegador. Si el
navegador muestra JSON pero esta prueba falla, casi
seguro que es un bloqueo de salida específico del .exe.</translation>
    </message>
    <message>
        <source>
Rendezvous service unreachable. Check the URL in
Settings → Collaboration → WAN Live Session — rendezvous,
or your firewall / proxy if the URL is correct.</source>
        <translation>
Servicio de rendezvous inaccesible. Comprueba la URL en
Configuración → Colaboración → Sesión en vivo por WAN — rendezvous,
o tu firewall / proxy si la URL es correcta.</translation>
    </message>
    <message>
        <source>
Test exceeded its overall budget. If your network is
slow, raise ICE timeout in the WAN Live Session section
above and try again.</source>
        <translation>
La prueba superó su presupuesto de tiempo total. Si tu red es
lenta, aumenta el tiempo de espera de ICE en la sección Sesión en vivo por WAN
de arriba y vuelve a intentarlo.</translation>
    </message>
</context>
<context>
    <name>CompleteMidiSetupDialog</name>
    <message>
        <source>No Sound?</source>
        <translation>¿Sin sonido?</translation>
    </message>
    <message>
        <source>&lt;h1&gt;Complete MIDI Setup&lt;/h1&gt;</source>
        <translation>&lt;h1&gt;Completar la configuración MIDI&lt;/h1&gt;</translation>
    </message>
    <message>
        <source>It appears that you did not complete your midi setup!</source>
        <translation>Parece que no completaste la configuración MIDI.</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Output is not connected&lt;/h3&gt;&lt;p&gt;In order to play your music, you have to connect MidiEditor to a midi device (on your computer or externally) which can play your sounds.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;La salida no está conectada&lt;/h3&gt;&lt;p&gt;Para reproducir tu música, tienes que conectar MidiEditor a un dispositivo MIDI (en tu equipo o externo) que pueda reproducir tus sonidos.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Input is not connected&lt;/h3&gt;&lt;p&gt;In order to record music, MidiEditor must be connected to a midi device that you will record music on.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;La entrada no está conectada&lt;/h3&gt;&lt;p&gt;Para grabar música, MidiEditor debe estar conectado a un dispositivo MIDI con el que vayas a grabar.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;Please refer to the manual for further instructions.&lt;p/&gt;</source>
        <translation>&lt;p&gt;Consulta el manual para más instrucciones.&lt;p/&gt;</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Configuración</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
</context>
<context>
    <name>ComposeFrame</name>
    <message>
        <source>None</source>
        <comment>drum kit</comment>
        <translation>Ninguno</translation>
    </message>
    <message>
        <source>Standard</source>
        <comment>drum kit</comment>
        <translation>Estándar</translation>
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
        <translation>Electrónico</translation>
    </message>
    <message>
        <source>Jazz</source>
        <comment>drum kit</comment>
        <translation>Jazz</translation>
    </message>
    <message>
        <source>Orchestra</source>
        <comment>drum kit</comment>
        <translation>Orquesta</translation>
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
        <translation>Escobillas</translation>
    </message>
</context>
<context>
    <name>ControlChangeSettingsWidget</name>
    <message>
        <source>Control Changes</source>
        <translation>Controladores</translation>
    </message>
    <message>
        <source>Edit the names of Control Change (CC) messages.</source>
        <translation>Edita los nombres de los mensajes Control Change (CC).</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Borrar configuración</translation>
    </message>
    <message>
        <source>Reset to default names</source>
        <translation>Restablecer nombres predeterminados</translation>
    </message>
    <message>
        <source>CC #</source>
        <translation>CC #</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
</context>
<context>
    <name>CreatorSession</name>
    <message>
        <source>channel %1</source>
        <translation>canal %1</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator already works on bars (a generation or a pick) - finish that first.</source>
        <translation>El Creator de MidiPilot ya está trabajando en compases (una generación o una elección): termina eso primero.</translation>
    </message>
    <message>
        <source>No document or no bars to write.</source>
        <translation>No hay documento o no hay compases que escribir.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Hay una generación en curso - espera a que termine.</translation>
    </message>
    <message>
        <source>The meter changes inside these bars (at bar %1) - write the bars before and after the change separately.</source>
        <translation>La indicación de compás cambia dentro de estos compases (en el compás %1): escribe por separado los compases anteriores y posteriores al cambio.</translation>
    </message>
    <message>
        <source>The bars before bar %1 cannot be the model&apos;s prompt: %2</source>
        <translation>Los compases anteriores al compás %1 no pueden ser el prompt del modelo: %2</translation>
    </message>
    <message>
        <source>Nothing plays before or in bar %1 - name the channels to write (a new track: add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.</source>
        <translation>No suena nada antes del compás %1 ni en él: indica los canales que escribir (una pista nueva: primero add_instrument_track) o compón algo nuevo en la pestaña MidiCreator o en el Song Plan.</translation>
    </message>
    <message numerus="yes">
        <source>No track of the document plays the channel(s) %1 - nothing could be written there.</source>
        <translation>
            <numerusform>Ninguna pista del documento reproduce el canal %1: no se pudo escribir nada ahí.</numerusform>
            <numerusform>Ninguna pista del documento reproduce los canales %1: no se pudo escribir nada ahí.</numerusform>
        </translation>
    </message>
    <message>
        <source>The MIDI model writes bars %1-%2 (%3) - %4...</source>
        <translation>El modelo MIDI escribe los compases %1-%2 (%3) - %4...</translation>
    </message>
    <message>
        <source>MidiPilot (Creator)</source>
        <translation>MidiPilot (Creator)</translation>
    </message>
    <message>
        <source>The model returned no variants.</source>
        <translation>El modelo no devolvió variantes.</translation>
    </message>
    <message>
        <source>New variants could not be made (%1) - the earlier ones are on offer again.</source>
        <translation>No se pudieron crear variantes nuevas (%1); se vuelven a ofrecer las anteriores.</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Se cerró el documento.</translation>
    </message>
    <message>
        <source>new bars</source>
        <translation>compases nuevos</translation>
    </message>
    <message>
        <source>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep none.</source>
        <translation>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - compases %2-%3 (%4)%5. Escucha las variantes y luego usa una o no conserves ninguna.</translation>
    </message>
    <message>
        <source>, composed new (nothing plays before)</source>
        <translation>, composición nueva (antes no suena nada)</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document - MidiPilot hears which one.</source>
        <translation>Conserva la variante seleccionada en el documento; MidiPilot oye cuál.</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document; more runs then write the bars it leaves empty at the end - MidiPilot hears which one.</source>
        <translation>Conserva la variante seleccionada en el documento; después, más ejecuciones escriben los compases que deja vacíos al final; MidiPilot oye cuál.</translation>
    </message>
    <message>
        <source>Keep None</source>
        <translation>No conservar ninguna</translation>
    </message>
    <message>
        <source>Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.</source>
        <translation>Retira la variante: los compases quedan como estaban. MidiPilot oye que no se conservó ninguna.</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting and the selected one stays in the bars for listening. &quot;Show Pick Window&quot; (right-click the piano roll&apos;s ruler) opens it again; Keep None or MidiPilot&apos;s Stop ends the pick.</source>
        <translation>Oculta esta ventana: las variantes siguen esperando y la seleccionada permanece en los compases para escucharla. “Mostrar ventana de elección” (clic derecho en la regla del piano roll) la abre de nuevo; No conservar ninguna o Detener en MidiPilot termina la elección.</translation>
    </message>
    <message>
        <source>Pick a Variant - MidiPilot Creator</source>
        <translation>Elegir variante - MidiPilot Creator</translation>
    </message>
    <message>
        <source>The variants keep waiting for your pick - right-click the piano roll&apos;s ruler: Show Pick Window. Keep None there, or Stop in MidiPilot, ends the pick.</source>
        <translation>Las variantes siguen esperando tu elección: haz clic derecho en la regla del piano roll y elige Mostrar ventana de elección. No conservar ninguna ahí, o Detener en MidiPilot, termina la elección.</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (v%4)</source>
        <translation>%1 Creator: compases %2-%3 (v%4)</translation>
    </message>
    <message>
        <source>No variants wait for a pick.</source>
        <translation>Ninguna variante espera una elección.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>No existe la variante %1.</translation>
    </message>
    <message>
        <source>The document&apos;s meter changed since the variants were made - they no longer fit bars %1-%2. Keep None, then ask again for the bars as they are now.</source>
        <translation>La indicación de compás del documento cambió desde que se crearon las variantes: ya no encajan en los compases %1-%2. Usa No conservar ninguna y vuelve a pedir los compases tal como están ahora.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the written channels - pick another one.</source>
        <translation>v%1 no tiene nada para los canales escritos: elige otra.</translation>
    </message>
    <message>
        <source>v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars %2-%3 (%4)...</source>
        <translation>Se conserva v%1; termina antes del compás %2. El modelo MIDI la continúa desde ahí y escribe los compases %2-%3 (%4)...</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (end, v%4)</source>
        <translation>%1 Creator: compases %2-%3 (final, v%4)</translation>
    </message>
    <message>
        <source>%1 Creator: remove empty track</source>
        <translation>%1 Creator: quitar pista vacía</translation>
    </message>
    <message>
        <source>The MIDI model writes new variants for bars %1-%2...</source>
        <translation>El modelo MIDI escribe variantes nuevas para los compases %1-%2...</translation>
    </message>
    <message numerus="yes">
        <source>MidiPilot&apos;s Creator stopped: the empty track(s) %1 made for this part were removed again (Undo brings them back).</source>
        <translation>
            <numerusform>El Creator de MidiPilot se detuvo: la pista vacía %1 creada para esta parte se quitó de nuevo (Deshacer la recupera).</numerusform>
            <numerusform>El Creator de MidiPilot se detuvo: las pistas vacías %1 creadas para esta parte se quitaron de nuevo (Deshacer las recupera).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>the voices the model writes for</comment>
        <translation>
            <numerusform>%n voz</numerusform>
            <numerusform>%n voces</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model writes about %n bar(s) per run for %1</source>
        <translation>
            <numerusform>el modelo escribe unos %n compás por ejecución para %1</numerusform>
            <numerusform>el modelo escribe unos %n compases por ejecución para %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model continues every instrument that plays before the bars (%1), not only the written channels, and writes about %n bar(s) of that per run</source>
        <translation>
            <numerusform>el modelo continúa todos los instrumentos que suenan antes de los compases (%1), no solo los canales escritos, y escribe unos %n compás de eso por ejecución</numerusform>
            <numerusform>el modelo continúa todos los instrumentos que suenan antes de los compases (%1), no solo los canales escritos, y escribe unos %n compases de eso por ejecución</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, then for the next bars from there.</source>
        <translation>
            <numerusform>%n compás es demasiado: %1, y un rango se escribe en un máximo de %2. Pide %3 y después los compases siguientes a partir de ahí.</numerusform>
            <numerusform>%n compases son demasiados: %1, y un rango se escribe en un máximo de %2. Pide %3 y después los compases siguientes a partir de ahí.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from there.</source>
        <translation>
            <numerusform>%n compás es demasiado para una ejecución: %1. Pide %2 y después los compases siguientes a partir de ahí.</numerusform>
            <numerusform>%n compases son demasiados para una ejecución: %1. Pide %2 y después los compases siguientes a partir de ahí.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it to bar %2.</source>
        <translation>
            <numerusform>Una ejecución escribe unos %1 de este %n compás: después de usar una variante, más ejecuciones la continúan hasta el compás %2.</numerusform>
            <numerusform>Una ejecución escribe unos %1 de estos %n compases: después de usar una variante, más ejecuciones la continúan hasta el compás %2.</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>desde su compás %1 (sin la cuenta previa), %2</translation>
    </message>
</context>
<context>
    <name>CreatorTools</name>
    <message>
        <source>%1 Creator: new track - %2</source>
        <translation>%1 Creator: pista nueva - %2</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsDialog</name>
    <message>
        <source>Delete Overlaps</source>
        <translation>Eliminar solapamientos</translation>
    </message>
    <message>
        <source>Delete Mode</source>
        <translation>Modo de eliminación</translation>
    </message>
    <message>
        <source>Delete Overlaps (Mono)</source>
        <translation>Eliminar solapamientos (mono)</translation>
    </message>
    <message>
        <source>Delete Overlaps (Poly)</source>
        <translation>Eliminar solapamientos (poli)</translation>
    </message>
    <message>
        <source>Delete Doubles</source>
        <translation>Eliminar duplicados</translation>
    </message>
    <message>
        <source>Boundary Options</source>
        <translation>Opciones de límites</translation>
    </message>
    <message>
        <source>Respect track boundaries</source>
        <translation>Respetar los límites de pista</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same track.
When unchecked: Process overlaps across all selected tracks.</source>
        <translation>Si está marcado: solo se procesan los solapamientos dentro de la misma pista.
Si no está marcado: se procesan los solapamientos entre todas las pistas seleccionadas.</translation>
    </message>
    <message>
        <source>Respect channel boundaries</source>
        <translation>Respetar los límites de canal</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same MIDI channel.
When unchecked: Process overlaps across all channels.</source>
        <translation>Si está marcado: solo se procesan los solapamientos dentro del mismo canal MIDI.
Si no está marcado: se procesan los solapamientos entre todos los canales.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Removes overlapping notes of the same pitch. When notes of the same pitch overlap, longer notes are preserved and shorter overlapping notes are removed or shortened. This is useful for cleaning up duplicate notes or notes hidden under long sustains.</source>
        <translation>Quita las notas solapadas de la misma altura. Cuando se solapan notas de la misma altura, se conservan las más largas y las notas solapadas más cortas se quitan o se acortan. Es útil para limpiar notas duplicadas o notas ocultas bajo sustains largos.</translation>
    </message>
    <message>
        <source>Makes the part monophonic by shortening all overlapping notes regardless of pitch. No two notes will overlap after this operation. This is useful for preparing parts for monophonic synthesizers or removing unwanted overlaps in solo lines.</source>
        <translation>Convierte la parte en monofónica acortando todas las notas solapadas, sea cual sea su altura. Tras esta operación no se solapará ninguna nota con otra. Es útil para preparar partes para sintetizadores monofónicos o quitar solapamientos no deseados en líneas solistas.</translation>
    </message>
    <message>
        <source>Removes notes that are exact duplicates (same pitch, start time, end time, and duration). This is useful for cleaning up accidentally duplicated notes or MIDI recording artifacts.</source>
        <translation>Quita las notas que son duplicados exactos (misma altura, mismo inicio, mismo final y misma duración). Es útil para limpiar notas duplicadas por accidente o artefactos de la grabación MIDI.</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsTool</name>
    <message>
        <source>Delete overlaps (mono)</source>
        <translation>Eliminar solapamientos (mono)</translation>
    </message>
    <message>
        <source>Delete overlaps (poly)</source>
        <translation>Eliminar solapamientos (poli)</translation>
    </message>
    <message>
        <source>Delete doubles</source>
        <translation>Eliminar duplicados</translation>
    </message>
</context>
<context>
    <name>DownloadSoundFontDialog</name>
    <message>
        <source>FFXIV Bard SoundFont (C3-C6 Fixed)</source>
        <translation>SoundFont de bardo de FFXIV (C3-C6 fijo)</translation>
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
        <translation>SoundFont de bardo de FFXIV (normal)</translation>
    </message>
    <message>
        <source>Commodore 64 / SID (C64 Mode)</source>
        <translation>Commodore 64 / SID (modo C64)</translation>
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
        <translation>MS Basic v2.0 (sin comprimir)</translation>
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
        <translation>MS Basic (sin comprimir)</translation>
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
        <translation>MuseScore_General (sin comprimir)</translation>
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
        <translation>Descargar SoundFonts</translation>
    </message>
    <message>
        <source>Select a SoundFont to download and install automatically.
Files will be saved to the soundfonts folder.</source>
        <translation>Elige un SoundFont para descargarlo e instalarlo automáticamente.
Los archivos se guardarán en la carpeta soundfonts.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Tamaño</translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Formato</translation>
    </message>
    <message>
        <source>Show Legacy SoundFonts</source>
        <translation>Mostrar SoundFonts antiguos</translation>
    </message>
    <message>
        <source>Find More Online...</source>
        <translation>Buscar más en línea...</translation>
    </message>
    <message>
        <source>Download Selected</source>
        <translation>Descargar seleccionado</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Already Downloaded</source>
        <translation>Ya descargado</translation>
    </message>
    <message>
        <source>This SoundFont is already downloaded.</source>
        <translation>Este SoundFont ya está descargado.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
    <message>
        <source>Could not create file for writing:
%1</source>
        <translation>No se pudo crear el archivo para escribir:
%1</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Descargando %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Error en la descarga</translation>
    </message>
    <message>
        <source>Could not write to file:
%1

%2</source>
        <translation>No se pudo escribir en el archivo:
%1

%2</translation>
    </message>
    <message>
        <source>Failed to download SoundFont: %1</source>
        <translation>No se pudo descargar el SoundFont: %1</translation>
    </message>
    <message>
        <source>Extraction Complete</source>
        <translation>Extracción completada</translation>
    </message>
    <message>
        <source>ZIP file extracted successfully. Proceeding to add SoundFont.</source>
        <translation>El archivo ZIP se extrajo correctamente. Se procede a añadir el SoundFont.</translation>
    </message>
    <message>
        <source>Extraction Failed</source>
        <translation>Error en la extracción</translation>
    </message>
    <message>
        <source>Downloaded the ZIP, but could not extract the SF2 file automatically. You may need to unzip it manually.</source>
        <translation>Se descargó el ZIP, pero no se pudo extraer el archivo SF2 automáticamente. Puede que tengas que descomprimirlo manualmente.</translation>
    </message>
    <message>
        <source>Download Complete</source>
        <translation>Descarga completada</translation>
    </message>
    <message>
        <source>SoundFont saved successfully and added to your configuration.</source>
        <translation>El SoundFont se guardó correctamente y se añadió a tu configuración.</translation>
    </message>
    <message>
        <source>%1 (Downloaded)</source>
        <translation>%1 (descargado)</translation>
    </message>
</context>
<context>
    <name>EraserTool</name>
    <message>
        <source>Remove event</source>
        <translation>Quitar evento</translation>
    </message>
</context>
<context>
    <name>EventMoveTool</name>
    <message>
        <source>Move events</source>
        <translation>Mover eventos</translation>
    </message>
</context>
<context>
    <name>EventTool</name>
    <message numerus="yes">
        <source>Paste %n event(s)</source>
        <translation>
            <numerusform>Pegar %n evento</numerusform>
            <numerusform>Pegar %n eventos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n event(s) from shared clipboard</source>
        <translation>
            <numerusform>Pegar %n evento del portapapeles compartido</numerusform>
            <numerusform>Pegar %n eventos del portapapeles compartido</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto another channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n cambio de programa no se pegó en otro canal: el canal conserva su instrumento</numerusform>
            <numerusform>%n cambios de programa no se pegaron en otro canal: el canal conserva su instrumento</numerusform>
        </translation>
    </message>
    <message>
        <source>All pasted notes are already present here - nothing pasted</source>
        <translation>Todas las notas pegadas ya están aquí: no se pegó nada</translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n event(s) (%1 skipped)</source>
        <translation>
            <numerusform>Se pegó %n evento (omitido: %1)</numerusform>
            <numerusform>Se pegaron %n eventos (omitido: %1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n already-present note(s)</source>
        <comment>Pasted %n event(s) (%1 skipped)</comment>
        <translation>
            <numerusform>%n nota ya presente</numerusform>
            <numerusform>%n notas ya presentes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto the edit channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n cambio de programa no se pegó en el canal de edición: el canal conserva su instrumento</numerusform>
            <numerusform>%n cambios de programa no se pegaron en el canal de edición: el canal conserva su instrumento</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to track %1</source>
        <translation>
            <numerusform>Copiar %n evento a la pista %1</numerusform>
            <numerusform>Copiar %n eventos a la pista %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to channel %1</source>
        <translation>
            <numerusform>Copiar %n evento al canal %1</numerusform>
            <numerusform>Copiar %n eventos al canal %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>EventWidget</name>
    <message>
        <source>Property</source>
        <translation>Propiedad</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valor</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <source>Midi Event</source>
        <translation>Evento MIDI</translation>
    </message>
    <message>
        <source>Channel Pressure Event</source>
        <translation>Evento de presión de canal</translation>
    </message>
    <message>
        <source>Control Change Event</source>
        <translation>Evento de Control Change</translation>
    </message>
    <message>
        <source>Key Pressure Event</source>
        <translation>Evento de presión de tecla</translation>
    </message>
    <message>
        <source>Key Signature Event</source>
        <translation>Evento de armadura</translation>
    </message>
    <message>
        <source>Note On/Off Event</source>
        <translation>Evento Note On/Off</translation>
    </message>
    <message>
        <source>Pitch Bend Event</source>
        <translation>Evento de Pitch Bend</translation>
    </message>
    <message>
        <source>Program Change Event</source>
        <translation>Evento de cambio de programa</translation>
    </message>
    <message>
        <source>Sysex Event</source>
        <translation>Evento SysEx</translation>
    </message>
    <message>
        <source>Text Event</source>
        <translation>Evento de texto</translation>
    </message>
    <message>
        <source>Time Signature Event</source>
        <translation>Evento de indicación de compás</translation>
    </message>
    <message>
        <source>Unknown Event</source>
        <translation>Evento desconocido</translation>
    </message>
    <message>
        <source>On Tick</source>
        <translation>Tick de inicio</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Canal</translation>
    </message>
    <message>
        <source>Control</source>
        <translation>Control</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>Tonalidad</translation>
    </message>
    <message>
        <source>Off Tick</source>
        <translation>Tick de fin</translation>
    </message>
    <message>
        <source>Duration</source>
        <translation>Duración</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Velocity</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programa</translation>
    </message>
    <message>
        <source>Data</source>
        <translation>Datos</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Texto</translation>
    </message>
    <message>
        <source>Numerator</source>
        <translation>Numerador</translation>
    </message>
    <message>
        <source>Denominator</source>
        <translation>Denominador</translation>
    </message>
    <message>
        <source>Track</source>
        <translation>Pista</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Tempo Change Event</source>
        <translation>Evento de cambio de tempo</translation>
    </message>
    <message>
        <source>Edited on tick</source>
        <translation>Tick de inicio editado</translation>
    </message>
    <message>
        <source>Edited off tick</source>
        <translation>Tick de fin editado</translation>
    </message>
    <message>
        <source>Edited duration</source>
        <translation>Duración editada</translation>
    </message>
    <message>
        <source>Edited value</source>
        <translation>Valor editado</translation>
    </message>
    <message>
        <source>Edited channel</source>
        <translation>Canal editado</translation>
    </message>
    <message>
        <source>Edited control</source>
        <translation>Control editado</translation>
    </message>
    <message>
        <source>Edited note</source>
        <translation>Nota editada</translation>
    </message>
    <message>
        <source>Edited key</source>
        <translation>Tonalidad editada</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Velocity editada</translation>
    </message>
    <message>
        <source>Edited program</source>
        <translation>Programa editado</translation>
    </message>
    <message>
        <source>Edited data</source>
        <translation>Datos editados</translation>
    </message>
    <message>
        <source>Edited tempo</source>
        <translation>Tempo editado</translation>
    </message>
    <message>
        <source>Edited type</source>
        <translation>Tipo editado</translation>
    </message>
    <message>
        <source>Edited text</source>
        <translation>Texto editado</translation>
    </message>
    <message>
        <source>Edited numerator</source>
        <translation>Numerador editado</translation>
    </message>
    <message>
        <source>Edited denominator</source>
        <translation>Denominador editado</translation>
    </message>
    <message>
        <source>Edited track</source>
        <translation>Pista editada</translation>
    </message>
    <message>
        <source>Edited event</source>
        <translation>Evento editado</translation>
    </message>
</context>
<context>
    <name>EventWidgetDelegate</name>
    <message>
        <source>The data must not contain byte 0xF7 (End of SysEx)</source>
        <translation>Los datos no deben contener el byte 0xF7 (fin de SysEx)</translation>
    </message>
    <message>
        <source>The entered type refers to known Meta Event (%1)</source>
        <extracomment>%1 is the event type&apos;s name as the MIDI file names it (English, e.g. &quot;Text Event&quot;)</extracomment>
        <translation>El tipo introducido corresponde a un evento Meta conocido (%1)</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
</context>
<context>
    <name>ExplodeChordsDialog</name>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Separar acordes en pistas</translation>
    </message>
    <message>
        <source>Chord Detection Strategy</source>
        <translation>Estrategia de detección de acordes</translation>
    </message>
    <message>
        <source>Same start tick</source>
        <translation>Mismo tick de inicio</translation>
    </message>
    <message>
        <source>Same start tick &amp; note length</source>
        <translation>Mismo tick de inicio y misma duración de nota</translation>
    </message>
    <message>
        <source>How to identify which notes belong to the same chord</source>
        <translation>Cómo identificar qué notas pertenecen al mismo acorde</translation>
    </message>
    <message>
        <source>Grouping Mode</source>
        <translation>Modo de agrupación</translation>
    </message>
    <message>
        <source>Group equal parts (voices) into tracks</source>
        <translation>Agrupar partes iguales (voces) en pistas</translation>
    </message>
    <message>
        <source>Each chord into separate track</source>
        <translation>Cada acorde en una pista aparte</translation>
    </message>
    <message>
        <source>All chords into single track</source>
        <translation>Todos los acordes en una sola pista</translation>
    </message>
    <message>
        <source>How to organize the separated chord notes into new tracks</source>
        <translation>Cómo organizar en pistas nuevas las notas separadas de los acordes</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Configuración</translation>
    </message>
    <message>
        <source>Minimum simultaneous notes:</source>
        <translation>Mínimo de notas simultáneas:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Opciones</translation>
    </message>
    <message>
        <source>Insert new tracks at end of track list</source>
        <translation>Insertar las pistas nuevas al final de la lista de pistas</translation>
    </message>
    <message>
        <source>When unchecked, new tracks are inserted directly below the source track</source>
        <translation>Si no está marcado, las pistas nuevas se insertan justo debajo de la pista de origen</translation>
    </message>
    <message>
        <source>Keep original notes on source track</source>
        <translation>Conservar las notas originales en la pista de origen</translation>
    </message>
    <message>
        <source>When checked, chord notes are copied instead of moved</source>
        <translation>Si está marcado, las notas de los acordes se copian en lugar de moverse</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>Vista previa</translation>
    </message>
    <message>
        <source>Analysis: ...</source>
        <translation>Análisis: ...</translation>
    </message>
    <message>
        <source>No chords found matching the criteria.</source>
        <translation>No se encontraron acordes que cumplan los criterios.</translation>
    </message>
    <message numerus="yes">
        <source>Found %n chord group(s) with up to %1.
Will create %2.</source>
        <translation>
            <numerusform>Se encontró %n grupo de acordes con hasta %1.
Se crearán %2.</numerusform>
            <numerusform>Se encontraron %n grupos de acordes con hasta %1.
Se crearán %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>Found %n chord group(s) with up to %1.</comment>
        <translation>
            <numerusform>%n voz</numerusform>
            <numerusform>%n voces</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n new track(s)</source>
        <comment>Will create %2.</comment>
        <translation>
            <numerusform>%n pista nueva</numerusform>
            <numerusform>%n pistas nuevas</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ExportDialog</name>
    <message>
        <source>Export Audio</source>
        <translation>Exportar audio</translation>
    </message>
    <message>
        <source>(no file)</source>
        <translation>(sin archivo)</translation>
    </message>
    <message>
        <source>Source: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Origen: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Duration: %1:%2</source>
        <translation>Duración: %1:%2</translation>
    </message>
    <message>
        <source>Exporting: &lt;b&gt;Original SID&lt;/b&gt; (authentic Commodore 64 emulation)</source>
        <translation>Exportando: &lt;b&gt;SID original&lt;/b&gt; (emulación auténtica de Commodore 64)</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Rango</translation>
    </message>
    <message>
        <source>Full song</source>
        <translation>Canción completa</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Selección</translation>
    </message>
    <message>
        <source>Custom range (measures):</source>
        <translation>Rango personalizado (compases):</translation>
    </message>
    <message>
        <source>From: </source>
        <translation>Desde: </translation>
    </message>
    <message>
        <source>To: </source>
        <translation>Hasta: </translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Formato</translation>
    </message>
    <message>
        <source>Format:</source>
        <translation>Formato:</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Calidad:</translation>
    </message>
    <message>
        <source>OGG Quality:</source>
        <translation>Calidad OGG:</translation>
    </message>
    <message>
        <source>Bitrate:</source>
        <translation>Tasa de bits:</translation>
    </message>
    <message>
        <source>128 kbps (small file)</source>
        <translation>128 kbps (archivo pequeño)</translation>
    </message>
    <message>
        <source>192 kbps (recommended)</source>
        <translation>192 kbps (recomendado)</translation>
    </message>
    <message>
        <source>256 kbps (high quality)</source>
        <translation>256 kbps (alta calidad)</translation>
    </message>
    <message>
        <source>320 kbps (maximum)</source>
        <translation>320 kbps (máximo)</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Opciones</translation>
    </message>
    <message>
        <source>Include reverb tail (2s after last note)</source>
        <translation>Incluir la cola de reverberación (2 s tras la última nota)</translation>
    </message>
    <message>
        <source>&lt;i&gt;No SoundFont set - add one in Settings &amp;gt; Midi I/O&lt;/i&gt;</source>
        <translation>&lt;i&gt;No hay ningún SoundFont definido: añade uno en Configuración &amp;gt; Entrada/salida MIDI&lt;/i&gt;</translation>
    </message>
    <message>
        <source>SoundFont: %1</source>
        <translation>SoundFont: %1</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;i&gt;Rendered with the built-in FluidSynth and these SoundFonts - the selected MIDI output only plays live.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Renderizado con el FluidSynth integrado y estos SoundFonts; la salida MIDI seleccionada solo suena en directo.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Authentic SID render - no SoundFont needed&lt;/i&gt;</source>
        <translation>&lt;i&gt;Renderizado SID auténtico: no hace falta SoundFont&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Export...</source>
        <translation>Exportar...</translation>
    </message>
    <message>
        <source>WAV — Uncompressed PCM (.wav)</source>
        <translation>WAV — PCM sin comprimir (.wav)</translation>
    </message>
    <message>
        <source>FLAC — Lossless Compressed (.flac)</source>
        <translation>FLAC — Compresión sin pérdida (.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis — Lossy Compressed (.ogg)</source>
        <translation>OGG Vorbis — Compresión con pérdida (.ogg)</translation>
    </message>
    <message>
        <source>MP3 — Lossy Compressed (.mp3)</source>
        <translation>MP3 — Compresión con pérdida (.mp3)</translation>
    </message>
    <message>
        <source>Draft (16-bit, 22050 Hz)</source>
        <translation>Borrador (16 bits, 22050 Hz)</translation>
    </message>
    <message>
        <source>CD Quality (16-bit, 44100 Hz)</source>
        <translation>Calidad CD (16 bits, 44100 Hz)</translation>
    </message>
    <message>
        <source>Studio (24-bit, 48000 Hz)</source>
        <translation>Estudio (24 bits, 48000 Hz)</translation>
    </message>
    <message>
        <source>Hi-Res (24-bit, 96000 Hz)</source>
        <translation>Alta resolución (24 bits, 96000 Hz)</translation>
    </message>
    <message>
        <source>Estimated file size: ~%1</source>
        <translation>Tamaño estimado del archivo: ~%1</translation>
    </message>
    <message>
        <source>Invalid Range</source>
        <translation>Rango no válido</translation>
    </message>
    <message>
        <source>The first measure of the export range must not be after the last measure.</source>
        <translation>El primer compás del rango de exportación no puede estar después del último compás.</translation>
    </message>
    <message>
        <source>Add a SoundFont in Settings &gt; Midi I/O first</source>
        <translation>Añade primero un SoundFont en Configuración &gt; Entrada/salida MIDI</translation>
    </message>
    <message>
        <source>Selection (Measure %1–%2, %3:%4–%5:%6)</source>
        <translation>Selección (compás %1–%2, %3:%4–%5:%6)</translation>
    </message>
    <message>
        <source>WAV Audio (*.wav)</source>
        <translation>Audio WAV (*.wav)</translation>
    </message>
    <message>
        <source>FLAC Audio (*.flac)</source>
        <translation>Audio FLAC (*.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis Audio (*.ogg)</source>
        <translation>Audio OGG Vorbis (*.ogg)</translation>
    </message>
    <message>
        <source>MP3 Audio (*.mp3)</source>
        <translation>Audio MP3 (*.mp3)</translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation>Todos los archivos (*)</translation>
    </message>
    <message numerus="yes">
        <source>SoundFont: %1 (+%n more)</source>
        <translation>
            <numerusform>SoundFont: %1 (+%n más)</numerusform>
            <numerusform>SoundFont: %1 (+%n más)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVChannelFixer</name>
    <message>
        <source>No FFXIV instrument names detected. Track names must match FFXIV instruments (e.g. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</source>
        <translation>No se detectaron nombres de instrumentos de FFXIV. Los nombres de pista deben coincidir con instrumentos de FFXIV (p. ej. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>No tracks in file.</source>
        <translation>No hay pistas en el archivo.</translation>
    </message>
    <message>
        <source>%1 and %2 more</source>
        <translation>%1 y %2 más</translation>
    </message>
    <message>
        <source>Track %1 is not an FFXIV instrument - rename it first.</source>
        <translation>La pista %1 no es un instrumento de FFXIV: cámbiale primero el nombre.</translation>
    </message>
    <message>
        <source>Tracks %1 are not FFXIV instruments - rename them first.</source>
        <translation>Las pistas %1 no son instrumentos de FFXIV: cámbiales primero el nombre.</translation>
    </message>
    <message numerus="yes">
        <source>This file has melodic tracks with notes beyond track 16 (MIDI has only 16 channels) - %1 would merge them onto channel 15. Use %2 instead, or merge tracks first. (%n track(s) with notes)</source>
        <translation>
            <numerusform>Este archivo tiene pistas melódicas con notas más allá de la pista 16 (MIDI solo tiene 16 canales): %1 las fusionaría en el canal 15. Usa %2 en su lugar o fusiona primero las pistas. (%n pista con notas)</numerusform>
            <numerusform>Este archivo tiene pistas melódicas con notas más allá de la pista 16 (MIDI solo tiene 16 canales): %1 las fusionaría en el canal 15. Usa %2 en su lugar o fusiona primero las pistas. (%n pistas con notas)</numerusform>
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
        <translation>División de batería de FFXIV</translation>
    </message>
    <message>
        <source>Split the drum kit (channel 10) into separate FFXIV percussion tracks.</source>
        <translation>Divide la batería (canal 10) en pistas de percusión de FFXIV separadas.</translation>
    </message>
    <message>
        <source>Pitch mapping</source>
        <translation>Asignación de alturas</translation>
    </message>
    <message>
        <source>Keep GM drum notes (tracks stay on channel 10)</source>
        <translation>Conservar las notas de batería GM (las pistas se quedan en el canal 10)</translation>
    </message>
    <message>
        <source>Edit kits...</source>
        <translation>Editar kits...</translation>
    </message>
    <message>
        <source>Duplicate a kit and change its note mappings</source>
        <translation>Duplica un kit y cambia sus asignaciones de notas</translation>
    </message>
    <message>
        <source>Percussion groups</source>
        <translation>Grupos de percusión</translation>
    </message>
    <message>
        <source>Overlapping notes</source>
        <translation>Notas solapadas</translation>
    </message>
    <message>
        <source>Remove overlapping notes (recommended for FFXIV)</source>
        <translation>Quitar las notas solapadas (recomendado para FFXIV)</translation>
    </message>
    <message>
        <source>Move overlapping notes to a separate track</source>
        <translation>Mover las notas solapadas a una pista aparte</translation>
    </message>
    <message>
        <source>Keep overlapping notes</source>
        <translation>Conservar las notas solapadas</translation>
    </message>
    <message>
        <source>Drum lines often stack same-pitch notes to reinforce a hit. FFXIV plays those sequentially instead of together, which changes the beat, so redundant overlaps are removed by default.</source>
        <translation>Las líneas de batería suelen apilar notas de la misma altura para reforzar un golpe. FFXIV las toca una tras otra en lugar de juntas, lo que cambia el ritmo, por eso los solapamientos redundantes se quitan de forma predeterminada.</translation>
    </message>
    <message>
        <source>Remove the original drum track if it becomes empty</source>
        <translation>Quitar la pista de batería original si queda vacía</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Dividir</translation>
    </message>
    <message>
        <source>Drums are transposed onto the kit&apos;s pitches. All tracks stay on the drum channel; the FFXIV instrument follows the track name. Drums the kit does not map (e.g. hi-hats) go to &quot;Other Percussion&quot; unchanged.</source>
        <translation>Las baterías se transponen a las alturas del kit. Todas las pistas se quedan en el canal de batería; el instrumento de FFXIV depende del nombre de la pista. Las baterías que el kit no asigna (p. ej. hi-hats) van a “Other Percussion” sin cambios.</translation>
    </message>
    <message>
        <source>Notes keep their GM pitches and stay on the drum channel - only the track layout changes.</source>
        <translation>Las notas conservan sus alturas GM y se quedan en el canal de batería: solo cambia la disposición de las pistas.</translation>
    </message>
    <message numerus="yes">
        <source>%1  (%n note(s))</source>
        <translation>
            <numerusform>%1  (%n nota)</numerusform>
            <numerusform>%1  (%n notas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Other Percussion  (%n note(s), keeps channel 10)</source>
        <translation>
            <numerusform>Other Percussion  (%n nota, conserva el canal 10)</numerusform>
            <numerusform>Other Percussion  (%n notas, conserva el canal 10)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVFixerDialog</name>
    <message>
        <source>FFXIV Channel Fixer</source>
        <translation>Corrector de canales de FFXIV</translation>
    </message>
    <message>
        <source>File Analysis</source>
        <translation>Análisis del archivo</translation>
    </message>
    <message>
        <source>Preserve (Minimal Changes)</source>
        <translation>Conservar (cambios mínimos)</translation>
    </message>
    <message>
        <source>Rebuild (Full Reassignment)</source>
        <translation>Reconstruir (reasignación completa)</translation>
    </message>
    <message>
        <source>Select Action</source>
        <translation>Elegir acción</translation>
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
        <translation>Conservación mínimamente invasiva:
• Mantiene todas las asignaciones de canal existentes
• Mantiene los cambios de programa de los canales que no son de guitarra
• Actualiza los cambios de programa de guitarra (tick 0 + puntos de cambio)
• Elimina controladores, pitch bend, aftertouch y SysEx (FFXIV los ignora)
• Cambia automáticamente el nombre de las pistas de guitarra si la primera nota difiere del nombre de la pista
• Normaliza la velocity de todas las notas a 127 (máx.)
Ideal para: archivos ya configurados que solo necesitan un retoque de guitarra.</translation>
    </message>
    <message>
        <source>Re-sync non-guitar channel instruments from track names</source>
        <translation>Resincronizar los instrumentos de los canales que no son de guitarra según los nombres de pista</translation>
    </message>
    <message>
        <source>Rewrites a channel&apos;s program change at tick 0 when it no longer matches
the track name (e.g. after renaming Trumpet to Trombone). Only channels
with a mismatch are touched; program changes later in the song are kept,
and running the fixer again changes nothing.
A non-guitar track on a guitar channel (a guitar track renamed to Cello)
gets a free channel of its own and its notes move there; the guitar
tracks and their channels stay as they are.</source>
        <translation>Reescribe el cambio de programa de un canal en el tick 0 cuando ya no coincide
con el nombre de la pista (p. ej., tras cambiar Trumpet por Trombone). Solo se tocan
los canales con discrepancia; los cambios de programa posteriores de la canción se conservan,
y volver a ejecutar el corrector no cambia nada.
Una pista que no es de guitarra en un canal de guitarra (una pista de guitarra renombrada como Cello)
recibe un canal libre propio y sus notas se mueven allí; las pistas de guitarra
y sus canales se quedan como están.</translation>
    </message>
    <message>
        <source>Abort</source>
        <translation>Abortar</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Continuar</translation>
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
            <numerusform>Reasignación completa de canales:
• Asigna cada pista a su canal correspondiente (T0→CH0, T1→CH1, …)
• Pistas de percusión → CH9
• Elimina %n cambio de programa existente
• Elimina controladores, pitch bend, aftertouch y SysEx (FFXIV los ignora)
• Mueve todos los eventos a los canales correctos
• Inserta nuevos cambios de programa en el tick 0
Ideal para: archivos MIDI nuevos o sin configurar.</numerusform>
            <numerusform>Reasignación completa de canales:
• Asigna cada pista a su canal correspondiente (T0→CH0, T1→CH1, …)
• Pistas de percusión → CH9
• Elimina los %n cambios de programa existentes
• Elimina controladores, pitch bend, aftertouch y SysEx (FFXIV los ignora)
• Mueve todos los eventos a los canales correctos
• Inserta nuevos cambios de programa en el tick 0
Ideal para: archivos MIDI nuevos o sin configurar.</numerusform>
        </translation>
    </message>
    <message>
        <source>Tracks detected: &lt;b&gt;%1&lt;/b&gt;, FFXIV instruments recognized: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Pistas detectadas: &lt;b&gt;%1&lt;/b&gt;, instrumentos de FFXIV reconocidos: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tracks with notes: &lt;b&gt;%1&lt;/b&gt;, of them not FFXIV instruments: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Pistas con notas: &lt;b&gt;%1&lt;/b&gt;, de ellas que no son instrumentos de FFXIV: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Existing program changes: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Cambios de programa existentes: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Not FFXIV: &lt;b&gt;%1&lt;/b&gt;</source>
        <extracomment>%1 = track names</extracomment>
        <translation>No son de FFXIV: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>controller/pitch bend/aftertouch: %1</source>
        <comment>FFXIV fixer: a number of events</comment>
        <translation>controladores/pitch bend/aftertouch: %1</translation>
    </message>
    <message>
        <source>SysEx: %1 (GM/GS/XG resets: %2)</source>
        <comment>FFXIV fixer: numbers of messages</comment>
        <translation>SysEx: %1 (reinicios GM/GS/XG: %2)</translation>
    </message>
    <message>
        <source>SysEx: %1</source>
        <comment>FFXIV fixer: a number of messages</comment>
        <translation>SysEx: %1</translation>
    </message>
    <message>
        <source>Events FFXIV ignores: &lt;b&gt;%1&lt;/b&gt; - both modes remove them</source>
        <translation>Eventos que FFXIV ignora: &lt;b&gt;%1&lt;/b&gt; - ambos modos los eliminan</translation>
    </message>
    <message>
        <source>Guitar variants: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Variantes de guitarra: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3)</source>
        <comment>FFXIV fixer: track number, track name, channel</comment>
        <translation>%1 %2 (CH%3)</translation>
    </message>
    <message>
        <source>Guitar tracks without a guitar program: &lt;b&gt;%1&lt;/b&gt; - the program is taken from the track name</source>
        <translation>Pistas de guitarra sin programa de guitarra: &lt;b&gt;%1&lt;/b&gt; - el programa se toma del nombre de la pista</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3, %4)</source>
        <comment>FFXIV fixer: track number, track name, channel, the other instrument</comment>
        <translation>%1 %2 (CH%3, %4)</translation>
    </message>
    <message>
        <source>Guitar tracks on another instrument&apos;s channel: &lt;b&gt;%1&lt;/b&gt; - Preserve leaves these channels to that instrument; move the guitar notes onto a guitar channel</source>
        <translation>Pistas de guitarra en el canal de otro instrumento: &lt;b&gt;%1&lt;/b&gt; - Conservar deja estos canales a ese instrumento; mueve las notas de guitarra a un canal de guitarra</translation>
    </message>
    <message>
        <source>Percussion: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Percusión: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Auto-detected: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Detectado automáticamente: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitEditorDialog</name>
    <message>
        <source>Edit FFXIV Drum Kits</source>
        <translation>Editar kits de batería de FFXIV</translation>
    </message>
    <message>
        <source>A kit maps each GM drum onto a pitch of an FFXIV percussion instrument. The shipped kits cannot be changed - pick one and press Duplicate to start your own from it.</source>
        <translation>Un kit asigna cada instrumento de batería GM a una altura de un instrumento de percusión de FFXIV. Los kits incluidos no se pueden modificar: elige uno y pulsa Duplicar para crear el tuyo a partir de él.</translation>
    </message>
    <message>
        <source>Kits</source>
        <translation>Kits</translation>
    </message>
    <message>
        <source>Duplicate...</source>
        <translation>Duplicar...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Add mapping</source>
        <translation>Añadir asignación</translation>
    </message>
    <message>
        <source>Remove selected</source>
        <translation>Quitar seleccionada</translation>
    </message>
    <message>
        <source>Preview group</source>
        <translation>Grupo de vista previa</translation>
    </message>
    <message>
        <source>Plays this instrument&apos;s mapped FFXIV pitches in drum order - hear whether the mapping makes musical sense as a run.</source>
        <translation>Reproduce las alturas de FFXIV asignadas a este instrumento en el orden de la batería: así oyes si la asignación tiene sentido musical como secuencia.</translation>
    </message>
    <message>
        <source>Save kit</source>
        <translation>Guardar kit</translation>
    </message>
    <message>
        <source>GM drum (source)</source>
        <translation>Batería GM (origen)</translation>
    </message>
    <message>
        <source>FFXIV pitch (target)</source>
        <translation>Altura de FFXIV (destino)</translation>
    </message>
    <message>
        <source>A/B</source>
        <translation>A/B</translation>
    </message>
    <message>
        <source>%1 (program %2)</source>
        <translation>%1 (programa %2)</translation>
    </message>
    <message>
        <source>Preview ready (FFXIV side only): no General MIDI drum kit is loaded, so the GM half of the A/B stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Vista previa lista (solo el lado de FFXIV): no hay ningún kit de batería General MIDI cargado, así que la mitad GM del A/B queda en silencio. Activa un SoundFont GM (p. ej., GeneralUser GS en Configuración &gt; Entrada/salida MIDI &gt; Descargar predeterminado...) junto con el SoundFont de FFXIV para oír ambos.</translation>
    </message>
    <message>
        <source>Speaker button: plays the GM drum, then the FFXIV target. &quot;Preview group&quot; plays a tab&apos;s mapped pitches as a run.</source>
        <translation>Botón de altavoz: reproduce la batería GM y luego el destino de FFXIV. “Grupo de vista previa” reproduce como secuencia las alturas asignadas de una pestaña.</translation>
    </message>
    <message>
        <source>%1 (shipped)</source>
        <translation>%1 (incluido)</translation>
    </message>
    <message>
        <source>No kit selected</source>
        <translation>Ningún kit seleccionado</translation>
    </message>
    <message>
        <source>Editing: %1</source>
        <translation>Editando: %1</translation>
    </message>
    <message>
        <source>%1 - shipped kit, read-only</source>
        <translation>%1 - kit incluido, solo lectura</translation>
    </message>
    <message>
        <source>Play the GM drum, then the FFXIV target</source>
        <translation>Reproduce la batería GM y luego el destino de FFXIV</translation>
    </message>
    <message>
        <source>Editing: %1 *</source>
        <translation>Editando: %1 *</translation>
    </message>
    <message>
        <source>Select a mapping row first.</source>
        <translation>Elige primero una fila de asignación.</translation>
    </message>
    <message>
        <source>Duplicate kit</source>
        <translation>Duplicar kit</translation>
    </message>
    <message>
        <source>Name for the copy:</source>
        <translation>Nombre de la copia:</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copia)</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists. Replace it with a copy of &quot;%2&quot;?</source>
        <translation>Ya existe un kit llamado “%1”. ¿Reemplazarlo por una copia de “%2”?</translation>
    </message>
    <message>
        <source>Created &quot;%1&quot; - edit its mappings and press Save kit.</source>
        <translation>Se creó “%1”: edita sus asignaciones y pulsa Guardar kit.</translation>
    </message>
    <message>
        <source>Replaced &quot;%1&quot; with a copy of &quot;%2&quot;.</source>
        <translation>Se reemplazó “%1” por una copia de “%2”.</translation>
    </message>
    <message>
        <source>Delete kit</source>
        <translation>Eliminar kit</translation>
    </message>
    <message>
        <source>Delete the kit &quot;%1&quot;?</source>
        <translation>¿Eliminar el kit “%1”?</translation>
    </message>
    <message>
        <source>Deleted &quot;%1&quot;.</source>
        <translation>Se eliminó “%1”.</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Cambios sin guardar</translation>
    </message>
    <message>
        <source>Save the changes to &quot;%1&quot; first?</source>
        <translation>¿Guardar primero los cambios de “%1”?</translation>
    </message>
    <message>
        <source>Stop playback to hear previews.</source>
        <translation>Detén la reproducción para oír las vistas previas.</translation>
    </message>
    <message>
        <source>This instrument is muted in the FFXIV SoundFont Equalizer - unmute it to hear the preview.</source>
        <translation>Este instrumento está silenciado en el ecualizador de SoundFont de FFXIV: reactívalo para oír la vista previa.</translation>
    </message>
    <message>
        <source>FFXIV</source>
        <translation>FFXIV</translation>
    </message>
    <message>
        <source>FFXIV target only - no General MIDI drum kit is loaded, so the GM half of the comparison stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Solo el destino de FFXIV: no hay ningún kit de batería General MIDI cargado, así que la mitad GM de la comparación queda en silencio. Activa un SoundFont GM (p. ej., GeneralUser GS en Configuración &gt; Entrada/salida MIDI &gt; Descargar predeterminado...) junto con el SoundFont de FFXIV para oír ambos.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4 - note: no FFXIV SoundFont is loaded, the target may not use the in-game sound.</source>
        <translation>Reproduciendo GM %1 (%2) y luego %3 en %4 - nota: no hay ningún SoundFont de FFXIV cargado, es posible que el destino no use el sonido del juego.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4.</source>
        <translation>Reproduciendo GM %1 (%2) y luego %3 en %4.</translation>
    </message>
    <message>
        <source>This instrument has no mappings to play.</source>
        <translation>Este instrumento no tiene asignaciones que reproducir.</translation>
    </message>
    <message numerus="yes">
        <source>Saved &quot;%1&quot; with %n mapping(s).</source>
        <translation>
            <numerusform>Se guardó “%1” con %n asignación.</numerusform>
            <numerusform>Se guardó “%1” con %n asignaciones.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Playing %n mapped %1 pitch(es) in drum order.</source>
        <translation>
            <numerusform>Reproduciendo %n altura asignada de %1 en el orden de la batería.</numerusform>
            <numerusform>Reproduciendo %n alturas asignadas de %1 en el orden de la batería.</numerusform>
        </translation>
    </message>
    <message>
        <source>The built-in synthesizer is not running - select &quot;%1&quot; as the MIDI output to hear previews.</source>
        <translation>El sintetizador integrado no está en marcha: selecciona “%1” como salida MIDI para oír las vistas previas.</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitStore</name>
    <message>
        <source>The kit needs a name.</source>
        <translation>El kit necesita un nombre.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be overwritten - save it under a different name.</source>
        <translation>“%1” es un kit incluido y no se puede sobrescribir: guárdalo con otro nombre.</translation>
    </message>
    <message>
        <source>The kit name cannot contain slashes.</source>
        <translation>El nombre del kit no puede contener barras.</translation>
    </message>
    <message>
        <source>Group %1 must stay &quot;%2&quot; with program %3.</source>
        <translation>El grupo %1 debe seguir siendo “%2” con el programa %3.</translation>
    </message>
    <message>
        <source>%1: source note %2 is outside the GM drum range %3-%4.</source>
        <translation>%1: la nota de origen %2 está fuera del rango de batería GM %3-%4.</translation>
    </message>
    <message>
        <source>%1: target pitch %2 is outside the playable range %3-%4.</source>
        <translation>%1: la altura de destino %2 está fuera del rango interpretable %3-%4.</translation>
    </message>
    <message>
        <source>Source note %1 is mapped more than once - every drum can only go to one place.</source>
        <translation>La nota de origen %1 está asignada más de una vez: cada instrumento de batería solo puede ir a un destino.</translation>
    </message>
    <message>
        <source>The kit has no mappings at all.</source>
        <translation>El kit no tiene ninguna asignación.</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists - kit names only differing in upper/lower case would share the same storage. Use that exact name to overwrite it, or pick a different one.</source>
        <translation>Ya existe un kit llamado “%1”: los nombres de kit que solo se diferencian en mayúsculas o minúsculas compartirían el mismo almacenamiento. Usa ese nombre exacto para sobrescribirlo o elige otro.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be deleted.</source>
        <translation>“%1” es un kit incluido y no se puede eliminar.</translation>
    </message>
    <message numerus="yes">
        <source>A kit must carry exactly the %n FFXIV percussion group(s).</source>
        <translation>
            <numerusform>Un kit debe contener exactamente %n grupo de percusión de FFXIV.</numerusform>
            <numerusform>Un kit debe contener exactamente los %n grupos de percusión de FFXIV.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivEqualizerDialog</name>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>Ecualizador de SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>Preset</source>
        <translation>Preajuste</translation>
    </message>
    <message>
        <source>Active:</source>
        <translation>Activo:</translation>
    </message>
    <message>
        <source>Save As...</source>
        <translation>Guardar como...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Reset to Built-in</source>
        <translation>Restablecer al integrado</translation>
    </message>
    <message>
        <source>Master:</source>
        <translation>Master:</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>Filtro:</translation>
    </message>
    <message>
        <source>Type to filter instruments...</source>
        <translation>Escribe para filtrar instrumentos...</translation>
    </message>
    <message>
        <source>Mute</source>
        <translation>Silenciar</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Restablecer</translation>
    </message>
    <message>
        <source>▶ Preview</source>
        <translation>▶ Vista previa</translation>
    </message>
    <message>
        <source>Plays C-D-E-G with this instrument so you can audition the gain change live.</source>
        <translation>Reproduce C-D-E-G con este instrumento para que puedas oír el cambio de ganancia en directo.</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Aplicar</translation>
    </message>
    <message>
        <source>Save Equalizer Preset</source>
        <translation>Guardar preajuste del ecualizador</translation>
    </message>
    <message>
        <source>Preset name:</source>
        <translation>Nombre del preajuste:</translation>
    </message>
    <message>
        <source>Reserved Name</source>
        <translation>Nombre reservado</translation>
    </message>
    <message>
        <source>&apos;%1&apos; is reserved for the built-in preset.</source>
        <translation>“%1” está reservado para el preajuste integrado.</translation>
    </message>
    <message>
        <source>Preset Saved</source>
        <translation>Preajuste guardado</translation>
    </message>
    <message>
        <source>Preset &apos;%1&apos; has been saved.</source>
        <translation>Se ha guardado el preajuste “%1”.</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Error al guardar</translation>
    </message>
    <message>
        <source>Could not save preset &apos;%1&apos;. Please try a different name.</source>
        <translation>No se pudo guardar el preajuste “%1”. Prueba con otro nombre.</translation>
    </message>
    <message>
        <source>Delete Preset</source>
        <translation>Eliminar preajuste</translation>
    </message>
    <message>
        <source>Delete preset &apos;%1&apos;?</source>
        <translation>¿Eliminar el preajuste “%1”?</translation>
    </message>
    <message>
        <source>Reset all instruments to the built-in FFXIV Default values?</source>
        <translation>¿Restablecer todos los instrumentos a los valores integrados de “FFXIV predeterminado”?</translation>
    </message>
    <message>
        <source>FFXIV Default</source>
        <translation>FFXIV predeterminado</translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityDialog</name>
    <message>
        <source>Simultaneous notes (%1)</source>
        <translation>Notas simultáneas (%1)</translation>
    </message>
    <message>
        <source>Stacked duplicates (%1)</source>
        <translation>Duplicados apilados (%1)</translation>
    </message>
    <message>
        <source>Notes outside C3-C6 (%1)</source>
        <translation>Notas fuera de C3-C6 (%1)</translation>
    </message>
    <message>
        <source>Voice limit (%1)</source>
        <translation>Límite de voces (%1)</translation>
    </message>
    <message>
        <source>Note-rate hotspots (%1)</source>
        <translation>Puntos críticos de ritmo de notas (%1)</translation>
    </message>
    <message>
        <source>Channel spread - editor playback only (%1)</source>
        <translation>Dispersión de canales: solo reproducción del editor (%1)</translation>
    </message>
    <message>
        <source>Track names (%1)</source>
        <translation>Nombres de pista (%1)</translation>
    </message>
    <message>
        <source>Empty instrument tracks (%1)</source>
        <translation>Pistas de instrumento vacías (%1)</translation>
    </message>
    <message>
        <source>Tempo map (%1)</source>
        <translation>Mapa de tempo (%1)</translation>
    </message>
    <message>
        <source>Events FFXIV ignores - editor playback only (%1)</source>
        <translation>Eventos que FFXIV ignora: solo reproducción del editor (%1)</translation>
    </message>
    <message>
        <source>Mid-song program changes - editor playback only (%1)</source>
        <translation>Cambios de programa a mitad de canción: solo reproducción del editor (%1)</translation>
    </message>
    <message>
        <source>FFXIV Playability Check</source>
        <translation>Comprobación de interpretación de FFXIV</translation>
    </message>
    <message>
        <source>Chords</source>
        <translation>Acordes</translation>
    </message>
    <message>
        <source>Several different pitches starting on the same tick on one performer. In game a performer plays one note at a time, so these play as a fast arpeggio. Often intentional - switch this off to hide them and look for real defects.</source>
        <translation>Varias alturas distintas que empiezan en el mismo tick en un intérprete. En el juego un intérprete toca una nota a la vez, así que suenan como un arpegio rápido. A menudo es intencionado: desactiva esta opción para ocultarlas y buscar defectos reales.</translation>
    </message>
    <message>
        <source>Stacked notes</source>
        <translation>Notas apiladas</translation>
    </message>
    <message>
        <source>The same pitch starting twice on the same tick on one performer. Almost always a MIDI defect (a doubled note) - the game plays it once and the duplicate is wasted.</source>
        <translation>La misma altura empezando dos veces en el mismo tick en un intérprete. Casi siempre es un defecto del MIDI (una nota duplicada): el juego la toca una vez y el duplicado se desperdicia.</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Rango</translation>
    </message>
    <message>
        <source>Notes outside C3-C6</source>
        <translation>Notas fuera de C3-C6</translation>
    </message>
    <message>
        <source>Track names</source>
        <translation>Nombres de pista</translation>
    </message>
    <message>
        <source>Names matching no FFXIV instrument (in game the track name selects the instrument)</source>
        <translation>Nombres que no coinciden con ningún instrumento de FFXIV (en el juego el nombre de la pista elige el instrumento)</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Canales</translation>
    </message>
    <message>
        <source>Non-guitar tracks with notes spread over several channels - affects editor playback only</source>
        <translation>Pistas que no son de guitarra con notas repartidas en varios canales: afecta solo a la reproducción del editor</translation>
    </message>
    <message>
        <source>Empty tracks</source>
        <translation>Pistas vacías</translation>
    </message>
    <message>
        <source>Instrument-named tracks without any notes</source>
        <translation>Pistas con nombre de instrumento sin ninguna nota</translation>
    </message>
    <message>
        <source>Tempo map</source>
        <translation>Mapa de tempo</translation>
    </message>
    <message>
        <source>Tempo maps dense enough to weigh the file down - a tempo ramp exported by a DAW can carry one event every few ticks, and both the editor and the game pay for every one of them.</source>
        <translation>Mapas de tempo tan densos que sobrecargan el archivo: una rampa de tempo exportada por un DAW puede llevar un evento cada pocos ticks, y tanto el editor como el juego pagan por cada uno de ellos.</translation>
    </message>
    <message>
        <source>Voice limit</source>
        <translation>Límite de voces</translation>
    </message>
    <message>
        <source>Raw voice peak vs the 16-voice ceiling and notes/sec hotspots</source>
        <translation>Pico bruto de voces frente al techo de 16 voces y puntos críticos de notas/s</translation>
    </message>
    <message>
        <source>Editor-only events</source>
        <translation>Eventos solo del editor</translation>
    </message>
    <message>
        <source>Controllers, pitch bend, aftertouch and SysEx - FFXIV ignores them, the editor plays them (a GM/GS/XG reset turns every channel into a piano) - and program changes in the middle of the song on non-guitar channels. Affects editor playback only.</source>
        <translation>Controladores, pitch bend, aftertouch y SysEx: FFXIV los ignora, el editor los reproduce (un reinicio GM/GS/XG convierte todos los canales en un piano), y cambios de programa a mitad de la canción en canales que no son de guitarra. Afecta solo a la reproducción del editor.</translation>
    </message>
    <message>
        <source>Run checks</source>
        <translation>Ejecutar comprobaciones</translation>
    </message>
    <message>
        <source>Click a finding to select its notes; Ctrl/Shift for several; click a group to take all of it. Right-click for actions.</source>
        <translation>Haz clic en un hallazgo para seleccionar sus notas; Ctrl/Mayús para varios; haz clic en un grupo para tomarlo entero. Clic derecho para ver las acciones.</translation>
    </message>
    <message>
        <source>Click an issue to select its notes and move the cursor there; double-click to jump to the spot with only the affected track shown (the previous visibility returns when this window closes). The buttons below offer the matching repair for what was found. Selecting findings - Ctrl/Shift for several, or a whole group row - limits the delete button and the right-click menu to exactly those.</source>
        <translation>Haz clic en un problema para seleccionar sus notas y mover el cursor allí; haz doble clic para saltar al punto mostrando solo la pista afectada (la visibilidad anterior vuelve al cerrar esta ventana). Los botones de abajo ofrecen la reparación correspondiente a lo encontrado. Al seleccionar hallazgos (Ctrl/Mayús para varios, o una fila de grupo entera), el botón de eliminar y el menú contextual se limitan exactamente a esos.</translation>
    </message>
    <message>
        <source>Select all offending notes</source>
        <translation>Seleccionar todas las notas problemáticas</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Eliminar notas que colisionan</translation>
    </message>
    <message>
        <source>Channel Fixer</source>
        <translation>Corrector de canales</translation>
    </message>
    <message>
        <source>Runs Fix X|V Channels: re-syncs the channels and programs of the tracks it recognises as FFXIV instruments. A rejected track name is not renamed for you - rename the track to an FFXIV instrument name instead.</source>
        <translation>Ejecuta Corregir canales X|V: resincroniza los canales y programas de las pistas que reconoce como instrumentos de FFXIV. Un nombre de pista rechazado no se cambia automáticamente: cambia tú el nombre de la pista a un nombre de instrumento de FFXIV.</translation>
    </message>
    <message>
        <source>Auto-Fit...</source>
        <translation>Auto-Fit...</translation>
    </message>
    <message>
        <source>Opens Auto-Fit Voice Load to thin the overloaded passages</source>
        <translation>Abre Auto-Fit de carga de voces para simplificar los pasajes sobrecargados</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Simplificar mapa de tempo...</translation>
    </message>
    <message>
        <source>Reduces the tempo map to the events that carry the timing, leaving the music where it is</source>
        <translation>Reduce el mapa de tempo a los eventos que llevan el tiempo, dejando la música donde está</translation>
    </message>
    <message>
        <source>Analyze with MidiPilot</source>
        <translation>Analizar con MidiPilot</translation>
    </message>
    <message>
        <source>Sends the findings to MidiPilot and shows its assessment here</source>
        <translation>Envía los hallazgos a MidiPilot y muestra aquí su valoración</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of every collision in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Elimina las notas sobrantes de cada colisión en un solo paso de deshacer: los duplicados conservan una copia, los acordes simultáneos conservan la nota más alta</translation>
    </message>
    <message>
        <source>Delete selected (nothing to delete)</source>
        <translation>Eliminar seleccionadas (nada que eliminar)</translation>
    </message>
    <message>
        <source>The selected findings are not collisions, so there are no surplus notes to remove</source>
        <translation>Los hallazgos seleccionados no son colisiones, así que no hay notas sobrantes que quitar</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of the selected findings only, in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Elimina solo las notas sobrantes de los hallazgos seleccionados, en un solo paso de deshacer: los duplicados conservan una copia, los acordes simultáneos conservan la nota más alta</translation>
    </message>
    <message>
        <source>Select these notes in editor</source>
        <translation>Seleccionar estas notas en el editor</translation>
    </message>
    <message>
        <source>Delete surplus notes of selected (%1)</source>
        <translation>Eliminar notas sobrantes de la selección (%1)</translation>
    </message>
    <message>
        <source>Expand all</source>
        <translation>Expandir todo</translation>
    </message>
    <message>
        <source>Collapse all</source>
        <translation>Contraer todo</translation>
    </message>
    <message>
        <source>Waiting for MidiPilot...</source>
        <translation>Esperando a MidiPilot...</translation>
    </message>
    <message>
        <source>*Asking MidiPilot...*</source>
        <translation>*Preguntando a MidiPilot...*</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;File is FFXIV-playable.&lt;/b&gt; %n note(s) on %1 checked with the selected checks - nothing found.</source>
        <translation>
            <numerusform>&lt;b&gt;El archivo se puede interpretar en FFXIV.&lt;/b&gt; %n nota comprobada en %1 con las comprobaciones seleccionadas - no se encontró nada.</numerusform>
            <numerusform>&lt;b&gt;El archivo se puede interpretar en FFXIV.&lt;/b&gt; %n notas comprobadas en %1 con las comprobaciones seleccionadas - no se encontró nada.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>File is FFXIV-playable. %n note(s) on %1 checked</comment>
        <translation>
            <numerusform>%n pista</numerusform>
            <numerusform>%n pistas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%n finding(s)&lt;/b&gt; in %1 on %2. A performer plays one note at a time: chords are rolled as a fast arpeggio, stacked notes waste the duplicate.</source>
        <translation>
            <numerusform>&lt;b&gt;%n hallazgo&lt;/b&gt; en %1 de %2. Un intérprete toca una nota a la vez: los acordes se tocan como un arpegio rápido y las notas apiladas desperdician el duplicado.</numerusform>
            <numerusform>&lt;b&gt;%n hallazgos&lt;/b&gt; en %1 de %2. Un intérprete toca una nota a la vez: los acordes se tocan como un arpegio rápido y las notas apiladas desperdician el duplicado.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n nota</numerusform>
            <numerusform>%n notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n pista</numerusform>
            <numerusform>%n pistas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete selected (%n note(s))</source>
        <translation>
            <numerusform>Eliminar seleccionadas (%n nota)</numerusform>
            <numerusform>Eliminar seleccionadas (%n notas)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityValidator</name>
    <message>
        <source>one tempo, repeated over and over</source>
        <translation>un solo tempo, repetido una y otra vez</translation>
    </message>
    <message>
        <source>continuous ramp up</source>
        <translation>rampa ascendente continua</translation>
    </message>
    <message>
        <source>continuous ramp down</source>
        <translation>rampa descendente continua</translation>
    </message>
    <message>
        <source>dense automation</source>
        <translation>automatización densa</translation>
    </message>
    <message>
        <source>%1, %2 distinct tempos</source>
        <translation>%1, %2 tempos distintos</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>Track name &apos;%1&apos; doesn&apos;t match any FFXIV instrument</source>
        <translation>El nombre de pista “%1” no coincide con ningún instrumento de FFXIV</translation>
    </message>
    <message>
        <source>Track &apos;%1&apos; is named like an instrument but has no notes</source>
        <translation>La pista “%1” tiene nombre de instrumento pero no tiene notas</translation>
    </message>
    <message>
        <source>Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3</source>
        <translation>Nota %1 (%2) fuera de C3-C6 (MIDI 48-84) en el tick %3</translation>
    </message>
    <message>
        <source>Duplicate %1 stacked on tick %2</source>
        <translation>%1 duplicado apilado en el tick %2</translation>
    </message>
    <message>
        <source>%1 x%2 stacked on tick %3</source>
        <translation>%1 x%2 apiladas en el tick %3</translation>
    </message>
    <message>
        <source>%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels removes them</source>
        <translation>%1 - FFXIV los ignora, el editor los reproduce; Corregir canales X|V los elimina</translation>
    </message>
    <message>
        <source>Program change to %1 (%2) at tick %3 on CH%4 - the editor plays it from here, in game the track name stays the instrument</source>
        <translation>Cambio de programa a %1 (%2) en el tick %3 en CH%4 - el editor lo reproduce desde aquí, en el juego el nombre de la pista sigue siendo el instrumento</translation>
    </message>
    <message numerus="yes">
        <source>Track &apos;%1&apos; has notes on %n channel(s) - editor playback will use different sounds for them (in game the track name decides; run the channel fixer to tidy up)</source>
        <translation>
            <numerusform>La pista “%1” tiene notas en %n canal - la reproducción del editor usará sonidos distintos para ellas (en el juego decide el nombre de la pista; ejecuta el corrector de canales para ordenar)</numerusform>
            <numerusform>La pista “%1” tiene notas en %n canales - la reproducción del editor usará sonidos distintos para ellas (en el juego decide el nombre de la pista; ejecuta el corrector de canales para ordenar)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n simultaneous note(s) at tick %1 (%2)</source>
        <translation>
            <numerusform>%n nota simultánea en el tick %1 (%2)</numerusform>
            <numerusform>%n notas simultáneas en el tick %1 (%2)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Tempo map: %1 event(s) (%2), about %3 per bar - every one of them costs time in the editor and in game; Thin Tempo Map reduces the map while keeping the timing</source>
        <translation>
            <numerusform>Mapa de tempo: %1 evento(s) (%2), unos %3 por compás - cada uno cuesta tiempo en el editor y en el juego; Simplificar mapa de tempo reduce el mapa conservando el tiempo</numerusform>
            <numerusform>Mapa de tempo: %1 evento(s) (%2), unos %3 por compás - cada uno cuesta tiempo en el editor y en el juego; Simplificar mapa de tempo reduce el mapa conservando el tiempo</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx (%1 - played from the start, every channel becomes a piano)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n SysEx (%1 - se reproduce desde el principio, todos los canales pasan a ser un piano)</numerusform>
            <numerusform>%n SysEx (%1 - se reproduce desde el principio, todos los canales pasan a ser un piano)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n GM/GS/XG reset(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n reinicio GM/GS/XG</numerusform>
            <numerusform>%n reinicios GM/GS/XG</numerusform>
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
            <numerusform>%n controlador (%1)</numerusform>
            <numerusform>%n controladores (%1)</numerusform>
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
            <numerusform>%n controlador</numerusform>
            <numerusform>%n controladores</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n pitch bend(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n pitch bend</numerusform>
            <numerusform>%n pitch bend</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n aftertouch event(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n evento de aftertouch</numerusform>
            <numerusform>%n eventos de aftertouch</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivSoundFontHelper</name>
    <message>
        <source>Download FFXIV SoundFont</source>
        <translation>Descargar SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode needs the FFXIV bard SoundFont (FF14-c3c6-fixed.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>El modo SoundFont de FFXIV necesita el SoundFont de bardo de FFXIV (FF14-c3c6-fixed.sf2), que aún no está instalado.

¿Abrir ahora el diálogo de descarga de SoundFont?</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the FFXIV bard SoundFont can be used.</source>
        <translation>Se cambió la salida MIDI a “%1” para poder usar el SoundFont de bardo de FFXIV.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot; so playback keeps working.</source>
        <translation>No hay SoundFonts cargados. Se cambió la salida MIDI a “%1” para que la reproducción siga funcionando.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded and the MIDI output could not be switched to &quot;%1&quot;. Playback will be silent until you pick another MIDI output or enable a SoundFont in the settings.</source>
        <translation>No hay SoundFonts cargados y no se pudo cambiar la salida MIDI a “%1”. La reproducción estará en silencio hasta que elijas otra salida MIDI o actives un SoundFont en la configuración.</translation>
    </message>
</context>
<context>
    <name>FfxivToggleWidget</name>
    <message>
        <source>FFXIV SoundFont Mode: ON — click to disable</source>
        <translation>Modo SoundFont de FFXIV: ACTIVADO — clic para desactivar</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode: OFF — click to enable</source>
        <translation>Modo SoundFont de FFXIV: DESACTIVADO — clic para activar</translation>
    </message>
</context>
<context>
    <name>FfxivVoiceGaugeWidget</name>
    <message>
        <source>FFXIV voices: 0 / %1</source>
        <translation>Voces de FFXIV: 0 / %1</translation>
    </message>
    <message>
        <source>FFXIV voices: %1 / %2</source>
        <translation>Voces de FFXIV: %1 / %2</translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s) (overflow: %1)</source>
        <translation>
            <numerusform>Máx. en la pieza: %n voz (desbordamiento: %1)</numerusform>
            <numerusform>Máx. en la pieza: %n voces (desbordamiento: %1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Max in piece: %n voice(s) (overflow: %1)</comment>
        <translation>
            <numerusform>%n evento</numerusform>
            <numerusform>%n eventos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s)</source>
        <translation>
            <numerusform>Máx. en la pieza: %n voz</numerusform>
            <numerusform>Máx. en la pieza: %n voces</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivVoiceLaneWidget</name>
    <message>
        <source>FFXIV Voice Limiter is disabled</source>
        <translation>El limitador de voces de FFXIV está desactivado</translation>
    </message>
    <message>
        <source>Auto-fit this overflow range...</source>
        <translation>Auto-Fit de este rango de desbordamiento...</translation>
    </message>
    <message>
        <source>Auto-fit this hotspot range...</source>
        <translation>Auto-Fit de este rango crítico...</translation>
    </message>
    <message>
        <source>Auto-fit whole file...</source>
        <translation>Auto-Fit de todo el archivo...</translation>
    </message>
    <message>
        <source>max %1</source>
        <comment>voice-load lane: the top of the scale</comment>
        <translation>máx. %1</translation>
    </message>
</context>
<context>
    <name>FileLengthDialog</name>
    <message>
        <source>File duration (ms): </source>
        <translation>Duración del archivo (ms): </translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
    <message>
        <source>File duration</source>
        <translation>Duración del archivo</translation>
    </message>
    <message>
        <source>Change file duration</source>
        <translation>Cambiar duración del archivo</translation>
    </message>
</context>
<context>
    <name>FluidSynthEngine</name>
    <message>
        <source>Failed to create FluidSynth settings</source>
        <translation>No se pudo crear la configuración de FluidSynth</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth synthesizer</source>
        <translation>No se pudo crear el sintetizador de FluidSynth</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth audio driver</source>
        <translation>No se pudo crear el controlador de audio de FluidSynth</translation>
    </message>
</context>
<context>
    <name>GeneratedSplice</name>
    <message>
        <source>The variant could not be read.</source>
        <translation>No se pudo leer la variante.</translation>
    </message>
    <message>
        <source>The variant only added notes on instruments the prompt does not have.</source>
        <translation>La variante solo añadió notas en instrumentos que el prompt no tiene.</translation>
    </message>
    <message>
        <source>The variant contains no new notes.</source>
        <translation>La variante no contiene notas nuevas.</translation>
    </message>
</context>
<context>
    <name>GeneratorAccount</name>
    <message>
        <source>profile &quot;%1&quot;, shared</source>
        <translation>perfil “%1”, compartido</translation>
    </message>
</context>
<context>
    <name>GeneratorService</name>
    <message>
        <source>The variant is not a readable MIDI file.</source>
        <translation>La variante no es un archivo MIDI legible.</translation>
    </message>
    <message>
        <source>this PC</source>
        <extracomment>where a model runs: on this computer; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>este PC</translation>
    </message>
    <message>
        <source>the Orpheus server %1</source>
        <translation>el servidor Orpheus %1</translation>
    </message>
    <message>
        <source>the Orpheus Space</source>
        <extracomment>where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>el Space de Orpheus</translation>
    </message>
    <message>
        <source>the midi-composer server %1</source>
        <translation>el servidor midi-composer %1</translation>
    </message>
    <message>
        <source>the midi-composer Space</source>
        <translation>el Space de midi-composer</translation>
    </message>
    <message>
        <source>the default model of %1</source>
        <translation>el modelo predeterminado (%1)</translation>
    </message>
    <message>
        <source>%1 on %2</source>
        <translation>%1 en %2</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>No hay ningún documento abierto.</translation>
    </message>
    <message>
        <source>No notes are selected.</source>
        <translation>No hay notas seleccionadas.</translation>
    </message>
    <message>
        <source>The prompt range needs 0 &lt;= startTick &lt; endTick.</source>
        <translation>El rango del prompt necesita 0 &lt;= startTick &lt; endTick.</translation>
    </message>
    <message>
        <source>Place the cursor (or give atTick) after the music to continue.</source>
        <translation>Coloca el cursor (o indica atTick) después de la música que quieres continuar.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches.</source>
        <translation>Selecciona las notas que deben recibir alturas nuevas.</translation>
    </message>
    <message>
        <source>The selection is too long for one run - select fewer bars.</source>
        <translation>La selección es demasiado larga para una sola ejecución: selecciona menos compases.</translation>
    </message>
    <message>
        <source>A generation is already running (started by %1). Wait for it, or cancel it in the MidiCreator tab.</source>
        <translation>Ya hay una generación en curso (iniciada por %1). Espera a que termine o cancélala en la pestaña MidiCreator.</translation>
    </message>
    <message>
        <source>someone else</source>
        <extracomment>who started the running generation, when that is not known; inserted as %1 into &quot;A generation is already running (started by %1). ...&quot;</extracomment>
        <translation>otra persona</translation>
    </message>
    <message>
        <source>The cancelled generation is still stopping - try again in a moment.</source>
        <translation>La generación cancelada aún se está deteniendo: inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.</source>
        <translation>“%1” pertenece a la pestaña Transcribe (grabaciones a MIDI): no puede componer.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - &quot;%1&quot; cannot run on this PC. Choose a Space model.</source>
        <translation>Esta versión no incluye ONNX Runtime: “%1” no puede ejecutarse en este PC. Elige un modelo de Space.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed on this PC - &quot;Models...&quot; in the MidiCreator tab downloads it, or choose another model.</source>
        <translation>El modelo “%1” no está instalado en este PC: “Modelos...” en la pestaña MidiCreator lo descarga, o elige otro modelo.</translation>
    </message>
    <message>
        <source>There is no prompt to continue.</source>
        <translation>No hay ningún prompt que continuar.</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator &gt; Models... downloads one).</source>
        <translation>Cambiar la altura requiere un modelo nativo de Orpheus: elige uno como modelo (MidiCreator &gt; Modelos... descarga uno).</translation>
    </message>
    <message>
        <source>No notes to re-pitch.</source>
        <translation>No hay notas a las que cambiar la altura.</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot; - instruments are named as in General MIDI.</source>
        <translation>Instrumento desconocido “%1”: los instrumentos se nombran como en General MIDI.</translation>
    </message>
    <message>
        <source>At most 15 instruments (%1 were asked for, names and program numbers together).</source>
        <translation>Máximo 15 instrumentos (se pidieron %1, entre nombres y números de programa).</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <source>Unknown jobId %1 (only the last %2 jobs of each caller are kept).</source>
        <translation>jobId %1 desconocido (solo se conservan las últimas %2 tareas de cada llamante).</translation>
    </message>
    <message>
        <source>Job %1 is still running.</source>
        <translation>La tarea %1 sigue en curso.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself - open the variant as a new document to look at it.</source>
        <translation>La tarea %1 pertenece a Song Plan o al modo creador de MidiPilot, que ya colocó su variante: abre la variante como documento nuevo para verla.</translation>
    </message>
    <message>
        <source>Insert is for continue jobs - open a compose variant as a new document.</source>
        <translation>Insertar es para tareas de continuación: abre una variante de composición como documento nuevo.</translation>
    </message>
    <message>
        <source>The source document of job %1 was closed - open the variant as a new document instead.</source>
        <translation>Se cerró el documento de origen de la tarea %1: abre la variante como documento nuevo.</translation>
    </message>
    <message>
        <source>Variant %1 of job %2 has no new pitches.</source>
        <translation>La variante %1 de la tarea %2 no tiene alturas nuevas.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself.</source>
        <translation>La tarea %1 pertenece a Song Plan o al modo creador de MidiPilot, que ya colocó su variante.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Ventana principal no disponible.</translation>
    </message>
    <message>
        <source>MidiCreator #%1 v%2</source>
        <translation>MidiCreator #%1 v%2</translation>
    </message>
    <message>
        <source>The MidiCreator is generating on this PC - wait for it or cancel it first.</source>
        <translation>MidiCreator está generando en este PC: espera a que termine o cancélalo antes.</translation>
    </message>
    <message>
        <source>A song is being built on this PC - wait for it or stop it first.</source>
        <translation>Se está creando una canción en este PC: espera a que termine o detén la creación antes.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>La transcripción cancelada aún está terminando su último paso - inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.</source>
        <translation>Hay una transcripción en curso en este PC: espera a que termine o cancélala en la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>The MidiCreator features are not available during a live collaboration session - end the session first.</source>
        <translation>Las funciones de MidiCreator no están disponibles durante una sesión de colaboración en vivo: termina antes la sesión.</translation>
    </message>
    <message numerus="yes">
        <source>Invalid track index %1 (the document has %n track(s)).</source>
        <translation>
            <numerusform>Índice de pista %1 no válido (el documento tiene %n pista).</numerusform>
            <numerusform>Índice de pista %1 no válido (el documento tiene %n pistas).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Variant %1 does not exist (the job has %n variant(s)).</source>
        <translation>
            <numerusform>La variante %1 no existe (la tarea tiene %n variante).</numerusform>
            <numerusform>La variante %1 no existe (la tarea tiene %n variantes).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MidiCreator: re-pitch v%1 (%n note(s))</source>
        <translation>
            <numerusform>MidiCreator: cambio de altura v%1 (%n nota)</numerusform>
            <numerusform>MidiCreator: cambio de altura v%1 (%n notas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1: MidiCreator re-pitch v%2 (%n note(s))</source>
        <translation>
            <numerusform>%1: cambio de altura de MidiCreator v%2 (%n nota)</numerusform>
            <numerusform>%1: cambio de altura de MidiCreator v%2 (%n notas)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GlueTool</name>
    <message>
        <source>Glue notes</source>
        <translation>Unir notas</translation>
    </message>
</context>
<context>
    <name>GradioClient</name>
    <message>
        <source>The server&apos;s answer is larger than %1 MB.</source>
        <translation>La respuesta del servidor supera %1 MB.</translation>
    </message>
    <message>
        <source>The Space is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>El Space se está iniciando (o su cola está llena): reintentando en %1 s...</translation>
    </message>
    <message>
        <source>The server is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>El servidor se está iniciando (o su cola está llena): reintentando en %1 s...</translation>
    </message>
    <message>
        <source>No answer from the server for %1 s.</source>
        <translation>Sin respuesta del servidor durante %1 s.</translation>
    </message>
    <message>
        <source>The connection failed.</source>
        <translation>La conexión falló.</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token)</source>
        <translation>HTTP %1 - el servidor rechazó el token de Hugging Face (Configuración &gt; Modelos MIDI &gt; Cuenta de Hugging Face: comprueba el token del perfil)</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login</source>
        <translation>HTTP %1 - el servidor rechaza el acceso sin inicio de sesión</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too)</source>
        <translation>HTTP 404 - no encontrado (comprueba la dirección del servidor; un Space al que se cambió el nombre o que se eliminó también responde así)</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again</source>
        <translation>HTTP 429 - demasiadas solicitudes; espera un momento e inténtalo de nuevo</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly</source>
        <translation>HTTP %1 - el servidor está ocupado o iniciándose (un Space inactivo tarda cerca de un minuto en despertar); inténtalo de nuevo en breve</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own</source>
        <translation>HTTP %1 - el servidor tuvo un error interno</translation>
    </message>
    <message>
        <source>The server did not answer with JSON.</source>
        <translation>El servidor no respondió con JSON.</translation>
    </message>
    <message>
        <source>The server address %1 cannot be used: a server on another computer needs an https address (plain http works only for a server on this computer, for example http://127.0.0.1:7860).</source>
        <translation>No se puede usar la dirección de servidor %1: un servidor en otro equipo necesita una dirección https (http sin cifrar solo funciona con un servidor en este equipo, por ejemplo http://127.0.0.1:7860).</translation>
    </message>
    <message>
        <source>The Space did not accept the request.</source>
        <translation>El Space no aceptó la solicitud.</translation>
    </message>
    <message>
        <source>The Space did not accept the request. %1</source>
        <translation>El Space no aceptó la solicitud. %1</translation>
    </message>
    <message>
        <source>The server sent more than %1 MB without completing a message.</source>
        <translation>El servidor envió más de %1 MB sin completar un mensaje.</translation>
    </message>
    <message>
        <source>The connection to the Space timed out (no data for %1 s).</source>
        <translation>Se agotó el tiempo de la conexión con el Space (sin datos durante %1 s).</translation>
    </message>
    <message>
        <source>The Space closed the connection before the result arrived.</source>
        <translation>El Space cerró la conexión antes de que llegara el resultado.</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer. %1</source>
        <translation>El servidor indicó una dirección de archivo que no se descarga. Los archivos generados solo se descargan por https desde el propio servidor, o por http desde un servidor en este equipo. %1</translation>
    </message>
    <message>
        <source>The file is larger than %1 MB.</source>
        <translation>El archivo supera %1 MB.</translation>
    </message>
    <message>
        <source>Unexpected upload answer.</source>
        <translation>Respuesta de carga inesperada.</translation>
    </message>
    <message>
        <source>Unexpected upload answer. %1</source>
        <translation>Respuesta de carga inesperada. %1</translation>
    </message>
    <message>
        <source>The Space reported an error without a message (a wrong input or an exhausted GPU quota are the usual causes).</source>
        <translation>El Space informó de un error sin mensaje (las causas habituales son una entrada incorrecta o una cuota de GPU agotada).</translation>
    </message>
    <message>
        <source>The Space reported an error. %1</source>
        <translation>El Space informó de un error. %1</translation>
    </message>
    <message>
        <source>The Space closed the stream before the result arrived.</source>
        <translation>El Space cerró el flujo antes de que llegara el resultado.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error.</source>
        <translation>El Space informó de un error inesperado.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error. %1</source>
        <translation>El Space informó de un error inesperado. %1</translation>
    </message>
    <message>
        <source>The Space stopped (restart or sleep). Try again in a minute.</source>
        <translation>El Space se detuvo (reinicio o suspensión). Inténtalo de nuevo en un minuto.</translation>
    </message>
    <message>
        <source>Server text: &quot;%1&quot;</source>
        <translation>Texto del servidor: “%1”</translation>
    </message>
    <message>
        <source>The connection failed. %1</source>
        <translation>La conexión falló. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token). %2</source>
        <translation>HTTP %1 - el servidor rechazó el token de Hugging Face (Configuración &gt; Modelos MIDI &gt; Cuenta de Hugging Face: comprueba el token del perfil). %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login. %2</source>
        <translation>HTTP %1 - el servidor rechaza el acceso sin inicio de sesión. %2</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too). %1</source>
        <translation>HTTP 404 - no encontrado (comprueba la dirección del servidor; un Space al que se cambió el nombre o que se eliminó también responde así). %1</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again. %1</source>
        <translation>HTTP 429 - demasiadas solicitudes; espera un momento e inténtalo de nuevo. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly. %2</source>
        <translation>HTTP %1 - el servidor está ocupado o iniciándose (un Space inactivo tarda cerca de un minuto en despertar); inténtalo de nuevo en breve. %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own. %2</source>
        <translation>HTTP %1 - el servidor tuvo un error interno. %2</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer.</source>
        <translation>El servidor indicó una dirección de archivo que no se descarga. Los archivos generados solo se descargan por https desde el propio servidor, o por http desde un servidor en este equipo.</translation>
    </message>
</context>
<context>
    <name>InstrumentChooser</name>
    <message>
        <source>Instrument: </source>
        <translation>Instrumento: </translation>
    </message>
    <message>
        <source>&lt;b&gt;Warning:&lt;/b&gt; this will edit the event at tick 0 of the file.&lt;br&gt;If there is a Program Change Event after this tick,&lt;br&gt;the instrument selected there will be audible!&lt;br&gt;If you want all other Program Change Events to be&lt;br&gt;removed, select the box below.</source>
        <translation>&lt;b&gt;Advertencia:&lt;/b&gt; esto editará el evento en el tick 0 del archivo.&lt;br&gt;Si hay un evento de cambio de programa después de este tick,&lt;br&gt;¡se oirá el instrumento seleccionado allí!&lt;br&gt;Si quieres que se eliminen todos los demás&lt;br&gt;eventos de cambio de programa, marca la casilla de abajo.</translation>
    </message>
    <message>
        <source>Remove other Program Change Events</source>
        <translation>Quitar los demás eventos de cambio de programa</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
    <message>
        <source>Edited instrument for channel</source>
        <translation>Instrumento editado para el canal</translation>
    </message>
    <message>
        <source>Choose Instrument for Channel %1</source>
        <translation>Elegir instrumento para el canal %1</translation>
    </message>
</context>
<context>
    <name>InstrumentSettingsWidget</name>
    <message>
        <source>Instruments</source>
        <translation>Instrumentos</translation>
    </message>
    <message>
        <source>Load an instrument definition file (.ins) to map MIDI program numbers to instrument names. You can also edit names in the table below.</source>
        <translation>Carga un archivo de definición de instrumentos (.ins) para asignar números de programa MIDI a nombres de instrumento. También puedes editar los nombres en la tabla de abajo.</translation>
    </message>
    <message>
        <source>Definition file:</source>
        <translation>Archivo de definición:</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Examinar...</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Borrar configuración</translation>
    </message>
    <message>
        <source>Reset to default (no instrument definitions)</source>
        <translation>Restablecer valores predeterminados (sin definiciones de instrumentos)</translation>
    </message>
    <message>
        <source>Instrument:</source>
        <translation>Instrumento:</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programa</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nombre</translation>
    </message>
    <message>
        <source>Open Instrument Definition</source>
        <translation>Abrir definición de instrumentos</translation>
    </message>
    <message>
        <source>Instrument Definitions (*.ins);;All Files (*)</source>
        <translation>Definiciones de instrumentos (*.ins);;Todos los archivos (*)</translation>
    </message>
</context>
<context>
    <name>KeySignatureEvent</name>
    <message>
        <source>C major</source>
        <extracomment>a key: the root, then major or minor (a lower-case root is a minor key)</extracomment>
        <translation>Do mayor</translation>
    </message>
    <message>
        <source>G major</source>
        <translation>Sol mayor</translation>
    </message>
    <message>
        <source>D major</source>
        <translation>Re mayor</translation>
    </message>
    <message>
        <source>A major</source>
        <translation>La mayor</translation>
    </message>
    <message>
        <source>E major</source>
        <translation>Mi mayor</translation>
    </message>
    <message>
        <source>B major</source>
        <translation>Si mayor</translation>
    </message>
    <message>
        <source>F sharp major</source>
        <translation>Fa sostenido mayor</translation>
    </message>
    <message>
        <source>F major</source>
        <translation>Fa mayor</translation>
    </message>
    <message>
        <source>B flat major</source>
        <translation>Si bemol mayor</translation>
    </message>
    <message>
        <source>E flat major</source>
        <translation>Mi bemol mayor</translation>
    </message>
    <message>
        <source>A flat major</source>
        <translation>La bemol mayor</translation>
    </message>
    <message>
        <source>D flat major</source>
        <translation>Re bemol mayor</translation>
    </message>
    <message>
        <source>G flat major</source>
        <translation>Sol bemol mayor</translation>
    </message>
    <message>
        <source>C sharp major</source>
        <translation>Do sostenido mayor</translation>
    </message>
    <message>
        <source>C flat major</source>
        <translation>Do bemol mayor</translation>
    </message>
    <message>
        <source>a minor</source>
        <translation>La menor</translation>
    </message>
    <message>
        <source>e minor</source>
        <translation>Mi menor</translation>
    </message>
    <message>
        <source>b minor</source>
        <translation>Si menor</translation>
    </message>
    <message>
        <source>f sharp minor</source>
        <translation>Fa sostenido menor</translation>
    </message>
    <message>
        <source>c sharp minor</source>
        <translation>Do sostenido menor</translation>
    </message>
    <message>
        <source>g sharp minor</source>
        <translation>Sol sostenido menor</translation>
    </message>
    <message>
        <source>d sharp minor</source>
        <translation>Re sostenido menor</translation>
    </message>
    <message>
        <source>d minor</source>
        <translation>Re menor</translation>
    </message>
    <message>
        <source>g minor</source>
        <translation>Sol menor</translation>
    </message>
    <message>
        <source>c minor</source>
        <translation>Do menor</translation>
    </message>
    <message>
        <source>f minor</source>
        <translation>Fa menor</translation>
    </message>
    <message>
        <source>b flat minor</source>
        <translation>Si bemol menor</translation>
    </message>
    <message>
        <source>e flat minor</source>
        <translation>Mi bemol menor</translation>
    </message>
    <message>
        <source>a sharp minor</source>
        <translation>La sostenido menor</translation>
    </message>
    <message>
        <source>a flat minor</source>
        <translation>La bemol menor</translation>
    </message>
</context>
<context>
    <name>KeybindsSettingsWidget</name>
    <message>
        <source>Customize keyboard shortcuts for actions.</source>
        <translation>Personaliza los atajos de teclado de las acciones.</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Acción</translation>
    </message>
    <message>
        <source>Shortcut</source>
        <translation>Atajo</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Restablecer</translation>
    </message>
    <message>
        <source>Restore All Defaults</source>
        <translation>Restaurar todos los valores predeterminados</translation>
    </message>
    <message>
        <source>Duplicate shortcut</source>
        <translation>Atajo duplicado</translation>
    </message>
    <message>
        <source>Shortcut &apos;%1&apos; assigned to: %2</source>
        <translation>Atajo “%1” asignado a: %2</translation>
    </message>
    <message>
        <source>Duplicate Shortcuts</source>
        <translation>Atajos duplicados</translation>
    </message>
    <message>
        <source>The following shortcuts are assigned to multiple actions:

%1

Please resolve these conflicts before saving.</source>
        <translation>Los siguientes atajos están asignados a varias acciones:

%1

Resuelve estos conflictos antes de guardar.</translation>
    </message>
    <message>
        <source>Keybinds</source>
        <translation>Atajos de teclado</translation>
    </message>
</context>
<context>
    <name>KnobWidget</name>
    <message>
        <source>Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.</source>
        <translation>Arrastra hacia arriba o abajo (Mayús: más fino) o usa la rueda. Doble clic: valor predeterminado. Intro: escribe un valor.</translation>
    </message>
</context>
<context>
    <name>LanLiveJoinDialog</name>
    <message>
        <source>Join LAN Live Session</source>
        <translation>Unirse a la sesión en vivo por LAN</translation>
    </message>
    <message>
        <source>Enter the 4-character pairing code your host shared with you. Both peers must be on the same local network.</source>
        <translation>Introduce el código de emparejamiento de 4 caracteres que te compartió tu anfitrión. Ambos participantes deben estar en la misma red local.</translation>
    </message>
    <message>
        <source>Pairing code:</source>
        <translation>Código de emparejamiento:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Conectar</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>El código debe tener exactamente 4 caracteres.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Buscando el código %1 en la LAN…</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Conectado con %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message>
        <source>⚠ No host with code %1 found in 30 seconds. Make sure both peers are on the same network and the host has clicked Start.</source>
        <translation>⚠ No se encontró ningún anfitrión con el código %1 en 30 segundos. Comprueba que ambos participantes estén en la misma red y que el anfitrión haya hecho clic en Iniciar.</translation>
    </message>
</context>
<context>
    <name>LanLiveSession</name>
    <message>
        <source>LAN session ended — file was closed.</source>
        <translation>Sesión LAN terminada — se cerró el archivo.</translation>
    </message>
    <message>
        <source>Could not open a TCP port for the LAN session.</source>
        <translation>No se pudo abrir un puerto TCP para la sesión LAN.</translation>
    </message>
    <message>
        <source>Could not bind multicast announce socket. Other peers in your LAN won&apos;t auto-discover this session.</source>
        <translation>No se pudo enlazar el socket de anuncio multicast. Otros participantes de tu LAN no descubrirán esta sesión automáticamente.</translation>
    </message>
    <message>
        <source>Hosting LAN session — code %1, port %2.</source>
        <translation>Alojando sesión LAN — código %1, puerto %2.</translation>
    </message>
    <message>
        <source>A pairing code is required.</source>
        <translation>Se requiere un código de emparejamiento.</translation>
    </message>
    <message>
        <source>Could not bind to the multicast group. Try the manual-IP fallback if your network blocks UDP multicast.</source>
        <translation>No se pudo enlazar al grupo multicast. Prueba la alternativa de IP manual si tu red bloquea el multicast UDP.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Buscando el código %1 en la LAN…</translation>
    </message>
    <message>
        <source>Sharing code %1 — waiting for peer(s)…</source>
        <translation>Compartiendo el código %1 — esperando participantes…</translation>
    </message>
    <message>
        <source>Peer joining — establishing connection…</source>
        <translation>Un participante se está uniendo — estableciendo conexión…</translation>
    </message>
    <message>
        <source>WAN session failed (%1): %2</source>
        <translation>Error en la sesión WAN (%1): %2</translation>
    </message>
    <message>
        <source>Reconnecting (attempt %1 of %2)…</source>
        <translation>Reconectando (intento %1 de %2)…</translation>
    </message>
    <message>
        <source>WAN connection failed: %1</source>
        <translation>Error de conexión WAN: %1</translation>
    </message>
    <message>
        <source>Starting WAN session — contacting rendezvous…</source>
        <translation>Iniciando sesión WAN — contactando con el Rendezvous…</translation>
    </message>
    <message>
        <source>A rendezvous code is required.</source>
        <translation>Se requiere un código de Rendezvous.</translation>
    </message>
    <message>
        <source>Code verified — gathering candidates…</source>
        <translation>Código verificado — recopilando candidatos…</translation>
    </message>
    <message>
        <source>Host answered — establishing connection…</source>
        <translation>El anfitrión respondió — estableciendo conexión…</translation>
    </message>
    <message>
        <source>Rendezvous (%1): %2</source>
        <translation>Rendezvous (%1): %2</translation>
    </message>
    <message>
        <source>Transport: %1</source>
        <translation>Transporte: %1</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Buscando el código %1…</translation>
    </message>
    <message>
        <source>LAN session ended.</source>
        <translation>Sesión LAN terminada.</translation>
    </message>
    <message>
        <source>Host-takeover is a host-only privilege.</source>
        <translation>La toma de control es un privilegio exclusivo del anfitrión.</translation>
    </message>
    <message>
        <source>Only the current presenter can transfer the hat.</source>
        <translation>Solo el presentador actual puede ceder el derecho de edición.</translation>
    </message>
    <message>
        <source>%1 has disconnected — the hat stays with you.</source>
        <translation>%1 se ha desconectado — el derecho de edición se queda contigo.</translation>
    </message>
    <message>
        <source>the target peer</source>
        <translation>el participante de destino</translation>
    </message>
    <message>
        <source>message too large</source>
        <translation>mensaje demasiado grande</translation>
    </message>
    <message>
        <source>rate limit</source>
        <translation>límite de solicitudes</translation>
    </message>
    <message>
        <source>Session is now in Show mode. You are the presenter.</source>
        <translation>La sesión está ahora en modo de presentación. Eres el presentador.</translation>
    </message>
    <message>
        <source>Session is now in Edit mode. All peers can edit again.</source>
        <translation>La sesión está ahora en modo de edición. Todos los participantes pueden volver a editar.</translation>
    </message>
    <message>
        <source>Host switched the session to Show mode.</source>
        <translation>El anfitrión cambió la sesión al modo de presentación.</translation>
    </message>
    <message>
        <source>Host switched the session back to Edit mode.</source>
        <translation>El anfitrión devolvió la sesión al modo de edición.</translation>
    </message>
    <message>
        <source>Live sync paused — last edit was too large to send. Save and split the change, or leave the session and rejoin.</source>
        <translation>Sincronización en vivo en pausa — la última edición era demasiado grande para enviarla. Guarda y divide el cambio, o sal de la sesión y vuelve a unirte.</translation>
    </message>
    <message>
        <source>Connecting to %1 (%2:%3)…</source>
        <translation>Conectando con %1 (%2:%3)…</translation>
    </message>
    <message>
        <source>Joined LAN session hosted by %1.</source>
        <translation>Te has unido a la sesión LAN alojada por %1.</translation>
    </message>
    <message>
        <source>Disconnected from host. LAN session ended.</source>
        <translation>Desconectado del anfitrión. Sesión LAN terminada.</translation>
    </message>
    <message>
        <source>Peer connected — %1 total.</source>
        <translation>Participante conectado — %1 en total.</translation>
    </message>
    <message>
        <source>Peer disconnected — %1 remaining.</source>
        <translation>Participante desconectado — quedan %1.</translation>
    </message>
    <message>
        <source>Peer %1 reconnected at the same commit — no merge needed.</source>
        <translation>El participante %1 se reconectó en el mismo commit — no hace falta combinar.</translation>
    </message>
    <message>
        <source>Host file is too large for the LAN transport (over 24 MB). Save a slimmer .mid before sharing.</source>
        <translation>El archivo del anfitrión es demasiado grande para el transporte LAN (más de 24 MB). Guarda un .mid más ligero antes de compartirlo.</translation>
    </message>
    <message>
        <source>Host hasn&apos;t saved this file yet. Tell the host to save the .mid before joining.</source>
        <translation>El anfitrión aún no ha guardado este archivo. Pide al anfitrión que guarde el .mid antes de unirte.</translation>
    </message>
    <message>
        <source>Joined LAN session — synced from %1</source>
        <translation>Te has unido a la sesión LAN — sincronizado desde %1</translation>
    </message>
    <message>
        <source>Sync: extend file length</source>
        <translation>Sincronización: ampliar la duración del archivo</translation>
    </message>
    <message>
        <source>Sync: shrink file length</source>
        <translation>Sincronización: reducir la duración del archivo</translation>
    </message>
    <message>
        <source>Host rejected the connection.</source>
        <translation>El anfitrión rechazó la conexión.</translation>
    </message>
    <message>
        <source>Couldn&apos;t build a merge bundle from your history.</source>
        <translation>No se pudo crear un bundle de combinación a partir de tu historial.</translation>
    </message>
    <message>
        <source>Merge was not applied - the peer is no longer connected.</source>
        <translation>No se aplicó la combinación - el participante ya no está conectado.</translation>
    </message>
    <message>
        <source>Merge was not applied - the session has ended.</source>
        <translation>No se aplicó la combinación - la sesión ha terminado.</translation>
    </message>
    <message>
        <source>Merge from %1 was not applied - the session has ended.</source>
        <translation>No se aplicó la combinación de %1 - la sesión ha terminado.</translation>
    </message>
    <message>
        <source>Host doesn&apos;t want to merge your changes right now.</source>
        <translation>El anfitrión no quiere combinar tus cambios ahora mismo.</translation>
    </message>
    <message>
        <source>host</source>
        <translation>anfitrión</translation>
    </message>
    <message>
        <source>(anonymous)</source>
        <translation>(anónimo)</translation>
    </message>
    <message numerus="yes">
        <source>Peer %1 reconnected, fast-forwarded by %n commit(s).</source>
        <translation>
            <numerusform>El participante %1 se reconectó, con avance rápido de %n commit.</numerusform>
            <numerusform>El participante %1 se reconectó, con avance rápido de %n commits.</numerusform>
        </translation>
    </message>
    <message>
        <source>Peer %1 has unmerged commits — awaiting their bundle…</source>
        <translation>El participante %1 tiene commits sin combinar — esperando su bundle…</translation>
    </message>
    <message numerus="yes">
        <source>Live edits paused for review: %n hunk(s) waiting from %1.</source>
        <translation>
            <numerusform>Ediciones en vivo en pausa para revisión: %n hunk en espera de %1.</numerusform>
            <numerusform>Ediciones en vivo en pausa para revisión: %n hunks en espera de %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Live sync from %1: %n hunk(s) applied, %2 skipped.</source>
        <translation>
            <numerusform>Sincronización en vivo de %1: %n hunk aplicado, %2 omitidos.</numerusform>
            <numerusform>Sincronización en vivo de %1: %n hunks aplicados, %2 omitidos.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Warning: host&apos;s file has more tracks (%1) than yours (%2). %n event(s) will be skipped — open the same .mid on both PCs.</source>
        <translation>
            <numerusform>Advertencia: el archivo del anfitrión tiene más pistas (%1) que el tuyo (%2). Se omitirá %n evento — abre el mismo .mid en ambos PC.</numerusform>
            <numerusform>Advertencia: el archivo del anfitrión tiene más pistas (%1) que el tuyo (%2). Se omitirán %n eventos — abre el mismo .mid en ambos PC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 accepted %n change(s).</source>
        <translation>
            <numerusform>✓ %1 aceptó %n cambio.</numerusform>
            <numerusform>✓ %1 aceptó %n cambios.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ %1 rechazó %n cambio — consulta el registro.</numerusform>
            <numerusform>⚠ %1 rechazó los %n cambios — consulta el registro.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 accepted %2 of %n change(s) — %3 skipped.</source>
        <translation>
            <numerusform>⚠ %1 aceptó %2 de %n cambio — %3 omitidos.</numerusform>
            <numerusform>⚠ %1 aceptó %2 de %n cambios — %3 omitidos.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Collaboration history synced from host (%n entry(ies)).</source>
        <translation>
            <numerusform>Historial de colaboración sincronizado desde el anfitrión (%n entrada).</numerusform>
            <numerusform>Historial de colaboración sincronizado desde el anfitrión (%n entradas).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Host has %n collaboration entry(ies) but Collaboration is disabled in your Settings — entries not adopted.</source>
        <translation>
            <numerusform>El anfitrión tiene %n entrada de colaboración, pero la colaboración está desactivada en tu configuración — entrada no adoptada.</numerusform>
            <numerusform>El anfitrión tiene %n entradas de colaboración, pero la colaboración está desactivada en tu configuración — entradas no adoptadas.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Could not adopt host&apos;s %n collaboration entry(ies) — see midieditor_ai.log for details.</source>
        <translation>
            <numerusform>No se pudo adoptar %n entrada de colaboración del anfitrión — consulta midieditor_ai.log para más detalles.</numerusform>
            <numerusform>No se pudieron adoptar las %n entradas de colaboración del anfitrión — consulta midieditor_ai.log para más detalles.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Welcome back — fast-forwarded %n change(s) from %1.</source>
        <translation>
            <numerusform>Bienvenido de nuevo — avance rápido de %n cambio de %1.</numerusform>
            <numerusform>Bienvenido de nuevo — avance rápido de %n cambios de %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ The peer accepted %n change(s).</source>
        <translation>
            <numerusform>✓ El participante aceptó %n cambio.</numerusform>
            <numerusform>✓ El participante aceptó %n cambios.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ El participante rechazó %n cambio — consulta el registro.</numerusform>
            <numerusform>⚠ El participante rechazó los %n cambios — consulta el registro.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer accepted %1 of %n change(s) — %2 skipped.</source>
        <translation>
            <numerusform>⚠ El participante aceptó %1 de %n cambio — %2 omitidos.</numerusform>
            <numerusform>⚠ El participante aceptó %1 de %n cambios — %2 omitidos.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LanLiveStartDialog</name>
    <message>
        <source>LAN Live Session</source>
        <translation>Sesión en vivo por LAN</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a LAN Live Session.&lt;/b&gt;&lt;br&gt;Share the code with peers on the same network. Their edits will flow into your file every second, and yours into theirs.</source>
        <translation>&lt;b&gt;Estás alojando una sesión en vivo por LAN.&lt;/b&gt;&lt;br&gt;Comparte el código con participantes de la misma red. Sus ediciones llegarán a tu archivo cada segundo, y las tuyas al de ellos.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Copiar código</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Copia solo el código de 4 caracteres en el portapapeles.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Copiar invitación</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Copia un mensaje de invitación amistoso que puedes pegar en Discord / chat / correo.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Participantes conectados&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Detener sesión</translation>
    </message>
    <message>
        <source>(waiting for someone to join…)</source>
        <translation>(esperando a que alguien se una…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Código %1 copiado en el portapapeles.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI LAN live session.

In MidiEditor: Collab → Join LAN Live Session…
Code: %1

(Both PCs must be on the same local network.)</source>
        <translation>Únete a mi sesión en vivo por LAN de MidiEditor AI.

En MidiEditor: Colaboración → Unirse a la sesión en vivo por LAN…
Código: %1

(Ambos PC deben estar en la misma red local.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Invitación copiada — pégala en Discord, en el chat o en un correo.</translation>
    </message>
</context>
<context>
    <name>LanguagesDialog</name>
    <message>
        <source>Languages</source>
        <translation>Idiomas</translation>
    </message>
    <message>
        <source>English is built in. Other languages are downloaded here when you want them. A downloaded language is chosen in the Language list and is used after a restart of the editor.</source>
        <translation>El inglés viene incluido. Los demás idiomas se descargan aquí cuando los quieras. Un idioma descargado se elige en la lista Idioma y se usa tras reiniciar el editor.</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <source>Texts</source>
        <translation>Textos</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Tamaño</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>Estado</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Abrir carpeta</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>cancelado</translation>
    </message>
    <message>
        <source>This is a development build (version %1): languages are offered for released versions only. Languages put into the languages folder by hand are listed below.</source>
        <translation>Esta es una versión de desarrollo (versión %1): los idiomas se ofrecen solo para versiones publicadas. Los idiomas colocados a mano en la carpeta de idiomas aparecen abajo.</translation>
    </message>
    <message>
        <source>Asking which languages version %1 offers...</source>
        <translation>Consultando qué idiomas ofrece la versión %1...</translation>
    </message>
    <message>
        <source>the list is larger than allowed</source>
        <translation>la lista es mayor de lo permitido</translation>
    </message>
    <message>
        <source>the server sent the request on to a place that is not allowed</source>
        <translation>el servidor redirigió la solicitud a un destino no permitido</translation>
    </message>
    <message>
        <source>No languages are offered for version %1 - a version that is not released, or a release without languages. Languages put into the languages folder by hand are listed below.</source>
        <translation>No se ofrecen idiomas para la versión %1: es una versión no publicada o una publicación sin idiomas. Los idiomas colocados a mano en la carpeta de idiomas aparecen abajo.</translation>
    </message>
    <message>
        <source>the server answered %1</source>
        <translation>el servidor respondió %1</translation>
    </message>
    <message>
        <source>Version %1 offers no other language yet.</source>
        <translation>La versión %1 aún no ofrece ningún otro idioma.</translation>
    </message>
    <message>
        <source>Languages offered for version %1:</source>
        <translation>Idiomas ofrecidos para la versión %1:</translation>
    </message>
    <message>
        <source>the list of languages is not valid (%1)</source>
        <translation>la lista de idiomas no es válida (%1)</translation>
    </message>
    <message>
        <source>The list of languages could not be loaded: %1. Languages that are installed are listed below.</source>
        <translation>No se pudo cargar la lista de idiomas: %1. Abajo aparecen los idiomas instalados.</translation>
    </message>
    <message>
        <source>%L1 of %L2 texts</source>
        <translation>%L1 de %L2 textos</translation>
    </message>
    <message>
        <source>available</source>
        <translation>disponible</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>instalado</translation>
    </message>
    <message>
        <source>update available</source>
        <translation>actualización disponible</translation>
    </message>
    <message>
        <source>installed by hand</source>
        <translation>instalado a mano</translation>
    </message>
    <message>
        <source>%1, in use</source>
        <translation>%1, en uso</translation>
    </message>
    <message>
        <source>Update</source>
        <translation>Actualizar</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Descargando %1...</translation>
    </message>
    <message>
        <source>the languages folder %1 cannot be created</source>
        <translation>no se puede crear la carpeta de idiomas %1</translation>
    </message>
    <message>
        <source>%1 cannot be replaced</source>
        <translation>no se puede reemplazar %1</translation>
    </message>
    <message>
        <source>%1 cannot be written</source>
        <translation>no se puede escribir %1</translation>
    </message>
    <message>
        <source>not an allowed file name: %1</source>
        <translation>nombre de archivo no permitido: %1</translation>
    </message>
    <message>
        <source>%1 cannot be written: %2</source>
        <translation>no se puede escribir %1: %2</translation>
    </message>
    <message>
        <source>%1 is larger than the list says</source>
        <translation>%1 es mayor de lo que indica la lista</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>no se pudo escribir en el disco</translation>
    </message>
    <message>
        <source>%1 is not the expected file (%2)</source>
        <translation>%1 no es el archivo esperado (%2)</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 está instalado.</translation>
    </message>
    <message>
        <source>%1 was not installed: %2</source>
        <translation>%1 no se instaló: %2</translation>
    </message>
    <message>
        <source>Remove language</source>
        <translation>Quitar idioma</translation>
    </message>
    <message>
        <source>Remove %1 from the languages folder?</source>
        <translation>¿Quitar %1 de la carpeta de idiomas?</translation>
    </message>
    <message>
        <source>%1 was removed.</source>
        <translation>Se quitó %1.</translation>
    </message>
    <message>
        <source>%1 could not be removed completely: %2</source>
        <translation>%1 no se pudo quitar por completo: %2</translation>
    </message>
    <message>
        <source>The languages folder %1 cannot be created.</source>
        <translation>No se puede crear la carpeta de idiomas %1.</translation>
    </message>
</context>
<context>
    <name>LayoutSettingsWidget</name>
    <message>
        <source>%1 (Essential)</source>
        <extracomment>%1 = the name of a toolbar action that cannot be removed</extracomment>
        <translation>%1 (esencial)</translation>
    </message>
    <message>
        <source>Customize Toolbar</source>
        <translation>Personalizar barra de herramientas</translation>
    </message>
    <message>
        <source>Enable Customize Toolbar</source>
        <translation>Activar la personalización de la barra de herramientas</translation>
    </message>
    <message>
        <source>Enable this to customize individual actions and their order. When disabled, uses ideal default layouts.</source>
        <translation>Actívalo para personalizar las acciones individuales y su orden. Si está desactivado, se usan los diseños predeterminados ideales.</translation>
    </message>
    <message>
        <source>Toolbar Layout</source>
        <translation>Disposición de la barra de herramientas</translation>
    </message>
    <message>
        <source>Single row (compact)</source>
        <translation>Una fila (compacta)</translation>
    </message>
    <message>
        <source>Double row (larger icons with text)</source>
        <translation>Dos filas (iconos más grandes con texto)</translation>
    </message>
    <message>
        <source>Toolbar Icon Size:</source>
        <translation>Tamaño de los iconos de la barra:</translation>
    </message>
    <message>
        <source>Toolbar Actions (drag to reorder):</source>
        <translation>Acciones de la barra de herramientas (arrastra para reordenar):</translation>
    </message>
    <message>
        <source>Row 1:</source>
        <translation>Fila 1:</translation>
    </message>
    <message>
        <source>Row 2:</source>
        <translation>Fila 2:</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Restablecer valores predeterminados</translation>
    </message>
    <message>
        <source>Standard Tool</source>
        <translation>Herramienta estándar</translation>
    </message>
    <message>
        <source>Select Left</source>
        <translation>Seleccionar a la izquierda</translation>
    </message>
    <message>
        <source>Select Right</source>
        <translation>Seleccionar a la derecha</translation>
    </message>
    <message>
        <source>Select Single</source>
        <translation>Seleccionar una sola</translation>
    </message>
    <message>
        <source>Select Box</source>
        <translation>Seleccionar con recuadro</translation>
    </message>
    <message>
        <source>--- Separator ---</source>
        <translation>--- Separador ---</translation>
    </message>
    <message>
        <source>New Note</source>
        <translation>Nueva nota</translation>
    </message>
    <message>
        <source>Remove Notes</source>
        <translation>Quitar notas</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Pegar</translation>
    </message>
    <message>
        <source>Glue Notes (Same Channel)</source>
        <translation>Unir notas (mismo canal)</translation>
    </message>
    <message>
        <source>Glue Notes (All Channels)</source>
        <translation>Unir notas (todos los canales)</translation>
    </message>
    <message>
        <source>Scissors</source>
        <translation>Tijeras</translation>
    </message>
    <message>
        <source>Delete Overlaps</source>
        <translation>Eliminar solapamientos</translation>
    </message>
    <message>
        <source>Back to Begin</source>
        <translation>Volver al principio</translation>
    </message>
    <message>
        <source>Back Marker</source>
        <translation>Marcador anterior</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>Atrás</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Reproducir</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pausa</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Grabar</translation>
    </message>
    <message>
        <source>Forward</source>
        <translation>Adelante</translation>
    </message>
    <message>
        <source>Forward Marker</source>
        <translation>Marcador siguiente</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Metrónomo</translation>
    </message>
    <message>
        <source>Align Left</source>
        <translation>Alinear a la izquierda</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Igualar</translation>
    </message>
    <message>
        <source>Align Right</source>
        <translation>Alinear a la derecha</translation>
    </message>
    <message>
        <source>Zoom Horizontal In</source>
        <translation>Acercar horizontalmente</translation>
    </message>
    <message>
        <source>Zoom Horizontal Out</source>
        <translation>Alejar horizontalmente</translation>
    </message>
    <message>
        <source>Zoom Vertical In</source>
        <translation>Acercar verticalmente</translation>
    </message>
    <message>
        <source>Zoom Vertical Out</source>
        <translation>Alejar verticalmente</translation>
    </message>
    <message>
        <source>Lock Screen</source>
        <translation>Fijar la vista</translation>
    </message>
    <message>
        <source>Quantize</source>
        <translation>Cuantizar</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Imán</translation>
    </message>
    <message>
        <source>MIDI Thru</source>
        <translation>MIDI Thru</translation>
    </message>
    <message>
        <source>Measure</source>
        <translation>Compases</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Indicación de compás</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Move All Directions</source>
        <translation>Mover en todas direcciones</translation>
    </message>
    <message>
        <source>Move Left/Right</source>
        <translation>Mover izquierda-derecha</translation>
    </message>
    <message>
        <source>Move Up/Down</source>
        <translation>Mover arriba-abajo</translation>
    </message>
    <message>
        <source>Size Change</source>
        <translation>Cambio de tamaño</translation>
    </message>
    <message>
        <source>MIDI Panic</source>
        <translation>Pánico MIDI</translation>
    </message>
    <message>
        <source>Transpose Selection</source>
        <translation>Transponer selección</translation>
    </message>
    <message>
        <source>Transpose Up</source>
        <translation>Transponer hacia arriba</translation>
    </message>
    <message>
        <source>Transpose Down</source>
        <translation>Transponer hacia abajo</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Separar acordes en pistas</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Dividir canales en pistas</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>Corregir canales X|V</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>División de batería de FFXIV</translation>
    </message>
    <message>
        <source>Check FFXIV Playability</source>
        <translation>Comprobar interpretación en FFXIV</translation>
    </message>
    <message>
        <source>MIDI Visualizer</source>
        <translation>Visualizador MIDI</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Visualizador de letras</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>Servidor MCP</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Modo SoundFont de C64</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>Cambio de motor C64 (SF2/EMU)</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>Indicador de voces de FFXIV</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Tiempo del cursor</translation>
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
        <translation>Nuevo</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Guardar</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Deshacer</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Rehacer</translation>
    </message>
</context>
<context>
    <name>LoggingSettingsWidget</name>
    <message>
        <source>Logging</source>
        <translation>Registro</translation>
    </message>
    <message>
        <source>Controls how much detail the app writes to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. Pick the lowest level that still surfaces what you&apos;re investigating &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; can produce hundreds of lines per second on a busy session.&lt;br&gt;&lt;br&gt;These rules apply to the whole app (Qt internals, MIDI engine, AI runner, collaboration, &amp;hellip;). For just-collab verbose logging use &lt;i&gt;Settings &amp;rarr; Collaboration &amp;rarr; Enable verbose collaboration logging&lt;/i&gt; instead.</source>
        <translation>Controla cuánto detalle escribe la aplicación en &lt;i&gt;midieditor_ai.log&lt;/i&gt;, junto al ejecutable. Elige el nivel más bajo que aún muestre lo que investigas &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; puede producir cientos de líneas por segundo en una sesión intensa.&lt;br&gt;&lt;br&gt;Estas reglas se aplican a toda la aplicación (componentes internos de Qt, motor MIDI, ejecutor de IA, colaboración, &amp;hellip;). Para un registro detallado solo de la colaboración, usa en su lugar &lt;i&gt;Configuración &amp;rarr; Colaboración &amp;rarr; Activar registro detallado de la colaboración&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>&lt;b&gt;What gets logged&lt;/b&gt;</source>
        <translation>&lt;b&gt;Qué se registra&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Desactivado</translation>
    </message>
    <message>
        <source>No logging. The file stops growing entirely.</source>
        <translation>Sin registro. El archivo deja de crecer por completo.</translation>
    </message>
    <message>
        <source>Errors only</source>
        <translation>Solo errores</translation>
    </message>
    <message>
        <source>Critical / fatal entries. Catches crashes; misses everything else.</source>
        <translation>Entradas críticas / fatales. Detecta los fallos graves; no ve nada más.</translation>
    </message>
    <message>
        <source>Warnings (default)</source>
        <translation>Advertencias (predeterminado)</translation>
    </message>
    <message>
        <source>+ recoverable issues, suspect state, network warnings.</source>
        <translation>+ problemas recuperables, estados sospechosos, advertencias de red.</translation>
    </message>
    <message>
        <source>Info (verbose)</source>
        <translation>Info (detallado)</translation>
    </message>
    <message>
        <source>+ lifecycle events: session start/stop, file load, sync ticks.</source>
        <translation>+ eventos de ciclo de vida: inicio/parada de sesión, carga de archivo, ticks de sincronización.</translation>
    </message>
    <message>
        <source>Debug (very verbose)</source>
        <translation>Debug (muy detallado)</translation>
    </message>
    <message>
        <source>+ per-frame trace, every tool call, ICE candidates, raw frames.</source>
        <translation>+ traza por fotograma, cada llamada a herramienta, candidatos ICE, frames sin procesar.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview&lt;/b&gt; &amp;mdash; sample lines you&apos;d see at the selected level</source>
        <translation>&lt;b&gt;Vista previa&lt;/b&gt; &amp;mdash; líneas de ejemplo que verías en el nivel seleccionado</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Abrir archivo de registro</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor / file viewer.</source>
        <translation>Abre midieditor_ai.log en tu editor de texto / visor de archivos predeterminado.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Rotates at 10 MB &amp;middot; .log.1 / .2 / .3 backups&lt;/i&gt;</source>
        <translation>&lt;i&gt;Rota a los 10 MB &amp;middot; copias .log.1 / .2 / .3&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Advanced &amp;mdash; per-category overrides (one Qt filter rule per line)&lt;/i&gt;</source>
        <translation>&lt;i&gt;Avanzado &amp;mdash; anulaciones por categoría (una regla de filtro de Qt por línea)&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Standard Qt logging filter rules. Per-category overrides take precedence over the level above. One rule per line. Empty = no overrides.

Examples:
  midieditor.collab.diff=true        — enable a single category
  midieditor.collab.rtc.*.debug=false — silence rtc-only debug
  qt.*=false                          — silence all of Qt</source>
        <translation>Reglas estándar de filtro de registro de Qt. Las anulaciones por categoría tienen prioridad sobre el nivel de arriba. Una regla por línea. Vacío = sin anulaciones.

Ejemplos:
  midieditor.collab.diff=true        — activa una sola categoría
  midieditor.collab.rtc.*.debug=false — silencia solo el debug de rtc
  qt.*=false                          — silencia todo Qt</translation>
    </message>
    <message>
        <source>(no log lines emitted at any severity)</source>
        <translation>(no se emitió ninguna línea de registro con ninguna gravedad)</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: none.&lt;/b&gt; No entries written. Pick this if you don&apos;t need a log at all.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Crecimiento del archivo: ninguno.&lt;/b&gt; No se escribe ninguna entrada. Elige esto si no necesitas ningún registro.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: minimal.&lt;/b&gt; Only critical / fatal lines (~kilobytes per session). Best when you want to keep the log file tiny but still capture crashes.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Crecimiento del archivo: mínimo.&lt;/b&gt; Solo líneas críticas / fatales (~kilobytes por sesión). Lo mejor si quieres mantener el archivo diminuto pero seguir capturando los fallos graves.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: small.&lt;/b&gt; A few hundred lines per typical session (~tens of KB). The default and the right choice for normal use.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Crecimiento del archivo: pequeño.&lt;/b&gt; Unos cientos de líneas por sesión típica (~decenas de KB). Es el valor predeterminado y la elección correcta para el uso normal.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E1; &lt;b&gt;File growth: moderate.&lt;/b&gt; Sync-tick summaries, session lifecycle, traffic counters &amp;mdash; roughly a few MB per hour of active editing. Useful when reproducing a Live-Mode issue.</source>
        <translation>&amp;#x1F7E1; &lt;b&gt;Crecimiento del archivo: moderado.&lt;/b&gt; Resúmenes de ticks de sincronización, ciclo de vida de la sesión, contadores de tráfico &amp;mdash; aproximadamente unos MB por hora de edición activa. Útil para reproducir un problema del modo en vivo.</translation>
    </message>
    <message>
        <source>&amp;#x1F534; &lt;b&gt;File growth: large + perf hit.&lt;/b&gt; Every frame, every ICE candidate, every diff iteration &amp;mdash; tens to hundreds of MB per hour, can lag the editor while writing. Use only briefly while debugging; switch back to &lt;i&gt;Warnings&lt;/i&gt; afterwards. Files rotate at 10&amp;nbsp;MB so disk usage caps at ~40&amp;nbsp;MB.</source>
        <translation>&amp;#x1F534; &lt;b&gt;Crecimiento del archivo: grande + impacto en el rendimiento.&lt;/b&gt; Cada fotograma, cada candidato ICE, cada iteración de diff &amp;mdash; de decenas a cientos de MB por hora; puede ralentizar el editor mientras escribe. Úsalo solo un momento al depurar; vuelve después a &lt;i&gt;Advertencias&lt;/i&gt;. Los archivos rotan a los 10&amp;nbsp;MB, así que el uso de disco se limita a ~40&amp;nbsp;MB.</translation>
    </message>
</context>
<context>
    <name>LyricImportDialog</name>
    <message>
        <source>Import Lyrics</source>
        <translation>Importar letras</translation>
    </message>
    <message>
        <source>Paste or type your lyrics below (one line = one phrase):</source>
        <translation>Pega o escribe tu letra abajo (una línea = una frase):</translation>
    </message>
    <message>
        <source>Verse 1:
I walk along the empty road
The only one that I have ever known

Chorus:
And the stars are shining bright</source>
        <translation>Estrofa 1:
Camino por el camino vacío
El único que he conocido

Coro:
Y las estrellas brillan con fuerza</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Opciones</translation>
    </message>
    <message>
        <source>Skip empty lines (treat as phrase separators)</source>
        <translation>Omitir líneas vacías (tratarlas como separadores de frase)</translation>
    </message>
    <message>
        <source>Skip lines starting with [ ] (section headers)</source>
        <translation>Omitir líneas que empiezan con [ ] (encabezados de sección)</translation>
    </message>
    <message>
        <source>Default phrase duration:</source>
        <translation>Duración predeterminada de la frase:</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Start offset:</source>
        <translation>Desfase inicial:</translation>
    </message>
    <message>
        <source>Preview: 0 phrases detected</source>
        <translation>Vista previa: 0 frases detectadas</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Later</source>
        <translation>Importar &amp;&amp; Sincronizar después</translation>
    </message>
    <message>
        <source>Creates blocks with placeholder timings.
Use Tap-to-Sync later to set precise timings.</source>
        <translation>Crea bloques con tiempos provisionales.
Usa Tap-to-Sync más tarde para fijar tiempos precisos.</translation>
    </message>
    <message>
        <source>Import with Even Spacing</source>
        <translation>Importar con espaciado uniforme</translation>
    </message>
    <message>
        <source>Distributes phrases evenly across the file duration.</source>
        <translation>Reparte las frases uniformemente por la duración del archivo.</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Now</source>
        <translation>Importar &amp;&amp; Sincronizar ahora</translation>
    </message>
    <message>
        <source>Import with placeholder timings and immediately
open the Tap-to-Sync dialog.</source>
        <translation>Importa con tiempos provisionales y abre de inmediato
el diálogo de Tap-to-Sync.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message numerus="yes">
        <source>Preview: %n phrase(s) detected</source>
        <translation>
            <numerusform>Vista previa: %n frase detectada</numerusform>
            <numerusform>Vista previa: %n frases detectadas</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricManager</name>
    <message>
        <source>Edit Lyric Metadata</source>
        <translation>Editar metadatos de la letra</translation>
    </message>
    <message>
        <source>Add Lyric Block</source>
        <translation>Añadir bloque de letra</translation>
    </message>
    <message>
        <source>Remove Lyric Block</source>
        <translation>Quitar bloque de letra</translation>
    </message>
    <message>
        <source>Move Lyric Block</source>
        <translation>Mover bloque de letra</translation>
    </message>
    <message>
        <source>Edit Lyric Text</source>
        <translation>Editar texto de la letra</translation>
    </message>
    <message>
        <source>Import Lyrics from Text</source>
        <translation>Importar letras desde texto</translation>
    </message>
    <message>
        <source>Import Lyrics from SRT</source>
        <translation>Importar letras desde SRT</translation>
    </message>
    <message>
        <source>Export Lyrics to MIDI</source>
        <translation>Exportar letras a MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Borrar todas las letras</translation>
    </message>
</context>
<context>
    <name>LyricMetadataDialog</name>
    <message>
        <source>Lyric Settings</source>
        <translation>Configuración de la letra</translation>
    </message>
    <message>
        <source>These fields are used when exporting to LRC format.
They correspond to standard LRC header tags.</source>
        <translation>Estos campos se usan al exportar al formato LRC.
Corresponden a las etiquetas de encabezado estándar de LRC.</translation>
    </message>
    <message>
        <source>e.g. Happy Tunes</source>
        <translation>p. ej., Happy Tunes</translation>
    </message>
    <message>
        <source>Artist [ar]:</source>
        <translation>Artista [ar]:</translation>
    </message>
    <message>
        <source>e.g. Saufen</source>
        <translation>p. ej., Saufen</translation>
    </message>
    <message>
        <source>Title [ti]:</source>
        <translation>Título [ti]:</translation>
    </message>
    <message>
        <source>e.g. Greatest Hits</source>
        <translation>p. ej., Greatest Hits</translation>
    </message>
    <message>
        <source>Album [al]:</source>
        <translation>Álbum [al]:</translation>
    </message>
    <message>
        <source>e.g. John Doe</source>
        <translation>p. ej., John Doe</translation>
    </message>
    <message>
        <source>Lyrics by [by]:</source>
        <translation>Letra de [by]:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>Positive = lyrics appear later, Negative = earlier</source>
        <translation>Positivo = la letra aparece más tarde, negativo = antes</translation>
    </message>
    <message>
        <source>Offset [offset]:</source>
        <translation>Desfase [offset]:</translation>
    </message>
</context>
<context>
    <name>LyricSyncDialog</name>
    <message>
        <source>Sync Lyrics</source>
        <translation>Sincronizar letras</translation>
    </message>
    <message>
        <source>Stopped: 00:00 / %1</source>
        <translation>Detenido: 00:00 / %1</translation>
    </message>
    <message>
        <source>Current phrase (%1 / %2):</source>
        <translation>Frase actual (%1 / %2):</translation>
    </message>
    <message>
        <source>Upcoming:</source>
        <translation>Siguientes:</translation>
    </message>
    <message>
        <source>HOLD [Space] while the phrase is being sung
Press = phrase starts    Release = phrase ends</source>
        <translation>MANTÉN [Espacio] mientras se canta la frase
Pulsar = empieza la frase    Soltar = termina la frase</translation>
    </message>
    <message>
        <source>Scroll editor</source>
        <translation>Desplazar editor</translation>
    </message>
    <message>
        <source>Scroll the background editor during playback</source>
        <translation>Desplaza el editor de fondo durante la reproducción</translation>
    </message>
    <message>
        <source>Rewind 5s</source>
        <translation>Retroceder 5 s</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Reproducir</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Undo Last</source>
        <translation>Deshacer última</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>Listo</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Playing: %1 / %2</source>
        <translation>Reproduciendo: %1 / %2</translation>
    </message>
    <message>
        <source>Stopped: %1 / %2</source>
        <translation>Detenido: %1 / %2</translation>
    </message>
    <message>
        <source>All phrases synced!</source>
        <translation>¡Todas las frases sincronizadas!</translation>
    </message>
    <message>
        <source>No lyrics available</source>
        <translation>No hay letras disponibles</translation>
    </message>
    <message>
        <source>--- end of lyrics ---</source>
        <translation>--- fin de la letra ---</translation>
    </message>
    <message>
        <source>All phrases synced! Press Done to apply timings.</source>
        <translation>¡Todas las frases sincronizadas! Pulsa Listo para aplicar los tiempos.</translation>
    </message>
    <message numerus="yes">
        <source>Synced: %1 / %n phrase(s)</source>
        <translation>
            <numerusform>Sincronizadas: %1 / %n frase</numerusform>
            <numerusform>Sincronizadas: %1 / %n frases</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricTimelineWidget</name>
    <message>
        <source>Edit Text...</source>
        <translation>Editar texto...</translation>
    </message>
    <message>
        <source>Delete Block</source>
        <translation>Eliminar bloque</translation>
    </message>
    <message>
        <source>Split at Cursor</source>
        <translation>Dividir en el cursor</translation>
    </message>
    <message>
        <source>Merge with Next</source>
        <translation>Combinar con el siguiente</translation>
    </message>
    <message>
        <source>Insert Block Before</source>
        <translation>Insertar bloque antes</translation>
    </message>
    <message>
        <source>Insert Block After</source>
        <translation>Insertar bloque después</translation>
    </message>
    <message>
        <source>Edit Lyric</source>
        <translation>Editar letra</translation>
    </message>
    <message>
        <source>Lyric text:</source>
        <translation>Texto de la letra:</translation>
    </message>
    <message>
        <source>Insert Block Here</source>
        <translation>Insertar bloque aquí</translation>
    </message>
    <message>
        <source>Lyric Settings...</source>
        <translation>Configuración de la letra...</translation>
    </message>
    <message>
        <source>No lyrics — add Text or Lyric events to see them here</source>
        <translation>Sin letras — añade eventos de texto o de letra para verlos aquí</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Configuración</translation>
    </message>
    <message>
        <source>Edit Lyric Block</source>
        <translation>Editar bloque de letra</translation>
    </message>
    <message>
        <source>Delete Lyric Blocks</source>
        <translation>Eliminar bloques de letra</translation>
    </message>
    <message>
        <source>Split Lyric Block</source>
        <translation>Dividir bloque de letra</translation>
    </message>
    <message>
        <source>Merge Lyric Blocks</source>
        <translation>Combinar bloques de letra</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>MIDI Visualizer</source>
        <translation>Visualizador MIDI</translation>
    </message>
    <message>
        <source>MIDI activity visualizer - shows per-channel velocity during playback</source>
        <translation>Visualizador de actividad MIDI: muestra la velocity por canal durante la reproducción</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Tiempo del cursor</translation>
    </message>
    <message>
        <source>Retro time display — cursor / playback time, length, remaining, BPM, bar; click to cycle</source>
        <translation>Pantalla de tiempo retro — tiempo del cursor / de reproducción, duración, restante, BPM, compás; clic para alternar</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Visualizador de letras</translation>
    </message>
    <message>
        <source>Live lyric display — shows current lyrics during playback (karaoke-style)</source>
        <translation>Visualización de letras en vivo — muestra la letra actual durante la reproducción (estilo karaoke)</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>Servidor MCP</translation>
    </message>
    <message>
        <source>Toggle MCP Server on/off</source>
        <translation>Activa o desactiva el servidor MCP</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>Toggle FFXIV SoundFont Mode on/off</source>
        <translation>Activa o desactiva el modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Modo SoundFont de C64</translation>
    </message>
    <message>
        <source>Toggle C64 SoundFont Mode (SID waveform presets) on/off</source>
        <translation>Activa o desactiva el modo SoundFont de C64 (preajustes de forma de onda SID)</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>Cambio de motor C64 (SF2/EMU)</translation>
    </message>
    <message>
        <source>Retro toolbar switch to pick the C64 engine: SoundFont or Emulation</source>
        <translation>Interruptor retro de la barra de herramientas para elegir el motor de C64: SoundFont o emulación</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>Indicador de voces de FFXIV</translation>
    </message>
    <message>
        <source>FFXIV voice-load gauge — shows how many of the 16 simultaneous voices are in use</source>
        <translation>Indicador de carga de voces de FFXIV — muestra cuántas de las 16 voces simultáneas están en uso</translation>
    </message>
    <message>
        <source>New tab (new empty document)</source>
        <translation>Nueva pestaña (documento vacío nuevo)</translation>
    </message>
    <message>
        <source>A second editor group is collapsed here - click to restore it</source>
        <translation>Aquí hay un segundo grupo de editores contraído: haz clic para restaurarlo</translation>
    </message>
    <message>
        <source>Close the collapsed second editor group and its tabs</source>
        <translation>Cierra el segundo grupo de editores contraído y sus pestañas</translation>
    </message>
    <message>
        <source>Lyrics</source>
        <translation>Letras</translation>
    </message>
    <message>
        <source>FFXIV
Voices</source>
        <translation>FFXIV
Voces</translation>
    </message>
    <message>
        <source>Add track</source>
        <translation>Añadir pista</translation>
    </message>
    <message>
        <source>All tracks audible</source>
        <translation>Todas las pistas audibles</translation>
    </message>
    <message>
        <source>Mute all tracks</source>
        <translation>Silenciar todas las pistas</translation>
    </message>
    <message>
        <source>Show all tracks</source>
        <translation>Mostrar todas las pistas</translation>
    </message>
    <message>
        <source>Hide all tracks</source>
        <translation>Ocultar todas las pistas</translation>
    </message>
    <message>
        <source>Tracks</source>
        <translation>Pistas</translation>
    </message>
    <message>
        <source>All channels audible</source>
        <translation>Todos los canales audibles</translation>
    </message>
    <message>
        <source>Mute all channels</source>
        <translation>Silenciar todos los canales</translation>
    </message>
    <message>
        <source>Show all channels</source>
        <translation>Mostrar todos los canales</translation>
    </message>
    <message>
        <source>Hide all channels</source>
        <translation>Ocultar todos los canales</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Canales</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Protocolo</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>Evento</translation>
    </message>
    <message>
        <source>Collaboration</source>
        <translation>Colaboración</translation>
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
        <translation>Tu último mensaje de chat no se entregó (%1). Los demás participantes no lo vieron.</translation>
    </message>
    <message>
        <source>Add new events to ...</source>
        <translation>Añadir nuevos eventos a ...</translation>
    </message>
    <message>
        <source>Channel: </source>
        <translation>Canal: </translation>
    </message>
    <message>
        <source>Percussion channel</source>
        <translation>Canal de percusión</translation>
    </message>
    <message>
        <source>Track: </source>
        <translation>Pista: </translation>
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
        <translation>Una canción completa a partir de una descripción: el modelo de lenguaje planifica y el modelo MIDI compone</translation>
    </message>
    <message>
        <source>MIDI generation with music-generation models: continue, compose, re-pitch - several variants per run</source>
        <translation>Generación de MIDI con modelos de generación musical: continuar, componer, cambiar altura (Re-pitch) - varias variantes por ejecución</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with a model that runs on this PC</source>
        <translation>Convierte una grabación en MIDI con un modelo que se ejecuta en este PC</translation>
    </message>
    <message>
        <source>CPU, memory, GPU and video memory, and what the local model servers use</source>
        <translation>CPU, memoria, GPU y memoria de vídeo, y lo que usan los servidores de modelos locales</translation>
    </message>
    <message>
        <source>Auto-saved</source>
        <translation>Guardado automático</translation>
    </message>
    <message>
        <source>Undo history of the active document and the undo-snapshot memory of all open tabs (structural estimate; Task Manager shows more).
It is a running total: it does not drop on Undo (undone steps stay in memory so Redo can restore them) and it does not drop when redo steps are discarded by a new edit - read it as an upper bound. Closed tabs leave the figure, but their history stays in memory until the app closes.</source>
        <translation>Historial de deshacer del documento activo y memoria de instantáneas de deshacer de todas las pestañas abiertas (estimación estructural; el Administrador de tareas muestra más).
Es un total acumulado: no baja al deshacer (los pasos deshechos permanecen en memoria para que Rehacer pueda restaurarlos) ni cuando una edición nueva descarta pasos de rehacer; léelo como un límite superior. Las pestañas cerradas dejan de contar, pero su historial permanece en memoria hasta que se cierra la aplicación.</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>Local</translation>
    </message>
    <message>
        <source>Online</source>
        <translation>En línea</translation>
    </message>
    <message>
        <source>%1: hosting (%2) — waiting for peers</source>
        <translation>%1: alojando (%2) — esperando participantes</translation>
    </message>
    <message>
        <source>%1: joined %2</source>
        <translation>%1: unido a %2</translation>
    </message>
    <message>
        <source>Tabs are locked for the live collaboration session</source>
        <translation>Las pestañas están bloqueadas durante la sesión de colaboración en vivo</translation>
    </message>
    <message>
        <source>%1 cannot be opened. %2</source>
        <translation>No se puede abrir %1. %2</translation>
    </message>
    <message>
        <source>Tabs are locked</source>
        <translation>Pestañas bloqueadas</translation>
    </message>
    <message>
        <source>The live collaboration session keeps the editor on one document.</source>
        <translation>La sesión de colaboración en vivo mantiene el editor en un solo documento.</translation>
    </message>
    <message>
        <source>Drop to transcribe</source>
        <translation>Suelta para transcribir</translation>
    </message>
    <message>
        <source>The recording goes to the Transcribe tab.</source>
        <translation>La grabación va a la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>No se puede leer esta grabación</translation>
    </message>
    <message>
        <source>Drop to open</source>
        <translation>Suelta para abrir</translation>
    </message>
    <message>
        <source>Opens in a new tab in this group.</source>
        <translation>Se abre en una pestaña nueva de este grupo.</translation>
    </message>
    <message>
        <source>Opens in a new tab.</source>
        <translation>Se abre en una pestaña nueva.</translation>
    </message>
    <message>
        <source>This file type cannot be opened</source>
        <translation>Este tipo de archivo no se puede abrir</translation>
    </message>
    <message>
        <source>Presenter is using: %1</source>
        <translation>El presentador está usando: %1</translation>
    </message>
    <message>
        <source>New tab in this editor group</source>
        <translation>Nueva pestaña en este grupo de editores</translation>
    </message>
    <message>
        <source>Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only</source>
        <translation>Sincroniza esta vista con la izquierda para comparar: el desplazamiento, el cursor y la reproducción siguen a la vista izquierda, y este lado pasa a ser de solo lectura</translation>
    </message>
    <message>
        <source>Collapse this group (keep its tabs; Split restores it)</source>
        <translation>Contraer este grupo (conserva sus pestañas; Dividir lo restaura)</translation>
    </message>
    <message>
        <source>Close this group and all its tabs</source>
        <translation>Cerrar este grupo y todas sus pestañas</translation>
    </message>
    <message>
        <source>Editor Groups</source>
        <translation>Grupos de editores</translation>
    </message>
    <message>
        <source>Open a second file in another tab, then split to move it into a second editor group.</source>
        <translation>Abre un segundo archivo en otra pestaña y luego divide para moverlo a un segundo grupo de editores.</translation>
    </message>
    <message>
        <source>Moved %1 into a second editor group (click a pane to focus it)</source>
        <translation>Se movió %1 a un segundo grupo de editores (haz clic en un panel para darle el foco)</translation>
    </message>
    <message>
        <source>Group 2 (%1)</source>
        <translation>Grupo 2 (%1)</translation>
    </message>
    <message>
        <source>Second editor group collapsed - its tabs are kept (Split restores it)</source>
        <translation>Segundo grupo de editores contraído: se conservan sus pestañas (Dividir lo restaura)</translation>
    </message>
    <message>
        <source>Second editor group restored</source>
        <translation>Segundo grupo de editores restaurado</translation>
    </message>
    <message>
        <source>Second editor group closed</source>
        <translation>Segundo grupo de editores cerrado</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>Sin título</translation>
    </message>
    <message>
        <source>New Tab</source>
        <translation>Nueva pestaña</translation>
    </message>
    <message>
        <source>Open a new empty document in a tab (in the focused group)</source>
        <translation>Abre un documento vacío nuevo en una pestaña (en el grupo con el foco)</translation>
    </message>
    <message>
        <source>Split into a second editor group / close it again</source>
        <translation>Dividir en un segundo grupo de editores / volver a cerrarlo</translation>
    </message>
    <message>
        <source>Duplicate the current document into a new tab</source>
        <translation>Duplica el documento actual en una pestaña nueva</translation>
    </message>
    <message>
        <source>Close All Tabs</source>
        <translation>Cerrar todas las pestañas</translation>
    </message>
    <message>
        <source>Close all tabs in both editor groups (with save prompts), then start fresh</source>
        <translation>Cierra todas las pestañas de ambos grupos de editores (con avisos de guardado) y empieza de cero</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copia)</translation>
    </message>
    <message>
        <source>Clone Tab</source>
        <translation>Clonar pestaña</translation>
    </message>
    <message>
        <source>Could not duplicate the current document.</source>
        <translation>No se pudo duplicar el documento actual.</translation>
    </message>
    <message>
        <source>The editor is shutting down.</source>
        <translation>El editor se está cerrando.</translation>
    </message>
    <message>
        <source>A live collaboration session keeps the editor on one document - the result can be opened as a tab when the session has ended.</source>
        <translation>Una sesión de colaboración en vivo mantiene el editor en un solo documento: el resultado se puede abrir como pestaña cuando termine la sesión.</translation>
    </message>
    <message>
        <source>The generated file could not be read.</source>
        <translation>No se pudo leer el archivo generado.</translation>
    </message>
    <message>
        <source>A live session began: what the generator had under way was stopped. A song build can be resumed after the session.</source>
        <translation>Comenzó una sesión en vivo: se detuvo lo que el generador tenía en marcha. Una creación de canción se puede reanudar después de la sesión.</translation>
    </message>
    <message>
        <source>No variants of MidiPilot&apos;s Creator wait for a pick.</source>
        <translation>Ninguna variante del modo creador de MidiPilot espera una elección.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus model running here.</source>
        <translation>Esta versión no incluye ONNX Runtime, así que no puede ejecutar modelos en este PC: cambiar la altura necesita un modelo Orpheus en ejecución aquí.</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - set one up in Settings &gt; MidiPilot AI.</source>
        <translation>MidiPilot aún no tiene proveedor de IA: configura uno en Configuración &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator still works on other bars - pick a variant (or keep none) first.</source>
        <translation>El modo creador de MidiPilot sigue trabajando en otros compases: elige primero una variante (o no conserves ninguna).</translation>
    </message>
    <message>
        <source>MidiPilot is still answering - wait for it, or click Stop.</source>
        <translation>MidiPilot sigue respondiendo: espera o haz clic en Detener.</translation>
    </message>
    <message>
        <source>MidiPilot stays in its current chat (the Creator mode starts a new one), or it is busy.</source>
        <translation>MidiPilot se queda en su chat actual (el modo creador empieza uno nuevo), o está ocupado.</translation>
    </message>
    <message>
        <source>Select notes of the bars to write anew first.</source>
        <translation>Selecciona primero notas de los compases que quieres reescribir.</translation>
    </message>
    <message>
        <source>bar %1</source>
        <translation>compás %1</translation>
    </message>
    <message>
        <source>bars %1-%2</source>
        <translation>compases %1-%2</translation>
    </message>
    <message>
        <source>Write %1 anew: </source>
        <translation>Reescribir %1: </translation>
    </message>
    <message>
        <source>Creator mode: say how %1 should sound - e.g. &quot;more drive&quot;, &quot;calmer&quot;, &quot;like before but wilder&quot;. With only some instruments&apos; notes selected, only those are written anew; the MIDI model writes variants, you listen and keep one or none.</source>
        <translation>Modo creador: describe cómo debe sonar (%1), p. ej., “más garra”, “más calmado”, “como antes pero más salvaje”. Si solo seleccionas las notas de algunos instrumentos, solo esos se reescriben; el modelo MIDI escribe variantes, tú las escuchas y conservas una o ninguna.</translation>
    </message>
    <message>
        <source>From bar %1, write 8 bars: </source>
        <translation>Desde el compás %1, escribir 8 compases: </translation>
    </message>
    <message>
        <source>Creator mode: say what should come from bar %1 on - e.g. &quot;a calm interlude&quot;, &quot;4 bars, build up to the chorus&quot;. The MIDI model continues the music before it; you listen and keep one or none.</source>
        <translation>Modo creador: di qué debe venir a partir del compás %1, p. ej., “un interludio tranquilo”, “4 compases, crescendo hasta el estribillo”. El modelo MIDI continúa la música anterior; tú escuchas y conservas una o ninguna.</translation>
    </message>
    <message>
        <source>A check against the recording is still listening - wait for it or cancel it.</source>
        <translation>Una comprobación con la grabación sigue escuchando: espera o cancélala.</translation>
    </message>
    <message>
        <source>Closed all tabs</source>
        <translation>Se cerraron todas las pestañas</translation>
    </message>
    <message>
        <source>Collaboration session ended - tabs unlocked</source>
        <translation>Sesión de colaboración terminada: pestañas desbloqueadas</translation>
    </message>
    <message>
        <source>Sync on - the right view follows the left (scroll, cursor &amp; playback); right is read-only</source>
        <translation>Sincronización activada: la vista derecha sigue a la izquierda (desplazamiento, cursor y reproducción); la derecha es de solo lectura</translation>
    </message>
    <message>
        <source>Sync off - both views are independent again</source>
        <translation>Sincronización desactivada: ambas vistas vuelven a ser independientes</translation>
    </message>
    <message>
        <source>The primary group must keep at least one tab</source>
        <translation>El grupo principal debe conservar al menos una pestaña</translation>
    </message>
    <message>
        <source>%1 overwrote %2</source>
        <translation>%1 sobrescribió %2</translation>
    </message>
    <message>
        <source>%1 saved %2</source>
        <translation>%1 guardó %2</translation>
    </message>
    <message>
        <source>%1 created a new document</source>
        <translation>%1 creó un documento nuevo</translation>
    </message>
    <message>
        <source>%1 opened %2</source>
        <translation>%1 abrió %2</translation>
    </message>
    <message>
        <source>%1 closed %2</source>
        <translation>%1 cerró %2</translation>
    </message>
    <message>
        <source>Could not start SID playback — check the audio output device.</source>
        <translation>No se pudo iniciar la reproducción de SID — comprueba el dispositivo de salida de audio.</translation>
    </message>
    <message>
        <source>Information</source>
        <translation>Información</translation>
    </message>
    <message>
        <source>No events recorded.</source>
        <translation>No se grabó ningún evento.</translation>
    </message>
    <message>
        <source>Save as MIDI</source>
        <translation>Guardar como MIDI</translation>
    </message>
    <message>
        <source>This file was imported from a format that can&apos;t be saved back in place (SID / Guitar Pro / MusicXML / MuseScore).

It will be saved as a Standard MIDI file (.mid). Your original file stays untouched.</source>
        <translation>Este archivo se importó de un formato que no se puede guardar en su sitio (SID / Guitar Pro / MusicXML / MuseScore).

Se guardará como archivo MIDI estándar (.mid). Tu archivo original no se toca.</translation>
    </message>
    <message>
        <source>Channels/Tracks mute</source>
        <translation>Silencio de canales/pistas</translation>
    </message>
    <message>
        <source>One or more channels/tracks are not audible. They will be audible in the saved file.</source>
        <translation>Uno o más canales/pistas no son audibles. Serán audibles en el archivo guardado.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
    <message>
        <source>The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.</source>
        <translation>No se pudo guardar el archivo. Asegúrate de que el directorio de destino existe y de que tienes los derechos de acceso necesarios para escribir en él.</translation>
    </message>
    <message>
        <source>Saved without the variant that was placed for listening - select it again in the pick window to hear it</source>
        <translation>Guardado sin la variante colocada para escuchar: vuelve a seleccionarla en la ventana de elección para oírla</translation>
    </message>
    <message>
        <source>Save file as...</source>
        <translation>Guardar archivo como...</translation>
    </message>
    <message>
        <source>MIDI files (*.mid *.midi);;All files (*)</source>
        <translation>Archivos MIDI (*.mid *.midi);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Open file</source>
        <translation>Abrir archivo</translation>
    </message>
    <message>
        <source>Auto-Save Recovery</source>
        <translation>Recuperación de guardado automático</translation>
    </message>
    <message>
        <source>A more recent auto-saved backup was found for:
%1

Backup from: %2
Original from: %3

Would you like to recover the backup?</source>
        <translation>Se encontró una copia de seguridad guardada automáticamente más reciente de:
%1

Copia de seguridad del: %2
Original del: %3

¿Quieres recuperar la copia de seguridad?</translation>
    </message>
    <message>
        <source>Rendering SID via the libsidplayfp engine…</source>
        <translation>Renderizando SID con el motor libsidplayfp…</translation>
    </message>
    <message>
        <source>Importing SID</source>
        <translation>Importando SID</translation>
    </message>
    <message>
        <source>Recovered from auto-save backup</source>
        <translation>Recuperado de la copia de seguridad del guardado automático</translation>
    </message>
    <message>
        <source>The MusicXML file could not be imported. It may be malformed, empty, or use unsupported features.</source>
        <translation>No se pudo importar el archivo MusicXML. Puede estar mal formado, vacío o usar funciones no compatibles.</translation>
    </message>
    <message>
        <source>The MuseScore file could not be imported. It may be malformed, password-protected, or use an unsupported version.</source>
        <translation>No se pudo importar el archivo MuseScore. Puede estar mal formado, protegido con contraseña o usar una versión no compatible.</translation>
    </message>
    <message>
        <source>The Guitar Pro file could not be imported. It may be damaged or use an unsupported version.</source>
        <translation>No se pudo importar el archivo Guitar Pro. Puede estar dañado o usar una versión no compatible.</translation>
    </message>
    <message>
        <source>The MML file could not be imported. It may contain syntax errors.</source>
        <translation>No se pudo importar el archivo MML. Puede contener errores de sintaxis.</translation>
    </message>
    <message>
        <source>The SID tune could not be imported. It may use a player the converter can&apos;t run yet (e.g. an RSID that installs its own IRQ with no play address).</source>
        <translation>No se pudo importar la pieza SID. Puede usar un reproductor que el conversor aún no puede ejecutar (p. ej., un RSID que instala su propia IRQ sin dirección de reproducción).</translation>
    </message>
    <message>
        <source>The file is damaged and cannot be opened.</source>
        <translation>El archivo está dañado y no se puede abrir.</translation>
    </message>
    <message>
        <source>All channels visible</source>
        <translation>Todos los canales visibles</translation>
    </message>
    <message>
        <source>Untitled document</source>
        <translation>Documento sin título</translation>
    </message>
    <message>
        <source>Save file?</source>
        <translation>¿Guardar el archivo?</translation>
    </message>
    <message>
        <source>Save &quot;%1&quot; before closing?</source>
        <translation>¿Guardar “%1” antes de cerrar?</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Guardar</translation>
    </message>
    <message>
        <source>Close without saving</source>
        <translation>Cerrar sin guardar</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Scalefactor</source>
        <translation>Factor de escala</translation>
    </message>
    <message>
        <source>Scalefactor:</source>
        <translation>Factor de escala:</translation>
    </message>
    <message>
        <source>Scale events</source>
        <translation>Escalar eventos</translation>
    </message>
    <message>
        <source>Align left</source>
        <translation>Alinear a la izquierda</translation>
    </message>
    <message>
        <source>Align right</source>
        <translation>Alinear a la derecha</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Igualar</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>Corregir canales X|V</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>Fixing channels...</source>
        <translation>Corrigiendo canales...</translation>
    </message>
    <message>
        <source>Fix X|V Channels - Result</source>
        <translation>Corregir canales X|V - Resultado</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>Ecualizador de SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>FluidSynth support is not compiled in.</source>
        <translation>La compatibilidad con FluidSynth no está incluida en esta versión.</translation>
    </message>
    <message>
        <source>Remove event(s)</source>
        <translation>Quitar evento(s)</translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) stayed on their channel - a channel keeps its instrument</source>
        <translation>
            <numerusform>%n cambio de programa se quedó en su canal: un canal conserva su instrumento</numerusform>
            <numerusform>%n cambios de programa se quedaron en su canal: un canal conserva su instrumento</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not copied - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n cambio de programa no se copió: el canal conserva su instrumento</numerusform>
            <numerusform>%n cambios de programa no se copiaron: el canal conserva su instrumento</numerusform>
        </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Igual que el seleccionado para eventos nuevos</translation>
    </message>
    <message>
        <source>Keep track</source>
        <translation>Conservar pista</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Silenciar canal</translation>
    </message>
    <message>
        <source>Select solo channel</source>
        <translation>Poner canal en solo</translation>
    </message>
    <message>
        <source>Channel visibility changed</source>
        <translation>Visibilidad de canal cambiada</translation>
    </message>
    <message>
        <source>Set Track Name</source>
        <translation>Establecer nombre de pista</translation>
    </message>
    <message>
        <source>Edit Track Name</source>
        <translation>Editar nombre de pista</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Quitar pista</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed!
 It&apos;s the last track of the file.</source>
        <translation>No se puede quitar la pista seleccionada.
 Es la última pista del archivo.</translation>
    </message>
    <message>
        <source>Track name (New Track)</source>
        <translation>Nombre de pista (Nueva pista)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Mostrar pista</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Silenciar pista</translation>
    </message>
    <message>
        <source>±2 semitones (General MIDI default)</source>
        <translation>±2 semitonos (predeterminado de General MIDI)</translation>
    </message>
    <message>
        <source>±12 semitones (Guitar/Bass VSTs)</source>
        <translation>±12 semitonos (VST de guitarra/bajo)</translation>
    </message>
    <message>
        <source>±24 semitones (Extreme pitch modulation)</source>
        <translation>±24 semitonos (modulación de altura extrema)</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>Personalizado...</translation>
    </message>
    <message>
        <source>Pitch Bend Range</source>
        <translation>Rango de pitch bend</translation>
    </message>
    <message>
        <source>Select pitch bend sensitivity range:</source>
        <translation>Elige el rango de sensibilidad del pitch bend:</translation>
    </message>
    <message>
        <source>Custom Pitch Bend Range</source>
        <translation>Rango de pitch bend personalizado</translation>
    </message>
    <message>
        <source>Enter pitch bend range in semitones (±):</source>
        <translation>Introduce el rango de pitch bend en semitonos (±):</translation>
    </message>
    <message>
        <source>Convert pitch bends to notes</source>
        <translation>Convertir pitch bends en notas</translation>
    </message>
    <message>
        <source>Explode chords to tracks</source>
        <translation>Separar acordes en pistas</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Dividir canales en pistas</translation>
    </message>
    <message>
        <source>This track only uses one channel - nothing to split.</source>
        <translation>Esta pista solo usa un canal: no hay nada que dividir.</translation>
    </message>
    <message>
        <source>Split channels to tracks</source>
        <translation>Dividir canales en pistas</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>División de batería de FFXIV</translation>
    </message>
    <message>
        <source>This track looks like the result of a previous drum split. Splitting it again can re-map notes that are already correct.

Continue anyway?</source>
        <translation>Esta pista parece el resultado de una división de batería anterior. Volver a dividirla puede reasignar notas que ya son correctas.

¿Continuar de todos modos?</translation>
    </message>
    <message>
        <source>The current track has no drum notes on channel 10 to split.</source>
        <translation>La pista actual no tiene notas de batería en el canal 10 que dividir.</translation>
    </message>
    <message>
        <source>FFXIV drum split</source>
        <translation>División de batería de FFXIV</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load: no notes selected</source>
        <translation>Auto-Fit de carga de voces: no hay notas seleccionadas</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - use &quot;Open Settings&quot; in the panel to set one up.</source>
        <translation>MidiPilot aún no tiene proveedor de IA: usa “Abrir configuración” en el panel para configurar uno.</translation>
    </message>
    <message>
        <source>MidiPilot is busy - try again when the current request finishes.</source>
        <translation>MidiPilot está ocupado: inténtalo de nuevo cuando termine la solicitud actual.</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Eliminar notas que colisionan</translation>
    </message>
    <message>
        <source>MidiPilot could not take the request right now (busy or not configured). Try again in a moment.</source>
        <translation>MidiPilot no pudo aceptar la solicitud ahora mismo (ocupado o sin configurar). Inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Clonar pista</translation>
    </message>
    <message>
        <source>Merge Track</source>
        <translation>Combinar pista</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed.</source>
        <translation>No se puede quitar la pista seleccionada.</translation>
    </message>
    <message>
        <source>Move Track Up</source>
        <translation>Subir pista</translation>
    </message>
    <message>
        <source>Move Track Down</source>
        <translation>Bajar pista</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Cuantizar pista</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Transponer una octava hacia arriba</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Transponer una octava hacia abajo</translation>
    </message>
    <message>
        <source>Clear Track Events</source>
        <translation>Borrar eventos de la pista</translation>
    </message>
    <message>
        <source>Move Track Events to Channel</source>
        <translation>Mover eventos de la pista al canal</translation>
    </message>
    <message>
        <source>PR token</source>
        <translation>Token de PR</translation>
    </message>
    <message>
        <source>Could not decode the smart-paste token.

%1

Falling back to a regular paste.</source>
        <translation>No se pudo decodificar el token de pegado inteligente.

%1

Se recurrirá a un pegado normal.</translation>
    </message>
    <message>
        <source>Smart-paste token</source>
        <translation>Token de pegado inteligente</translation>
    </message>
    <message>
        <source>This PR was created against a different file you have locally:

%1

Switch to it and apply the PR there?</source>
        <translation>Este PR se creó para otro archivo que tienes en local:

%1

¿Cambiar a él y aplicar allí el PR?</translation>
    </message>
    <message>
        <source>Paste Special</source>
        <translation>Pegado especial</translation>
    </message>
    <message>
        <source>No cross-instance clipboard data is available.
Copy events in another MidiEditor window first.</source>
        <translation>No hay datos de portapapeles entre instancias disponibles.
Copia primero eventos en otra ventana de MidiEditor.</translation>
    </message>
    <message>
        <source>Auto-saved - the variant that was placed for listening was taken out for the backup; select it again in the pick window to hear it</source>
        <translation>Guardado automático: la variante colocada para escuchar se quitó de la copia de seguridad; vuelve a seleccionarla en la ventana de elección para oírla</translation>
    </message>
    <message numerus="yes">
        <source>... and %n more</source>
        <translation>
            <numerusform>... y %n más</numerusform>
            <numerusform>... y %n más</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-saved backups of %n document(s) that had not been saved to a file were found:</source>
        <translation>
            <numerusform>Se encontraron copias de seguridad guardadas automáticamente de %n documento que no se había guardado en un archivo:</numerusform>
            <numerusform>Se encontraron copias de seguridad guardadas automáticamente de %n documentos que no se habían guardado en un archivo:</numerusform>
        </translation>
    </message>
    <message>
        <source>Recover them? Each one opens in a tab of its own. &quot;No&quot; deletes the backups.</source>
        <translation>¿Recuperarlas? Cada una se abre en su propia pestaña. “No” elimina las copias de seguridad.</translation>
    </message>
    <message numerus="yes">
        <source>%n backup(s) could not be read and were deleted.</source>
        <translation>
            <numerusform>No se pudo leer %n copia de seguridad y se eliminó.</numerusform>
            <numerusform>No se pudieron leer %n copias de seguridad y se eliminaron.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Recovered %n document(s) from auto-save backups</source>
        <translation>
            <numerusform>Se recuperó %n documento de copias del guardado automático</numerusform>
            <numerusform>Se recuperaron %n documentos de copias del guardado automático</numerusform>
        </translation>
    </message>
    <message>
        <source>Set spread-time</source>
        <translation>Establecer tiempo de esparcido</translation>
    </message>
    <message>
        <source>Spread time [ms]</source>
        <translation>Tiempo de esparcido [ms]</translation>
    </message>
    <message>
        <source>Spread events</source>
        <translation>Esparcir eventos</translation>
    </message>
    <message>
        <source>Spreading done</source>
        <translation>Esparcido terminado</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Archivo</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>Editar</translation>
    </message>
    <message>
        <source>Tools</source>
        <translation>Herramientas</translation>
    </message>
    <message>
        <source>View</source>
        <translation>Ver</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Reproducción</translation>
    </message>
    <message>
        <source>Midi</source>
        <translation>Midi</translation>
    </message>
    <message>
        <source>Help</source>
        <translation>Ayuda</translation>
    </message>
    <message>
        <source>New</source>
        <translation>Nuevo</translation>
    </message>
    <message>
        <source>Open...</source>
        <translation>Abrir...</translation>
    </message>
    <message>
        <source>Open recent...</source>
        <translation>Abrir reciente...</translation>
    </message>
    <message>
        <source>Save as...</source>
        <translation>Guardar como...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Exportar audio...</translation>
    </message>
    <message>
        <source>Export MusicXML...</source>
        <translation>Exportar MusicXML...</translation>
    </message>
    <message>
        <source>Transcribe Audio...</source>
        <translation>Transcribir audio...</translation>
    </message>
    <message>
        <source>Turn a recording (wav, mp3, ...) into MIDI on this PC</source>
        <translation>Convierte una grabación (wav, mp3, ...) en MIDI en este PC</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it cannot transcribe recordings</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC, así que no puede transcribir grabaciones</translation>
    </message>
    <message>
        <source>Create PR...</source>
        <translation>Crear PR...</translation>
    </message>
    <message>
        <source>Create a shareable PR from the current file&apos;s latest commit — copy as token or save as bundle file.</source>
        <translation>Crea un PR compartible a partir del último commit del archivo actual: cópialo como token o guárdalo como archivo bundle.</translation>
    </message>
    <message>
        <source>Save first</source>
        <translation>Guarda primero</translation>
    </message>
    <message>
        <source>Save the file first — collaboration history is stored in a sidecar next to the .mid on disk.</source>
        <translation>Guarda primero el archivo — el historial de colaboración se almacena en un archivo auxiliar junto al .mid en el disco.</translation>
    </message>
    <message>
        <source>Could not initialize collaboration</source>
        <translation>No se pudo inicializar la colaboración</translation>
    </message>
    <message>
        <source>Could not write the collaboration sidecar. Check directory permissions for the folder containing the MIDI file.</source>
        <translation>No se pudo escribir el archivo auxiliar de colaboración. Comprueba los permisos de la carpeta que contiene el archivo MIDI.</translation>
    </message>
    <message>
        <source>Compact history...</source>
        <translation>Compactar historial...</translation>
    </message>
    <message>
        <source>Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved.</source>
        <translation>Quita los datos de diferencias de los commits antiguos para reducir el archivo auxiliar. Se conservan los autores, los mensajes y la cadena de hashes.</translation>
    </message>
    <message>
        <source>Compact collaboration history?</source>
        <translation>¿Compactar el historial de colaboración?</translation>
    </message>
    <message>
        <source>This strips diff data (hunks) from commits older than the last %1.

Author, message, and hash chain are preserved — only the bulky before/after event arrays are dropped. This is one-way: removed hunks cannot be restored.

Continue?</source>
        <translation>Esto quita los datos de diferencias (hunks) de los commits anteriores a los últimos %1.

Se conservan el autor, el mensaje y la cadena de hashes: solo se descartan las voluminosas matrices de eventos de antes/después. Es irreversible: los hunks eliminados no se pueden restaurar.

¿Continuar?</translation>
    </message>
    <message>
        <source>Compact history</source>
        <translation>Compactar historial</translation>
    </message>
    <message>
        <source>No older commits had hunk data — nothing to compact.</source>
        <translation>Ningún commit antiguo tenía datos de hunks — no hay nada que compactar.</translation>
    </message>
    <message>
        <source>Import PR...</source>
        <translation>Importar PR...</translation>
    </message>
    <message>
        <source>Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging.</source>
        <translation>Importa un archivo bundle de PR (.midiedit-pr.json) y revisa sus hunks antes de combinar.</translation>
    </message>
    <message>
        <source>Import PR bundle</source>
        <translation>Importar bundle de PR</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)</source>
        <translation>Bundle de PR de MidiEditor (*.midiedit-pr.json);;Todos los archivos (*.*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>Error al importar</translation>
    </message>
    <message>
        <source>Could not load the PR bundle.

%1</source>
        <translation>No se pudo cargar el bundle de PR.

%1</translation>
    </message>
    <message>
        <source>This file hasn&apos;t been saved yet. Save it first — &quot;work on a copy when hosting&quot; needs the original on disk to base the copy off.</source>
        <translation>Este archivo aún no se ha guardado. Guárdalo primero — “trabajar en una copia al alojar” necesita el original en disco para basar la copia en él.</translation>
    </message>
    <message>
        <source>Could not write the session copy to %1. The session has not started.</source>
        <translation>No se pudo escribir la copia de sesión en %1. La sesión no se ha iniciado.</translation>
    </message>
    <message>
        <source>Wrote the session copy to %1 but couldn&apos;t open it. Try opening it manually.</source>
        <translation>Se escribió la copia de sesión en %1, pero no se pudo abrir. Prueba a abrirla manualmente.</translation>
    </message>
    <message>
        <source>Hosting on a copy: %1 (original unchanged)</source>
        <translation>Alojando en una copia: %1 (original sin cambios)</translation>
    </message>
    <message>
        <source>How should peers be able to edit?</source>
        <translation>¿Cómo deben poder editar los participantes?</translation>
    </message>
    <message>
        <source>Edit mode: every peer can edit and broadcast changes (the original co-editing behaviour).

Show mode: only you can edit; other peers see your edits live but cannot contribute. The hat (= editing rights) can be passed to a peer later, one at a time. Useful for tutorials, demos, and walkthroughs.</source>
        <translation>Modo de edición: todos los participantes pueden editar y difundir cambios (el comportamiento original de coedición).

Modo de presentación: solo tú puedes editar; los demás participantes ven tus ediciones en vivo pero no pueden contribuir. El derecho de edición se puede ceder más tarde a un participante, de uno en uno. Útil para tutoriales, demostraciones y recorridos guiados.</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Presentar</translation>
    </message>
    <message>
        <source>Start LAN Live Session...</source>
        <translation>Iniciar sesión en vivo por LAN...</translation>
    </message>
    <message>
        <source>Host a real-time co-editing session for peers on the same local network.</source>
        <translation>Aloja una sesión de coedición en tiempo real para participantes de la misma red local.</translation>
    </message>
    <message>
        <source>LAN Live Session</source>
        <translation>Sesión en vivo por LAN</translation>
    </message>
    <message>
        <source>Open a MIDI file first — there&apos;s nothing to sync yet.</source>
        <translation>Abre primero un archivo MIDI — todavía no hay nada que sincronizar.</translation>
    </message>
    <message>
        <source>Could not start the LAN session (TCP port or multicast bind failed).</source>
        <translation>No se pudo iniciar la sesión LAN (falló el puerto TCP o el enlace multicast).</translation>
    </message>
    <message>
        <source>Join LAN Live Session...</source>
        <translation>Unirse a la sesión en vivo por LAN...</translation>
    </message>
    <message>
        <source>Connect to a peer on the same local network using their pairing code.</source>
        <translation>Conéctate con un participante de la misma red local usando su código de emparejamiento.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot; — your currently loaded file is not touched.
Choosing No ends the session.</source>
        <translation>El anfitrión quiere compartir este archivo MIDI:

%1

¿Abrirlo? Se guardará en tu carpeta compartida como &quot;&lt;name&gt;_shared.mid&quot; — tu archivo cargado actualmente no se toca.
Si eliges No, la sesión termina.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file with you:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot;.
Choosing No ends the session — there&apos;s nothing to edit without a file.</source>
        <translation>El anfitrión quiere compartir este archivo MIDI contigo:

%1

¿Abrirlo? Se guardará en tu carpeta compartida como &quot;&lt;name&gt;_shared.mid&quot;.
Si eliges No, la sesión termina — no hay nada que editar sin un archivo.</translation>
    </message>
    <message>
        <source>Could not write the received MIDI to %1.</source>
        <translation>No se pudo escribir el MIDI recibido en %1.</translation>
    </message>
    <message>
        <source>Could not open the received MIDI file. The session has been ended.</source>
        <translation>No se pudo abrir el archivo MIDI recibido. Se ha terminado la sesión.</translation>
    </message>
    <message>
        <source>Opened local copy of session file before connecting</source>
        <translation>Se abrió una copia local del archivo de sesión antes de conectar</translation>
    </message>
    <message>
        <source>Leave Live Session</source>
        <translation>Salir de la sesión en vivo</translation>
    </message>
    <message>
        <source>End the current Live Session.</source>
        <translation>Termina la sesión en vivo actual.</translation>
    </message>
    <message>
        <source>Leave Local Live Session</source>
        <translation>Salir de la sesión en vivo local</translation>
    </message>
    <message>
        <source>End the current Local Live Session.</source>
        <translation>Termina la sesión en vivo local actual.</translation>
    </message>
    <message>
        <source>Leave Online Live Session</source>
        <translation>Salir de la sesión en vivo en línea</translation>
    </message>
    <message>
        <source>End the current Online Live Session.</source>
        <translation>Termina la sesión en vivo en línea actual.</translation>
    </message>
    <message>
        <source>Start WAN Live Session…</source>
        <translation>Iniciar sesión en vivo por WAN…</translation>
    </message>
    <message>
        <source>Host a live session over the internet — share a 4-character code with one peer to connect.</source>
        <translation>Aloja una sesión en vivo por internet — comparte un código de 4 caracteres con un participante para conectar.</translation>
    </message>
    <message>
        <source>Checking rendezvous…</source>
        <translation>Comprobando el Rendezvous…</translation>
    </message>
    <message>
        <source>Could not reach the rendezvous service.

Reason: %1
URL:    %2

Open Settings → Collaboration → WAN Live Session — rendezvous to switch to a different URL or clear the field to use the bundled default.</source>
        <translation>No se pudo contactar con el servicio Rendezvous.

Motivo: %1
URL:    %2

Abre Configuración → Colaboración → Sesión en vivo por WAN — Rendezvous para cambiar a otra URL, o borra el campo para usar la predeterminada incluida.</translation>
    </message>
    <message>
        <source>WAN Live Session</source>
        <translation>Sesión en vivo por WAN</translation>
    </message>
    <message>
        <source>Could not start the WAN session (transport setup failed).</source>
        <translation>No se pudo iniciar la sesión WAN (falló la configuración del transporte).</translation>
    </message>
    <message>
        <source>Join WAN Live Session…</source>
        <translation>Unirse a la sesión en vivo por WAN…</translation>
    </message>
    <message>
        <source>Connect to a peer over the internet using the 4-character code they shared with you.</source>
        <translation>Conéctate con un participante por internet usando el código de 4 caracteres que compartió contigo.</translation>
    </message>
    <message>
        <source>Join WAN Live Session</source>
        <translation>Unirse a la sesión en vivo por WAN</translation>
    </message>
    <message>
        <source>Pause incoming live edits for review</source>
        <translation>Pausar las ediciones en vivo entrantes para revisarlas</translation>
    </message>
    <message>
        <source>Queue incoming live edits (LAN and WAN) instead of applying them immediately. Use &apos;Review pending live edits…&apos; to inspect and apply.</source>
        <translation>Pone en cola las ediciones en vivo entrantes (LAN y WAN) en lugar de aplicarlas de inmediato. Usa “Revisar ediciones en vivo pendientes…” para inspeccionarlas y aplicarlas.</translation>
    </message>
    <message>
        <source>Review pending live edits…</source>
        <translation>Revisar ediciones en vivo pendientes…</translation>
    </message>
    <message>
        <source>Open the cherry-pick review dialog for incoming live edits (LAN or WAN) that have been paused.</source>
        <translation>Abre el diálogo de revisión selectiva de las ediciones en vivo entrantes (LAN o WAN) que se han pausado.</translation>
    </message>
    <message>
        <source>Review pending live edits</source>
        <translation>Revisar ediciones en vivo pendientes</translation>
    </message>
    <message>
        <source>No queued live edits to review.</source>
        <translation>No hay ediciones en vivo en cola que revisar.</translation>
    </message>
    <message>
        <source>Open a MIDI file first.</source>
        <translation>Abre primero un archivo MIDI.</translation>
    </message>
    <message>
        <source>Switch session mode</source>
        <translation>Cambiar modo de sesión</translation>
    </message>
    <message>
        <source>Host-only: flip the active session between Edit (everyone edits) and Show (you become the presenter, others watch). Useful for ad-hoc demos in the middle of a co-edit session.</source>
        <translation>Solo anfitrión: alterna la sesión activa entre edición (todos editan) y presentación (tú pasas a ser el presentador, los demás miran). Útil para demostraciones improvisadas en mitad de una sesión de coedición.</translation>
    </message>
    <message>
        <source>Pass the hat to...</source>
        <translation>Ceder el derecho de edición a...</translation>
    </message>
    <message>
        <source>Show Mode: hand editing rights to a peer. Only the current presenter can transfer the hat.</source>
        <translation>Modo de presentación: cede los permisos de edición a un participante. Solo el presentador actual puede transferir el derecho de edición.</translation>
    </message>
    <message>
        <source>Pass the hat</source>
        <translation>Ceder el derecho de edición</translation>
    </message>
    <message>
        <source>No peers are currently connected to pass the hat to.</source>
        <translation>No hay participantes conectados a quienes ceder el derecho de edición.</translation>
    </message>
    <message>
        <source>Choose a peer to hand editing rights to:</source>
        <translation>Elige un participante al que ceder los permisos de edición:</translation>
    </message>
    <message>
        <source>Yield the hat</source>
        <translation>Devolver el derecho de edición</translation>
    </message>
    <message>
        <source>Show Mode: hand the hat back to the host without picking a specific successor. Useful when you&apos;re done presenting and have no particular next presenter in mind.</source>
        <translation>Modo de presentación: devuelve el derecho de edición al anfitrión sin elegir un sucesor concreto. Útil cuando has terminado de presentar y no tienes en mente un siguiente presentador.</translation>
    </message>
    <message>
        <source>Request the hat</source>
        <translation>Solicitar el derecho de edición</translation>
    </message>
    <message>
        <source>Show Mode: ask the current presenter for editing rights. They will see a prompt and can accept or decline.</source>
        <translation>Modo de presentación: pide al presentador actual los permisos de edición. Verá un aviso y podrá aceptar o rechazar.</translation>
    </message>
    <message>
        <source>Hat request sent to the presenter.</source>
        <translation>Solicitud de derecho de edición enviada al presentador.</translation>
    </message>
    <message>
        <source>Take the hat</source>
        <translation>Tomar el derecho de edición</translation>
    </message>
    <message>
        <source>Show Mode: host privilege — reclaim the hat when the current presenter has stopped responding.</source>
        <translation>Modo de presentación: privilegio del anfitrión — recupera el derecho de edición cuando el presentador actual ha dejado de responder.</translation>
    </message>
    <message>
        <source>Hat request</source>
        <translation>Solicitud de derecho de edición</translation>
    </message>
    <message>
        <source>%1 is requesting the hat.</source>
        <translation>%1 solicita el derecho de edición.</translation>
    </message>
    <message>
        <source>Accept to hand them editing rights, or decline to keep the hat.</source>
        <translation>Acepta para cederle los permisos de edición, o rechaza para conservar el derecho de edición.</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
    <message>
        <source>Decline</source>
        <translation>Rechazar</translation>
    </message>
    <message>
        <source>Hat request from %1 declined.</source>
        <translation>Solicitud de derecho de edición de %1 rechazada.</translation>
    </message>
    <message>
        <source>Host took the hat (presenter was silent).</source>
        <translation>El anfitrión tomó el derecho de edición (el presentador no respondía).</translation>
    </message>
    <message>
        <source>Presenter yielded the hat back to %1.</source>
        <translation>El presentador devolvió el derecho de edición a %1.</translation>
    </message>
    <message>
        <source>Hat is now held by %1.</source>
        <translation>El derecho de edición lo tiene ahora %1.</translation>
    </message>
    <message>
        <source>Older peer connected</source>
        <translation>Participante con versión anterior conectado</translation>
    </message>
    <message>
        <source>Peer %1 is on an older build (pre-%2).

They will not see chat messages, Show Mode locks, or version warnings on their side. Their local edits won&apos;t reach the rest of the session if you&apos;re in Show Mode.

Consider asking them to update and reconnect.</source>
        <translation>El participante %1 usa una versión anterior (previa a %2).

No verá los mensajes de chat, los bloqueos del modo de presentación ni los avisos de versión de su lado. Sus ediciones locales no llegarán al resto de la sesión si estás en modo de presentación.

Considera pedirle que actualice y vuelva a conectarse.</translation>
    </message>
    <message>
        <source>Peer %1 is on v%2 — you are on v%3. Some features may behave differently between the two builds.</source>
        <translation>El participante %1 usa la v%2 — tú usas la v%3. Algunas funciones pueden comportarse de forma distinta entre ambas versiones.</translation>
    </message>
    <message>
        <source>Host is on v%1 — you are on v%2. Some features may behave differently between the two builds.</source>
        <translation>El anfitrión usa la v%1 — tú usas la v%2. Algunas funciones pueden comportarse de forma distinta entre ambas versiones.</translation>
    </message>
    <message>
        <source>Host is on an older build</source>
        <translation>El anfitrión usa una versión anterior</translation>
    </message>
    <message>
        <source>Host is on an older build (pre-%1).

Chat and Show Mode features won&apos;t work — they also can&apos;t see any warnings on their side.

Ask them to update and rejoin to get the full experience.</source>
        <translation>El anfitrión usa una versión anterior (previa a %1).

El chat y el modo de presentación no funcionarán — además, no puede ver ningún aviso de su lado.

Pídele que actualice y se vuelva a unir para disfrutar de la experiencia completa.</translation>
    </message>
    <message>
        <source>Switch to Edit mode</source>
        <translation>Cambiar al modo de edición</translation>
    </message>
    <message>
        <source>Switch to Show mode</source>
        <translation>Cambiar al modo de presentación</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Salir</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Deshacer</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Rehacer</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Seleccionar todo</translation>
    </message>
    <message>
        <source>Select all visible events</source>
        <translation>Seleccionar todos los eventos visibles</translation>
    </message>
    <message>
        <source>Select all events from channel...</source>
        <translation>Seleccionar todos los eventos del canal...</translation>
    </message>
    <message>
        <source>Select all events from track...</source>
        <translation>Seleccionar todos los eventos de la pista...</translation>
    </message>
    <message>
        <source>Navigate selection up</source>
        <translation>Mover la selección hacia arriba</translation>
    </message>
    <message>
        <source>Navigate selection down</source>
        <translation>Mover la selección hacia abajo</translation>
    </message>
    <message>
        <source>Navigate selection left</source>
        <translation>Navegar selección a la izquierda</translation>
    </message>
    <message>
        <source>Navigate selection right</source>
        <translation>Navegar selección a la derecha</translation>
    </message>
    <message>
        <source>Copy events</source>
        <translation>Copiar eventos</translation>
    </message>
    <message>
        <source>Paste events</source>
        <translation>Pegar eventos</translation>
    </message>
    <message>
        <source>Paste events at cursor position</source>
        <translation>Pegar eventos en la posición del cursor</translation>
    </message>
    <message>
        <source>Paste to track...</source>
        <translation>Pegar en pista...</translation>
    </message>
    <message>
        <source>Paste to channel...</source>
        <translation>Pegar en canal...</translation>
    </message>
    <message>
        <source>Paste options...</source>
        <translation>Opciones de pegado...</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Mantener canal</translation>
    </message>
    <message>
        <source>Paste Special...</source>
        <translation>Pegado especial...</translation>
    </message>
    <message>
        <source>Choose how to map cross-instance clipboard tracks/channels</source>
        <translation>Elige cómo asignar las pistas y los canales del portapapeles de otra instancia</translation>
    </message>
    <message>
        <source>Ask MidiPilot...</source>
        <translation>Preguntar a MidiPilot...</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Configuración</translation>
    </message>
    <message>
        <source>Current tool...</source>
        <translation>Herramienta actual...</translation>
    </message>
    <message>
        <source>Tweak...</source>
        <translation>Ajustar...</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>Tiempo</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation>Tiempo de inicio</translation>
    </message>
    <message>
        <source>End time</source>
        <translation>Tiempo de fin</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Nota</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valor</translation>
    </message>
    <message>
        <source>Small decrease</source>
        <translation>Disminución pequeña</translation>
    </message>
    <message>
        <source>Small increase</source>
        <translation>Aumento pequeño</translation>
    </message>
    <message>
        <source>Medium decrease</source>
        <translation>Disminución media</translation>
    </message>
    <message>
        <source>Medium increase</source>
        <translation>Aumento medio</translation>
    </message>
    <message>
        <source>Large decrease</source>
        <translation>Disminución grande</translation>
    </message>
    <message>
        <source>Large increase</source>
        <translation>Aumento grande</translation>
    </message>
    <message>
        <source>Note Duration...</source>
        <translation>Duración de nota...</translation>
    </message>
    <message>
        <source>Drag Mode</source>
        <translation>Modo de arrastre</translation>
    </message>
    <message>
        <source>Whole Note (1/1)</source>
        <translation>Redonda (1/1)</translation>
    </message>
    <message>
        <source>Half Note (1/2)</source>
        <translation>Blanca (1/2)</translation>
    </message>
    <message>
        <source>Quarter Note (1/4)</source>
        <translation>Negra (1/4)</translation>
    </message>
    <message>
        <source>8th Note (1/8)</source>
        <translation>Corchea (1/8)</translation>
    </message>
    <message>
        <source>16th Note (1/16)</source>
        <translation>Semicorchea (1/16)</translation>
    </message>
    <message>
        <source>32nd Note (1/32)</source>
        <translation>Fusa (1/32)</translation>
    </message>
    <message>
        <source>64th Note (1/64)</source>
        <translation>Semifusa (1/64)</translation>
    </message>
    <message>
        <source>Triplet (1/3)</source>
        <translation>Tresillo (1/3)</translation>
    </message>
    <message>
        <source>Quintuplet (1/5)</source>
        <translation>Quintillo (1/5)</translation>
    </message>
    <message>
        <source>Sextuplet (1/6)</source>
        <translation>Seisillo (1/6)</translation>
    </message>
    <message>
        <source>Septuplet (1/7)</source>
        <translation>Septillo (1/7)</translation>
    </message>
    <message>
        <source>Nonuplet (1/9)</source>
        <translation>Nonillo (1/9)</translation>
    </message>
    <message>
        <source>8th Triplet (1/12)</source>
        <translation>Tresillo de corchea (1/12)</translation>
    </message>
    <message>
        <source>16th Triplet (1/24)</source>
        <translation>Tresillo de semicorchea (1/24)</translation>
    </message>
    <message>
        <source>32nd Triplet (1/48)</source>
        <translation>Tresillo de fusa (1/48)</translation>
    </message>
    <message>
        <source>Remove events</source>
        <translation>Quitar eventos</translation>
    </message>
    <message>
        <source>Remove selected events</source>
        <translation>Quitar eventos seleccionados</translation>
    </message>
    <message>
        <source>Equalize selection</source>
        <translation>Igualar selección</translation>
    </message>
    <message>
        <source>Glue notes (same channel)</source>
        <translation>Unir notas (mismo canal)</translation>
    </message>
    <message>
        <source>Glue notes (all channels)</source>
        <translation>Unir notas (todos los canales)</translation>
    </message>
    <message>
        <source>Delete overlaps</source>
        <translation>Eliminar solapamientos</translation>
    </message>
    <message>
        <source>Strum selection</source>
        <translation>Rasguear selección</translation>
    </message>
    <message>
        <source>Check FFXIV Playability...</source>
        <translation>Comprobación de interpretación de FFXIV...</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load...</source>
        <translation>Auto-Fit de carga de voces...</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer...</source>
        <translation>Ecualizador SoundFont de FFXIV...</translation>
    </message>
    <message>
        <source>Lyrics...</source>
        <translation>Letras...</translation>
    </message>
    <message>
        <source>Import Lyrics (SRT)...</source>
        <translation>Importar letras (SRT)...</translation>
    </message>
    <message>
        <source>Import Lyrics (Text)...</source>
        <translation>Importar letras (texto)...</translation>
    </message>
    <message>
        <source>Sync Lyrics (Tap-to-Sync)...</source>
        <translation>Sincronizar letras (marcar con toques)...</translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)...</source>
        <translation>Importar letras (LRC)...</translation>
    </message>
    <message>
        <source>Export Lyrics (SRT)...</source>
        <translation>Exportar letras (SRT)...</translation>
    </message>
    <message>
        <source>Export Lyrics (LRC)...</source>
        <translation>Exportar letras (LRC)...</translation>
    </message>
    <message>
        <source>Embed Lyrics in MIDI</source>
        <translation>Incrustar letras en MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Borrar todas las letras</translation>
    </message>
    <message>
        <source>Tempo Tools</source>
        <translation>Herramientas de tempo</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir tempo conservando la duración...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Simplificar mapa de tempo...</translation>
    </message>
    <message>
        <source>Quantify selection</source>
        <translation>Cuantizar selección</translation>
    </message>
    <message>
        <source>Quantization fractions...</source>
        <translation>Fracciones de cuantización...</translation>
    </message>
    <message>
        <source>Regular Notes</source>
        <translation>Notas regulares</translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Redonda</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Blanca</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Negra</translation>
    </message>
    <message>
        <source>32nd note</source>
        <translation>Fusa</translation>
    </message>
    <message>
        <source>Triplets</source>
        <translation>Tresillos</translation>
    </message>
    <message>
        <source>Whole note triplets</source>
        <translation>Tresillos de redonda</translation>
    </message>
    <message>
        <source>Half note triplets</source>
        <translation>Tresillos de blanca</translation>
    </message>
    <message>
        <source>Quarter note triplets</source>
        <translation>Tresillos de negra</translation>
    </message>
    <message>
        <source>8th note triplets</source>
        <translation>Tresillos de corchea</translation>
    </message>
    <message>
        <source>16th note triplets</source>
        <translation>Tresillos de semicorchea</translation>
    </message>
    <message>
        <source>32nd note triplets</source>
        <translation>Tresillos de fusa</translation>
    </message>
    <message>
        <source>Other Tuplets</source>
        <translation>Otros grupos irregulares</translation>
    </message>
    <message>
        <source>Quintuplets</source>
        <translation>Quintillos</translation>
    </message>
    <message>
        <source>Quarter quintuplets</source>
        <translation>Quintillos de negra</translation>
    </message>
    <message>
        <source>8th quintuplets</source>
        <translation>Quintillos de corchea</translation>
    </message>
    <message>
        <source>16th quintuplets</source>
        <translation>Quintillos de semicorchea</translation>
    </message>
    <message>
        <source>Sextuplets</source>
        <translation>Seisillos</translation>
    </message>
    <message>
        <source>Quarter sextuplets</source>
        <translation>Seisillos de negra</translation>
    </message>
    <message>
        <source>8th sextuplets</source>
        <translation>Seisillos de corchea</translation>
    </message>
    <message>
        <source>Dotted Notes</source>
        <translation>Notas con puntillo</translation>
    </message>
    <message>
        <source>Dotted quarter notes</source>
        <translation>Negras con puntillo</translation>
    </message>
    <message>
        <source>Dotted 8th notes</source>
        <translation>Corcheas con puntillo</translation>
    </message>
    <message>
        <source>Quantify tuplet</source>
        <translation>Cuantizar grupo irregular</translation>
    </message>
    <message>
        <source>Repeat tuplet quantization</source>
        <translation>Repetir cuantización de grupo irregular</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Transponer selección</translation>
    </message>
    <message>
        <source>Transpose octave up</source>
        <translation>Transponer una octava hacia arriba</translation>
    </message>
    <message>
        <source>Transpose octave down</source>
        <translation>Transponer una octava hacia abajo</translation>
    </message>
    <message>
        <source>Remove events from channel...</source>
        <translation>Quitar eventos del canal...</translation>
    </message>
    <message>
        <source>Move events to channel...</source>
        <translation>Mover eventos al canal...</translation>
    </message>
    <message>
        <source>Move events to track...</source>
        <translation>Mover eventos a la pista...</translation>
    </message>
    <message>
        <source>Copy events to channel...</source>
        <translation>Copiar eventos al canal...</translation>
    </message>
    <message>
        <source>Copy events to track...</source>
        <translation>Copiar eventos a la pista...</translation>
    </message>
    <message>
        <source>Set file duration</source>
        <translation>Establecer duración del archivo</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Imán</translation>
    </message>
    <message>
        <source>Zoom...</source>
        <translation>Zoom...</translation>
    </message>
    <message>
        <source>Horizontal out</source>
        <translation>Alejar horizontalmente</translation>
    </message>
    <message>
        <source>Horizontal in</source>
        <translation>Acercar horizontalmente</translation>
    </message>
    <message>
        <source>Vertical out</source>
        <translation>Alejar verticalmente</translation>
    </message>
    <message>
        <source>Vertical in</source>
        <translation>Acercar verticalmente</translation>
    </message>
    <message>
        <source>Restore default zoom</source>
        <translation>Restablecer zoom predeterminado</translation>
    </message>
    <message>
        <source>Zoom to fit</source>
        <translation>Ajustar zoom</translation>
    </message>
    <message>
        <source>Reset view</source>
        <translation>Restablecer vista</translation>
    </message>
    <message>
        <source>Reset zoom, scroll position, and cursor to defaults</source>
        <translation>Restablece el zoom, la posición de desplazamiento y el cursor a los valores predeterminados</translation>
    </message>
    <message>
        <source>Compare View (side by side)</source>
        <translation>Vista de comparación (en paralelo)</translation>
    </message>
    <message>
        <source>Show another open document next to the editor for comparison</source>
        <translation>Muestra otro documento abierto junto al editor para compararlo</translation>
    </message>
    <message>
        <source>Show the Song Plan tab: a whole song from a description</source>
        <translation>Mostrar la pestaña Song Plan: una canción completa a partir de una descripción</translation>
    </message>
    <message>
        <source>Show the MidiCreator tab: continue, compose and re-pitch with MIDI models</source>
        <translation>Mostrar la pestaña MidiCreator: continuar, componer y cambiar la altura con modelos MIDI</translation>
    </message>
    <message>
        <source>Show the Transcribe tab: a recording to MIDI on this PC</source>
        <translation>Mostrar la pestaña Transcribe: una grabación a MIDI en este PC</translation>
    </message>
    <message>
        <source>Show the Monitor tab: processor, memory and graphics card, and what local models use</source>
        <translation>Mostrar la pestaña Monitor: procesador, memoria y tarjeta gráfica, y lo que usan los modelos locales</translation>
    </message>
    <message>
        <source>Lyric Timeline</source>
        <translation>Línea de tiempo de letras</translation>
    </message>
    <message>
        <source>Toggle Lyric Timeline panel (Ctrl+L)</source>
        <translation>Mostrar u ocultar el panel de la línea de tiempo de letras (Ctrl+L)</translation>
    </message>
    <message>
        <source>Show FFXIV Voice Lane</source>
        <translation>Mostrar carril de voces de FFXIV</translation>
    </message>
    <message>
        <source>Always show the voice-load graph beneath the piano roll.
Plots the simultaneous voice count vs the FFXIV 16-voice ceiling.</source>
        <translation>Muestra siempre el gráfico de carga de voces bajo el piano roll.
Representa el número de voces simultáneas frente al límite de 16 voces de FFXIV.</translation>
    </message>
    <message>
        <source>Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode</source>
        <translation>Mostrar automáticamente el carril de voces de FFXIV con el modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>When enabled, the FFXIV Voice Lane appears automatically while
FFXIV SoundFont Mode is on and hides again when you turn it off.
Independent of the explicit &quot;Show FFXIV Voice Lane&quot; toggle above.</source>
        <translation>Si está activado, el carril de voces de FFXIV aparece automáticamente mientras
el modo SoundFont de FFXIV está activo y vuelve a ocultarse al desactivarlo.
Independiente del interruptor “Mostrar carril de voces de FFXIV” de arriba.</translation>
    </message>
    <message>
        <source>Colors...</source>
        <translation>Colores...</translation>
    </message>
    <message>
        <source>From channels</source>
        <translation>Desde canales</translation>
    </message>
    <message>
        <source>From tracks</source>
        <translation>Desde pistas</translation>
    </message>
    <message>
        <source>Raster...</source>
        <translation>Cuadrícula...</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Desactivado</translation>
    </message>
    <message>
        <source>16th sextuplets</source>
        <translation>Seisillos de semicorchea</translation>
    </message>
    <message>
        <source>Septuplets</source>
        <translation>Septillos</translation>
    </message>
    <message>
        <source>Quarter septuplets</source>
        <translation>Septillos de negra</translation>
    </message>
    <message>
        <source>8th septuplets</source>
        <translation>Septillos de corchea</translation>
    </message>
    <message>
        <source>16th septuplets</source>
        <translation>Septillos de semicorchea</translation>
    </message>
    <message>
        <source>Dotted half notes</source>
        <translation>Blancas con puntillo</translation>
    </message>
    <message>
        <source>Double dotted quarters</source>
        <translation>Negras con doble puntillo</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Reproducir</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pausa</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Grabar</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Back to begin</source>
        <translation>Volver al principio</translation>
    </message>
    <message>
        <source>Previous measure</source>
        <translation>Compás anterior</translation>
    </message>
    <message>
        <source>Next measure</source>
        <translation>Compás siguiente</translation>
    </message>
    <message>
        <source>Previous marker</source>
        <translation>Marcador anterior</translation>
    </message>
    <message>
        <source>Next marker</source>
        <translation>Marcador siguiente</translation>
    </message>
    <message>
        <source>Playback speed...</source>
        <translation>Velocidad de reproducción...</translation>
    </message>
    <message>
        <source>Lock screen while playing</source>
        <translation>Fijar la vista durante la reproducción</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Metrónomo</translation>
    </message>
    <message>
        <source>Piano emulation</source>
        <translation>Emulación de piano</translation>
    </message>
    <message>
        <source>Connect Midi In/Out</source>
        <translation>Conectar entrada/salida MIDI</translation>
    </message>
    <message>
        <source>Midi panic</source>
        <translation>Pánico MIDI</translation>
    </message>
    <message>
        <source>About MidiEditor</source>
        <translation>Acerca de MidiEditor</translation>
    </message>
    <message>
        <source>Manual</source>
        <translation>Manual</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>Buscar actualizaciones</translation>
    </message>
    <message>
        <source>WebRTC STUN Test (debug)</source>
        <translation>Prueba STUN de WebRTC (depuración)</translation>
    </message>
    <message>
        <source>WebRTC STUN Test</source>
        <translation>Prueba STUN de WebRTC</translation>
    </message>
    <message>
        <source>ICE gathering started. Watch the log for &apos;midieditor.collab.rtc.smoke&apos; entries — a candidate with &apos;typ srflx&apos; confirms STUN works.</source>
        <translation>Se inició la recopilación de ICE. Mira el registro en busca de entradas &apos;midieditor.collab.rtc.smoke&apos; — un candidato con &apos;typ srflx&apos; confirma que STUN funciona.</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test (debug)</source>
        <translation>Prueba de bucle local de WebRTC (depuración)</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test</source>
        <translation>Prueba de bucle local de WebRTC</translation>
    </message>
    <message>
        <source>Two in-process transports started. Watch the log — look for &apos;ROUND-TRIP COMPLETE&apos; confirming framed messages flow bidirectionally over DTLS.</source>
        <translation>Se iniciaron dos transportes en el mismo proceso. Mira el registro y busca &apos;ROUND-TRIP COMPLETE&apos; — confirma que los mensajes con trama fluyen en ambos sentidos por DTLS.</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Actualización automática</translation>
    </message>
    <message>
        <source>No downloadable ZIP found in this release.
Opening the release page instead.</source>
        <translation>No se encontró ningún ZIP descargable en esta versión.
Se abre la página de la versión en su lugar.</translation>
    </message>
    <message>
        <source>Update Scheduled</source>
        <translation>Actualización programada</translation>
    </message>
    <message>
        <source>The update will be applied when you close the application.</source>
        <translation>La actualización se aplicará al cerrar la aplicación.</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Error en la descarga</translation>
    </message>
    <message>
        <source>Update Check</source>
        <translation>Búsqueda de actualizaciones</translation>
    </message>
    <message>
        <source>You are using the latest version.</source>
        <translation>Estás usando la última versión.</translation>
    </message>
    <message>
        <source>Update Check Failed</source>
        <translation>Error al buscar actualizaciones</translation>
    </message>
    <message>
        <source>Could not check for updates: %1</source>
        <translation>No se pudo comprobar si hay actualizaciones: %1</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Pegar</translation>
    </message>
    <message>
        <source>Thin Tempo Map</source>
        <translation>Simplificar mapa de tempo</translation>
    </message>
    <message>
        <source>This file&apos;s tempo map already holds a single event - there is nothing to thin.</source>
        <translation>El mapa de tempo de este archivo ya tiene un solo evento - no hay nada que simplificar.</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far any point of the piece may end up from where it was when the file was opened. Smaller keeps more tempo events, larger keeps fewer.</source>
        <translation>Cuánto puede alejarse cualquier punto de la pieza de donde estaba al abrir el archivo. Un valor menor conserva más eventos de tempo; uno mayor, menos.</translation>
    </message>
    <message>
        <source>Allowed timing shift:</source>
        <translation>Desplazamiento temporal permitido:</translation>
    </message>
    <message>
        <source>Nothing to remove at this setting - every tempo event is carrying part of the timing.</source>
        <translation>No hay nada que quitar con este ajuste - cada evento de tempo aporta parte de la temporización.</translation>
    </message>
    <message>
        <source>Tempo map unchanged - every event carries part of the timing.</source>
        <translation>Mapa de tempo sin cambios - cada evento aporta parte de la temporización.</translation>
    </message>
    <message>
        <source>Quantify events</source>
        <translation>Cuantizar eventos</translation>
    </message>
    <message>
        <source>Undo %1 | ~%2 MB</source>
        <translation>Deshacer %1 | ~%2 MB</translation>
    </message>
    <message>
        <source>Import Lyrics</source>
        <translation>Importar letras</translation>
    </message>
    <message>
        <source>Import SRT Lyrics</source>
        <translation>Importar letras SRT</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt);;All Files (*)</source>
        <translation>Archivos de subtítulos SRT (*.srt);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Sync Lyrics</source>
        <translation>Sincronizar letras</translation>
    </message>
    <message>
        <source>No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text).</source>
        <translation>No hay letras que sincronizar. Importa primero las letras con Importar letras (SRT) o Importar letras (texto).</translation>
    </message>
    <message>
        <source>Export Lyrics</source>
        <translation>Exportar letras</translation>
    </message>
    <message>
        <source>No lyrics to export.</source>
        <translation>No hay letras que exportar.</translation>
    </message>
    <message>
        <source>Export SRT Lyrics</source>
        <translation>Exportar letras SRT</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt)</source>
        <translation>Archivos de subtítulos SRT (*.srt)</translation>
    </message>
    <message>
        <source>Failed to export lyrics to SRT file.</source>
        <translation>No se pudieron exportar las letras a un archivo SRT.</translation>
    </message>
    <message>
        <source>Import LRC Lyrics</source>
        <translation>Importar letras LRC</translation>
    </message>
    <message>
        <source>LRC Lyric Files (*.lrc)</source>
        <translation>Archivos de letras LRC (*.lrc)</translation>
    </message>
    <message>
        <source>No lyrics found in the LRC file.</source>
        <translation>No se encontraron letras en el archivo LRC.</translation>
    </message>
    <message>
        <source>Export LRC Lyrics</source>
        <translation>Exportar letras LRC</translation>
    </message>
    <message>
        <source>Failed to export lyrics to LRC file.</source>
        <translation>No se pudieron exportar las letras a un archivo LRC.</translation>
    </message>
    <message>
        <source>Export MusicXML</source>
        <translation>Exportar MusicXML</translation>
    </message>
    <message>
        <source>Nothing to export — this file has no notes.</source>
        <translation>No hay nada que exportar — este archivo no tiene notas.</translation>
    </message>
    <message>
        <source>MusicXML (*.musicxml)</source>
        <translation>MusicXML (*.musicxml)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>No se pudo escribir en:
%1</translation>
    </message>
    <message>
        <source>Embed Lyrics</source>
        <translation>Incrustar letras</translation>
    </message>
    <message>
        <source>No lyrics to embed.</source>
        <translation>No hay letras que incrustar.</translation>
    </message>
    <message>
        <source>Clear Lyrics</source>
        <translation>Borrar letras</translation>
    </message>
    <message>
        <source>No lyrics to clear.</source>
        <translation>No hay letras que borrar.</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Error al exportar</translation>
    </message>
    <message>
        <source>Could not prepare MIDI data for export.</source>
        <translation>No se pudieron preparar los datos MIDI para exportar.</translation>
    </message>
    <message>
        <source>Exporting audio...</source>
        <translation>Exportando audio...</translation>
    </message>
    <message>
        <source>Encoding MP3...</source>
        <translation>Codificando MP3...</translation>
    </message>
    <message>
        <source>Exporting SID audio...</source>
        <translation>Exportando audio SID...</translation>
    </message>
    <message>
        <source>Export Complete</source>
        <translation>Exportación completada</translation>
    </message>
    <message>
        <source>Audio exported successfully to:
%1</source>
        <translation>El audio se exportó correctamente en:
%1</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <translation>Abrir carpeta</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Failed to export audio to:
%1

Check that SoundFonts are loaded and the output path is writable.</source>
        <translation>No se pudo exportar el audio en:
%1

Comprueba que haya SoundFonts cargados y que se pueda escribir en la ruta de salida.</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message numerus="yes">
        <source>%n pending review</source>
        <comment>live session status: hunks waiting for review</comment>
        <translation>
            <numerusform>%n pendiente de revisión</numerusform>
            <numerusform>%n pendientes de revisión</numerusform>
        </translation>
    </message>
    <message>
        <source>🎩 PRESENTING</source>
        <translation>🎩 PRESENTANDO</translation>
    </message>
    <message>
        <source>👀 Watching %1</source>
        <translation>👀 Viendo %1</translation>
    </message>
    <message>
        <source>%1  •  %2</source>
        <comment>live session status: two parts of the label</comment>
        <translation>%1  •  %2</translation>
    </message>
    <message numerus="yes">
        <source>%1: hosting (%2) — %n peer(s)</source>
        <translation>
            <numerusform>%1: anfitrión (%2) — %n participante</numerusform>
            <numerusform>%1: anfitrión (%2) — %n participantes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only the first of the %n files opens.</source>
        <translation>
            <numerusform>Solo se abre el primero del %n archivo.</numerusform>
            <numerusform>Solo se abre el primero de los %n archivos.</numerusform>
        </translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files, and recordings for Transcribe.</source>
        <translation>El editor abre archivos MIDI (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML y SID, y grabaciones para Transcribe.</translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files.</source>
        <translation>El editor abre archivos MIDI (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML y SID.</translation>
    </message>
    <message>
        <source>%1 v%2 - Untitled Document[*]</source>
        <translation>%1 v%2 - Documento sin título[*]</translation>
    </message>
    <message>
        <source>The file [%1] does not exist!</source>
        <translation>¡El archivo [%1] no existe!</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Track name (Track %1)</source>
        <translation>Nombre de pista (Pista %1)</translation>
    </message>
    <message>
        <source>Split %1 into %2 (%3 moved)</source>
        <comment>split channels: channels, tracks, events</comment>
        <translation>Dividir %1 en %2 (%3 movidos)</translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n canal</numerusform>
            <numerusform>%n canales</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n pista</numerusform>
            <numerusform>%n pistas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n evento</numerusform>
            <numerusform>%n eventos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n percussion track(s)</source>
        <comment>FFXIV drum split: created ...</comment>
        <translation>
            <numerusform>%n pista de percusión</numerusform>
            <numerusform>%n pistas de percusión</numerusform>
        </translation>
    </message>
    <message>
        <source>FFXIV drum split: created %1</source>
        <translation>División de batería de FFXIV: creación de %1</translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, moved %n overlapping note(s)</source>
        <translation>
            <numerusform>División de batería de FFXIV: creación de %1, %n nota solapada movida</numerusform>
            <numerusform>División de batería de FFXIV: creación de %1, %n notas solapadas movidas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, removed %n overlapping note(s)</source>
        <translation>
            <numerusform>División de batería de FFXIV: creación de %1, %n nota solapada quitada</numerusform>
            <numerusform>División de batería de FFXIV: creación de %1, %n notas solapadas quitadas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Raw peak %1/16 voices in %n overflow range(s) - more notes sound at once than the game mixes; Auto-Fit can thin them</source>
        <translation>
            <numerusform>Pico bruto de %1/16 voces en %n rango de desbordamiento - suenan más notas a la vez de las que mezcla el juego; Auto-Fit puede simplificarlas</numerusform>
            <numerusform>Pico bruto de %1/16 voces en %n rangos de desbordamiento - suenan más notas a la vez de las que mezcla el juego; Auto-Fit puede simplificarlas</numerusform>
        </translation>
    </message>
    <message>
        <source>Channel %1: %2 notes/sec around tick %3 (cap %4) - the game drops notes above the rate; Auto-Fit&apos;s density thinning helps</source>
        <translation>Canal %1: %2 notas/s alrededor del tick %3 (límite %4) - el juego descarta las notas que superan esa tasa; la reducción de densidad de Auto-Fit ayuda</translation>
    </message>
    <message numerus="yes">
        <source>Spread %n event(s)</source>
        <translation>
            <numerusform>Esparcir %n evento</numerusform>
            <numerusform>Esparcir %n eventos</numerusform>
        </translation>
    </message>
    <message>
        <source>Note: %1</source>
        <translation>Nota: %1</translation>
    </message>
    <message numerus="yes">
        <source>Stripped hunk data from %n commit(s).</source>
        <translation>
            <numerusform>Datos de hunk eliminados de %n commit.</numerusform>
            <numerusform>Datos de hunk eliminados de %n commits.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>Nota 1/%1</translation>
    </message>
    <message>
        <source>Toggle MidiPilot AI assistant panel (%1)</source>
        <translation>Mostrar u ocultar el panel del asistente de IA MidiPilot (%1)</translation>
    </message>
    <message>
        <source>Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, Transcribe and Monitor tabs (%1)</source>
        <translation>Mostrar u ocultar el panel de MidiPilot: el chat de IA y las pestañas Song Plan, MidiCreator, Transcribe y Monitor (%1)</translation>
    </message>
    <message numerus="yes">
        <source>Would keep &lt;b&gt;%1&lt;/b&gt; of %Ln event(s) (removing %2). Largest timing shift anywhere in the piece: %L3 ms, end of the file: %L4 ms.</source>
        <translation>
            <numerusform>Se conservaría &lt;b&gt;%1&lt;/b&gt; de %Ln evento (quitando %2). Mayor desplazamiento temporal en cualquier punto de la pieza: %L3 ms, final del archivo: %L4 ms.</numerusform>
            <numerusform>Se conservarían &lt;b&gt;%1&lt;/b&gt; de %Ln eventos (quitando %2). Mayor desplazamiento temporal en cualquier punto de la pieza: %L3 ms, final del archivo: %L4 ms.</numerusform>
        </translation>
    </message>
    <message>
        <source>This tempo map has already been thinned in this session and sits %L1 ms away from the file as opened - the figures above count from there, not from now.</source>
        <translation>Este mapa de tempo ya se simplificó en esta sesión y está a %L1 ms del archivo tal como se abrió - las cifras de arriba cuentan desde ahí, no desde ahora.</translation>
    </message>
    <message>
        <source>The piece is already further away than %L1 ms and the earlier thinning cannot be taken back from here - undo it first if the timing has to stay closer than that.</source>
        <translation>La pieza ya está a más de %L1 ms y la simplificación anterior no se puede deshacer desde aquí - deshazla primero si la temporización debe quedar más cerca.</translation>
    </message>
    <message numerus="yes">
        <source>Tempo map thinned: %1 -&gt; %Ln event(s), largest timing shift %L2 ms from the file as opened.</source>
        <translation>
            <numerusform>Mapa de tempo simplificado: %1 -&gt; %Ln evento, mayor desplazamiento temporal %L2 ms respecto al archivo tal como se abrió.</numerusform>
            <numerusform>Mapa de tempo simplificado: %1 -&gt; %Ln eventos, mayor desplazamiento temporal %L2 ms respecto al archivo tal como se abrió.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from SRT file.</source>
        <translation>
            <numerusform>Se importó %n bloque de letra del archivo SRT.</numerusform>
            <numerusform>Se importaron %n bloques de letra del archivo SRT.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric phrase(s).</source>
        <translation>
            <numerusform>Se importó %n frase de letra.</numerusform>
            <numerusform>Se importaron %n frases de letra.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to SRT file.</source>
        <translation>
            <numerusform>Se exportó %n bloque de letra a un archivo SRT.</numerusform>
            <numerusform>Se exportaron %n bloques de letra a un archivo SRT.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from LRC file.</source>
        <translation>
            <numerusform>Se importó %n bloque de letra del archivo LRC.</numerusform>
            <numerusform>Se importaron %n bloques de letra del archivo LRC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to LRC file.</source>
        <translation>
            <numerusform>Se exportó %n bloque de letra a un archivo LRC.</numerusform>
            <numerusform>Se exportaron %n bloques de letra a un archivo LRC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n part(s) to MusicXML: %1</source>
        <translation>
            <numerusform>Se exportó %n parte a MusicXML: %1</numerusform>
            <numerusform>Se exportaron %n partes a MusicXML: %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Embedded %n lyric event(s) into the MIDI file.</source>
        <translation>
            <numerusform>Se incrustó %n evento de letra en el archivo MIDI.</numerusform>
            <numerusform>Se incrustaron %n eventos de letra en el archivo MIDI.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Are you sure you want to remove all %n lyric block(s)?
This action can be undone with Ctrl+Z.</source>
        <translation>
            <numerusform>¿Seguro que quieres quitar el único bloque de letra (%n)?
Esta acción se puede deshacer con Ctrl+Z.</numerusform>
            <numerusform>¿Seguro que quieres quitar todos los %n bloques de letra?
Esta acción se puede deshacer con Ctrl+Z.</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove all events from channel %1</source>
        <translation>Quitar todos los eventos del canal %1</translation>
    </message>
    <message>
        <source>Move selected events to channel %1</source>
        <translation>Mover los eventos seleccionados al canal %1</translation>
    </message>
    <message>
        <source>Move selected events to track %1</source>
        <translation>Mover los eventos seleccionados a la pista %1</translation>
    </message>
    <message numerus="yes">
        <source>This file&apos;s tempo map holds &lt;b&gt;%Ln&lt;/b&gt; tempo event(s). Thinning keeps the events that carry the timing and drops the rest, so the music stays where it is while the editor and the game have far less to read. The timing shift is counted from the file as it was opened, so running this tool a second time cannot move the music twice.</source>
        <translation>
            <numerusform>El mapa de tempo de este archivo tiene &lt;b&gt;%Ln&lt;/b&gt; evento de tempo. La simplificación conserva los eventos que aportan la temporización y descarta el resto, de modo que la música se queda donde está mientras el editor y el juego tienen mucho menos que leer. El desplazamiento temporal se cuenta desde el archivo tal como se abrió, así que usar esta herramienta una segunda vez no puede mover la música dos veces.</numerusform>
            <numerusform>El mapa de tempo de este archivo tiene &lt;b&gt;%Ln&lt;/b&gt; eventos de tempo. La simplificación conserva los eventos que aportan la temporización y descarta el resto, de modo que la música se queda donde está mientras el editor y el juego tienen mucho menos que leer. El desplazamiento temporal se cuenta desde el archivo tal como se abrió, así que usar esta herramienta una segunda vez no puede mover la música dos veces.</numerusform>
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
        <translation>Sincronizar</translation>
    </message>
    <message>
        <source>Split</source>
        <comment>verb: split the editor area</comment>
        <translation>Dividir</translation>
    </message>
    <message>
        <source>Clone</source>
        <comment>verb: duplicate the document into a new tab</comment>
        <translation>Clonar</translation>
    </message>
    <message>
        <source>Thin</source>
        <comment>verb: thin out the tempo map</comment>
        <translation>Simplificar</translation>
    </message>
    <message>
        <source>Single mode</source>
        <translation>Modo individual</translation>
    </message>
    <message>
        <source>Free-hand mode</source>
        <translation>Modo a mano alzada</translation>
    </message>
    <message>
        <source>Line mode</source>
        <translation>Modo de línea</translation>
    </message>
    <message>
        <source>Action not yet implemented: %1</source>
        <extracomment>%1 = the identifier of an unknown toolbar action</extracomment>
        <translation>Acción aún no implementada: %1</translation>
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
        <translation>Archivos de música (%1 %2 %3 %4 %5 %6);;Archivos MIDI (%1);;Archivos de Guitar Pro (%2);;Archivos MML (%3);;Archivos MusicXML (%4);;Archivos de MuseScore (%5);;Archivos SID de C64 (%6);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Success</source>
        <comment>Fix X|V Channels result: heading</comment>
        <translation>Correcto</translation>
    </message>
    <message>
        <source>Mode:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Modo:</translation>
    </message>
    <message>
        <source>Tracks processed:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Pistas procesadas:</translation>
    </message>
    <message>
        <source>Track</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Pista</translation>
    </message>
    <message>
        <source>Instrument</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Instrumento</translation>
    </message>
    <message>
        <source>Channel</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Can.</translation>
    </message>
    <message>
        <source>Program</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Prog.</translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; old program change(s)</source>
        <translation>
            <numerusform>Se quitó &lt;b&gt;%n&lt;/b&gt; cambio de programa antiguo</numerusform>
            <numerusform>Se quitaron &lt;b&gt;%n&lt;/b&gt; cambios de programa antiguos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; controller, pitch bend and aftertouch event(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>Se quitó &lt;b&gt;%n&lt;/b&gt; evento de controlador, pitch bend o aftertouch - FFXIV lo ignora</numerusform>
            <numerusform>Se quitaron &lt;b&gt;%n&lt;/b&gt; eventos de controlador, pitch bend o aftertouch - FFXIV los ignora</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; SysEx message(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>Se quitó &lt;b&gt;%n&lt;/b&gt; mensaje SysEx - FFXIV lo ignora</numerusform>
            <numerusform>Se quitaron &lt;b&gt;%n&lt;/b&gt; mensajes SysEx - FFXIV los ignora</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Moved the notes of &lt;b&gt;%n&lt;/b&gt; track(s) off guitar channels:</source>
        <translation>
            <numerusform>Se movieron las notas de &lt;b&gt;%n&lt;/b&gt; pista fuera de los canales de guitarra:</numerusform>
            <numerusform>Se movieron las notas de &lt;b&gt;%n&lt;/b&gt; pistas fuera de los canales de guitarra:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3 (new channel, was CH%4)</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels</extracomment>
        <translation>
            <numerusform>T%1 %2: %n nota &amp;rarr; CH%3 (canal nuevo, antes CH%4)</numerusform>
            <numerusform>T%1 %2: %n notas &amp;rarr; CH%3 (canal nuevo, antes CH%4)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3</source>
        <translation>
            <numerusform>T%1 %2: %n nota &amp;rarr; CH%3</numerusform>
            <numerusform>T%1 %2: %n notas &amp;rarr; CH%3</numerusform>
        </translation>
    </message>
    <message>
        <source>No free channel left for these tracks - they still play on a guitar channel:</source>
        <translation>No quedan canales libres para estas pistas - siguen sonando en un canal de guitarra:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel</extracomment>
        <translation>
            <numerusform>T%1 %2: %n nota en CH%3</numerusform>
            <numerusform>T%1 %2: %n notas en CH%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted &lt;b&gt;%n&lt;/b&gt; mid-song guitar switch(es)</source>
        <translation>
            <numerusform>Se insertó &lt;b&gt;%n&lt;/b&gt; cambio de guitarra a mitad de canción</numerusform>
            <numerusform>Se insertaron &lt;b&gt;%n&lt;/b&gt; cambios de guitarra a mitad de canción</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Set the velocity of &lt;b&gt;%n&lt;/b&gt; note(s) to 127</source>
        <translation>
            <numerusform>Se estableció la velocity de &lt;b&gt;%n&lt;/b&gt; nota en 127</numerusform>
            <numerusform>Se estableció la velocity de &lt;b&gt;%n&lt;/b&gt; notas en 127</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Renamed &lt;b&gt;%n&lt;/b&gt; track(s):</source>
        <translation>
            <numerusform>Se cambió el nombre de &lt;b&gt;%n&lt;/b&gt; pista:</numerusform>
            <numerusform>Se cambió el nombre de &lt;b&gt;%n&lt;/b&gt; pistas:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Program taken from the track name on &lt;b&gt;%n&lt;/b&gt; channel(s):</source>
        <translation>
            <numerusform>Programa tomado del nombre de pista en &lt;b&gt;%n&lt;/b&gt; canal:</numerusform>
            <numerusform>Programa tomado del nombre de pista en &lt;b&gt;%n&lt;/b&gt; canales:</numerusform>
        </translation>
    </message>
    <message>
        <source>T%1 %2 &amp;rarr; CH%3 program %4</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number</extracomment>
        <translation>T%1 %2 &amp;rarr; CH%3 programa %4</translation>
    </message>
    <message>
        <source>Guitar notes on a channel without a guitar program - no switch was written for them; move them onto a guitar channel:</source>
        <translation>Notas de guitarra en un canal sin programa de guitarra - no se escribió ningún cambio para ellas; muévelas a un canal de guitarra:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3 (%4)</source>
        <translation>
            <numerusform>T%1 %2: %n nota en CH%3 (%4)</numerusform>
            <numerusform>T%1 %2: %n notas en CH%3 (%4)</numerusform>
        </translation>
    </message>
    <message>
        <source>Press Ctrl+Z to undo all changes.</source>
        <translation>Pulsa Ctrl+Z para deshacer todos los cambios.</translation>
    </message>
    <message>
        <source>Select all events from channel %1</source>
        <translation>Seleccionar todos los eventos del canal %1</translation>
    </message>
    <message>
        <source>Select all events from track %1</source>
        <translation>Seleccionar todos los eventos de la pista %1</translation>
    </message>
    <message>
        <source>M:%1 B:%2 | T:%3</source>
        <comment>status bar: measure, beat, tick</comment>
        <translation>C:%1 P:%2 | T:%3</translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>status bar: the selected events</comment>
        <translation>
            <numerusform>%n evento</numerusform>
            <numerusform>%n eventos</numerusform>
        </translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)</source>
        <translation>Importar letras (LRC)</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Batería)</translation>
    </message>
    <message numerus="yes">
        <source>All %n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: every removed message was a reset</extracomment>
        <translation>
            <numerusform>El único (%n) era un reinicio GM/GS/XG que cambiaba todos los canales a piano en la reproducción</numerusform>
            <numerusform>Todos (%n) eran reinicios GM/GS/XG que cambiaban todos los canales a piano en la reproducción</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: %n of those messages were resets</extracomment>
        <translation>
            <numerusform>%n de ellos era un reinicio GM/GS/XG que cambiaba todos los canales a piano en la reproducción</numerusform>
            <numerusform>%n de ellos eran reinicios GM/GS/XG que cambiaban todos los canales a piano en la reproducción</numerusform>
        </translation>
    </message>
    <message>
        <source>Play / Stop</source>
        <translation>Reproducir / Detener</translation>
    </message>
    <message>
        <source>%1 cloned %2 into a new tab</source>
        <extracomment>%1 = MidiPilot or the MCP client, %2 = the title of the duplicated document</extracomment>
        <translation>%1 clonó %2 en una pestaña nueva</translation>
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
        <translation>Cambio de tempo</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Indicación de compás</translation>
    </message>
    <message>
        <source>Key Signature</source>
        <translation>Armadura</translation>
    </message>
    <message>
        <source>Program Change</source>
        <translation>Cambio de programa</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>Presión de tecla</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Presión de canal</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Texto</translation>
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
        <translation>(Desconocido)</translation>
    </message>
    <message>
        <source>From PR: %1</source>
        <translation>Del PR: %1</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir tempo conservando la duración...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Simplificar mapa de tempo...</translation>
    </message>
    <message>
        <source>Zoom to Fit</source>
        <translation>Ajustar zoom</translation>
    </message>
    <message>
        <source>Continue from Here with MidiCreator...</source>
        <translation>Continuar desde aquí con MidiCreator...</translation>
    </message>
    <message>
        <source>Continue from Here with MidiPilot...</source>
        <translation>Continuar desde aquí con MidiPilot...</translation>
    </message>
    <message>
        <source>Show Pick Window (MidiPilot Creator)</source>
        <translation>Mostrar ventana de elección (MidiPilot Creator)</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Seleccionar notas dudosas</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Comparar con la grabación...</translation>
    </message>
    <message>
        <source>Quantize Selection</source>
        <translation>Cuantizar selección</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load (selection)...</source>
        <translation>Auto-Fit de carga de voces (selección)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot about the selection</source>
        <translation>Preguntar a MidiPilot sobre la selección</translation>
    </message>
    <message>
        <source>Continue Selection with MidiCreator...</source>
        <translation>Continuar la selección con MidiCreator...</translation>
    </message>
    <message>
        <source>Re-pitch Selection with Orpheus...</source>
        <translation>Cambiar la altura de la selección con Orpheus...</translation>
    </message>
    <message>
        <source>Regenerate These Bars with MidiPilot...</source>
        <translation>Regenerar estos compases con MidiPilot...</translation>
    </message>
    <message>
        <source>Check Selection Against the Recording...</source>
        <translation>Comparar la selección con la grabación...</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transponer...</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Transponer una octava hacia arriba</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Transponer una octava hacia abajo</translation>
    </message>
    <message>
        <source>Move to Track</source>
        <translation>Mover a pista</translation>
    </message>
    <message>
        <source>Move to Channel</source>
        <translation>Mover a canal</translation>
    </message>
    <message>
        <source>Copy to Track</source>
        <translation>Copiar a pista</translation>
    </message>
    <message>
        <source>Copy to Channel</source>
        <translation>Copiar a canal</translation>
    </message>
    <message>
        <source>Scale Selection...</source>
        <translation>Escalar selección...</translation>
    </message>
    <message>
        <source>Export Selection as Audio...</source>
        <translation>Exportar selección como audio...</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Compás %1</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Batería)</translation>
    </message>
</context>
<context>
    <name>McpToggleWidget</name>
    <message>
        <source>MCP Server running on port %1 - click to stop</source>
        <translation>Servidor MCP en ejecución en el puerto %1 - haz clic para detenerlo</translation>
    </message>
    <message>
        <source>MCP Server stopped - click to start</source>
        <translation>Servidor MCP detenido - haz clic para iniciarlo</translation>
    </message>
</context>
<context>
    <name>MeasureTool</name>
    <message>
        <source>Insert Measures</source>
        <translation>Insertar compases</translation>
    </message>
    <message>
        <source>Number of measures:</source>
        <translation>Número de compases:</translation>
    </message>
    <message>
        <source>Insert measures</source>
        <translation>Insertar compases</translation>
    </message>
    <message>
        <source>Remove measures</source>
        <translation>Quitar compases</translation>
    </message>
</context>
<context>
    <name>MidiComposerBackend</name>
    <message>
        <source>The Space no longer offers the expected functions (lambda, lambda_1, run, finish_run) - its API has changed.</source>
        <translation>El Space ya no ofrece las funciones esperadas (lambda, lambda_1, run, finish_run) - su API ha cambiado.</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (%1 inputs, expected %2).</source>
        <translation>La función de generación del Space ha cambiado (%1 entradas, se esperaban %2).</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (input %1 is a %2, expected a %3).</source>
        <translation>La función de generación del Space ha cambiado (la entrada %1 es un %2, se esperaba un %3).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (%1 inputs, expected 2).</source>
        <translation>La función de resultado del Space ha cambiado (%1 entradas, se esperaban 2).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (it returns no files).</source>
        <translation>La función de resultado del Space ha cambiado (no devuelve archivos).</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>El Space no muestra ningún modelo.</translation>
    </message>
    <message>
        <source>Unknown model &quot;%1&quot;. Models: %2.</source>
        <translation>Modelo desconocido “%1”. Modelos: %2.</translation>
    </message>
    <message>
        <source>Instrument program %1 is out of range (0-%2, General MIDI order).</source>
        <translation>El programa de instrumento %1 está fuera de rango (0-%2, orden de General MIDI).</translation>
    </message>
    <message>
        <source>At most 15 instruments (got %1).</source>
        <translation>Como máximo 15 instrumentos (se recibieron %1).</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot;.</source>
        <translation>Instrumento desconocido “%1”.</translation>
    </message>
    <message>
        <source>Unknown drum kit &quot;%1&quot;. Drum kits: %2.</source>
        <translation>Kit de batería desconocido “%1”. Kits de batería: %2.</translation>
    </message>
    <message>
        <source>Unknown time signature &quot;%1&quot;. Accepted: %2.</source>
        <translation>Indicación de compás desconocida “%1”. Admitidas: %2.</translation>
    </message>
    <message>
        <source>Unknown key &quot;%1&quot;. Accepted: %2.</source>
        <translation>Tonalidad desconocida “%1”. Admitidas: %2.</translation>
    </message>
    <message>
        <source>Could not read the Space&apos;s configuration: %1</source>
        <translation>No se pudo leer la configuración del Space: %1</translation>
    </message>
    <message>
        <source>Reading the Space&apos;s configuration...</source>
        <translation>Leyendo la configuración del Space...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>Esperando a la GPU...</translation>
    </message>
    <message>
        <source>Collecting the variants...</source>
        <translation>Recopilando las variantes...</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>No hay material de prompt para continuar.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Subiendo el prompt...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Error al subir: %1</translation>
    </message>
    <message>
        <source>Collecting the variants failed - trying again in %1 s...</source>
        <translation>Error al recopilar las variantes - reintentando en %1 s...</translation>
    </message>
    <message>
        <source>The Space returned no MIDI files.</source>
        <translation>El Space no devolvió archivos MIDI.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>En cola: posición %1 de %2...</translation>
    </message>
    <message>
        <source>Generating...</source>
        <translation>Generando...</translation>
    </message>
    <message>
        <source>Generating... %1 %</source>
        <translation>Generando... %1 %</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Error en la descarga: %1</translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>Descargando %n variante...</numerusform>
            <numerusform>Descargando %n variantes...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%1 de %n variante no se pudo descargar (%2) - las otras %3 se conservan.</numerusform>
            <numerusform>%1 de %n variantes no se pudieron descargar (%2) - las otras %3 se conservan.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiCreatorWidget</name>
    <message>
        <source>Stops the run on this PC at its next step.</source>
        <translation>Detiene la ejecución en este PC en su siguiente paso.</translation>
    </message>
    <message>
        <source>Stops waiting. The Space finishes the run anyway and it still counts against the GPU quota.</source>
        <translation>Deja de esperar. El Space termina la ejecución de todos modos y sigue contando para la cuota de GPU.</translation>
    </message>
    <message>
        <source>%1
Model: %2</source>
        <translation>%1
Modelo: %2</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <source>Cancelled. The Space may still finish the run on its side.</source>
        <translation>Cancelado. Es posible que el Space aún termine la ejecución por su cuenta.</translation>
    </message>
    <message>
        <source>Generates MIDI with a music-generation model: continue your music, compose something new, or give a selection new pitches. Every run returns several variants.</source>
        <translation>Genera MIDI con un modelo de generación de música: continúa tu música, compón algo nuevo o da nuevas alturas a una selección. Cada ejecución devuelve varias variantes.</translation>
    </message>
    <message>
        <source>Space: not checked</source>
        <translation>Space: sin comprobar</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Comprobar</translation>
    </message>
    <message>
        <source>Check whether the Space is running and read its models</source>
        <translation>Comprobar si el Space está en ejecución y leer sus modelos</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelos...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modelos que se ejecutan dentro del editor: descargar, buscar en Hugging Face, añadir tu propia carpeta</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message>
        <source>Continue</source>
        <extracomment>a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)</extracomment>
        <translation>Continuar</translation>
    </message>
    <message>
        <source>Compose new</source>
        <translation>Componer nuevo</translation>
    </message>
    <message>
        <source>Re-pitch</source>
        <translation>Cambiar altura</translation>
    </message>
    <message>
        <source>New pitches for the selected notes, chosen by Orpheus on this PC from the music around them: rhythm, lengths, velocities and instruments stay (a native Orpheus model).</source>
        <translation>Nuevas alturas para las notas seleccionadas, elegidas por Orpheus en este PC a partir de la música que las rodea: el ritmo, las duraciones, las velocities y los instrumentos se mantienen (un modelo Orpheus nativo).</translation>
    </message>
    <message>
        <source>Re-pitching needs an Orpheus model running on this PC, and this build has no ONNX Runtime to run one.</source>
        <translation>Cambiar la altura requiere un modelo Orpheus que se ejecute en este PC, y esta versión no incluye ONNX Runtime para ejecutarlo.</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Selección</translation>
    </message>
    <message>
        <source>Bars before the cursor:</source>
        <translation>Compases antes del cursor:</translation>
    </message>
    <message>
        <source>Bars before the selection the model hears:</source>
        <translation>Compases antes de la selección que oye el modelo:</translation>
    </message>
    <message>
        <source>Compose</source>
        <extracomment>the settings of the mode &quot;Compose new&quot;, as a verb: write new music from scratch</extracomment>
        <translation>Componer</translation>
    </message>
    <message>
        <source>Filter instruments...</source>
        <translation>Filtrar instrumentos...</translation>
    </message>
    <message>
        <source>From document</source>
        <translation>Del documento</translation>
    </message>
    <message>
        <source>Check the instruments the open document uses</source>
        <translation>Marcar los instrumentos que usa el documento abierto</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Borrar</translation>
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
        <translation>El tempo que se pide al modelo; todo hacia abajo = lo elige él.</translation>
    </message>
    <message>
        <source>Drums:</source>
        <translation>Batería:</translation>
    </message>
    <message>
        <source>Tempo:</source>
        <translation>Tempo:</translation>
    </message>
    <message>
        <source>Meter:</source>
        <translation>Compás:</translation>
    </message>
    <message>
        <source>Key:</source>
        <translation>Tonalidad:</translation>
    </message>
    <message>
        <source>Generation</source>
        <translation>Generación</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Longitud</translation>
    </message>
    <message>
        <source>Number of MIDI events to generate (more events = longer result and more GPU time)</source>
        <translation>Número de eventos MIDI que generar (más eventos = resultado más largo y más tiempo de GPU)</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>Temperatura</translation>
    </message>
    <message>
        <source>How freely the model chooses: lower stays closer to the prompt and the style, higher takes more chances.</source>
        <translation>Con cuánta libertad elige el modelo: un valor menor se mantiene más cerca del prompt y del estilo; uno mayor arriesga más.</translation>
    </message>
    <message>
        <source>Top-p</source>
        <translation>Top-p</translation>
    </message>
    <message>
        <source>Only the most likely next events that together reach this share are considered.</source>
        <translation>Solo se consideran los siguientes eventos más probables que juntos alcanzan esta proporción.</translation>
    </message>
    <message>
        <source>Top-k</source>
        <translation>Top-k</translation>
    </message>
    <message>
        <source>Only this many of the most likely next events are considered.</source>
        <translation>Solo se consideran este número de los siguientes eventos más probables.</translation>
    </message>
    <message>
        <source>random</source>
        <extracomment>the seed field at its lowest value: each run uses a new random seed</extracomment>
        <translation>aleatorio</translation>
    </message>
    <message>
        <source>Seed:</source>
        <translation>Seed:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Generar</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Variants</source>
        <translation>Variantes</translation>
    </message>
    <message>
        <source>The runs that are kept - this tab&apos;s, MidiPilot&apos;s, MCP clients&apos;, the Song Plan&apos;s. The list below shows the selected one.</source>
        <translation>Las ejecuciones que se conservan: las de esta pestaña, las de MidiPilot, las de los clientes MCP y las del Song Plan. La lista de abajo muestra la seleccionada.</translation>
    </message>
    <message>
        <source>Open as tab</source>
        <translation>Abrir como pestaña</translation>
    </message>
    <message>
        <source>Open the variant as a new untitled document (double-click)</source>
        <translation>Abrir la variante como un documento nuevo sin título (doble clic)</translation>
    </message>
    <message>
        <source>Insert into source</source>
        <translation>Insertar en el origen</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels - one undo step</source>
        <translation>Añade las notas nuevas de la variante al documento de origen, en las pistas que reproducen esos canales - un solo paso de deshacer</translation>
    </message>
    <message>
        <source>As new tracks</source>
        <translation>Como pistas nuevas</translation>
    </message>
    <message>
        <source>Insert the new notes into one new track per channel instead of the tracks that play those channels.</source>
        <translation>Inserta las notas nuevas en una pista nueva por canal, en lugar de en las pistas que reproducen esos canales.</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Reproducir</translation>
    </message>
    <message>
        <source>Plays the variant on its own, with its own instruments - a continuation together with the bars it continued from</source>
        <translation>Reproduce la variante sola, con sus propios instrumentos - una continuación junto con los compases de los que continúa</translation>
    </message>
    <message>
        <source>Play New Part</source>
        <translation>Reproducir parte nueva</translation>
    </message>
    <message>
        <source>Plays a continuation from where the source ended: only what is new</source>
        <translation>Reproduce una continuación desde donde terminó el origen: solo lo nuevo</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may generate, and where the models on this PC run - set in Settings &gt; MIDI Models.
With a Space model the prompt material (the selection or the bars) is sent to that server; with a model on this PC nothing leaves the machine.</source>
        <translation>Adónde van las ejecuciones, de quién es la cuota de GPU que usan, si MidiPilot y los clientes MCP pueden generar y dónde se ejecutan los modelos de este PC - se configura en Configuración &gt; Modelos MIDI.
Con un modelo de Space, el material del prompt (la selección o los compases) se envía a ese servidor; con un modelo de este PC no sale nada de la máquina.</translation>
    </message>
    <message>
        <source>Servers: %1</source>
        <translation>Servidores: %1</translation>
    </message>
    <message>
        <source>Account: %1</source>
        <translation>Cuenta: %1</translation>
    </message>
    <message>
        <source>AI tools: %1</source>
        <translation>Herramientas de IA: %1</translation>
    </message>
    <message>
        <source>on</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>activado</translation>
    </message>
    <message>
        <source>off</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>desactivado</translation>
    </message>
    <message>
        <source>Models on this PC: %1</source>
        <translation>Modelos en este PC: %1</translation>
    </message>
    <message>
        <source>Settings...</source>
        <translation>Configuración...</translation>
    </message>
    <message>
        <source>A generation is running - check again when it is done.</source>
        <translation>Hay una generación en curso - vuelve a comprobar cuando termine.</translation>
    </message>
    <message>
        <source>Custom server - reading its configuration...</source>
        <translation>Servidor personalizado - leyendo su configuración...</translation>
    </message>
    <message>
        <source>Space: checking...</source>
        <translation>Space: comprobando...</translation>
    </message>
    <message>
        <source>Space: status unknown (%1)</source>
        <translation>Space: estado desconocido (%1)</translation>
    </message>
    <message>
        <source>Space: %1</source>
        <translation>Space: %1</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>desconocido</translation>
    </message>
    <message>
        <source>(Space default)</source>
        <translation>(predeterminado del Space)</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer (asigalov61): 10 variants, the strongest continuation; top-k and the seed do not apply.</source>
        <translation>Orpheus Music Transformer (asigalov61): 10 variantes, la continuación más potente; top-k y el seed no se aplican.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 10 variants, the strongest continuation; no Python, no server, no quota; top-k does not apply.</source>
        <translation>Orpheus Music Transformer dentro del editor en este PC (procesador o tarjeta gráfica, según Configuración &gt; Modelos MIDI): 10 variantes, la continuación más potente; sin Python, sin servidor, sin cuota; top-k no se aplica.</translation>
    </message>
    <message>
        <source>Runs inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 8 variants, no Python, no server, no quota.</source>
        <translation>Se ejecuta dentro del editor en este PC (procesador o tarjeta gráfica, según Configuración &gt; Modelos MIDI): 8 variantes, sin Python, sin servidor, sin cuota.</translation>
    </message>
    <message>
        <source>%1 - not installed</source>
        <translation>%1 - no instalado</translation>
    </message>
    <message>
        <source>This model is not installed on this PC any more: &quot;Models...&quot; downloads it again, or choose another one.</source>
        <translation>Este modelo ya no está instalado en este PC: “Modelos...” lo descarga de nuevo, o elige otro.</translation>
    </message>
    <message>
        <source>The model chosen last. It is not in the list (yet): Check reads the server&apos;s models.</source>
        <translation>El último modelo elegido. Todavía no está en la lista: Comprobar lee los modelos del servidor.</translation>
    </message>
    <message>
        <source>Orpheus does not use top-k: it chooses by top-p alone.</source>
        <translation>Orpheus no usa top-k: elige solo por top-p.</translation>
    </message>
    <message>
        <source>The same seed with the same settings and prompt repeats a run; random = a new one every time.</source>
        <translation>El mismo seed con los mismos ajustes y prompt repite una ejecución; aleatorio = una nueva cada vez.</translation>
    </message>
    <message>
        <source>The Orpheus Space chooses its own seed: a run cannot be repeated with it.</source>
        <translation>El Space de Orpheus elige su propio seed: con él no se puede repetir una ejecución.</translation>
    </message>
    <message>
        <source>Orpheus takes at most 1.0.</source>
        <translation>Orpheus admite como máximo 1.0.</translation>
    </message>
    <message>
        <source>Re-pitching needs a native Orpheus model: download one in &quot;Models...&quot;.</source>
        <translation>Cambiar la altura requiere un modelo Orpheus nativo: descarga uno en “Modelos...”.</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: &quot;%1&quot; is the chosen model now.</source>
        <translation>Cambiar la altura se hace con un modelo Orpheus nativo: ahora el modelo elegido es “%1”.</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>No hay ningún documento abierto.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches (read when you click Generate).</source>
        <translation>Selecciona las notas que deben recibir nuevas alturas (se leen al hacer clic en Generar).</translation>
    </message>
    <message>
        <source>Choose a native Orpheus model above (&quot;Models...&quot; adds one).</source>
        <translation>Elige arriba un modelo Orpheus nativo (“Modelos...” añade uno).</translation>
    </message>
    <message>
        <source>Select the notes to continue (the selection is read when you click Generate).</source>
        <translation>Selecciona las notas que continuar (la selección se lee al hacer clic en Generar).</translation>
    </message>
    <message>
        <source>The cursor is at the very start: there is nothing before it to continue. Move it after the music (or right-click the ruler there).</source>
        <translation>El cursor está justo al principio: no hay nada antes que continuar. Muévelo después de la música (o haz clic derecho en la regla ahí).</translation>
    </message>
    <message>
        <source>No instruments: the model chooses</source>
        <translation>Sin instrumentos: elige el modelo</translation>
    </message>
    <message>
        <source>the MidiCreator tab</source>
        <translation>la pestaña MidiCreator</translation>
    </message>
    <message>
        <source>%1 started a generation (job #%2)...</source>
        <translation>%1 inició una generación (tarea #%2)...</translation>
    </message>
    <message>
        <source>Failed: %1</source>
        <translation>Error: %1</translation>
    </message>
    <message>
        <source>
For your own account&apos;s GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models.</source>
        <translation>
Para usar la cuota de GPU de tu propia cuenta, añade un perfil de Hugging Face en Configuración &gt; MidiPilot AI (URL base https://router.huggingface.co/v1) y elígelo en Configuración &gt; Modelos MIDI.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now.</source>
        <translation>
La cuota de GPU de tu cuenta de Hugging Face está agotada por ahora.</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>continuar</translation>
    </message>
    <message>
        <source>re-pitch</source>
        <translation>cambiar altura</translation>
    </message>
    <message>
        <source>compose</source>
        <translation>componer</translation>
    </message>
    <message>
        <source>running</source>
        <translation>en curso</translation>
    </message>
    <message>
        <source>failed</source>
        <translation>error</translation>
    </message>
    <message>
        <source>#%1 %2 - %3 (%4)</source>
        <translation>#%1 %2 - %3 (%4)</translation>
    </message>
    <message>
        <source>No runs yet</source>
        <translation>Aún no hay ejecuciones</translation>
    </message>
    <message>
        <source>Opened as &quot;%1&quot;.</source>
        <translation>Abierto como “%1”.</translation>
    </message>
    <message>
        <source>Insert is for Continue results. Open this variant as a tab and copy what you like.</source>
        <translation>Insertar es para resultados de Continuar. Abre esta variante como pestaña y copia lo que te guste.</translation>
    </message>
    <message>
        <source>This run belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself. Open it as a tab to look at it.</source>
        <translation>Esta ejecución pertenece al Song Plan o al Creator de MidiPilot, que colocó su variante por su cuenta. Ábrela como pestaña para verla.</translation>
    </message>
    <message>
        <source>The source document was closed - open the variant as a tab instead.</source>
        <translation>Se cerró el documento de origen - abre la variante como pestaña.</translation>
    </message>
    <message>
        <source>Switch to the source document&apos;s tab first.</source>
        <translation>Cambia primero a la pestaña del documento de origen.</translation>
    </message>
    <message>
        <source>into %1</source>
        <translation>en %1</translation>
    </message>
    <message>
        <source>v%1 plays from its new part.</source>
        <translation>v%1 se reproduce desde su parte nueva.</translation>
    </message>
    <message>
        <source>v%1 plays.</source>
        <translation>v%1 se reproduce.</translation>
    </message>
    <message>
        <source>Apply to source</source>
        <translation>Aplicar al origen</translation>
    </message>
    <message>
        <source>The Song Plan or MidiPilot&apos;s Creator placed this run&apos;s variants itself - inserting one again would place it twice. Open it as a tab to look at it.</source>
        <translation>El Song Plan o el Creator de MidiPilot colocó por su cuenta las variantes de esta ejecución - insertar una otra vez la colocaría dos veces. Ábrela como pestaña para verla.</translation>
    </message>
    <message>
        <source>Give the selected notes of the source document this variant&apos;s pitches - one undo step</source>
        <translation>Da a las notas seleccionadas del documento de origen las alturas de esta variante - un solo paso de deshacer</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels (or as new tracks) - one undo step</source>
        <translation>Añade las notas nuevas de la variante al documento de origen, en las pistas que reproducen esos canales (o como pistas nuevas) - un solo paso de deshacer</translation>
    </message>
    <message numerus="yes">
        <source>Configuration read: %n model(s), %1.</source>
        <translation>
            <numerusform>Configuración leída: %n modelo, %1.</numerusform>
            <numerusform>Configuración leída: %n modelos, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n instrument(s)</source>
        <comment>Configuration read: %n model(s), %1.</comment>
        <translation>
            <numerusform>%n instrumento</numerusform>
            <numerusform>%n instrumentos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.</source>
        <translation>
            <numerusform>La %n nota seleccionada recibe una nueva altura; Orpheus oye %1 antes de ella y todo lo que suena a la vez.</numerusform>
            <numerusform>Las %n notas seleccionadas reciben nuevas alturas; Orpheus oye %1 antes de ellas y todo lo que suena a la vez.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Orpheus hears %1 before them</comment>
        <extracomment>inserted as %1 into &quot;The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.&quot;</extracomment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) are the prompt; the model continues after them.</source>
        <translation>
            <numerusform>La %n nota seleccionada es el prompt; el modelo continúa después de ella.</numerusform>
            <numerusform>Las %n notas seleccionadas son el prompt; el modelo continúa después de ellas.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Cursor in bar %1: the %n bar(s) before it are the prompt (move the cursor or right-click the ruler to choose the position).</source>
        <translation>
            <numerusform>Cursor en el compás %1: el compás anterior (%n) es el prompt (mueve el cursor o haz clic derecho en la regla para elegir la posición).</numerusform>
            <numerusform>Cursor en el compás %1: los %n compases anteriores son el prompt (mueve el cursor o haz clic derecho en la regla para elegir la posición).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of max. %n instrument(s)</source>
        <translation>
            <numerusform>%1 de máx. %n instrumento</numerusform>
            <numerusform>%1 de máx. %n instrumentos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>At most %n instrument(s).</source>
        <translation>
            <numerusform>Como máximo %n instrumento.</numerusform>
            <numerusform>Como máximo %n instrumentos.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt was shortened by %n bar(s) to fit the model.</source>
        <translation>
            <numerusform>El prompt se acortó en %n compás para ajustarse al modelo.</numerusform>
            <numerusform>El prompt se acortó en %n compases para ajustarse al modelo.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only %1 of the %n selected note(s) reach the model: the selection is longer than one run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.</source>
        <translation>
            <numerusform>Solo %1 de la %n nota seleccionada llega al modelo: la selección es más larga de lo que lee una ejecución, así que las primeras %2 conservan sus alturas. Selecciona menos compases para cambiar también su altura.</numerusform>
            <numerusform>Solo %1 de las %n notas seleccionadas llegan al modelo: la selección es más larga de lo que lee una ejecución, así que las primeras %2 conservan sus alturas. Selecciona menos compases para cambiar también su altura.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The model hears %n bar(s) less before the selection than asked for: more did not fit into one run.</source>
        <translation>
            <numerusform>El modelo oye %n compás menos antes de la selección de lo pedido: no cupo más en una ejecución.</numerusform>
            <numerusform>El modelo oye %n compases menos antes de la selección de lo pedido: no cupo más en una ejecución.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.</source>
        <translation>
            <numerusform>La tarea #%1 (%2) ha terminado: %n variante - elígela en la lista de tareas para verla.</numerusform>
            <numerusform>La tarea #%1 (%2) ha terminado: %n variantes - elige la tarea en la lista para verlas.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s (seed %3) with %4.</source>
        <translation>
            <numerusform>Tarea #%1: %n variante en %2 s (seed %3) con %4.</numerusform>
            <numerusform>Tarea #%1: %n variantes en %2 s (seed %3) con %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s with %3.</source>
        <translation>
            <numerusform>Tarea #%1: %n variante en %2 s con %3.</numerusform>
            <numerusform>Tarea #%1: %n variantes en %2 s con %3.</numerusform>
        </translation>
    </message>
    <message>
        <source>Started by %1.</source>
        <translation>Iniciada por %1.</translation>
    </message>
    <message>
        <source>Insert one into the source (Ctrl+Z removes it again) or open it as a tab.</source>
        <translation>Inserta una en el origen (Ctrl+Z la quita de nuevo) o ábrela como pestaña.</translation>
    </message>
    <message>
        <source>Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.</source>
        <translation>Aplica una al origen (Ctrl+Z restaura las alturas) o ábrela como pestaña para escucharla.</translation>
    </message>
    <message>
        <source>Open one as a tab.</source>
        <translation>Abre una como pestaña.</translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %2 of %n pitch(es) changed</source>
        <translation>
            <numerusform>v%1 - %2 de %n altura cambiada</numerusform>
            <numerusform>v%1 - %2 de %n alturas cambiadas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n nota nueva, compases %2-%3</numerusform>
            <numerusform>v%1 - %n notas nuevas, compases %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n nota, compases %2-%3</numerusform>
            <numerusform>v%1 - %n notas, compases %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s)</source>
        <translation>
            <numerusform>v%1 - %n nota nueva</numerusform>
            <numerusform>v%1 - %n notas nuevas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s)</source>
        <translation>
            <numerusform>v%1 - %n nota</numerusform>
            <numerusform>v%1 - %n notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n variant(s)</source>
        <translation>
            <numerusform>%n variante</numerusform>
            <numerusform>%n variantes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Applied v%1: %n note(s) got new pitches. Ctrl+Z restores them in one step.</source>
        <translation>
            <numerusform>Se aplicó v%1: %n nota recibió una nueva altura. Ctrl+Z la restaura en un solo paso.</numerusform>
            <numerusform>Se aplicó v%1: %n notas recibieron nuevas alturas. Ctrl+Z las restaura en un solo paso.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were changed or removed since and were left alone.</source>
        <translation>
            <numerusform>%n nota se cambió o se quitó desde entonces y se dejó como estaba.</numerusform>
            <numerusform>%n notas se cambiaron o se quitaron desde entonces y se dejaron como estaban.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>into %1 and %n new track(s)</source>
        <translation>
            <numerusform>en %1 y %n pista nueva</numerusform>
            <numerusform>en %1 y %n pistas nuevas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>in %n new track(s)</source>
        <translation>
            <numerusform>en %n pista nueva</numerusform>
            <numerusform>en %n pistas nuevas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.</source>
        <translation>
            <numerusform>Se insertó v%1: %n nota %2, compases %3-%4. Ctrl+Z la quita en un solo paso.</numerusform>
            <numerusform>Se insertó v%1: %n notas %2, compases %3-%4. Ctrl+Z las quita en un solo paso.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on instruments the prompt does not have were left out.</source>
        <translation>
            <numerusform>Se dejó fuera %n nota de instrumentos que el prompt no tiene.</numerusform>
            <numerusform>Se dejaron fuera %n notas de instrumentos que el prompt no tiene.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were left out: a note of the same key starts there already.</source>
        <translation>
            <numerusform>Se dejó fuera %n nota: ya empieza ahí una nota de la misma tecla.</numerusform>
            <numerusform>Se dejaron fuera %n notas: ya empieza ahí una nota de la misma tecla.</numerusform>
        </translation>
    </message>
    <message>
        <source>Space: %1 - the first run wakes it up (can take a minute)</source>
        <translation>Space: %1 - la primera ejecución lo despierta (puede tardar un minuto)</translation>
    </message>
    <message>
        <source>Space: %1 - the owner has paused it, generation is not possible</source>
        <translation>Space: %1 - su propietario lo ha pausado, no se puede generar</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>The new part starts before bar %1, where the prompt ended.</source>
        <translation>La parte nueva empieza antes del compás %1, donde terminó el prompt.</translation>
    </message>
</context>
<context>
    <name>MidiFile</name>
    <message>
        <source>undefined</source>
        <translation>indefinido</translation>
    </message>
    <message>
        <source>File opened</source>
        <translation>Archivo abierto</translation>
    </message>
    <message>
        <source>Acoustic Grand Piano</source>
        <translation>Piano de cola acústico</translation>
    </message>
    <message>
        <source>Bright Acoustic Piano</source>
        <translation>Piano acústico brillante</translation>
    </message>
    <message>
        <source>Electric Grand Piano</source>
        <translation>Piano de cola eléctrico</translation>
    </message>
    <message>
        <source>Honky-tonk Piano</source>
        <translation>Piano honky-tonk</translation>
    </message>
    <message>
        <source>Electric Piano 1</source>
        <translation>Piano eléctrico 1</translation>
    </message>
    <message>
        <source>Electric Piano 2</source>
        <translation>Piano eléctrico 2</translation>
    </message>
    <message>
        <source>Harpsichord</source>
        <translation>Clavicémbalo</translation>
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
        <translation>Caja de música</translation>
    </message>
    <message>
        <source>Vibraphone</source>
        <translation>Vibráfono</translation>
    </message>
    <message>
        <source>Marimba</source>
        <translation>Marimba</translation>
    </message>
    <message>
        <source>Xylophone</source>
        <translation>Xilófono</translation>
    </message>
    <message>
        <source>Tubular Bells</source>
        <translation>Campanas tubulares</translation>
    </message>
    <message>
        <source>Dulcimer</source>
        <translation>Dulcémele</translation>
    </message>
    <message>
        <source>Drawbar Organ</source>
        <translation>Órgano de tiradores</translation>
    </message>
    <message>
        <source>Percussive Organ</source>
        <translation>Órgano percusivo</translation>
    </message>
    <message>
        <source>Rock Organ</source>
        <translation>Órgano de rock</translation>
    </message>
    <message>
        <source>Church Organ</source>
        <translation>Órgano de iglesia</translation>
    </message>
    <message>
        <source>Reed Organ</source>
        <translation>Armonio</translation>
    </message>
    <message>
        <source>Accordion</source>
        <translation>Acordeón</translation>
    </message>
    <message>
        <source>Harmonica</source>
        <translation>Armónica</translation>
    </message>
    <message>
        <source>Tango Accordion</source>
        <translation>Acordeón de tango</translation>
    </message>
    <message>
        <source>Acoustic Guitar (nylon)</source>
        <translation>Guitarra acústica (nailon)</translation>
    </message>
    <message>
        <source>Acoustic Guitar (steel)</source>
        <translation>Guitarra acústica (acero)</translation>
    </message>
    <message>
        <source>Electric Guitar (jazz)</source>
        <translation>Guitarra eléctrica (jazz)</translation>
    </message>
    <message>
        <source>Electric Guitar (clean)</source>
        <translation>Guitarra eléctrica (limpia)</translation>
    </message>
    <message>
        <source>Electric Guitar (muted)</source>
        <translation>Guitarra eléctrica (apagada)</translation>
    </message>
    <message>
        <source>Overdriven Guitar</source>
        <translation>Guitarra saturada</translation>
    </message>
    <message>
        <source>Distortion Guitar</source>
        <translation>Guitarra distorsionada</translation>
    </message>
    <message>
        <source>Guitar harmonics</source>
        <translation>Armónicos de guitarra</translation>
    </message>
    <message>
        <source>Acoustic Bass</source>
        <translation>Bajo acústico</translation>
    </message>
    <message>
        <source>Electric Bass (finger)</source>
        <translation>Bajo eléctrico (dedos)</translation>
    </message>
    <message>
        <source>Electric Bass (pick)</source>
        <translation>Bajo eléctrico (púa)</translation>
    </message>
    <message>
        <source>Fretless Bass</source>
        <translation>Bajo sin trastes</translation>
    </message>
    <message>
        <source>Slap Bass 1</source>
        <translation>Bajo slap 1</translation>
    </message>
    <message>
        <source>Slap Bass 2</source>
        <translation>Bajo slap 2</translation>
    </message>
    <message>
        <source>Synth Bass 1</source>
        <translation>Bajo sintetizado 1</translation>
    </message>
    <message>
        <source>Synth Bass 2</source>
        <translation>Bajo sintetizado 2</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violín</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Viola</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Violonchelo</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Contrabajo</translation>
    </message>
    <message>
        <source>Tremolo Strings</source>
        <translation>Cuerdas con trémolo</translation>
    </message>
    <message>
        <source>Pizzicato Strings</source>
        <translation>Cuerdas con pizzicato</translation>
    </message>
    <message>
        <source>Orchestral Harp</source>
        <translation>Arpa orquestal</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Timbales</translation>
    </message>
    <message>
        <source>String Ensemble 1</source>
        <translation>Conjunto de cuerdas 1</translation>
    </message>
    <message>
        <source>String Ensemble 2</source>
        <translation>Conjunto de cuerdas 2</translation>
    </message>
    <message>
        <source>Synth Strings 1</source>
        <translation>Cuerdas sintetizadas 1</translation>
    </message>
    <message>
        <source>Synth Strings 2</source>
        <translation>Cuerdas sintetizadas 2</translation>
    </message>
    <message>
        <source>Choir Aahs</source>
        <translation>Coro “aah”</translation>
    </message>
    <message>
        <source>Voice Oohs</source>
        <translation>Voces “ooh”</translation>
    </message>
    <message>
        <source>Synth Choir</source>
        <translation>Coro sintetizado</translation>
    </message>
    <message>
        <source>Orchestra Hit</source>
        <translation>Golpe de orquesta</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompeta</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Trombón</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>Muted Trumpet</source>
        <translation>Trompeta con sordina</translation>
    </message>
    <message>
        <source>French Horn</source>
        <translation>Trompa</translation>
    </message>
    <message>
        <source>Brass Section</source>
        <translation>Sección de metales</translation>
    </message>
    <message>
        <source>Synth Brass 1</source>
        <translation>Metales sintetizados 1</translation>
    </message>
    <message>
        <source>Synth Brass 2</source>
        <translation>Metales sintetizados 2</translation>
    </message>
    <message>
        <source>Soprano Sax</source>
        <translation>Saxo soprano</translation>
    </message>
    <message>
        <source>Alto Sax</source>
        <translation>Saxo alto</translation>
    </message>
    <message>
        <source>Tenor Sax</source>
        <translation>Saxo tenor</translation>
    </message>
    <message>
        <source>Baritone Sax</source>
        <translation>Saxo barítono</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Oboe</translation>
    </message>
    <message>
        <source>English Horn</source>
        <translation>Corno inglés</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Fagot</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Clarinete</translation>
    </message>
    <message>
        <source>Piccolo</source>
        <translation>Flautín</translation>
    </message>
    <message>
        <source>Flute</source>
        <translation>Flauta</translation>
    </message>
    <message>
        <source>Recorder</source>
        <translation>Flauta dulce</translation>
    </message>
    <message>
        <source>Pan Flute</source>
        <translation>Flauta de Pan</translation>
    </message>
    <message>
        <source>Blown Bottle</source>
        <translation>Botella soplada</translation>
    </message>
    <message>
        <source>Shakuhachi</source>
        <translation>Shakuhachi</translation>
    </message>
    <message>
        <source>Whistle</source>
        <translation>Silbido</translation>
    </message>
    <message>
        <source>Ocarina</source>
        <translation>Ocarina</translation>
    </message>
    <message>
        <source>Lead 1 (square)</source>
        <translation>Lead 1 (onda cuadrada)</translation>
    </message>
    <message>
        <source>Lead 2 (sawtooth)</source>
        <translation>Lead 2 (diente de sierra)</translation>
    </message>
    <message>
        <source>Lead 3 (calliope)</source>
        <translation>Lead 3 (calíope)</translation>
    </message>
    <message>
        <source>Lead 4 (chiff)</source>
        <translation>Lead 4 (chiff)</translation>
    </message>
    <message>
        <source>Lead 5 (charang)</source>
        <translation>Lead 5 (charang)</translation>
    </message>
    <message>
        <source>Lead 6 (voice)</source>
        <translation>Lead 6 (voz)</translation>
    </message>
    <message>
        <source>Lead 7 (fifths)</source>
        <translation>Lead 7 (quintas)</translation>
    </message>
    <message>
        <source>Lead 8 (bass + lead)</source>
        <translation>Lead 8 (bajo + lead)</translation>
    </message>
    <message>
        <source>Pad 1 (new age)</source>
        <translation>Pad 1 (new age)</translation>
    </message>
    <message>
        <source>Pad 2 (warm)</source>
        <translation>Pad 2 (cálido)</translation>
    </message>
    <message>
        <source>Pad 3 (polysynth)</source>
        <translation>Pad 3 (polysynth)</translation>
    </message>
    <message>
        <source>Pad 4 (choir)</source>
        <translation>Pad 4 (coro)</translation>
    </message>
    <message>
        <source>Pad 5 (bowed)</source>
        <translation>Pad 5 (con arco)</translation>
    </message>
    <message>
        <source>Pad 6 (metallic)</source>
        <translation>Pad 6 (metálico)</translation>
    </message>
    <message>
        <source>Pad 7 (halo)</source>
        <translation>Pad 7 (halo)</translation>
    </message>
    <message>
        <source>Pad 8 (sweep)</source>
        <translation>Pad 8 (barrido)</translation>
    </message>
    <message>
        <source>FX 1 (rain)</source>
        <translation>FX 1 (lluvia)</translation>
    </message>
    <message>
        <source>FX 2 (soundtrack)</source>
        <translation>FX 2 (banda sonora)</translation>
    </message>
    <message>
        <source>FX 3 (crystal)</source>
        <translation>FX 3 (cristal)</translation>
    </message>
    <message>
        <source>FX 4 (atmosphere)</source>
        <translation>FX 4 (atmósfera)</translation>
    </message>
    <message>
        <source>FX 5 (brightness)</source>
        <translation>FX 5 (brillo)</translation>
    </message>
    <message>
        <source>FX 6 (goblins)</source>
        <translation>FX 6 (duendes)</translation>
    </message>
    <message>
        <source>FX 7 (echoes)</source>
        <translation>FX 7 (ecos)</translation>
    </message>
    <message>
        <source>FX 8 (sci-fi)</source>
        <translation>FX 8 (ciencia ficción)</translation>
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
        <translation>Gaita</translation>
    </message>
    <message>
        <source>Fiddle</source>
        <translation>Violín popular (fiddle)</translation>
    </message>
    <message>
        <source>Shanai</source>
        <translation>Shehnai</translation>
    </message>
    <message>
        <source>Tinkle Bell</source>
        <translation>Campanilla</translation>
    </message>
    <message>
        <source>Agogo</source>
        <translation>Agogó</translation>
    </message>
    <message>
        <source>Steel Drums</source>
        <translation>Tambores de acero</translation>
    </message>
    <message>
        <source>Woodblock</source>
        <translation>Bloque de madera</translation>
    </message>
    <message>
        <source>Taiko Drum</source>
        <translation>Tambor taiko</translation>
    </message>
    <message>
        <source>Melodic Tom</source>
        <translation>Tom melódico</translation>
    </message>
    <message>
        <source>Synth Drum</source>
        <translation>Tambor sintetizado</translation>
    </message>
    <message>
        <source>Reverse Cymbal</source>
        <translation>Platillo invertido</translation>
    </message>
    <message>
        <source>Guitar Fret Noise</source>
        <translation>Ruido de trastes</translation>
    </message>
    <message>
        <source>Breath Noise</source>
        <translation>Sonido de respiración</translation>
    </message>
    <message>
        <source>Seashore</source>
        <translation>Orilla del mar</translation>
    </message>
    <message>
        <source>Bird Tweet</source>
        <translation>Canto de pájaros</translation>
    </message>
    <message>
        <source>Telephone Ring</source>
        <translation>Timbre de teléfono</translation>
    </message>
    <message>
        <source>Helicopter</source>
        <translation>Helicóptero</translation>
    </message>
    <message>
        <source>Applause</source>
        <translation>Aplausos</translation>
    </message>
    <message>
        <source>Gunshot</source>
        <translation>Disparo</translation>
    </message>
    <message>
        <source>out of range</source>
        <translation>fuera de rango</translation>
    </message>
    <message>
        <source>Bank Select (MSB)</source>
        <translation>Bank Select (MSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (MSB)</source>
        <translation>Rueda de modulación (MSB)</translation>
    </message>
    <message>
        <source>Breath Controller (MSB)</source>
        <translation>Controlador de soplo (MSB)</translation>
    </message>
    <message>
        <source>Foot Controller (MSB)</source>
        <translation>Controlador de pedal (MSB)</translation>
    </message>
    <message>
        <source>Portamento Time (MSB)</source>
        <translation>Tiempo de portamento (MSB)</translation>
    </message>
    <message>
        <source>Data Entry (MSB)</source>
        <translation>Entrada de datos (MSB)</translation>
    </message>
    <message>
        <source>Channel Volume (MSB)</source>
        <translation>Volumen de canal (MSB)</translation>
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
        <translation>Expresión (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (MSB)</source>
        <translation>Control de efectos 1 (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (MSB)</source>
        <translation>Control de efectos 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (MSB)</source>
        <translation>Controlador de propósito general 1 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (MSB)</source>
        <translation>Controlador de propósito general 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (MSB)</source>
        <translation>Controlador de propósito general 3 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (MSB)</source>
        <translation>Controlador de propósito general 4 (MSB)</translation>
    </message>
    <message>
        <source>Bank Select (LSB)</source>
        <translation>Bank Select (LSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (LSB)</source>
        <translation>Rueda de modulación (LSB)</translation>
    </message>
    <message>
        <source>Breath Controller (LSB)</source>
        <translation>Controlador de soplo (LSB)</translation>
    </message>
    <message>
        <source>Foot Controller (LSB)</source>
        <translation>Controlador de pedal (LSB)</translation>
    </message>
    <message>
        <source>Portamento Time (LSB)</source>
        <translation>Tiempo de portamento (LSB)</translation>
    </message>
    <message>
        <source>Channel Volume (LSB)</source>
        <translation>Volumen de canal (LSB)</translation>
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
        <translation>Expresión (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (LSB)</source>
        <translation>Control de efectos 1 (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (LSB)</source>
        <translation>Control de efectos 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (LSB)</source>
        <translation>Controlador de propósito general 1 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (LSB)</source>
        <translation>Controlador de propósito general 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (LSB)</source>
        <translation>Controlador de propósito general 3 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (LSB)</source>
        <translation>Controlador de propósito general 4 (LSB)</translation>
    </message>
    <message>
        <source>Sustain Pedal</source>
        <translation>Pedal de sustain</translation>
    </message>
    <message>
        <source>Portamento On/Off</source>
        <translation>Portamento activado/desactivado</translation>
    </message>
    <message>
        <source>Sostenuto</source>
        <translation>Sostenuto</translation>
    </message>
    <message>
        <source>Soft Pedal</source>
        <translation>Pedal suave</translation>
    </message>
    <message>
        <source>Legato Footswitch</source>
        <translation>Interruptor de legato</translation>
    </message>
    <message>
        <source>Hold 2</source>
        <translation>Retención 2</translation>
    </message>
    <message>
        <source>Sound Controller 1</source>
        <translation>Controlador de sonido 1</translation>
    </message>
    <message>
        <source>Sound Controller 2</source>
        <translation>Controlador de sonido 2</translation>
    </message>
    <message>
        <source>Sound Controller 3</source>
        <translation>Controlador de sonido 3</translation>
    </message>
    <message>
        <source>Sound Controller 4</source>
        <translation>Controlador de sonido 4</translation>
    </message>
    <message>
        <source>Sound Controller 5</source>
        <translation>Controlador de sonido 5</translation>
    </message>
    <message>
        <source>Sound Controller 6</source>
        <translation>Controlador de sonido 6</translation>
    </message>
    <message>
        <source>Sound Controller 7</source>
        <translation>Controlador de sonido 7</translation>
    </message>
    <message>
        <source>Sound Controller 8</source>
        <translation>Controlador de sonido 8</translation>
    </message>
    <message>
        <source>Sound Controller 9</source>
        <translation>Controlador de sonido 9</translation>
    </message>
    <message>
        <source>Sound Controller 10 (GM2 default: Undefined)</source>
        <translation>Controlador de sonido 10 (GM2 predeterminado: sin definir)</translation>
    </message>
    <message>
        <source>General Purpose Controller 5</source>
        <translation>Controlador de propósito general 5</translation>
    </message>
    <message>
        <source>General Purpose Controller 6</source>
        <translation>Controlador de propósito general 6</translation>
    </message>
    <message>
        <source>General Purpose Controller 7</source>
        <translation>Controlador de propósito general 7</translation>
    </message>
    <message>
        <source>General Purpose Controller 8</source>
        <translation>Controlador de propósito general 8</translation>
    </message>
    <message>
        <source>Portamento Control</source>
        <translation>Control de portamento</translation>
    </message>
    <message>
        <source>Effects 1 Depth (default: Reverb Send)</source>
        <translation>Profundidad de efectos 1 (predeterminado: envío de reverb)</translation>
    </message>
    <message>
        <source>Effects 2 Depth (default: Tremolo Depth)</source>
        <translation>Profundidad de efectos 2 (predeterminado: profundidad de trémolo)</translation>
    </message>
    <message>
        <source>Effects 3 Depth (default: Chorus Send)</source>
        <translation>Profundidad de efectos 3 (predeterminado: envío de chorus)</translation>
    </message>
    <message>
        <source>Effects 4 Depth (default: Celeste [Detune] Depth)</source>
        <translation>Profundidad de efectos 4 (predeterminado: profundidad de celeste [desafinación])</translation>
    </message>
    <message>
        <source>Effects 5 Depth (default: Phaser Depth)</source>
        <translation>Profundidad de efectos 5 (predeterminado: profundidad de phaser)</translation>
    </message>
    <message>
        <source>Data Increment</source>
        <translation>Incremento de datos</translation>
    </message>
    <message>
        <source>Data Decrement</source>
        <translation>Decremento de datos</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (LSB)</source>
        <translation>Número de parámetro no registrado (LSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (LSB)</source>
        <translation>Número de parámetro registrado (LSB)</translation>
    </message>
    <message>
        <source>All Sound Off</source>
        <translation>Todo el sonido desactivado</translation>
    </message>
    <message>
        <source>Reset All Controllers</source>
        <translation>Restablecer todos los controladores</translation>
    </message>
    <message>
        <source>Local Control On/Off</source>
        <translation>Control local activado/desactivado</translation>
    </message>
    <message>
        <source>All Notes Off</source>
        <translation>Todas las notas desactivadas</translation>
    </message>
    <message>
        <source>Omni Mode Off</source>
        <translation>Modo omni desactivado</translation>
    </message>
    <message>
        <source>Omni Mode On</source>
        <translation>Modo omni activado</translation>
    </message>
    <message>
        <source>Poly Mode Off</source>
        <translation>Modo poli desactivado</translation>
    </message>
    <message>
        <source>Poly Mode On</source>
        <translation>Modo poli activado</translation>
    </message>
    <message>
        <source>Acoustic Bass Drum</source>
        <translation>Bombo acústico</translation>
    </message>
    <message>
        <source>Bass Drum 1</source>
        <translation>Bombo 1</translation>
    </message>
    <message>
        <source>Side Stick</source>
        <translation>Aro</translation>
    </message>
    <message>
        <source>Acoustic Snare</source>
        <translation>Caja acústica</translation>
    </message>
    <message>
        <source>Hand Clap</source>
        <translation>Palmas</translation>
    </message>
    <message>
        <source>Electric Snare</source>
        <translation>Caja eléctrica</translation>
    </message>
    <message>
        <source>Low Floor Tom</source>
        <translation>Tom de suelo grave</translation>
    </message>
    <message>
        <source>Closed Hi-Hat</source>
        <translation>Hi-hat cerrado</translation>
    </message>
    <message>
        <source>High Floor Tom</source>
        <translation>Tom de suelo agudo</translation>
    </message>
    <message>
        <source>Pedal Hi-Hat</source>
        <translation>Hi-hat de pedal</translation>
    </message>
    <message>
        <source>Low Tom</source>
        <translation>Tom grave</translation>
    </message>
    <message>
        <source>Open Hi-Hat</source>
        <translation>Hi-hat abierto</translation>
    </message>
    <message>
        <source>Low-Mid Tom</source>
        <translation>Tom medio-grave</translation>
    </message>
    <message>
        <source>Hi-Mid Tom</source>
        <translation>Tom medio-agudo</translation>
    </message>
    <message>
        <source>Crash Cymbal 1</source>
        <translation>Platillo crash 1</translation>
    </message>
    <message>
        <source>High Tom</source>
        <translation>Tom agudo</translation>
    </message>
    <message>
        <source>Ride Cymbal 1</source>
        <translation>Platillo ride 1</translation>
    </message>
    <message>
        <source>Chinese Cymbal</source>
        <translation>Platillo chino</translation>
    </message>
    <message>
        <source>Ride Bell</source>
        <translation>Campana del ride</translation>
    </message>
    <message>
        <source>Tambourine</source>
        <translation>Pandereta</translation>
    </message>
    <message>
        <source>Splash Cymbal</source>
        <translation>Platillo splash</translation>
    </message>
    <message>
        <source>Cowbell</source>
        <translation>Cencerro</translation>
    </message>
    <message>
        <source>Crash Cymbal 2</source>
        <translation>Platillo crash 2</translation>
    </message>
    <message>
        <source>Vibraslap</source>
        <translation>Vibraslap</translation>
    </message>
    <message>
        <source>Ride Cymbal 2</source>
        <translation>Platillo ride 2</translation>
    </message>
    <message>
        <source>Hi Bongo</source>
        <translation>Bongó agudo</translation>
    </message>
    <message>
        <source>Low Bongo</source>
        <translation>Bongó grave</translation>
    </message>
    <message>
        <source>Mute Hi Conga</source>
        <translation>Conga aguda apagada</translation>
    </message>
    <message>
        <source>Open Hi Conga</source>
        <translation>Conga aguda abierta</translation>
    </message>
    <message>
        <source>Low Conga</source>
        <translation>Conga grave</translation>
    </message>
    <message>
        <source>High Timbale</source>
        <translation>Timbal agudo</translation>
    </message>
    <message>
        <source>Low Timbale</source>
        <translation>Timbal grave</translation>
    </message>
    <message>
        <source>High Agogo</source>
        <translation>Agogó agudo</translation>
    </message>
    <message>
        <source>Low Agogo</source>
        <translation>Agogó grave</translation>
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
        <translation>Silbato corto</translation>
    </message>
    <message>
        <source>Long Whistle</source>
        <translation>Silbato largo</translation>
    </message>
    <message>
        <source>Short Guiro</source>
        <translation>Güiro corto</translation>
    </message>
    <message>
        <source>Long Guiro</source>
        <translation>Güiro largo</translation>
    </message>
    <message>
        <source>Claves</source>
        <translation>Claves</translation>
    </message>
    <message>
        <source>Hi Wood Block</source>
        <translation>Bloque de madera agudo</translation>
    </message>
    <message>
        <source>Low Wood Block</source>
        <translation>Bloque de madera grave</translation>
    </message>
    <message>
        <source>Mute Cuica</source>
        <translation>Cuíca apagada</translation>
    </message>
    <message>
        <source>Open Cuica</source>
        <translation>Cuíca abierta</translation>
    </message>
    <message>
        <source>Mute Triangle</source>
        <translation>Triángulo silenciado</translation>
    </message>
    <message>
        <source>Open Triangle</source>
        <translation>Triángulo abierto</translation>
    </message>
    <message>
        <source>Data Entry (LSB)</source>
        <translation>Entrada de datos (LSB)</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (MSB)</source>
        <translation>Número de parámetro no registrado (MSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (MSB)</source>
        <translation>Número de parámetro registrado (MSB)</translation>
    </message>
    <message>
        <source>New file</source>
        <translation>Archivo nuevo</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettings</name>
    <message>
        <source>processor (the graphics card is not available)</source>
        <translation>procesador (la tarjeta gráfica no está disponible)</translation>
    </message>
    <message>
        <source>graphics card (%1)</source>
        <translation>tarjeta gráfica (%1)</translation>
    </message>
    <message>
        <source>Settings &gt; MIDI Models chooses between the processor and the graphics card.</source>
        <translation>Configuración &gt; Modelos MIDI elige entre el procesador y la tarjeta gráfica.</translation>
    </message>
    <message>
        <source>public Spaces</source>
        <translation>Spaces públicos</translation>
    </message>
    <message>
        <source>public Space</source>
        <translation>Space público</translation>
    </message>
    <message>
        <source>%1 (midi-composer), %2 (Orpheus)</source>
        <translation>%1 (midi-composer), %2 (Orpheus)</translation>
    </message>
    <message>
        <source>anonymous</source>
        <translation>anónimo</translation>
    </message>
    <message>
        <source>anonymous (profile &quot;%1&quot; has no usable token)</source>
        <translation>anónimo (el perfil “%1” no tiene un token utilizable)</translation>
    </message>
    <message>
        <source>profile &quot;%1&quot;</source>
        <translation>perfil “%1”</translation>
    </message>
    <message>
        <source>anonymous (%1 has no usable token)</source>
        <translation>anónimo (%1 no tiene un token utilizable)</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettingsWidget</name>
    <message>
        <source>%1: &quot;%2&quot; is not a server address.</source>
        <translation>%1: “%2” no es una dirección de servidor.</translation>
    </message>
    <message>
        <source>%1: plain http works only for a server on this PC - a server on another machine needs an https address.</source>
        <translation>%1: el http simple solo funciona con un servidor de este PC - un servidor de otra máquina necesita una dirección https.</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>Modelos MIDI</translation>
    </message>
    <message>
        <source>What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every change here counts at once.</source>
        <translation>Lo que usan las pestañas MidiCreator, Song Plan y Transcribe en cada ejecución: dónde se ejecutan los modelos, a qué cuenta de Hugging Face se imputan las ejecuciones en un Space y si MidiPilot y los clientes MCP pueden usar los modelos. El modelo, el modo y los controles de una ejecución se eligen en las pestañas. Cada cambio aquí se aplica al instante.</translation>
    </message>
    <message>
        <source>Hugging Face Spaces</source>
        <translation>Spaces de Hugging Face</translation>
    </message>
    <message>
        <source>Models whose name does not end in &quot;(native)&quot; run on these servers: by default the public Hugging Face Spaces, or a local copy of a Space (for example http://127.0.0.1:7861). With such a model the prompt material - the selection or the bars - is sent to that server. A model running on this PC sends nothing anywhere.</source>
        <translation>Los modelos cuyo nombre no termina en “(native)” se ejecutan en estos servidores: por defecto los Spaces públicos de Hugging Face, o una copia local de un Space (por ejemplo http://127.0.0.1:7861). Con un modelo así, el material del prompt - la selección o los compases - se envía a ese servidor. Un modelo que se ejecuta en este PC no envía nada a ninguna parte.</translation>
    </message>
    <message>
        <source>midi-composer server:</source>
        <translation>Servidor midi-composer:</translation>
    </message>
    <message>
        <source>Where the midi-composer models (skytnt) run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space.</source>
        <translation>Dónde se ejecutan los modelos midi-composer (skytnt): el Space de Hugging Face o una copia local (p. ej. http://127.0.0.1:7860). Vacío: el Space público.</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Predeterminado</translation>
    </message>
    <message>
        <source>Back to the public Hugging Face Space</source>
        <translation>Volver al Space público de Hugging Face</translation>
    </message>
    <message>
        <source>Orpheus server:</source>
        <translation>Servidor Orpheus:</translation>
    </message>
    <message>
        <source>Where the Orpheus models run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7861). Empty: the public Space.</source>
        <translation>Dónde se ejecutan los modelos Orpheus: el Space de Hugging Face o una copia local (p. ej. http://127.0.0.1:7861). Vacío: el Space público.</translation>
    </message>
    <message>
        <source>Hugging Face account</source>
        <translation>Cuenta de Hugging Face</translation>
    </message>
    <message>
        <source>Runs on a Space use the GPU quota of a Hugging Face account. Without a token they share a small anonymous quota; with one they count against your own account. The token comes from a provider profile of the MidiPilot AI page with the base URL https://router.huggingface.co/v1 and a token that starts with hf_.</source>
        <translation>Las ejecuciones en un Space usan la cuota de GPU de una cuenta de Hugging Face. Sin token comparten una pequeña cuota anónima; con uno cuentan contra tu propia cuenta. El token procede de un perfil de proveedor de la página MidiPilot AI con la URL base https://router.huggingface.co/v1 y un token que empieza por hf_.</translation>
    </message>
    <message>
        <source>Use the token of:</source>
        <translation>Usar el token de:</translation>
    </message>
    <message>
        <source>The provider profile whose Hugging Face token goes with the runs on the Spaces, so they count against your account&apos;s GPU quota. The token is sent over https only, to the Spaces set above and to huggingface.co - never to another server. A Space is another author&apos;s program: a read-only token is enough and the recommended choice.
Nobody: no token is sent and the runs are anonymous.</source>
        <translation>El perfil de proveedor cuyo token de Hugging Face acompaña a las ejecuciones en los Spaces, para que cuenten contra la cuota de GPU de tu cuenta. El token se envía solo por https, a los Spaces indicados arriba y a huggingface.co - nunca a otro servidor. Un Space es un programa de otro autor: basta un token de solo lectura y es la opción recomendada.
Nadie: no se envía ningún token y las ejecuciones son anónimas.</translation>
    </message>
    <message>
        <source>No provider profile with a Hugging Face token yet: save one on the &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; page.</source>
        <translation>Aún no hay ningún perfil de proveedor con un token de Hugging Face: guarda uno en la página &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt;.</translation>
    </message>
    <message>
        <source>AI tools</source>
        <translation>Herramientas de IA</translation>
    </message>
    <message>
        <source>Let MidiPilot and MCP clients use the generator and the transcriber</source>
        <translation>Permitir que MidiPilot y los clientes MCP usen el generador y el transcriptor</translation>
    </message>
    <message>
        <source>Adds the tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (they use the Song Plan tab&apos;s language model) and build_song, and for recordings transcribe_audio, compare_with_recording and get_transcription_options, plus a steering guide for MidiPilot&apos;s agent mode and MCP clients.</source>
        <translation>Añade las herramientas generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (usan el modelo de lenguaje de la pestaña Song Plan) y build_song, y para grabaciones transcribe_audio, compare_with_recording y get_transcription_options, además de una guía de orientación para el modo agente de MidiPilot y los clientes MCP.</translation>
    </message>
    <message>
        <source>Every generation they start on a Space costs GPU quota; the guide tells them to ask before generating repeatedly. Transcribing and comparing run on this PC only.</source>
        <translation>Cada generación que inician en un Space cuesta cuota de GPU; la guía les indica que pregunten antes de generar repetidamente. Transcribir y comparar se ejecutan solo en este PC.</translation>
    </message>
    <message>
        <source>Device</source>
        <translation>Dispositivo</translation>
    </message>
    <message>
        <source>Run local models on the graphics card when one can</source>
        <translation>Ejecutar los modelos locales en la tarjeta gráfica cuando sea posible</translation>
    </message>
    <message>
        <source>The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on an NVIDIA graphics card through CUDA instead of the processor. While the card cannot run them, because something is missing or there is no such card, they run on the processor.</source>
        <translation>Los modelos de este PC - en las pestañas MidiCreator, Song Plan y Transcribe - se ejecutan en una tarjeta gráfica NVIDIA mediante CUDA en lugar de en el procesador. Mientras la tarjeta no pueda ejecutarlos, porque falta algo o no hay tal tarjeta, se ejecutan en el procesador.</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>Comprobar de nuevo</translation>
    </message>
    <message>
        <source>Looks for the graphics card and its libraries again - after installing a driver, the CUDA Toolkit or cuDNN.</source>
        <translation>Busca de nuevo la tarjeta gráfica y sus bibliotecas - tras instalar un controlador, el CUDA Toolkit o cuDNN.</translation>
    </message>
    <message>
        <source>Models on this PC</source>
        <translation>Modelos en este PC</translation>
    </message>
    <message>
        <source>The models that run inside the editor are stored in this folder. &quot;Models...&quot; downloads them, searches Hugging Face for more, or adds a folder of your own - nothing is downloaded unasked.</source>
        <translation>Los modelos que se ejecutan dentro del editor se guardan en esta carpeta. “Modelos...” los descarga, busca más en Hugging Face o añade una carpeta propia - no se descarga nada sin que lo pidas.</translation>
    </message>
    <message>
        <source>Folder:</source>
        <translation>Carpeta:</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Abrir carpeta</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelos...</translation>
    </message>
    <message>
        <source>The model manager: download models and the runtime they run on, search Hugging Face, add your own folder</source>
        <translation>El gestor de modelos: descarga modelos y el runtime en el que se ejecutan, busca en Hugging Face, añade tu propia carpeta</translation>
    </message>
    <message>
        <source>Song building</source>
        <translation>Creación de canciones</translation>
    </message>
    <message>
        <source>Fill sections to the end</source>
        <translation>Rellenar las secciones hasta el final</translation>
    </message>
    <message>
        <source>When one run of the model does not reach a section&apos;s end, a second run continues the missing bars.</source>
        <translation>Si una ejecución del modelo no llega al final de una sección, una segunda ejecución continúa los compases que faltan.</translation>
    </message>
    <message>
        <source>A generation is running and keeps its server - the addresses can be changed when it is done.</source>
        <translation>Hay una generación en curso y conserva su servidor - las direcciones se pueden cambiar cuando termine.</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>Servidor midi-composer</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Servidor Orpheus</translation>
    </message>
    <message>
        <source>Nobody (anonymous runs)</source>
        <translation>Nadie (ejecuciones anónimas)</translation>
    </message>
    <message>
        <source>%1 (no usable Hugging Face token)</source>
        <translation>%1 (sin token de Hugging Face utilizable)</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC.</translation>
    </message>
    <message>
        <source>The graphics card is looked for when this page is shown.</source>
        <translation>La tarjeta gráfica se busca al mostrar esta página.</translation>
    </message>
    <message>
        <source>Models on this PC run on the graphics card: %1.</source>
        <translation>Los modelos de este PC se ejecutan en la tarjeta gráfica: %1.</translation>
    </message>
    <message>
        <source>Graphics card ready (%1). Models on this PC run on the processor.</source>
        <translation>Tarjeta gráfica lista (%1). Los modelos de este PC se ejecutan en el procesador.</translation>
    </message>
    <message>
        <source>Models on this PC run on the processor. %1</source>
        <translation>Los modelos de este PC se ejecutan en el procesador. %1</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1 is not installed yet - &quot;Models...&quot; downloads it.</source>
        <translation>Runtime: ONNX Runtime %1 aún no está instalado - “Modelos...” lo descarga.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime: ONNX Runtime %1, en el procesador.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime: ONNX Runtime %1, en el procesador y la tarjeta gráfica.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Reinicia el editor para usarlo.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - &quot;Models...&quot; downloads it again.</source>
        <translation>El runtime de %1 no superó su comprobación (%2) - “Modelos...” lo descarga de nuevo.</translation>
    </message>
    <message>
        <source>The token entered for the provider &quot;Hugging Face&quot; on that page can be used as well. It goes to a Space only after you choose it here.</source>
        <translation>También se puede usar el token introducido para el proveedor “Hugging Face” en esa página. Solo se envía a un Space después de que lo elijas aquí.</translation>
    </message>
</context>
<context>
    <name>MidiPilotAuth</name>
    <message>
        <source>Using ChatGPT plan - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Usando la suscripción de ChatGPT - &lt;a href=&quot;%1&quot;&gt;Gestionar el uso&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan limit reached - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Límite de la suscripción de ChatGPT alcanzado - &lt;a href=&quot;%1&quot;&gt;Gestionar el uso&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT sign-in needed - &lt;a href=&quot;%1&quot;&gt;Sign in&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Se necesita iniciar sesión en ChatGPT - &lt;a href=&quot;%1&quot;&gt;Iniciar sesión&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan not available - &lt;a href=&quot;%1&quot;&gt;Settings&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Suscripción de ChatGPT no disponible - &lt;a href=&quot;%1&quot;&gt;Configuración&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Using API key</source>
        <translation>Usando la clave de API</translation>
    </message>
    <message>
        <source>Local endpoint</source>
        <translation>Punto de conexión local</translation>
    </message>
    <message>
        <source>Your ChatGPT plan&apos;s usage for MidiEditor AI is used up for now.</source>
        <translation>El uso de tu suscripción de ChatGPT para MidiEditor AI está agotado por ahora.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin.</source>
        <translation>Esta cuenta o espacio de trabajo de ChatGPT no puede usar su suscripción en MidiEditor AI. Revisa tu suscripción o consulta al administrador de tu espacio de trabajo.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again to keep using your plan.</source>
        <translation>Tu inicio de sesión de ChatGPT ha caducado. Inicia sesión de nuevo para seguir usando tu suscripción.</translation>
    </message>
    <message>
        <source>MidiPilot now uses your OpenAI API key - requests are billed to your API account. This applies from your next request; nothing was resent.</source>
        <translation>MidiPilot ahora usa tu clave de API de OpenAI - las solicitudes se facturan a tu cuenta de API. Se aplica desde tu próxima solicitud; no se reenvió nada.</translation>
    </message>
</context>
<context>
    <name>MidiPilotWidget</name>
    <message>
        <source>The running request was stopped because you signed out of ChatGPT.</source>
        <translation>La solicitud en curso se detuvo porque cerraste sesión en ChatGPT.</translation>
    </message>
    <message>
        <source>Simple: single-shot edits
Agent: multi-step autonomous editing
Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you listen to the variants and keep one</source>
        <translation>Simple: ediciones de un solo paso
Agente: edición autónoma de varios pasos
Creator: describe compases - el modelo MIDI de la pestaña MidiCreator los escribe, tú escuchas las variantes y te quedas con una</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>Clave de API</translation>
    </message>
    <message>
        <source>How MidiPilot pays for OpenAI requests: your ChatGPT plan (sign in with ChatGPT in Settings) or your OpenAI API key.
Applies to your next request.</source>
        <translation>Cómo paga MidiPilot las solicitudes a OpenAI: tu suscripción de ChatGPT (inicia sesión con ChatGPT en Configuración) o tu clave de API de OpenAI.
Se aplica a tu próxima solicitud.</translation>
    </message>
    <message>
        <source>The ChatGPT plan is not available on this system.</source>
        <translation>La suscripción de ChatGPT no está disponible en este sistema.</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Actualizar la lista de modelos desde el proveedor</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Perfiles de prompt…</translation>
    </message>
    <message>
        <source>Save connection as provider profile…</source>
        <translation>Guardar conexión como perfil de proveedor…</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Un inicio de sesión de ChatGPT no se puede guardar como perfil de proveedor.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Guardar perfil de proveedor</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model):</source>
        <translation>Nombre para este punto de conexión (proveedor, URL base, clave de API y modelo):</translation>
    </message>
    <message>
        <source>A provider profile named &quot;%1&quot; already exists. Overwrite it?</source>
        <translation>Ya existe un perfil de proveedor llamado “%1”. ¿Sobrescribirlo?</translation>
    </message>
    <message>
        <source>Could not store the provider profile.</source>
        <translation>No se pudo guardar el perfil de proveedor.</translation>
    </message>
    <message>
        <source>Provider profile saved: %1</source>
        <translation>Perfil de proveedor guardado: %1</translation>
    </message>
    <message>
        <source>Retry tool support for this model</source>
        <translation>Reintentar la compatibilidad con herramientas para este modelo</translation>
    </message>
    <message>
        <source>Tool support flag cleared</source>
        <translation>Marca de compatibilidad con herramientas borrada</translation>
    </message>
    <message>
        <source>Tool support will be retried for %1</source>
        <translation>Se reintentará la compatibilidad con herramientas para %1</translation>
    </message>
    <message>
        <source>ChatGPT plan not available on this system</source>
        <translation>Suscripción de ChatGPT no disponible en este sistema</translation>
    </message>
    <message>
        <source>The ChatGPT plan can&apos;t be used on this system.
Switch the OpenAI entry to &quot;API key&quot;, or pick another provider.</source>
        <translation>La suscripción de ChatGPT no se puede usar en este sistema.
Cambia la entrada de OpenAI a “Clave de API” o elige otro proveedor.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings</source>
        <translation>Inicia sesión con ChatGPT en Configuración</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings to use your ChatGPT plan.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Inicia sesión con ChatGPT en Configuración para usar tu suscripción de ChatGPT.
MidiPilot puede analizar, transformar y generar eventos MIDI.</translation>
    </message>
    <message>
        <source>Grant plan access in Settings</source>
        <translation>Concede acceso a la suscripción en Configuración</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in doesn&apos;t allow plan usage yet.
Open Settings and choose Grant access on the account card.</source>
        <translation>Tu inicio de sesión de ChatGPT aún no permite usar la suscripción.
Abre Configuración y elige Conceder acceso en la tarjeta de la cuenta.</translation>
    </message>
    <message>
        <source>ChatGPT plan not available for this account</source>
        <translation>Suscripción de ChatGPT no disponible para esta cuenta</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.
Switch the OpenAI entry to &quot;API key&quot;, or sign in with another account.</source>
        <translation>Esta cuenta o espacio de trabajo de ChatGPT no puede usar su suscripción en MidiEditor AI.
Cambia la entrada de OpenAI a “Clave de API” o inicia sesión con otra cuenta.</translation>
    </message>
    <message>
        <source>Load your plan&apos;s models</source>
        <translation>Cargar los modelos de tu suscripción</translation>
    </message>
    <message>
        <source>Click the refresh button next to the model list to load the models of your ChatGPT plan, then pick one.</source>
        <translation>Haz clic en el botón de actualizar junto a la lista de modelos para cargar los modelos de tu suscripción de ChatGPT y elige uno.</translation>
    </message>
    <message>
        <source>Enter your API key in Settings to get started.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Introduce tu clave de API en Configuración para empezar.
MidiPilot puede analizar, transformar y generar eventos MIDI.</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.</source>
        <translation>El streaming en vivo falló para este modelo en modo simple y en modo agente durante esta sesión. Abre la configuración de MidiPilot y haz clic en Forzar streaming para volver a intentarlo.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>El streaming en vivo falló en modo simple durante esta sesión. El modo agente sigue usando streaming. Abre la configuración de MidiPilot y haz clic en Forzar streaming para reintentarlo.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>El streaming en vivo falló en modo agente durante esta sesión. El modo simple sigue usando streaming. Abre la configuración de MidiPilot y haz clic en Forzar streaming para reintentarlo.</translation>
    </message>
    <message>
        <source>(click ↻ to load installed models)</source>
        <translation>(haz clic en ↻ para cargar los modelos instalados)</translation>
    </message>
    <message>
        <source>(click ↻ to load your plan&apos;s models)</source>
        <translation>(haz clic en ↻ para cargar los modelos de tu suscripción)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(inicia sesión para cargar los modelos de tu suscripción)</translation>
    </message>
    <message>
        <source>(click ↻ to load this endpoint&apos;s models)</source>
        <translation>(haz clic en ↻ para cargar los modelos de este punto de conexión)</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings first.</source>
        <translation>Primero inicia sesión con ChatGPT en Configuración.</translation>
    </message>
    <message>
        <source>Fetching your plan&apos;s models…</source>
        <translation>Obteniendo los modelos de tu suscripción…</translation>
    </message>
    <message>
        <source>Set the endpoint&apos;s base URL in MidiPilot Settings first.</source>
        <translation>Primero indica la URL base del punto de conexión en la configuración de MidiPilot.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Obteniendo modelos de %1…</translation>
    </message>
    <message>
        <source>Model refresh failed: %1</source>
        <translation>Error al actualizar los modelos: %1</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Detenido</translation>
    </message>
    <message>
        <source>MidiPilot request was stopped.</source>
        <translation>La solicitud de MidiPilot se detuvo.</translation>
    </message>
    <message>
        <source>Show Mode: MidiPilot is locked. Ask the presenter to pass you the hat to drive the AI.</source>
        <translation>Modo de presentación: MidiPilot está bloqueado. Pide a quien presenta que te ceda el derecho de edición para manejar la IA.</translation>
    </message>
    <message>
        <source>Stopped the running request — click New Chat again to clear</source>
        <translation>Se detuvo la solicitud en curso — haz clic de nuevo en Nuevo chat para borrar</translation>
    </message>
    <message>
        <source>Attach files</source>
        <translation>Adjuntar archivos</translation>
    </message>
    <message>
        <source>Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)</source>
        <translation>Imágenes, PDF y texto (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <source>Rough estimate for the attachments. In Agent mode the whole conversation, attachments included, is sent again with every step.</source>
        <translation>Estimación aproximada de los adjuntos. En modo agente se vuelve a enviar toda la conversación, adjuntos incluidos, en cada paso.</translation>
    </message>
    <message>
        <source>MidiPilot request failed: %1</source>
        <translation>Error en la solicitud de MidiPilot: %1</translation>
    </message>
    <message>
        <source>Connection change applies to your next request.</source>
        <translation>El cambio de conexión se aplica a tu próxima solicitud.</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your ChatGPT plan</source>
        <translation>OpenAI: tu próxima solicitud usa tu suscripción de ChatGPT</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your API key</source>
        <translation>OpenAI: tu próxima solicitud usa tu clave de API</translation>
    </message>
    <message>
        <source>Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT&apos;s own settings page (Manage usage).</source>
        <translation>Las solicitudes usan tu suscripción de ChatGPT. OpenAI muestra el uso de la suscripción solo en la página de configuración de ChatGPT (Gestionar el uso).</translation>
    </message>
    <message>
        <source>The usage your ChatGPT plan allows MidiEditor AI is used up for now. MidiPilot does not switch to your API key on its own.</source>
        <translation>El uso que tu suscripción de ChatGPT permite a MidiEditor AI está agotado por ahora. MidiPilot no cambia a tu clave de API por su cuenta.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings &gt; MidiPilot AI to use your plan.</source>
        <translation>Inicia sesión con ChatGPT en Configuración &gt; MidiPilot AI para usar tu suscripción.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.</source>
        <translation>Esta cuenta o espacio de trabajo de ChatGPT no puede usar su suscripción en MidiEditor AI.</translation>
    </message>
    <message>
        <source>Requests are billed to the account of the API key set in Settings.</source>
        <translation>Las solicitudes se facturan a la cuenta de la clave de API definida en Configuración.</translation>
    </message>
    <message>
        <source>Requests go to a server that needs no API key.</source>
        <translation>Las solicitudes van a un servidor que no necesita clave de API.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Gestionar el uso</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Iniciar sesión de nuevo</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Usar la clave de API en su lugar</translation>
    </message>
    <message>
        <source>Switch MidiPilot to your OpenAI API key for your next request. Those requests are billed to your API account.</source>
        <translation>Cambia MidiPilot a tu clave de API de OpenAI para tu próxima solicitud. Esas solicitudes se facturan a tu cuenta de API.</translation>
    </message>
    <message>
        <source>Add an API key...</source>
        <translation>Añadir una clave de API...</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Reintentar con la suscripción</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan again from your next request.</source>
        <translation>Vuelve a usar tu suscripción de ChatGPT desde tu próxima solicitud.</translation>
    </message>
    <message>
        <source>MidiPilot will try your ChatGPT plan again with your next request.</source>
        <translation>MidiPilot volverá a probar tu suscripción de ChatGPT con tu próxima solicitud.</translation>
    </message>
    <message>
        <source>Wait for the current request to finish, then switch.</source>
        <translation>Espera a que termine la solicitud actual y luego cambia.</translation>
    </message>
    <message>
        <source>Using your OpenAI API key</source>
        <translation>Usando tu clave de API de OpenAI</translation>
    </message>
    <message>
        <source>Saved endpoint &quot;%1&quot; (provider, base URL, API key and model).
Pick another entry to switch the connection in one step.</source>
        <translation>Punto de conexión guardado “%1” (proveedor, URL base, clave de API y modelo).
Elige otra entrada para cambiar la conexión en un solo paso.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider
profile appears as its own entry.</source>
        <translation>Adónde van las solicitudes. Debajo del separador, cada perfil de proveedor
guardado aparece como una entrada propia.</translation>
    </message>
    <message>
        <source>Provider profile: %1 - this endpoint needs an API key</source>
        <translation>Perfil de proveedor: %1 - este punto de conexión necesita una clave de API</translation>
    </message>
    <message>
        <source>Provider profile: %1</source>
        <translation>Perfil de proveedor: %1</translation>
    </message>
    <message>
        <source>Agent finished without making any MIDI changes — nothing to review.</source>
        <translation>El agente terminó sin hacer cambios MIDI — no hay nada que revisar.</translation>
    </message>
    <message>
        <source>Some attachments could not be saved with the conversation</source>
        <translation>Algunos adjuntos no se pudieron guardar con la conversación</translation>
    </message>
    <message>
        <source>Conversation history</source>
        <translation>Historial de conversaciones</translation>
    </message>
    <message>
        <source>Search…</source>
        <translation>Buscar…</translation>
    </message>
    <message>
        <source>No saved conversations</source>
        <translation>No hay conversaciones guardadas</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <source>Delete conversation</source>
        <translation>Eliminar conversación</translation>
    </message>
    <message>
        <source>Clear all history</source>
        <translation>Borrar todo el historial</translation>
    </message>
    <message>
        <source>Clear History</source>
        <translation>Borrar historial</translation>
    </message>
    <message>
        <source>Delete all saved conversations?</source>
        <translation>¿Eliminar todas las conversaciones guardadas?</translation>
    </message>
    <message>
        <source>This cannot be undone.</source>
        <translation>Esta acción no se puede deshacer.</translation>
    </message>
    <message>
        <source>Stopped the running request — open the conversation again to load it</source>
        <translation>Se detuvo la solicitud en curso — abre de nuevo la conversación para cargarla</translation>
    </message>
    <message>
        <source>This file&apos;s preset names another provider - keeping your ChatGPT plan.</source>
        <translation>El preajuste de este archivo indica otro proveedor - se mantiene tu suscripción de ChatGPT.</translation>
    </message>
    <message>
        <source>📋 Provider profile &quot;%1&quot; applied from this file&apos;s preset.</source>
        <translation>📋 Perfil de proveedor “%1” aplicado desde el preajuste de este archivo.</translation>
    </message>
    <message>
        <source>📋 This file&apos;s preset asks for provider profile &quot;%1&quot;, which does not exist here - using the preset&apos;s provider and model instead.</source>
        <translation>📋 El preajuste de este archivo pide el perfil de proveedor “%1”, que no existe aquí - se usan en su lugar el proveedor y el modelo del preajuste.</translation>
    </message>
    <message>
        <source>Pass either bpm or microsecondsPerQuarter, not both.</source>
        <translation>Indica bpm o microsecondsPerQuarter, no ambos.</translation>
    </message>
    <message>
        <source>Invalid microsecondsPerQuarter (must be an integer 60060-16777215; 500000 = 120 BPM).</source>
        <translation>microsecondsPerQuarter no válido (debe ser un entero 60060-16777215; 500000 = 120 BPM).</translation>
    </message>
    <message>
        <source>Invalid BPM value (must be 3.58-999).</source>
        <translation>Valor de BPM no válido (debe ser 3.58-999).</translation>
    </message>
    <message>
        <source>A tempo below 3.58 BPM cannot be stored in a MIDI file.</source>
        <translation>Un tempo inferior a 3.58 BPM no se puede guardar en un archivo MIDI.</translation>
    </message>
    <message>
        <source>Give the tempo as bpm or as microsecondsPerQuarter.</source>
        <translation>Indica el tempo como bpm o como microsecondsPerQuarter.</translation>
    </message>
    <message>
        <source>No events found in the specified range.</source>
        <translation>No se encontraron eventos en el rango especificado.</translation>
    </message>
    <message>
        <source>No events of the requested types found in the specified range.</source>
        <translation>No se encontraron eventos de los tipos pedidos en el rango especificado.</translation>
    </message>
    <message numerus="yes">
        <source>Models updated (%n entry(ies))</source>
        <translation>
            <numerusform>Modelos actualizados (%n entrada)</numerusform>
            <numerusform>Modelos actualizados (%n entradas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The selected model does not support tool calling and cannot be used in Agent mode.

Pick a different model in Settings → AI (look for tool/function-calling support), or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below - the check is also repeated automatically after %n day(s).</source>
        <translation>
            <numerusform>⚠ El modelo seleccionado no admite llamadas a herramientas y no se puede usar en modo agente.

Elige otro modelo en Configuración → IA (busca compatibilidad con herramientas o llamadas a funciones) o cambia este chat a modo simple.

Si crees que este modelo puede llamar a herramientas, elige “Reintentar la compatibilidad con herramientas para este modelo” en el menú ⚙ de abajo - la comprobación también se repite automáticamente tras %n día.</numerusform>
            <numerusform>⚠ El modelo seleccionado no admite llamadas a herramientas y no se puede usar en modo agente.

Elige otro modelo en Configuración → IA (busca compatibilidad con herramientas o llamadas a funciones) o cambia este chat a modo simple.

Si crees que este modelo puede llamar a herramientas, elige “Reintentar la compatibilidad con herramientas para este modelo” en el menú ⚙ de abajo - la comprobación también se repite automáticamente tras %n días.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n msg(s)</source>
        <translation>
            <numerusform>%n mensaje</numerusform>
            <numerusform>%n mensajes</numerusform>
        </translation>
    </message>
    <message>
        <source>Today</source>
        <translation>Hoy</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>Ayer</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Simple+Agente)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Simple)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agente)</translation>
    </message>
    <message>
        <source>No file loaded</source>
        <translation>Ningún archivo cargado</translation>
    </message>
    <message>
        <source>Welcome to MidiPilot</source>
        <translation>Te damos la bienvenida a MidiPilot</translation>
    </message>
    <message>
        <source>Open Settings</source>
        <translation>Abrir configuración</translation>
    </message>
    <message>
        <source>New Chat — clear current conversation</source>
        <translation>Nuevo chat — borrar la conversación actual</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Simple</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>Agente</translation>
    </message>
    <message>
        <source>Creator</source>
        <translation>Creator</translation>
    </message>
    <message>
        <source>Agent (PR)</source>
        <translation>Agente (PR)</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <source>Stop Agent</source>
        <translation>Detener agente</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>Preparado</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Configuración</translation>
    </message>
    <message>
        <source>Save AI Preset</source>
        <translation>Guardar preajuste de IA</translation>
    </message>
    <message>
        <source>No file is currently open.</source>
        <translation>No hay ningún archivo abierto.</translation>
    </message>
    <message>
        <source>%1 - waiting for your answer</source>
        <comment>agent step</comment>
        <translation>%1 - esperando tu respuesta</translation>
    </message>
    <message>
        <source>%1 - retrying</source>
        <comment>agent step</comment>
        <translation>%1 - reintentando</translation>
    </message>
    <message>
        <source>%1 - failed</source>
        <comment>agent step</comment>
        <translation>%1 - error</translation>
    </message>
    <message>
        <source>Agent Steps</source>
        <translation>Pasos del agente</translation>
    </message>
    <message>
        <source>Steps (%1/%2)</source>
        <extracomment>header of the Agent Steps pane: %1 steps done of %2</extracomment>
        <translation>Pasos (%1/%2)</translation>
    </message>
    <message>
        <source>Agent self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Reintento con autocorrección del agente %1/%2: %3</translation>
    </message>
    <message>
        <source>Retrying (%1/%2)...</source>
        <translation>Reintentando (%1/%2)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot... (Enter to send, Shift+Enter for newline)</source>
        <translation>Pregunta a MidiPilot... (Intro para enviar, Mayús+Intro para nueva línea)</translation>
    </message>
    <message>
        <source>Attach files - pictures, PDFs, text files and more
(you can also drop them on the panel or paste a screenshot)</source>
        <translation>Adjuntar archivos - imágenes, PDF, archivos de texto y más
(también puedes soltarlos en el panel o pegar una captura de pantalla)</translation>
    </message>
    <message>
        <source>Token usage: last request | session total
Scissors icon (✂) = output token limit active</source>
        <translation>Uso de tokens: última solicitud | total de la sesión
Icono de tijeras (✂) = límite de tokens de salida activo</translation>
    </message>
    <message>
        <source>Counting notes...</source>
        <translation>Contando notas...</translation>
    </message>
    <message>
        <source>Analyzing chord progressions...</source>
        <translation>Analizando progresiones de acordes...</translation>
    </message>
    <message>
        <source>Tuning virtual instruments...</source>
        <translation>Afinando instrumentos virtuales...</translation>
    </message>
    <message>
        <source>Checking harmony...</source>
        <translation>Comprobando la armonía...</translation>
    </message>
    <message>
        <source>Crunching MIDI data...</source>
        <translation>Triturando datos MIDI...</translation>
    </message>
    <message>
        <source>Polishing melodies...</source>
        <translation>Puliendo melodías...</translation>
    </message>
    <message>
        <source>Transposing stuff...</source>
        <translation>Transponiendo cosas...</translation>
    </message>
    <message>
        <source>Quantizing to the grid...</source>
        <translation>Cuantizando a la cuadrícula...</translation>
    </message>
    <message>
        <source>Calculating optimal velocity...</source>
        <translation>Calculando la velocity óptima...</translation>
    </message>
    <message>
        <source>Arranging voices...</source>
        <translation>Disponiendo las voces...</translation>
    </message>
    <message>
        <source>Warming up the synths...</source>
        <translation>Calentando los sintetizadores...</translation>
    </message>
    <message>
        <source>Double-checking the time signature...</source>
        <translation>Comprobando otra vez la indicación de compás...</translation>
    </message>
    <message>
        <source>Choosing the perfect octave...</source>
        <translation>Eligiendo la octava perfecta...</translation>
    </message>
    <message>
        <source>Resolving dissonances...</source>
        <translation>Resolviendo disonancias...</translation>
    </message>
    <message>
        <source>Fine-tuning dynamics...</source>
        <translation>Afinando la dinámica...</translation>
    </message>
    <message>
        <source>Mixing channels...</source>
        <translation>Mezclando canales...</translation>
    </message>
    <message>
        <source>Balancing frequencies...</source>
        <translation>Equilibrando frecuencias...</translation>
    </message>
    <message>
        <source>Aligning staccatos...</source>
        <translation>Alineando staccatos...</translation>
    </message>
    <message>
        <source>Calibrating the sustain pedal...</source>
        <translation>Calibrando el pedal de sustain...</translation>
    </message>
    <message>
        <source>Stacking harmonics...</source>
        <translation>Apilando armónicos...</translation>
    </message>
    <message>
        <source>Adding musical rizz...</source>
        <translation>Añadiendo mucho flow musical...</translation>
    </message>
    <message>
        <source>Making it slap...</source>
        <translation>Haciendo que suene brutal...</translation>
    </message>
    <message>
        <source>Adding groove...</source>
        <translation>Añadiendo groove...</translation>
    </message>
    <message>
        <source>Vibing with the tempo...</source>
        <translation>Pillando el rollo del tempo...</translation>
    </message>
    <message>
        <source>Generating fresh bars...</source>
        <translation>Generando compases frescos...</translation>
    </message>
    <message>
        <source>Dropping the beat...</source>
        <translation>Soltando el beat...</translation>
    </message>
    <message>
        <source>Cooking up a masterpiece...</source>
        <translation>Cocinando una obra maestra...</translation>
    </message>
    <message>
        <source>Sprinkling reverb...</source>
        <translation>Espolvoreando reverb...</translation>
    </message>
    <message>
        <source>Rolling out the red carpet for notes...</source>
        <translation>Extendiendo la alfombra roja para las notas...</translation>
    </message>
    <message>
        <source>Turning it up to eleven...</source>
        <translation>Subiéndolo hasta once...</translation>
    </message>
    <message>
        <source>Making the bass go brrrr...</source>
        <translation>Haciendo que el bajo haga brrrr...</translation>
    </message>
    <message>
        <source>Yeeting bad notes...</source>
        <translation>Echando a patadas las notas malas...</translation>
    </message>
    <message>
        <source>Adding extra sauce...</source>
        <translation>Añadiendo salsa extra...</translation>
    </message>
    <message>
        <source>Putting the lit in polyphonic literature...</source>
        <translation>Dándole caña a la polifonía...</translation>
    </message>
    <message>
        <source>Achieving maximum bop...</source>
        <translation>Alcanzando el máximo nivel de ritmazo...</translation>
    </message>
    <message>
        <source>Composing like it&apos;s 1791...</source>
        <translation>Componiendo como en 1791...</translation>
    </message>
    <message>
        <source>Channeling inner Mozart...</source>
        <translation>Canalizando al Mozart interior...</translation>
    </message>
    <message>
        <source>Consulting the music theory gods...</source>
        <translation>Consultando a los dioses de la teoría musical...</translation>
    </message>
    <message>
        <source>Summoning the ghost of Beethoven...</source>
        <translation>Invocando al fantasma de Beethoven...</translation>
    </message>
    <message>
        <source>Asking Bach for permission...</source>
        <translation>Pidiendo permiso a Bach...</translation>
    </message>
    <message>
        <source>Borrowing Chopin&apos;s left hand...</source>
        <translation>Tomando prestada la mano izquierda de Chopin...</translation>
    </message>
    <message>
        <source>Debussy would be proud...</source>
        <translation>Debussy estaría orgulloso...</translation>
    </message>
    <message>
        <source>Vivaldi called, he wants his tempo back...</source>
        <translation>Vivaldi ha llamado: quiere que le devuelvan su tempo...</translation>
    </message>
    <message>
        <source>Defragmenting the MIDI bus...</source>
        <translation>Desfragmentando el bus MIDI...</translation>
    </message>
    <message>
        <source>Reticulating musical splines...</source>
        <translation>Reticulando splines musicales...</translation>
    </message>
    <message>
        <source>Converting feelings to hex...</source>
        <translation>Convirtiendo sentimientos a hexadecimal...</translation>
    </message>
    <message>
        <source>Compiling emotions into bytecode...</source>
        <translation>Compilando emociones a bytecode...</translation>
    </message>
    <message>
        <source>Running notes through the algorithm...</source>
        <translation>Pasando las notas por el algoritmo...</translation>
    </message>
    <message>
        <source>Optimizing semibreve throughput...</source>
        <translation>Optimizando el rendimiento de las redondas...</translation>
    </message>
    <message>
        <source>Garbage-collecting unused rests...</source>
        <translation>Recogiendo la basura de los silencios sin usar...</translation>
    </message>
    <message>
        <source>Allocating memory for vibes...</source>
        <translation>Reservando memoria para las buenas vibras...</translation>
    </message>
    <message>
        <source>Teaching the AI to feel rhythm...</source>
        <translation>Enseñando a la IA a sentir el ritmo...</translation>
    </message>
    <message>
        <source>Bribing the metronome...</source>
        <translation>Sobornando al metrónomo...</translation>
    </message>
    <message>
        <source>Negotiating with middle C...</source>
        <translation>Negociando con el do central...</translation>
    </message>
    <message>
        <source>Convincing the sharps to be natural...</source>
        <translation>Convenciendo a los sostenidos de ser naturales...</translation>
    </message>
    <message>
        <source>Apologizing to the neighbors...</source>
        <translation>Pidiendo disculpas a los vecinos...</translation>
    </message>
    <message>
        <source>Hiding the wrong notes...</source>
        <translation>Escondiendo las notas falsas...</translation>
    </message>
    <message>
        <source>Pretending to know music theory...</source>
        <translation>Fingiendo que sé de teoría musical...</translation>
    </message>
    <message>
        <source>Googling what a fermata is...</source>
        <translation>Buscando en Google qué es un calderón...</translation>
    </message>
    <message>
        <source>Telling the rests to be patient...</source>
        <translation>Pidiendo paciencia a los silencios...</translation>
    </message>
    <message>
        <source>Feeding the MIDI hamster...</source>
        <translation>Dando de comer al hámster MIDI...</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode — constrains output to game rules
(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)</source>
        <translation>Activa el modo de interpretación de bardo de FFXIV — limita la salida a las reglas del juego
(rango C3-C6, monofónico, máx. 8 pistas, nombres de instrumentos de FFXIV)</translation>
    </message>
    <message>
        <source>off</source>
        <comment>reasoning effort, short</comment>
        <translation>no</translation>
    </message>
    <message>
        <source>low</source>
        <comment>reasoning effort, short</comment>
        <translation>bajo</translation>
    </message>
    <message>
        <source>med</source>
        <comment>reasoning effort, short for medium</comment>
        <translation>medio</translation>
    </message>
    <message>
        <source>high</source>
        <comment>reasoning effort, short</comment>
        <translation>alto</translation>
    </message>
    <message>
        <source>xhigh</source>
        <comment>reasoning effort, short for extra high</comment>
        <translation>muy alto</translation>
    </message>
    <message>
        <source>max</source>
        <comment>reasoning effort, short for maximum</comment>
        <translation>máx.</translation>
    </message>
    <message>
        <source>MidiPilot Settings...</source>
        <translation>Configuración de MidiPilot...</translation>
    </message>
    <message>
        <source>Save AI preset for this file...</source>
        <translation>Guardar preajuste de IA para este archivo...</translation>
    </message>
    <message>
        <source>Not configured</source>
        <translation>Sin configurar</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Pista %1</translation>
    </message>
    <message>
        <source>Ch %1</source>
        <comment>channel, short</comment>
        <translation>Can. %1</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Compás %1</translation>
    </message>
    <message numerus="yes">
        <source>%n selected</source>
        <extracomment>number of selected events</extracomment>
        <translation>
            <numerusform>%n seleccionado</numerusform>
            <numerusform>%n seleccionados</numerusform>
        </translation>
    </message>
    <message>
        <source>New Chat</source>
        <translation>Nuevo chat</translation>
    </message>
    <message>
        <source>Start a new conversation?</source>
        <translation>¿Iniciar una conversación nueva?</translation>
    </message>
    <message>
        <source>This will clear the current chat history and token counters.</source>
        <translation>Se borrarán el historial del chat actual y los contadores de tokens.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is too large to attach.</source>
        <translation>“%1” es demasiado grande para adjuntarlo.</translation>
    </message>
    <message numerus="yes">
        <source>≈ %Ln token(s)</source>
        <translation>
            <numerusform>≈ %Ln token</numerusform>
            <numerusform>≈ %Ln tokens</numerusform>
        </translation>
    </message>
    <message>
        <source>Processing...</source>
        <translation>Procesando...</translation>
    </message>
    <message>
        <source>Agent running...</source>
        <translation>Agente en ejecución...</translation>
    </message>
    <message>
        <source>Model does not support tools</source>
        <translation>El modelo no admite herramientas</translation>
    </message>
    <message>
        <source>Not during a live session</source>
        <translation>No durante una sesión en vivo</translation>
    </message>
    <message>
        <source>Note: Sending %1 surrounding events (~%2 tokens). Consider reducing the context range in Settings if responses are slow.</source>
        <translation>Nota: se envían %1 eventos circundantes (~%2 tokens). Considera reducir el rango de contexto en Configuración si las respuestas son lentas.</translation>
    </message>
    <message>
        <source>Actions applied.</source>
        <translation>Acciones aplicadas.</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Error: %1</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Listo.</translation>
    </message>
    <message>
        <source>Response was truncated (output too large for Simple mode). Switch to **Agent** mode for complex compositions — it handles multi-step work like creating 8-track FFXIV songs.</source>
        <translation>La respuesta se truncó (salida demasiado grande para el modo simple). Cambia al modo **Agente** para composiciones complejas — gestiona trabajo de varios pasos, como crear canciones de FFXIV de 8 pistas.</translation>
    </message>
    <message>
        <source>Composing actions…</source>
        <translation>Componiendo acciones…</translation>
    </message>
    <message>
        <source>Self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Reintento con autocorrección %1/%2: %3</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (tras %n reintento)</numerusform>
            <numerusform>%1 (tras %n reintentos)</numerusform>
        </translation>
    </message>
    <message>
        <source>Switched to &apos;%1&apos; — the agent now reads and edits that tab. The view stays here; from now on its edits (and their undo steps) are in &apos;%1&apos;.</source>
        <extracomment>%1 = the title of the tab (twice)</extracomment>
        <translation>Se cambió a “%1” — el agente ahora lee y edita esa pestaña. La vista se queda aquí; a partir de ahora sus ediciones (y sus pasos de deshacer) están en “%1”.</translation>
    </message>
    <message>
        <source>(closed document)</source>
        <translation>(documento cerrado)</translation>
    </message>
    <message>
        <source>Agent step %1: %2...</source>
        <translation>Paso %1 del agente: %2...</translation>
    </message>
    <message>
        <source>Step %1: %2</source>
        <translation>Paso %1: %2</translation>
    </message>
    <message>
        <source>waiting for your answer</source>
        <comment>agent step</comment>
        <translation>esperando tu respuesta</translation>
    </message>
    <message>
        <source>OK</source>
        <comment>agent step</comment>
        <translation>OK</translation>
    </message>
    <message>
        <source>retrying</source>
        <comment>agent step</comment>
        <translation>reintentando</translation>
    </message>
    <message>
        <source>failed</source>
        <comment>agent step</comment>
        <translation>error</translation>
    </message>
    <message>
        <source>tool</source>
        <comment>a tool call without a name</comment>
        <translation>herramienta</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3 - retrying with corrected instructions.</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Paso %1 (%2): %3 - reintentando con instrucciones corregidas.</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Paso %1 (%2): %3</translation>
    </message>
    <message>
        <source>Saved %1 — the file was overwritten, as you chose for this tab.</source>
        <translation>Se guardó %1 — el archivo se sobrescribió, como elegiste para esta pestaña.</translation>
    </message>
    <message>
        <source>Saved %1 — the tab continues on this file, the previous file is unchanged.</source>
        <translation>Se guardó %1 — la pestaña continúa en este archivo; el archivo anterior no cambia.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>%1 = the path of the saved file</extracomment>
        <translation>Guardado %1</translation>
    </message>
    <message>
        <source>Thinking…</source>
        <translation>Pensando…</translation>
    </message>
    <message numerus="yes">
        <source>This run worked on %n document(s): %1. Undo steps live in the document each edit was applied to - switch to that tab to undo its steps.</source>
        <extracomment>%1 = the list of tab titles</extracomment>
        <translation>
            <numerusform>Esta ejecución trabajó en %n documento: %1. Los pasos de deshacer están en el documento al que se aplicó cada edición - cambia a esa pestaña para deshacer sus pasos.</numerusform>
            <numerusform>Esta ejecución trabajó en %n documentos: %1. Los pasos de deshacer están en el documento al que se aplicó cada edición - cambia a esa pestaña para deshacer sus pasos.</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent error: %1</source>
        <translation>Error del agente: %1</translation>
    </message>
    <message>
        <source>MidiPilot Agent</source>
        <translation>Agente de MidiPilot</translation>
    </message>
    <message numerus="yes">
        <source>The agent has reached the step limit (%n step(s)).

The task may not be complete yet. Would you like to continue?</source>
        <translation>
            <numerusform>El agente ha alcanzado el límite de pasos (%n paso).

Puede que la tarea aún no esté completa. ¿Quieres continuar?</numerusform>
            <numerusform>El agente ha alcanzado el límite de pasos (%n pasos).

Puede que la tarea aún no esté completa. ¿Quieres continuar?</numerusform>
        </translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Continuar</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message numerus="yes">
        <source>Step limit reached (%n step(s)). Continuing...</source>
        <translation>
            <numerusform>Límite de pasos alcanzado (%n paso). Continuando...</numerusform>
            <numerusform>Límite de pasos alcanzado (%n pasos). Continuando...</numerusform>
        </translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <source>Select All</source>
        <translation>Seleccionar todo</translation>
    </message>
    <message>
        <source>Warning: Some events could not be applied.</source>
        <translation>Advertencia: no se pudieron aplicar algunos eventos.</translation>
    </message>
    <message>
        <source>Invalid track index or name for rename.</source>
        <translation>Índice o nombre de pista no válido para cambiar el nombre.</translation>
    </message>
    <message>
        <source>Invalid track index for channel assignment.</source>
        <translation>Índice de pista no válido para asignar canal.</translation>
    </message>
    <message>
        <source>Channel must be 0-15.</source>
        <translation>El canal debe ser 0-15.</translation>
    </message>
    <message>
        <source>Invalid track index for remove.</source>
        <translation>Índice de pista no válido para quitar.</translation>
    </message>
    <message>
        <source>Invalid target track index.</source>
        <translation>Índice de pista de destino no válido.</translation>
    </message>
    <message>
        <source>No events found to move.</source>
        <translation>No se encontraron eventos que mover.</translation>
    </message>
    <message>
        <source>Invalid numerator (must be 1-32).</source>
        <translation>Numerador no válido (debe ser 1-32).</translation>
    </message>
    <message>
        <source>Invalid denominator (must be 1, 2, 4, 8, 16, or 32).</source>
        <translation>Denominador no válido (debe ser 1, 2, 4, 8, 16 o 32).</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_edit.</source>
        <translation>Índice de pista no válido para select_and_edit.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_edit.</source>
        <translation>Rango de ticks no válido para select_and_edit.</translation>
    </message>
    <message>
        <source>No events provided for select_and_edit.</source>
        <translation>No se proporcionaron eventos para select_and_edit.</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_delete.</source>
        <translation>Índice de pista no válido para select_and_delete.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_delete.</source>
        <translation>Rango de ticks no válido para select_and_delete.</translation>
    </message>
    <message numerus="yes">
        <source>%n attachment(s) left the conversation, so the next message can be sent: %1. Attach them again for a model that reads them.</source>
        <extracomment>%1 = the file names</extracomment>
        <translation>
            <numerusform>%n adjunto salió de la conversación, para poder enviar el siguiente mensaje: %1. Adjúntalo de nuevo para un modelo que lo lea.</numerusform>
            <numerusform>%n adjuntos salieron de la conversación, para poder enviar el siguiente mensaje: %1. Adjúntalos de nuevo para un modelo que los lea.</numerusform>
        </translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(sin título)</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step under a reloaded answer, %2 = the title of the tab it worked in</extracomment>
        <translation>%1 [en %2]</translation>
    </message>
    <message>
        <source>Steps: %1</source>
        <translation>Pasos: %1</translation>
    </message>
    <message>
        <source>Loaded AI preset for this file.</source>
        <translation>Preajuste de IA cargado para este archivo.</translation>
    </message>
    <message>
        <source>Save AI Preset — choose MIDI file</source>
        <translation>Guardar preajuste de IA — elegir archivo MIDI</translation>
    </message>
    <message>
        <source>MIDI Files (*.mid *.midi *.kar);;All Files (*)</source>
        <translation>Archivos MIDI (*.mid *.midi *.kar);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>Custom instructions for this file (optional):</source>
        <translation>Instrucciones personalizadas para este archivo (opcional):</translation>
    </message>
    <message>
        <source>Could not write preset file:
%1</source>
        <translation>No se pudo escribir el archivo de preajuste:
%1</translation>
    </message>
    <message>
        <source>AI preset saved for this file.</source>
        <translation>Preajuste de IA guardado para este archivo.</translation>
    </message>
    <message>
        <source>%1: Agent insert events - %2 (%3)</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events</extracomment>
        <translation>%1: Agente inserta eventos - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events (%2)</source>
        <translation>%1: Agente elimina eventos (%2)</translation>
    </message>
    <message>
        <source>%1: Agent create track - %2</source>
        <translation>%1: Agente crea pista - %2</translation>
    </message>
    <message>
        <source>%1: Agent rename track %2 - %3</source>
        <translation>%1: Agente cambia el nombre de la pista %2 - %3</translation>
    </message>
    <message>
        <source>%1: Agent set channel - Track %2 - Ch %3</source>
        <translation>%1: Agente establece canal - Pista %2 - Can. %3</translation>
    </message>
    <message>
        <source>%1: Agent remove track %2</source>
        <translation>%1: Agente quita la pista %2</translation>
    </message>
    <message>
        <source>%1: Agent move events - %2 (%3)</source>
        <translation>%1: Agente mueve eventos - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent set tempo - %2 BPM</source>
        <translation>%1: Agente establece tempo - %2 BPM</translation>
    </message>
    <message>
        <source>%1: Agent set time sig - %2/%3</source>
        <translation>%1: Agente establece compás - %2/%3</translation>
    </message>
    <message>
        <source>%1: Agent edit events - %2 (%3)</source>
        <translation>%1: Agente edita eventos - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events - %2</source>
        <translation>%1: Agente elimina eventos - %2</translation>
    </message>
    <message>
        <source>image</source>
        <comment>an attached picture without a name</comment>
        <translation>imagen</translation>
    </message>
    <message>
        <source>Task: None</source>
        <translation>Tarea: ninguna</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>Task: instructions you write once for a recurring job. Choose one, and from then on
a short request is enough - MidiPilot and connected MCP clients know the rest.
Applies from the next message.</source>
        <translation>Tarea: instrucciones que escribes una sola vez para un trabajo recurrente. Elige una y, a partir
de entonces, basta con una petición breve: MidiPilot y los clientes MCP conectados saben el resto.
Se aplica desde el siguiente mensaje.</translation>
    </message>
    <message>
        <source>⚠ The Hugging Face model list reports no inference provider with tool calling for the selected model, so it cannot be used in Agent mode.

Pick a different model, or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below. The check is made again whenever the model list is refreshed.</source>
        <translation>⚠ La lista de modelos de Hugging Face no indica ningún proveedor de inferencia con llamadas a herramientas para el modelo seleccionado, por lo que no se puede usar en modo agente.

Elige otro modelo o cambia este chat a modo simple.

Si crees que este modelo puede llamar a herramientas, elige “Reintentar la compatibilidad con herramientas para este modelo” en el menú ⚙ de abajo. La comprobación se repite cada vez que se actualiza la lista de modelos.</translation>
    </message>
</context>
<context>
    <name>MidiSettingsWidget</name>
    <message>
        <source>Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data.</source>
        <translation>Elige los puertos MIDI de tu equipo a los que se conecta MidiEditor para reproducir y grabar datos MIDI.</translation>
    </message>
    <message>
        <source>Midi output: </source>
        <translation>Salida MIDI: </translation>
    </message>
    <message>
        <source>Refresh port list</source>
        <translation>Actualizar lista de puertos</translation>
    </message>
    <message>
        <source>Midi input: </source>
        <translation>Entrada MIDI: </translation>
    </message>
    <message>
        <source>FluidSynth Settings</source>
        <translation>Configuración de FluidSynth</translation>
    </message>
    <message>
        <source>SoundFonts (top = highest priority):</source>
        <translation>SoundFonts (arriba = mayor prioridad):</translation>
    </message>
    <message>
        <source>Add...</source>
        <translation>Añadir...</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Quitar</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Subir</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Bajar</translation>
    </message>
    <message>
        <source>Download Default...</source>
        <translation>Descargar predeterminado...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Exportar audio...</translation>
    </message>
    <message>
        <source>Driver:</source>
        <translation>Driver:</translation>
    </message>
    <message>
        <source>Rate:</source>
        <translation>Frecuencia:</translation>
    </message>
    <message>
        <source>Reverb Engine:</source>
        <translation>Motor de reverb:</translation>
    </message>
    <message>
        <source>FDN Reverb (Default)</source>
        <translation>Reverb FDN (predeterminado)</translation>
    </message>
    <message>
        <source>Freeverb (Pre-2.1.0)</source>
        <translation>Freeverb (anterior a 2.1.0)</translation>
    </message>
    <message>
        <source>LEXverb</source>
        <translation>LEXverb</translation>
    </message>
    <message>
        <source>Dattorro Reverb</source>
        <translation>Reverb Dattorro</translation>
    </message>
    <message>
        <source>Gain:</source>
        <translation>Ganancia:</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Restablecer</translation>
    </message>
    <message>
        <source>Reset gain to default (0.50)</source>
        <translation>Restablecer la ganancia al valor predeterminado (0.50)</translation>
    </message>
    <message>
        <source>Reverb</source>
        <translation>Reverb</translation>
    </message>
    <message>
        <source>Chorus</source>
        <translation>Chorus</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Modo SoundFont de FFXIV</translation>
    </message>
    <message>
        <source>Treats all 16 channels as melodic (bank 0) and injects
per-note program changes for percussion based on track names.
Enable when using FFXIV SoundFonts.</source>
        <translation>Trata los 16 canales como melódicos (banco 0) e inyecta
cambios de programa por nota para la percusión según los nombres de pista.
Actívalo al usar SoundFonts de FFXIV.</translation>
    </message>
    <message>
        <source>Open FFXIV SoundFont Equalizer...</source>
        <translation>Abrir ecualizador SoundFont de FFXIV...</translation>
    </message>
    <message>
        <source>Per-instrument volume mixer for the FFXIV SoundFont.
Let you trim each instrument&apos;s loudness and save presets.</source>
        <translation>Mezclador de volumen por instrumento para el SoundFont de FFXIV.
Permite ajustar el volumen de cada instrumento y guardar preajustes.</translation>
    </message>
    <message>
        <source>FFXIV Voice Limiter:</source>
        <translation>Limitador de voces de FFXIV:</translation>
    </message>
    <message>
        <source>Auto (follow FFXIV Mode)</source>
        <translation>Auto (según el modo FFXIV)</translation>
    </message>
    <message>
        <source>Always On</source>
        <translation>Siempre activado</translation>
    </message>
    <message>
        <source>Always Off</source>
        <translation>Siempre desactivado</translation>
    </message>
    <message>
        <source>Controls the FFXIV voice-load gauge in the toolbar.
Auto: enabled while FFXIV SoundFont Mode is on.
Always On: always analyse, even with normal SoundFonts.
Always Off: hide the gauge entirely.</source>
        <translation>Controla el indicador de carga de voces de FFXIV en la barra de herramientas.
Auto: activado mientras el modo SoundFont de FFXIV está activo.
Siempre activado: analiza siempre, incluso con SoundFonts normales.
Siempre desactivado: oculta el indicador por completo.</translation>
    </message>
    <message>
        <source>Commodore 64 / SID</source>
        <translation>Commodore 64 / SID</translation>
    </message>
    <message>
        <source>C64 sound (what the C64 toolbar button activates):</source>
        <translation>Sonido de C64 (lo que activa el botón C64 de la barra de herramientas):</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with C64 timbres</source>
        <translation>SoundFont — reproduce el MIDI convertido con timbres de C64</translation>
    </message>
    <message>
        <source>Emulation — play the original SID via libsidplayfp (authentic)</source>
        <translation>Emulación — reproduce el SID original mediante libsidplayfp (auténtico)</translation>
    </message>
    <message>
        <source>Authentic playback: the C64 toolbar button plays the original .sid
through the libsidplayfp engine (instead of the converted MIDI).</source>
        <translation>Reproducción auténtica: el botón C64 de la barra de herramientas reproduce el .sid original
a través del motor libsidplayfp (en lugar del MIDI convertido).</translation>
    </message>
    <message>
        <source>Emulation needs an imported .sid file. Open a .sid first to play
the original tune; a plain MIDI can only use the SoundFont.</source>
        <translation>La emulación necesita un archivo .sid importado. Abre primero un .sid para reproducir
la melodía original; un MIDI normal solo puede usar el SoundFont.</translation>
    </message>
    <message>
        <source>Default SID import length when no loop is detected:</source>
        <translation>Duración de importación de SID predeterminada si no se detecta bucle:</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>SID tunes loop forever; when automatic loop detection fails the
importer captures this many seconds (still overridable per import).</source>
        <translation>Las melodías SID se repiten sin fin; cuando falla la detección automática de bucle,
el importador captura esta cantidad de segundos (se puede cambiar en cada importación).</translation>
    </message>
    <message>
        <source>FluidSynth Error</source>
        <translation>Error de FluidSynth</translation>
    </message>
    <message>
        <source>Failed to initialize FluidSynth.

None of the available audio drivers could be loaded.
Please check your audio setup.</source>
        <translation>No se pudo inicializar FluidSynth.

No se pudo cargar ninguno de los controladores de audio disponibles.
Comprueba la configuración de audio.</translation>
    </message>
    <message>
        <source>Select SoundFont Files</source>
        <translation>Seleccionar archivos SoundFont</translation>
    </message>
    <message>
        <source>SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)</source>
        <translation>Archivos SoundFont (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>SoundFont Error</source>
        <translation>Error de SoundFont</translation>
    </message>
    <message>
        <source>The following SoundFonts could not be loaded:

%1</source>
        <translation>No se pudieron cargar los siguientes SoundFonts:

%1</translation>
    </message>
    <message>
        <source>FluidSynth (Built-in Synthesizer)</source>
        <translation>FluidSynth (sintetizador integrado)</translation>
    </message>
    <message>
        <source>Midi I/O</source>
        <translation>Entrada/salida MIDI</translation>
    </message>
</context>
<context>
    <name>MidiSnippet</name>
    <message>
        <source>No document is open.</source>
        <translation>No hay ningún documento abierto.</translation>
    </message>
    <message>
        <source>The prompt range is empty.</source>
        <translation>El rango del prompt está vacío.</translation>
    </message>
    <message>
        <source>The selection contains no notes.</source>
        <translation>La selección no contiene notas.</translation>
    </message>
    <message>
        <source>There are no audible notes in the prompt range.</source>
        <translation>No hay notas audibles en el rango del prompt.</translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: the last bar alone has more than %n event(s).</source>
        <translation>
            <numerusform>El prompt es demasiado denso: solo el último compás tiene más de %n evento.</numerusform>
            <numerusform>El prompt es demasiado denso: solo el último compás tiene más de %n eventos.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: its bars with notes have more than %n event(s), and the bars after them are empty.</source>
        <translation>
            <numerusform>El prompt es demasiado denso: sus compases con notas tienen más de %n evento, y los compases siguientes están vacíos.</numerusform>
            <numerusform>El prompt es demasiado denso: sus compases con notas tienen más de %n eventos, y los compases siguientes están vacíos.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiTrack</name>
    <message>
        <source>Untitled track</source>
        <translation>Pista sin título</translation>
    </message>
</context>
<context>
    <name>MiscWidget</name>
    <message>
        <source>Velocity</source>
        <translation>Velocity</translation>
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
        <translation>Presión de tecla</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Presión de canal</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Changed selection</source>
        <translation>Selección cambiada</translation>
    </message>
    <message>
        <source>Cleared selection</source>
        <translation>Selección borrada</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Velocity editada</translation>
    </message>
    <message>
        <source>Edited Control Change Events</source>
        <translation>Eventos de Control Change editados</translation>
    </message>
    <message>
        <source>Edited Pitch Bend Events</source>
        <translation>Eventos de Pitch Bend editados</translation>
    </message>
    <message>
        <source>Edited Key Pressure Events</source>
        <translation>Eventos de presión de tecla editados</translation>
    </message>
    <message>
        <source>Edited Channel Pressure Events</source>
        <translation>Eventos de presión de canal editados</translation>
    </message>
    <message>
        <source>Edited Tempo Change Events</source>
        <translation>Eventos de cambio de tempo editados</translation>
    </message>
    <message>
        <source>Inserted Control Change Event</source>
        <translation>Evento de Control Change insertado</translation>
    </message>
    <message>
        <source>Inserted Pitch Bend Event</source>
        <translation>Evento de Pitch Bend insertado</translation>
    </message>
    <message>
        <source>Inserted Key Pressure Event</source>
        <translation>Evento de presión de tecla insertado</translation>
    </message>
    <message>
        <source>Inserted Channel Pressure Event</source>
        <translation>Evento de presión de canal insertado</translation>
    </message>
    <message>
        <source>Inserted Tempo Change Event</source>
        <translation>Evento de cambio de tempo insertado</translation>
    </message>
    <message>
        <source>Changed velocity</source>
        <translation>Velocity cambiada</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Seleccionar notas dudosas</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Comparar con la grabación...</translation>
    </message>
</context>
<context>
    <name>ModelChoice</name>
    <message>
        <source>&quot;%1&quot; runs on this PC, but new material and bars with drums only are written by a midi-composer model, and none is installed here. Install a midi-composer model for this PC in Models..., or choose a Space model.</source>
        <translation>“%1” se ejecuta en este PC, pero el material nuevo y los compases solo con batería los escribe un modelo midi-composer, y aquí no hay ninguno instalado. Instala un modelo midi-composer para este PC en Modelos... o elige un modelo de Space.</translation>
    </message>
</context>
<context>
    <name>ModelFavoritesDialog</name>
    <message>
        <source>Model Favorites</source>
        <translation>Modelos favoritos</translation>
    </message>
    <message>
        <source>Pick the models you actually use per provider. If none are
selected for a provider, every chat-capable model in the cache
is shown. Image, audio, video and embedding models are always
filtered out.</source>
        <translation>Elige los modelos que realmente usas por proveedor. Si no hay ninguno
seleccionado para un proveedor, se muestran todos los modelos de chat
de la caché. Los modelos de imagen, audio, vídeo y embeddings siempre se
filtran.</translation>
    </message>
    <message>
        <source>OpenAI</source>
        <translation>OpenAI</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (suscripción de ChatGPT)</translation>
    </message>
    <message>
        <source>The models your ChatGPT plan offers MidiEditor AI.</source>
        <translation>Los modelos que tu suscripción de ChatGPT ofrece a MidiEditor AI.</translation>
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
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>The Custom provider configured by hand, without a provider profile.</source>
        <translation>El proveedor Personalizado configurado a mano, sin perfil de proveedor.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot;
%2</source>
        <translation>Perfil de proveedor “%1”
%2</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Seleccionar todo</translation>
    </message>
    <message>
        <source>Clear current tab</source>
        <translation>Borrar pestaña actual</translation>
    </message>
    <message>
        <source>Refresh from endpoint</source>
        <translation>Actualizar desde el punto de conexión</translation>
    </message>
    <message>
        <source>Fetches the model list from this profile&apos;s own endpoint.
The connection MidiPilot currently uses is not changed.</source>
        <translation>Obtiene la lista de modelos del propio punto de conexión de este perfil.
La conexión que MidiPilot usa actualmente no cambia.</translation>
    </message>
    <message>
        <source>No models loaded from your ChatGPT plan yet.
Sign in under Settings → MidiPilot AI (OpenAI, &quot;ChatGPT plan&quot;),
then click &quot;Refresh from endpoint&quot; here.</source>
        <translation>Aún no se han cargado modelos de tu suscripción de ChatGPT.
Inicia sesión en Configuración → MidiPilot AI (OpenAI, “Suscripción de ChatGPT”)
y luego haz clic aquí en “Actualizar desde el punto de conexión”.</translation>
    </message>
    <message>
        <source>No cached models for %1.
Open Settings → AI and click the refresh icon next to the
model dropdown to fetch the live list, then come back here.</source>
        <translation>No hay modelos en caché para %1.
Abre Configuración → IA y haz clic en el icono de actualizar junto al
menú desplegable de modelos para obtener la lista actual y vuelve aquí.</translation>
    </message>
    <message>
        <source>No cached models for the provider profile &quot;%1&quot;.
Click &quot;Refresh from endpoint&quot; to fetch its model list.</source>
        <translation>No hay modelos en caché para el perfil de proveedor “%1”.
Haz clic en “Actualizar desde el punto de conexión” para obtener su lista de modelos.</translation>
    </message>
    <message>
        <source>Loads the model list of your ChatGPT plan with the signed-in account.
Uses no plan usage. The connection MidiPilot uses is not changed.</source>
        <translation>Carga la lista de modelos de tu suscripción de ChatGPT con la cuenta con la que has iniciado sesión.
No consume uso de la suscripción. La conexión que usa MidiPilot no cambia.</translation>
    </message>
    <message>
        <source>The provider profile &quot;%1&quot; no longer exists.</source>
        <translation>El perfil de proveedor “%1” ya no existe.</translation>
    </message>
    <message>
        <source>Fetching models for &quot;%1&quot;…</source>
        <translation>Obteniendo modelos de “%1”…</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Error al actualizar: %1</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Sign in under Settings → MidiPilot AI first.</source>
        <translation>No has iniciado sesión con ChatGPT. Primero inicia sesión en Configuración → MidiPilot AI.</translation>
    </message>
    <message>
        <source>Loading the models of your ChatGPT plan…</source>
        <translation>Cargando los modelos de tu suscripción de ChatGPT…</translation>
    </message>
    <message>
        <source>your ChatGPT sign-in has expired - sign in again in Settings.</source>
        <translation>tu inicio de sesión de ChatGPT ha caducado - inicia sesión de nuevo en Configuración.</translation>
    </message>
    <message>
        <source>couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>no se pudo conectar con el servicio de inicio de sesión de ChatGPT.</translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot;: %n chat model(s) cached.</source>
        <translation>
            <numerusform>“%1”: %n modelo de chat en caché.</numerusform>
            <numerusform>“%1”: %n modelos de chat en caché.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1  — %L2 ctx</source>
        <comment>a model and its context window in tokens</comment>
        <translation>%1  — %L2 ctx</translation>
    </message>
</context>
<context>
    <name>ModelListFetcher</name>
    <message>
        <source>Sign in with ChatGPT to load your plan&apos;s models</source>
        <translation>Inicia sesión con ChatGPT para cargar los modelos de tu suscripción</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Tu inicio de sesión de ChatGPT ha caducado. Inicia sesión de nuevo.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service</source>
        <translation>No se pudo conectar con el servicio de inicio de sesión de ChatGPT</translation>
    </message>
    <message>
        <source>No base URL configured for Custom provider</source>
        <translation>No hay URL base configurada para el proveedor Personalizado</translation>
    </message>
    <message>
        <source>Network error: %1</source>
        <translation>Error de red: %1</translation>
    </message>
    <message>
        <source>HTTP %1: %2</source>
        <translation>HTTP %1: %2</translation>
    </message>
    <message>
        <source>HTTP %1: unexpected redirect, not followed</source>
        <translation>HTTP %1: redirección inesperada, no se siguió</translation>
    </message>
    <message>
        <source>Invalid JSON response</source>
        <translation>Respuesta JSON no válida</translation>
    </message>
    <message>
        <source>No usable chat models in response</source>
        <translation>No hay modelos de chat utilizables en la respuesta</translation>
    </message>
</context>
<context>
    <name>MuScriptorGenerator</name>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - la transcripción no está disponible.</translation>
    </message>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 debe ser un número positivo</translation>
    </message>
    <message>
        <source>%1 leaves no room for the frames and the tokens</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 no deja espacio para los fotogramas ni los tokens</translation>
    </message>
    <message>
        <source>No transcription model in &quot;%1&quot; (it needs frontend.onnx, decoder.onnx and muscriptor.json).</source>
        <translation>No hay ningún modelo de transcripción en “%1” (necesita frontend.onnx, decoder.onnx y muscriptor.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor.</source>
        <translation>“%1” no describe una exportación de MuScriptor para el editor.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor: %2.</source>
        <extracomment>%1 the file muscriptor.json, %2 what is wrong in it (&quot;frames must be a positive number&quot;)</extracomment>
        <translation>“%1” no describe una exportación de MuScriptor para el editor: %2.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a MuScriptor export for the editor.</source>
        <translation>El modelo de “%1” no es una exportación de MuScriptor para el editor.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>No hay ningún modelo cargado.</translation>
    </message>
    <message>
        <source>The recording is empty.</source>
        <translation>La grabación está vacía.</translation>
    </message>
    <message>
        <source>None of the listed instruments is one the model knows.</source>
        <translation>Ninguno de los instrumentos indicados es uno que el modelo conozca.</translation>
    </message>
    <message>
        <source>Too many instruments for the model&apos;s context.</source>
        <translation>Demasiados instrumentos para el contexto del modelo.</translation>
    </message>
    <message>
        <source>Too many notes sound at once for the model (%1 at %2 s).</source>
        <extracomment>%1 how many notes, %2 where in the recording (seconds)</extracomment>
        <translation>Suenan demasiadas notas a la vez para el modelo (%1 en %2 s).</translation>
    </message>
    <message>
        <source>The model&apos;s front end gave %1 rows where %2 were expected: the export does not match its muscriptor.json.</source>
        <translation>El front end del modelo dio %1 filas cuando se esperaban %2: la exportación no coincide con su muscriptor.json.</translation>
    </message>
</context>
<context>
    <name>MuScriptorTokens</name>
    <message>
        <source>Acoustic piano</source>
        <translation>Piano acústico</translation>
    </message>
    <message>
        <source>Electric piano</source>
        <translation>Piano eléctrico</translation>
    </message>
    <message>
        <source>Chromatic percussion</source>
        <translation>Percusión cromática</translation>
    </message>
    <message>
        <source>Organ</source>
        <translation>Órgano</translation>
    </message>
    <message>
        <source>Acoustic guitar</source>
        <translation>Guitarra acústica</translation>
    </message>
    <message>
        <source>Clean electric guitar</source>
        <translation>Guitarra eléctrica limpia</translation>
    </message>
    <message>
        <source>Distorted electric guitar</source>
        <translation>Guitarra eléctrica distorsionada</translation>
    </message>
    <message>
        <source>Acoustic bass</source>
        <translation>Bajo acústico</translation>
    </message>
    <message>
        <source>Electric bass</source>
        <translation>Bajo eléctrico</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violín</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Viola</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Violonchelo</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Contrabajo</translation>
    </message>
    <message>
        <source>Orchestral harp</source>
        <translation>Arpa orquestal</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Timbales</translation>
    </message>
    <message>
        <source>String ensemble</source>
        <translation>Conjunto de cuerdas</translation>
    </message>
    <message>
        <source>Synth strings</source>
        <translation>Cuerdas sintetizadas</translation>
    </message>
    <message>
        <source>Voice</source>
        <translation>Voz</translation>
    </message>
    <message>
        <source>Orchestra hit</source>
        <translation>Golpe de orquesta</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompeta</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Trombón</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>French horn</source>
        <translation>Trompa</translation>
    </message>
    <message>
        <source>Brass section</source>
        <translation>Sección de metales</translation>
    </message>
    <message>
        <source>Soprano and alto sax</source>
        <translation>Saxo soprano y alto</translation>
    </message>
    <message>
        <source>Tenor sax</source>
        <translation>Saxo tenor</translation>
    </message>
    <message>
        <source>Baritone sax</source>
        <translation>Saxo barítono</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Oboe</translation>
    </message>
    <message>
        <source>English horn</source>
        <translation>Corno inglés</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Fagot</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Clarinete</translation>
    </message>
    <message>
        <source>Flutes</source>
        <translation>Flautas</translation>
    </message>
    <message>
        <source>Synth lead</source>
        <translation>Lead sintetizado</translation>
    </message>
    <message>
        <source>Synth pad</source>
        <translation>Pad sintetizado</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Batería</translation>
    </message>
</context>
<context>
    <name>NToleQuantizationDialog</name>
    <message>
        <source>Tuplet Quantization</source>
        <translation>Cuantización de grupos irregulares</translation>
    </message>
    <message>
        <source>tuplet: </source>
        <translation>grupo: </translation>
    </message>
    <message>
        <source>instead of: </source>
        <translation>en lugar de: </translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Redonda</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Blanca</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Negra</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>Nota 1/%1</translation>
    </message>
</context>
<context>
    <name>NativeBackend</name>
    <message>
        <source>A generation is already running.</source>
        <translation>Ya hay una generación en curso.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - el generador nativo no está disponible.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it or add a folder with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>El modelo “%1” no está instalado - descárgalo o añade una carpeta con “Modelos...” en MidiCreator.</translation>
    </message>
    <message>
        <source>The prompt is not a MIDI file.</source>
        <translation>El prompt no es un archivo MIDI.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Cargando el modelo...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>Esperando a que se detenga la ejecución anterior...</translation>
    </message>
    <message>
        <source>The native generator returned no variants.</source>
        <translation>El generador nativo no devolvió variantes.</translation>
    </message>
    <message numerus="yes">
        <source>Generating on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Generando en la tarjeta gráfica (%n variante)...</numerusform>
            <numerusform>Generando en la tarjeta gráfica (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Generating on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Generando en este PC (%n variante)...</numerusform>
            <numerusform>Generando en este PC (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%1 de %n variante se detuvo al final de los compases pedidos, tras %2 de hasta %3.</numerusform>
            <numerusform>%1 de %n variantes se detuvieron al final de los compases pedidos, tras %2 de hasta %3.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n evento</numerusform>
            <numerusform>%n eventos</numerusform>
        </translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; or the key &quot;%2&quot; - it chooses that itself.</source>
        <translation>No se le pueden dar al modelo la indicación de compás “%1” ni la tonalidad “%2” - los elige él mismo.</translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; - it chooses that itself.</source>
        <translation>No se le puede dar al modelo la indicación de compás “%1” - la elige él mismo.</translation>
    </message>
    <message>
        <source>The model cannot be given the key &quot;%1&quot; - it chooses that itself.</source>
        <translation>No se le puede dar al modelo la tonalidad “%1” - la elige él mismo.</translation>
    </message>
</context>
<context>
    <name>NativeDevice</name>
    <message>
        <source>this build of the editor cannot run models on this PC</source>
        <translation>esta versión del editor no puede ejecutar modelos en este PC</translation>
    </message>
    <message>
        <source>a restart of the editor (the runtime&apos;s graphics card support is installed; the processor runtime stays in use until then)</source>
        <translation>un reinicio del editor (el soporte de tarjeta gráfica del runtime ya está instalado; hasta entonces se sigue usando el runtime del procesador)</translation>
    </message>
    <message>
        <source>the runtime&apos;s graphics card support (&quot;Models...&quot; downloads it)</source>
        <translation>el soporte de tarjeta gráfica del runtime (“Modelos...” lo descarga)</translation>
    </message>
    <message>
        <source>no NVIDIA graphics card</source>
        <translation>ninguna tarjeta gráfica NVIDIA</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1)</source>
        <translation>cuDNN 9 para CUDA 12 (%1)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1)</source>
        <translation>runtime de CUDA 12 (%1)</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)</source>
        <translation>cuDNN 9 para CUDA 12 (%1 no se carga - error de Windows %2)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1 does not load - Windows error %2)</source>
        <translation>runtime de CUDA 12 (%1 no se carga - error de Windows %2)</translation>
    </message>
    <message>
        <source>a CUDA device (the driver does not answer - update the NVIDIA driver)</source>
        <translation>un dispositivo CUDA (el driver no responde - actualiza el driver de NVIDIA)</translation>
    </message>
    <message>
        <source>a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)</source>
        <translation>un driver de NVIDIA más reciente (admite CUDA %1, se necesita CUDA 12)</translation>
    </message>
    <message>
        <source>the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer driver helps</source>
        <translation>el driver admite CUDA %1, el runtime es %2 - si la tarjeta falla, un driver más reciente ayuda</translation>
    </message>
    <message>
        <source>CUDA is only checked on Windows</source>
        <translation>CUDA solo se comprueba en Windows</translation>
    </message>
    <message>
        <source>graphics card (CUDA)</source>
        <translation>tarjeta gráfica (CUDA)</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>procesador</translation>
    </message>
    <message>
        <source>For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 (developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.</source>
        <translation>Para la tarjeta gráfica: una tarjeta NVIDIA con un driver actual, el CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - versión 12, no 13) y cuDNN 9 para CUDA 12 (developer.nvidia.com/cudnn-downloads); el editor los encuentra en sus carpetas de instalación.</translation>
    </message>
    <message>
        <source>%1, CUDA %2</source>
        <translation>%1, CUDA %2</translation>
    </message>
    <message>
        <source>GPU not available - missing: %1</source>
        <translation>GPU no disponible - falta: %1</translation>
    </message>
</context>
<context>
    <name>NativeGenerator</name>
    <message>
        <source>No model in &quot;%1&quot; (it needs model_base.onnx and model_token.onnx).</source>
        <translation>No hay ningún modelo en “%1” (necesita model_base.onnx y model_token.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a midi-composer (v2) export.</source>
        <translation>El modelo en “%1” no es una exportación de midi-composer (v2).</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - el generador nativo no está disponible.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>No hay ningún modelo cargado.</translation>
    </message>
    <message>
        <source>The prompt is empty.</source>
        <translation>El prompt está vacío.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives hidden states of another size than a midi-composer (v2) export.</source>
        <translation>El modelo en “%1” devuelve estados ocultos de un tamaño distinto al de una exportación de midi-composer (v2).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives logits of another size than a midi-composer (v2) export.</source>
        <translation>El modelo en “%1” devuelve logits de un tamaño distinto al de una exportación de midi-composer (v2).</translation>
    </message>
</context>
<context>
    <name>NativeModels</name>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of the size and clearly faster, a little less accurate. For a PC whose processor or graphics card is too slow for medium. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Convierte una grabación en MIDI (pestaña Transcribe) - el modelo más ligero: un tercio del tamaño y claramente más rápido, algo menos preciso. Para un PC cuyo procesador o tarjeta gráfica es demasiado lento para medium. Los pesos de los autores, convertidos para el editor - solo uso no comercial.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the one to start with: more accurate than small, three times the size and slower; fastest on a graphics card. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Convierte una grabación en MIDI (pestaña Transcribe) - el modelo con el que empezar: más preciso que small, tres veces el tamaño y más lento; lo más rápido es en una tarjeta gráfica. Los pesos de los autores, convertidos para el editor - solo uso no comercial.</translation>
    </message>
    <message>
        <source>Finds tempo, bars and time signature for a transcription. The authors&apos; model converted for the editor.</source>
        <translation>Encuentra el tempo, los compases y la indicación de compás para una transcripción. El modelo de los autores, convertido para el editor.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, compose, re-pitch.</source>
        <translation>Orpheus Music Transformer, el modelo base, convertido para el editor (4 bits): continuar, componer, cambiar altura.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the large quality fine-tune, converted for the editor (4 bit): more detail, slower.</source>
        <translation>Orpheus Music Transformer, el ajuste fino de calidad grande, convertido para el editor (4 bits): más detalle, más lento.</translation>
    </message>
    <message>
        <source>The generic model - the Space&apos;s default. A good all-rounder.</source>
        <translation>El modelo genérico - el predeterminado del Space. Un buen todoterreno.</translation>
    </message>
    <message>
        <source>A generic model of the same size with its own training.</source>
        <translation>Un modelo genérico del mismo tamaño con su propio entrenamiento.</translation>
    </message>
    <message>
        <source>The large one (24 layers): more detail, about twice as slow and twice the memory.</source>
        <translation>El grande (24 capas): más detalle, aproximadamente el doble de lento y el doble de memoria.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on J-pop.</source>
        <translation>tv2o-medium con ajuste fino en J-pop.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on Touhou game music.</source>
        <translation>tv2o-medium con ajuste fino en música de juegos de Touhou.</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>sin indicar</translation>
    </message>
    <message>
        <source>A community model built like tv2o-medium.</source>
        <translation>Un modelo de la comunidad construido como tv2o-medium.</translation>
    </message>
    <message>
        <source>Found on Hugging Face.</source>
        <translation>Encontrado en Hugging Face.</translation>
    </message>
    <message>
        <source>No folder.</source>
        <translation>Sin carpeta.</translation>
    </message>
    <message>
        <source>The folder does not exist.</source>
        <translation>La carpeta no existe.</translation>
    </message>
    <message>
        <source>It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, beat_model.onnx and beat_this.json (the beat tracker).</source>
        <translation>Necesita model_base.onnx y model_token.onnx (una exportación ONNX de midi-composer), orpheus.onnx (una exportación de Orpheus para el editor), frontend.onnx, decoder.onnx y muscriptor.json (una exportación de MuScriptor para el editor), o beat_frontend.onnx, beat_model.onnx y beat_this.json (el detector de pulso).</translation>
    </message>
    <message>
        <source>Its tokenizer is %1 - only v2 models work (not the older midi-model).</source>
        <translation>Su tokenizador es %1 - solo funcionan los modelos v2 (no el midi-model anterior).</translation>
    </message>
    <message>
        <source>midi-composer (native, on this PC)</source>
        <translation>midi-composer (nativo, en este PC)</translation>
    </message>
    <message>
        <source>%1 (native, own)</source>
        <extracomment>a model folder of the user&apos;s own that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (nativo, propio)</translation>
    </message>
    <message>
        <source>%1 (native)</source>
        <extracomment>a model that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (nativo)</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>Falta %1</translation>
    </message>
    <message>
        <source>%1 has %2 bytes instead of %3</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 tiene %2 bytes en lugar de %3</translation>
    </message>
    <message>
        <source>%1 cannot be read</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 no se puede leer</translation>
    </message>
    <message>
        <source>the check of %1 was stopped</source>
        <extracomment>a downloaded file&apos;s check, given up by Cancel; %1 is the file name</extracomment>
        <translation>se detuvo la comprobación de %1</translation>
    </message>
    <message>
        <source>%1 is not the published file</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 no es el archivo publicado</translation>
    </message>
</context>
<context>
    <name>NativeModelsDialog</name>
    <message>
        <source>Native models</source>
        <translation>Modelos nativos</translation>
    </message>
    <message>
        <source>Downloaded once from Hugging Face into %1. After that everything runs on this PC.</source>
        <translation>Se descargan una vez de Hugging Face en %1. Después todo se ejecuta en este PC.</translation>
    </message>
    <message>
        <source>Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, no quota, nothing leaves the PC. You choose which: they come from their authors&apos; Hugging Face pages into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add a folder of your own.</source>
        <translation>Modelos que se ejecutan dentro del editor, en este PC (procesador o tarjeta gráfica) - sin Python, sin servidor, sin cuota, nada sale del PC. Tú eliges cuáles: vienen de las páginas de Hugging Face de sus autores a %1 y no se descarga nada sin que lo pidas. Los tamaños, licencias y disponibilidad se leen en directo de Hugging Face. Sirve cualquier exportación ONNX de midi-composer: busca más, introduce un ID de repositorio o añade una carpeta propia.</translation>
    </message>
    <message>
        <source>Where to start</source>
        <translation>Por dónde empezar</translation>
    </message>
    <message>
        <source>For the Transcribe tab: &quot;MuScriptor medium&quot; turns a recording into MIDI (small is the lighter one, for a slower PC), and &quot;Beat This!&quot; adds tempo, bars and time signature. The other models compose - they are for MidiCreator and Song Plan.</source>
        <translation>Para la pestaña Transcribe: “MuScriptor medium” convierte una grabación en MIDI (small es el más ligero, para un PC más lento) y “Beat This!” añade tempo, compases e indicación de compás. Los demás modelos componen - son para MidiCreator y Song Plan.</translation>
    </message>
    <message>
        <source>For MidiCreator and Song Plan, to start with: &quot;midi-composer tv2o-medium&quot; composes and continues in both, and &quot;Orpheus medium&quot; adds its own continuations and re-pitching (in Song Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the Transcribe tab.</source>
        <translation>Para MidiCreator y Song Plan, para empezar: “midi-composer tv2o-medium” compone y continúa en ambos, y “Orpheus medium” añade sus propias continuaciones y el cambio de altura (en Song Plan funciona junto con un modelo midi-composer). MuScriptor y Beat This! son para la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>The column &quot;For&quot; says what a model is used for, and &quot;recommended&quot; marks the ones to start with: &quot;Orpheus medium&quot; and &quot;midi-composer tv2o-medium&quot; for MidiCreator and Song Plan, &quot;MuScriptor medium&quot; and &quot;Beat This!&quot; for the Transcribe tab.</source>
        <translation>La columna “Para” indica para qué se usa un modelo, y “recomendado” marca los que conviene probar primero: “Orpheus medium” y “midi-composer tv2o-medium” para MidiCreator y Song Plan, “MuScriptor medium” y “Beat This!” para la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>On the project&apos;s Hugging Face account &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, converted for the editor: %2. The midi-composer models come from their authors&apos; own pages.</source>
        <translation>En la cuenta de Hugging Face del proyecto &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, convertidos para el editor: %2. Los modelos midi-composer vienen de las páginas de sus propios autores.</translation>
    </message>
    <message>
        <source>For an NVIDIA graphics card: the runtime&apos;s GPU build with its CUDA provider. The card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings &gt; MIDI Models &gt; Device says what is missing.</source>
        <translation>Para una tarjeta gráfica NVIDIA: la versión GPU del runtime con su proveedor CUDA. La tarjeta también necesita un driver actual, el CUDA Toolkit 12.x y cuDNN 9 - Configuración &gt; Modelos MIDI &gt; Dispositivo indica qué falta.</translation>
    </message>
    <message>
        <source>Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)</source>
        <translation>Busca en Hugging Face (p. ej. midi-model) o introduce un ID de repositorio (usuario/nombre)</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>Buscar</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Actualizar</translation>
    </message>
    <message>
        <source>Asks Hugging Face again about the models it could not reach</source>
        <translation>Vuelve a preguntar a Hugging Face por los modelos a los que no pudo acceder</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modelo</translation>
    </message>
    <message>
        <source>For</source>
        <translation>Para</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Autor</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Tamaño</translation>
    </message>
    <message>
        <source>License</source>
        <translation>Licencia</translation>
    </message>
    <message>
        <source>Also as Space</source>
        <translation>También como Space</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>Estado</translation>
    </message>
    <message>
        <source>What the model is used for - the tab that lists it once it is downloaded. &quot;recommended&quot; marks the one to start with.</source>
        <translation>Para qué se usa el modelo - la pestaña que lo lista una vez descargado. “recomendado” marca el que conviene probar primero.</translation>
    </message>
    <message>
        <source>Every model in this list runs on this PC once it is downloaded. Some also run online on a Hugging Face Space - without a download, but the bars of the prompt are sent there and the Space&apos;s GPU quota applies.</source>
        <translation>Todos los modelos de esta lista se ejecutan en este PC una vez descargados. Algunos también funcionan en línea en un Space de Hugging Face - sin descarga, pero los compases del prompt se envían allí y se aplica la cuota de GPU del Space.</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>Más información</translation>
    </message>
    <message>
        <source>All models...</source>
        <translation>Todos los modelos...</translation>
    </message>
    <message>
        <source>Shows the whole model manager - the downloads go on</source>
        <translation>Muestra el gestor de modelos completo - las descargas continúan</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <source>Cancel download</source>
        <translation>Cancelar descarga</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Hugging Face page</source>
        <translation>Página de Hugging Face</translation>
    </message>
    <message>
        <source>Add folder...</source>
        <translation>Añadir carpeta...</translation>
    </message>
    <message>
        <source>A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</source>
        <translation>Una carpeta con una exportación de modelo ONNX: midi-composer (model_base.onnx, model_token.onnx, config.json - p. ej. una copia cuantizada más pequeña), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) o el detector de pulso Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</translation>
    </message>
    <message>
        <source>Remove from list</source>
        <translation>Quitar de la lista</translation>
    </message>
    <message>
        <source>Your own folder or a model you added - files on disk stay (a partial download is offered for deletion)</source>
        <translation>Tu propia carpeta o un modelo que añadiste - los archivos del disco se conservan (se ofrece eliminar una descarga parcial)</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Abrir carpeta</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>cancelado</translation>
    </message>
    <message>
        <source>Download running</source>
        <translation>Descarga en curso</translation>
    </message>
    <message>
        <source>Stop the download? What has arrived stays - the next Download continues there.</source>
        <translation>¿Detener la descarga? Lo que ya ha llegado se conserva - la próxima descarga continúa desde ahí.</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>instalado</translation>
    </message>
    <message>
        <source>not usable: %1</source>
        <translation>no se puede usar: %1</translation>
    </message>
    <message>
        <source>downloading...</source>
        <translation>descargando...</translation>
    </message>
    <message>
        <source>being downloaded in another window</source>
        <translation>se está descargando en otra ventana</translation>
    </message>
    <message>
        <source>installed (no longer on Hugging Face)</source>
        <translation>instalado (ya no está en Hugging Face)</translation>
    </message>
    <message>
        <source>installed (Hugging Face not reachable)</source>
        <translation>instalado (Hugging Face no accesible)</translation>
    </message>
    <message>
        <source>Hugging Face not reachable (%1) - Refresh asks again</source>
        <translation>Hugging Face no accesible (%1) - Actualizar vuelve a preguntar</translation>
    </message>
    <message>
        <source>checking...</source>
        <translation>comprobando...</translation>
    </message>
    <message>
        <source>gated - needs a Hugging Face account, which downloads here do not use</source>
        <translation>de acceso restringido - necesita una cuenta de Hugging Face, que las descargas de aquí no usan</translation>
    </message>
    <message>
        <source>no ONNX export</source>
        <translation>sin exportación ONNX</translation>
    </message>
    <message>
        <source>not complete on Hugging Face</source>
        <translation>incompleto en Hugging Face</translation>
    </message>
    <message>
        <source>Hugging Face names no size for its files</source>
        <translation>Hugging Face no indica el tamaño de sus archivos</translation>
    </message>
    <message>
        <source>partly downloaded - Download continues</source>
        <translation>descargado en parte - Descargar continúa</translation>
    </message>
    <message>
        <source>found - Download adds it</source>
        <translation>encontrado - Descargar lo añade</translation>
    </message>
    <message>
        <source>available</source>
        <translation>disponible</translation>
    </message>
    <message>
        <source>your folder</source>
        <translation>tu carpeta</translation>
    </message>
    <message>
        <source>%1 - recommended</source>
        <translation>%1 - recomendado</translation>
    </message>
    <message>
        <source>The one to start with for this use.</source>
        <translation>El que conviene probar primero para este uso.</translation>
    </message>
    <message>
        <source>Downloaded from huggingface.co/%1</source>
        <translation>Descargado de huggingface.co/%1</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>sin indicar</translation>
    </message>
    <message>
        <source>Only on this PC - no Space runs this model.</source>
        <translation>Solo en este PC - ningún Space ejecuta este modelo.</translation>
    </message>
    <message>
        <source>%1 Space</source>
        <translation>Space de %1</translation>
    </message>
    <message>
        <source>Also runs online on the %1 Space as &quot;%2&quot; - choose it in the model list without downloading.</source>
        <translation>También se ejecuta en línea en el Space de %1 como “%2” - elígelo en la lista de modelos sin descargar.</translation>
    </message>
    <message>
        <source>the transcription model (%1, non-commercial use only)</source>
        <translation>el modelo de transcripción (%1, solo uso no comercial)</translation>
    </message>
    <message>
        <source>finds tempo, bars and time signature</source>
        <translation>encuentra el tempo, los compases y la indicación de compás</translation>
    </message>
    <message>
        <source>composes and continues</source>
        <translation>compone y continúa</translation>
    </message>
    <message>
        <source>%1 - %2 (%3)</source>
        <translation>%1 - %2 (%3)</translation>
    </message>
    <message>
        <source>ONNX Runtime %1 - what the models run on (%2)</source>
        <translation>ONNX Runtime %1 - sobre lo que se ejecutan los modelos (%2)</translation>
    </message>
    <message>
        <source>ONNX Runtime - what the models run on</source>
        <translation>ONNX Runtime - sobre lo que se ejecutan los modelos</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>%1 could not be downloaded: %2 &quot;Refresh&quot; asks Hugging Face again.</source>
        <translation>No se pudo descargar %1: %2 “Actualizar” vuelve a preguntar a Hugging Face.</translation>
    </message>
    <message>
        <source>Asking Hugging Face about %1...</source>
        <translation>Preguntando a Hugging Face por %1...</translation>
    </message>
    <message>
        <source>Everything is installed.</source>
        <translation>Todo está instalado.</translation>
    </message>
    <message>
        <source>not on Hugging Face anymore</source>
        <translation>ya no está en Hugging Face</translation>
    </message>
    <message>
        <source>no readable answer from Hugging Face</source>
        <translation>Hugging Face no dio una respuesta legible</translation>
    </message>
    <message>
        <source>Checking %1...</source>
        <translation>Comprobando %1...</translation>
    </message>
    <message>
        <source>Searching Hugging Face for &quot;%1&quot;...</source>
        <translation>Buscando “%1” en Hugging Face...</translation>
    </message>
    <message>
        <source>Search failed: %1</source>
        <translation>Error en la búsqueda: %1</translation>
    </message>
    <message numerus="yes">
        <source>No other models for &quot;%1&quot; that can be downloaded (%n gated one(s) left out - they need a Hugging Face account).</source>
        <translation>
            <numerusform>No hay otros modelos para “%1” que se puedan descargar (%n modelo de acceso restringido omitido - necesita una cuenta de Hugging Face).</numerusform>
            <numerusform>No hay otros modelos para “%1” que se puedan descargar (%n modelos de acceso restringido omitidos - necesitan una cuenta de Hugging Face).</numerusform>
        </translation>
    </message>
    <message>
        <source>No other models for &quot;%1&quot;.</source>
        <translation>No hay otros modelos para “%1”.</translation>
    </message>
    <message numerus="yes">
        <source>Checking %n model(s) for an ONNX export...</source>
        <translation>
            <numerusform>Comprobando si %n modelo tiene una exportación ONNX...</numerusform>
            <numerusform>Comprobando si %n modelos tienen una exportación ONNX...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n compatible model(s) found - select one to download.</source>
        <translation>
            <numerusform>%n modelo compatible encontrado - selecciónalo para descargarlo.</numerusform>
            <numerusform>%n modelos compatibles encontrados - selecciona uno para descargarlo.</numerusform>
        </translation>
    </message>
    <message>
        <source>No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 tokenizer).</source>
        <translation>No se encontró ningún modelo compatible (necesita onnx/model_base.onnx, onnx/model_token.onnx y el tokenizador v2).</translation>
    </message>
    <message numerus="yes">
        <source>%n gated one(s) left out - they need a Hugging Face account.</source>
        <translation>
            <numerusform>%n modelo de acceso restringido omitido - necesita una cuenta de Hugging Face.</numerusform>
            <numerusform>%n modelos de acceso restringido omitidos - necesitan una cuenta de Hugging Face.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n could not be checked (%1).</source>
        <translation>
            <numerusform>%n no se pudo comprobar (%1).</numerusform>
            <numerusform>%n no se pudieron comprobar (%1).</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 could not be checked: %2</source>
        <translation>No se pudo comprobar %1: %2</translation>
    </message>
    <message>
        <source>%1 has no ONNX export (onnx/model_base.onnx and onnx/model_token.onnx).</source>
        <translation>%1 no tiene exportación ONNX (onnx/model_base.onnx y onnx/model_token.onnx).</translation>
    </message>
    <message>
        <source>%1 was not found on Hugging Face.</source>
        <translation>%1 no se encontró en Hugging Face.</translation>
    </message>
    <message>
        <source>Not usable</source>
        <translation>No se puede usar</translation>
    </message>
    <message>
        <source>%1 is gated: it needs a Hugging Face account with access, which downloads here do not use.</source>
        <translation>%1 es de acceso restringido: necesita una cuenta de Hugging Face con acceso, que las descargas de aquí no usan.</translation>
    </message>
    <message>
        <source>%1 is in the list - select it to download.</source>
        <translation>%1 está en la lista - selecciónalo para descargarlo.</translation>
    </message>
    <message>
        <source>%1 added - Download fetches it.</source>
        <translation>%1 añadido - Descargar lo obtiene.</translation>
    </message>
    <message>
        <source>%1 uses tokenizer %2 - only v2 models run natively.</source>
        <translation>%1 usa el tokenizador %2 - solo los modelos v2 se ejecutan de forma nativa.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC.</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.</source>
        <translation>Los modelos de este PC se ejecutan con ONNX Runtime %1. Aún no está instalado - una descarga de %2, una sola vez.</translation>
    </message>
    <message>
        <source>Models on this PC need ONNX Runtime %1 next to the editor.</source>
        <translation>Los modelos de este PC necesitan ONNX Runtime %1 junto al editor.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime: ONNX Runtime %1, en el procesador.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime: ONNX Runtime %1, en el procesador y la tarjeta gráfica.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Reinicia el editor para usarlo.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - download it again.</source>
        <translation>El runtime de %1 no superó su comprobación (%2) - descárgalo de nuevo.</translation>
    </message>
    <message>
        <source>Another editor window is downloading the runtime.</source>
        <translation>Otra ventana del editor está descargando el runtime.</translation>
    </message>
    <message>
        <source>Download runtime again (%1)</source>
        <translation>Descargar runtime de nuevo (%1)</translation>
    </message>
    <message>
        <source>Download runtime (%1)</source>
        <translation>Descargar runtime (%1)</translation>
    </message>
    <message>
        <source>Download graphics card support again (%1)</source>
        <translation>Descargar de nuevo el soporte de tarjeta gráfica (%1)</translation>
    </message>
    <message>
        <source>With graphics card support (%1)</source>
        <translation>Con soporte de tarjeta gráfica (%1)</translation>
    </message>
    <message>
        <source>Add graphics card support (%1)</source>
        <translation>Añadir soporte de tarjeta gráfica (%1)</translation>
    </message>
    <message>
        <source>The runtime is installed already.</source>
        <translation>El runtime ya está instalado.</translation>
    </message>
    <message>
        <source>Could not create %1.</source>
        <translation>No se pudo crear %1.</translation>
    </message>
    <message>
        <source>ONNX Runtime with graphics card support</source>
        <translation>ONNX Runtime con soporte de tarjeta gráfica</translation>
    </message>
    <message>
        <source>ONNX Runtime</source>
        <translation>ONNX Runtime</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Descargando %1...</translation>
    </message>
    <message>
        <source>Another MidiEditor AI window (process %1) is downloading into %2. Wait until it is done - the list shows the result when this window opens again.</source>
        <translation>Otra ventana de MidiEditor AI (proceso %1) está descargando en %2. Espera a que termine - la lista muestra el resultado cuando se vuelva a abrir esta ventana.</translation>
    </message>
    <message>
        <source>%1 cannot be locked for the download.</source>
        <translation>%1 no se puede bloquear para la descarga.</translation>
    </message>
    <message>
        <source>Not enough disk space: %1 needed, %2 free.</source>
        <translation>No hay suficiente espacio en disco: se necesitan %1 y hay %2 libres.</translation>
    </message>
    <message>
        <source>Deletes the partly downloaded files of this model</source>
        <translation>Elimina los archivos descargados en parte de este modelo</translation>
    </message>
    <message>
        <source>Your folder: %1</source>
        <translation>Tu carpeta: %1</translation>
    </message>
    <message>
        <source>Source: huggingface.co/%1.</source>
        <translation>Origen: huggingface.co/%1.</translation>
    </message>
    <message>
        <source>Also on the %1 Space as &quot;%2&quot; (online, no download).</source>
        <translation>También en el Space de %1 como “%2” (en línea, sin descarga).</translation>
    </message>
    <message>
        <source>Its authors&apos; conditions of use are shown before the download.</source>
        <translation>Las condiciones de uso de sus autores se muestran antes de la descarga.</translation>
    </message>
    <message>
        <source>Updated %1.</source>
        <translation>Actualizado %1.</translation>
    </message>
    <message>
        <source>Folder: %1</source>
        <translation>Carpeta: %1</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it downloads none.</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC, así que no descarga ninguno.</translation>
    </message>
    <message>
        <source>%1 was not downloaded.</source>
        <translation>%1 no se descargó.</translation>
    </message>
    <message>
        <source>Runtime</source>
        <translation>Runtime</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the editor&apos;s data folder). Download it now, before %3?</source>
        <translation>Los modelos de este PC se ejecutan con ONNX Runtime %1, que aún no está instalado (%2, se descarga una vez en la carpeta de datos del editor). ¿Descargarlo ahora, antes de %3?</translation>
    </message>
    <message>
        <source>%1 was not downloaded: Hugging Face does not offer its files right now.</source>
        <translation>%1 no se descargó: Hugging Face no ofrece sus archivos ahora mismo.</translation>
    </message>
    <message>
        <source>%1 was not downloaded: its folder would lie outside the models folder.</source>
        <translation>%1 no se descargó: su carpeta quedaría fuera de la carpeta de modelos.</translation>
    </message>
    <message>
        <source>Downloading %1 from huggingface.co/%2...</source>
        <translation>Descargando %1 de huggingface.co/%2...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Transcribe: tempo, bars</source>
        <translation>Transcribe: tempo, compases</translation>
    </message>
    <message>
        <source>MidiCreator, Song Plan</source>
        <translation>MidiCreator, Song Plan</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Es “%1” en la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>The Transcribe tab uses it to find tempo and bars.</source>
        <translation>La pestaña Transcribe lo usa para encontrar el tempo y los compases.</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the model lists.</source>
        <translation>Es “%1” en las listas de modelos.</translation>
    </message>
    <message>
        <source>Conditions of use - %1</source>
        <translation>Condiciones de uso - %1</translation>
    </message>
    <message>
        <source>%1 is the work of %2. Its weights are licensed %3 - &lt;b&gt;non-commercial use only&lt;/b&gt; - and its authors add the conditions below. What you download is a copy converted for the editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); the same license and conditions apply to it. The authors&apos; own page: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</source>
        <translation>%1 es obra de %2. Sus pesos tienen licencia %3 - &lt;b&gt;solo uso no comercial&lt;/b&gt; - y sus autores añaden las condiciones siguientes. Lo que descargas es una copia convertida para el editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); se le aplican la misma licencia y las mismas condiciones. La página de los autores: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</translation>
    </message>
    <message>
        <source>The license: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</source>
        <translation>La licencia: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</translation>
    </message>
    <message>
        <source>I have read the license and these conditions and accept them.</source>
        <translation>He leído la licencia y estas condiciones y las acepto.</translation>
    </message>
    <message>
        <source>Could not write %1: %2</source>
        <translation>No se pudo escribir %1: %2</translation>
    </message>
    <message>
        <source>Downloading %1: %2 of %3</source>
        <translation>Descargando %1: %2 de %3</translation>
    </message>
    <message>
        <source>the window was closed</source>
        <translation>se cerró la ventana</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>no se pudo escribir en el disco</translation>
    </message>
    <message>
        <source>the server did not send the file</source>
        <translation>el servidor no envió el archivo</translation>
    </message>
    <message>
        <source>The connection broke off (%1) - trying again in %2 s (%3 of %4)...</source>
        <translation>Se interrumpió la conexión (%1) - reintentando en %2 s (%3 de %4)...</translation>
    </message>
    <message>
        <source>%1 was left out: %2</source>
        <translation>%1 se omitió: %2</translation>
    </message>
    <message>
        <source>not the expected file (%1) - it was removed, the checked files stay</source>
        <translation>no es el archivo esperado (%1) - se eliminó, los archivos comprobados se conservan</translation>
    </message>
    <message>
        <source>could not rename %1</source>
        <translation>no se pudo cambiar el nombre de %1</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2. Download continues where it stopped.</source>
        <translation>Se detuvo la descarga de %1: %2. Descargar continúa donde se detuvo.</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2</source>
        <translation>Se detuvo la descarga de %1: %2</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 está instalado.</translation>
    </message>
    <message>
        <source>Not downloaded (not needed to run): %1.</source>
        <translation>No descargado (no se necesita para ejecutar): %1.</translation>
    </message>
    <message>
        <source>Stopping...</source>
        <translation>Deteniendo...</translation>
    </message>
    <message>
        <source>A generation or a transcription is running and may be reading the model&apos;s files - try again when it is done.</source>
        <translation>Hay una generación o una transcripción en curso que puede estar leyendo los archivos del modelo - inténtalo de nuevo cuando termine.</translation>
    </message>
    <message>
        <source>Delete model</source>
        <translation>Eliminar modelo</translation>
    </message>
    <message>
        <source>Delete %1 (%2) from this PC? You can download it again later.</source>
        <translation>¿Eliminar %1 (%2) de este PC? Puedes volver a descargarlo más tarde.</translation>
    </message>
    <message>
        <source>%1 deleted.</source>
        <translation>%1 eliminado.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1 - is the model still in use (another editor window)?</source>
        <translation>No se pudo eliminar todo en %1 - ¿sigue en uso el modelo (otra ventana del editor)?</translation>
    </message>
    <message>
        <source>Delete partial download</source>
        <translation>Eliminar descarga parcial</translation>
    </message>
    <message>
        <source>Delete the partly downloaded files of %1 (%2)? A later Download starts from the beginning.</source>
        <translation>¿Eliminar los archivos descargados en parte de %1 (%2)? Una descarga posterior empieza desde el principio.</translation>
    </message>
    <message>
        <source>%1 is being downloaded by another window - nothing was deleted.</source>
        <translation>%1 se está descargando en otra ventana - no se eliminó nada.</translation>
    </message>
    <message>
        <source>The partial download of %1 was deleted.</source>
        <translation>Se eliminó la descarga parcial de %1.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1.</source>
        <translation>No se pudo eliminar todo en %1.</translation>
    </message>
    <message>
        <source>Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)</source>
        <translation>Carpeta de un modelo ONNX (midi-composer, Orpheus, MuScriptor, Beat This!)</translation>
    </message>
    <message>
        <source>Not a usable model</source>
        <translation>No es un modelo utilizable</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Añadido - es “%1” en la pestaña Transcribe.</translation>
    </message>
    <message>
        <source>Added - the Transcribe tab uses it to find tempo and bars.</source>
        <translation>Añadido - la pestaña Transcribe lo usa para encontrar el tempo y los compases.</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the model lists.</source>
        <translation>Añadido - es “%1” en las listas de modelos.</translation>
    </message>
    <message>
        <source>%1 has a partial download (%2). Delete those files as well?</source>
        <translation>%1 tiene una descarga parcial (%2). ¿Eliminar también esos archivos?</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Native models on the graphics card (CUDA) instead of the processor.</source>
        <translation>Modelos nativos en la tarjeta gráfica (CUDA) en lugar del procesador.</translation>
    </message>
    <message>
        <source>Graphics card</source>
        <translation>Tarjeta gráfica</translation>
    </message>
    <message>
        <source>Native models on the graphics card: %1.
Off: on the processor.</source>
        <translation>Modelos nativos en la tarjeta gráfica: %1.
Desactivado: en el procesador.</translation>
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
        <translation>no es ONNX Runtime</translation>
    </message>
    <message>
        <source>it does not answer</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation>no responde</translation>
    </message>
    <message>
        <source>it is version %1, the editor needs %2</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed</extracomment>
        <translation>es la versión %1, el editor necesita la %2</translation>
    </message>
    <message>
        <source>no package</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against</extracomment>
        <translation>sin paquete</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>Falta %1</translation>
    </message>
    <message>
        <source>%1 has the wrong size</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 tiene un tamaño incorrecto</translation>
    </message>
    <message>
        <source>%1 is not the expected file</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 no es el archivo esperado</translation>
    </message>
    <message>
        <source>Close other programs, or choose a smaller model.</source>
        <translation>Cierra otros programas o elige un modelo más pequeño.</translation>
    </message>
    <message>
        <source>Close what else uses the graphics card - a game, a video or stream, another model or another MidiEditor AI window (the %1 tab shows who holds video memory; %2 there releases what a window holds) - or run on the processor (%3 &gt; %4 &gt; %5).</source>
        <extracomment>%1 the resource monitor&apos;s tab, %2 its button that releases the models, %3 &gt; %4 &gt; %5 the settings page and section of the device</extracomment>
        <translation>Cierra lo que más use la tarjeta gráfica - un juego, un vídeo o una retransmisión, otro modelo u otra ventana de MidiEditor AI (la pestaña %1 muestra quién retiene la memoria de vídeo; %2 libera lo que retiene una ventana) - o ejecuta en el procesador (%3 &gt; %4 &gt; %5).</translation>
    </message>
    <message>
        <source>Generation failed: %1</source>
        <translation>Error en la generación: %1</translation>
    </message>
    <message>
        <source>Re-pitching failed: %1</source>
        <translation>Error al cambiar la altura: %1</translation>
    </message>
    <message>
        <source>Transcription failed: %1</source>
        <translation>Error en la transcripción: %1</translation>
    </message>
    <message>
        <source>Tempo detection failed: %1</source>
        <translation>Error en la detección de tempo: %1</translation>
    </message>
    <message>
        <source>Loading the model failed: %1</source>
        <translation>Error al cargar el modelo: %1</translation>
    </message>
    <message>
        <source>Generation stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Generación detenida: la tarjeta gráfica se quedó sin memoria. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Generation stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Generación detenida: no hay suficiente memoria libre. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Cambio de altura detenido: la tarjeta gráfica se quedó sin memoria. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Cambio de altura detenido: no hay suficiente memoria libre. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transcripción detenida: la tarjeta gráfica se quedó sin memoria. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transcripción detenida: no hay suficiente memoria libre. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Detección de tempo detenida: la tarjeta gráfica se quedó sin memoria. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Detección de tempo detenida: no hay suficiente memoria libre. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Carga del modelo detenida: la tarjeta gráfica se quedó sin memoria. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Carga del modelo detenida: no hay suficiente memoria libre. %1 (ONNX Runtime: %2)</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - models on this PC are not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - los modelos de este PC no están disponibles.</translation>
    </message>
    <message>
        <source>Another ONNX Runtime is already loaded in the editor (%1): %2. Restart the editor - if this comes back, remove that onnxruntime.dll or the program that puts it into other programs.</source>
        <extracomment>%1 a folder, %2 why that DLL cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>Ya hay otro ONNX Runtime cargado en el editor (%1): %2. Reinicia el editor - si vuelve a ocurrir, elimina ese onnxruntime.dll o el programa que lo introduce en otros programas.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: the runtime in %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 a folder, %2 why its files failed the check (&quot;onnxruntime.dll is missing&quot;)</extracomment>
        <translation>No se pudo cargar el runtime de los modelos de este PC: el runtime de %1 no se puede usar (%2). “Modelos...” lo descarga de nuevo.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 does not load (Windows error %2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 the number of the Windows error</extracomment>
        <translation>No se pudo cargar el runtime de los modelos de este PC: %1 no se carga (error de Windows %2). “Modelos...” lo descarga de nuevo.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 why it cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>No se pudo cargar el runtime de los modelos de este PC: %1 no se puede usar (%2). “Modelos...” lo descarga de nuevo.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC is not installed - &quot;Models...&quot; downloads it.</source>
        <translation>El runtime de los modelos de este PC no está instalado - “Modelos...” lo descarga.</translation>
    </message>
</context>
<context>
    <name>NewNoteTool</name>
    <message>
        <source>Create note</source>
        <translation>Crear nota</translation>
    </message>
    <message>
        <source>Create Program Change Event</source>
        <translation>Crear evento de cambio de programa</translation>
    </message>
    <message>
        <source>Create Time Signature Event</source>
        <translation>Crear evento de indicación de compás</translation>
    </message>
    <message>
        <source>Create Tempo Change Event</source>
        <translation>Crear evento de cambio de tempo</translation>
    </message>
    <message>
        <source>Create Key Signature Event</source>
        <translation>Crear evento de armadura</translation>
    </message>
    <message>
        <source>Create Control Change Event</source>
        <translation>Crear evento de Control Change</translation>
    </message>
    <message>
        <source>Create Key Pressure Event</source>
        <translation>Crear evento de presión de tecla</translation>
    </message>
    <message>
        <source>Create Channel Pressure Event</source>
        <translation>Crear evento de presión de canal</translation>
    </message>
    <message>
        <source>Create Text Event</source>
        <translation>Crear evento de texto</translation>
    </message>
    <message>
        <source>Create Unknown Event</source>
        <translation>Crear evento desconocido</translation>
    </message>
    <message>
        <source>Create SysEx Event</source>
        <translation>Crear evento SysEx</translation>
    </message>
    <message>
        <source>Create Pitch Bend Event</source>
        <translation>Crear evento de pitch bend</translation>
    </message>
</context>
<context>
    <name>OrpheusBackend</name>
    <message>
        <source>The Space does not offer the expected handlers (update_state_from_dropdown, generate_music_and_state) - it may have changed.</source>
        <translation>El Space no ofrece los handlers esperados (update_state_from_dropdown, generate_music_and_state) - puede haber cambiado.</translation>
    </message>
    <message>
        <source>generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.</source>
        <translation>generate_music_and_state toma %1 entradas, se esperaban %2 - el Space ha cambiado.</translation>
    </message>
    <message>
        <source>Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.</source>
        <translation>La entrada %1 de generate_music_and_state es de tipo %2, se esperaba %3 - el Space ha cambiado.</translation>
    </message>
    <message>
        <source>generate_music_and_state returns no MIDI files - the Space has changed.</source>
        <translation>generate_music_and_state no devuelve archivos MIDI - el Space ha cambiado.</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>El Space no muestra ningún modelo.</translation>
    </message>
    <message>
        <source>Could not read the Orpheus Space&apos;s configuration: %1</source>
        <translation>No se pudo leer la configuración del Space de Orpheus: %1</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model only (MidiCreator &gt; Models...: download one).</source>
        <translation>El cambio de altura solo funciona con un modelo nativo de Orpheus (MidiCreator &gt; Modelos...: descarga uno).</translation>
    </message>
    <message>
        <source>Reading the Orpheus Space&apos;s configuration...</source>
        <translation>Leyendo la configuración del Space de Orpheus...</translation>
    </message>
    <message>
        <source>Orpheus composes from instruments: choose at least one pitched instrument (drums alone are not enough).</source>
        <translation>Orpheus compone a partir de instrumentos: elige al menos un instrumento con altura definida (solo batería no basta).</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>No hay material de prompt para continuar.</translation>
    </message>
    <message>
        <source>Orpheus continues from pitched instruments - the prompt has drums only. Use midi-composer for it, or include an instrument.</source>
        <translation>Orpheus continúa a partir de instrumentos con altura definida - el prompt solo tiene batería. Usa midi-composer para eso o incluye un instrumento.</translation>
    </message>
    <message>
        <source>Unknown Orpheus model &quot;%1&quot;. Models: %2.</source>
        <translation>Modelo de Orpheus desconocido “%1”. Modelos: %2.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Subiendo el prompt...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Error al subir: %1</translation>
    </message>
    <message>
        <source>Choosing the model %1...</source>
        <translation>Eligiendo el modelo %1...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>Esperando a la GPU...</translation>
    </message>
    <message>
        <source>Waiting for the GPU... %1</source>
        <translation>Esperando a la GPU... %1</translation>
    </message>
    <message>
        <source>The Orpheus Space returned no MIDI files.</source>
        <translation>El Space de Orpheus no devolvió archivos MIDI.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>En cola: posición %1 de %2...</translation>
    </message>
    <message>
        <source>Orpheus is composing (10 variants)...</source>
        <translation>Orpheus está componiendo (10 variantes)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Error en la descarga: %1</translation>
    </message>
    <message>
        <source>A variant has no new notes.</source>
        <translation>Una variante no tiene notas nuevas.</translation>
    </message>
    <message>
        <source>No variant could be placed on the song&apos;s grid: %1</source>
        <translation>Ninguna variante se pudo colocar en la cuadrícula de la canción: %1</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - native models are not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - los modelos nativos no están disponibles.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it (or add its folder) with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>El modelo “%1” no está instalado - descárgalo (o añade su carpeta) con “Modelos...” en MidiCreator.</translation>
    </message>
    <message>
        <source>Loading the Orpheus model...</source>
        <translation>Cargando el modelo de Orpheus...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>Esperando a que se detenga la ejecución anterior...</translation>
    </message>
    <message>
        <source>The native Orpheus model returned no variants.</source>
        <translation>El modelo nativo de Orpheus no devolvió variantes.</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on the graphics card...</source>
        <translation>Orpheus está eligiendo nuevas alturas en la tarjeta gráfica...</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on this PC...</source>
        <translation>Orpheus está eligiendo nuevas alturas en este PC...</translation>
    </message>
    <message>
        <source>None of the chosen notes reached the model (muted, or outside the prompt).</source>
        <translation>Ninguna de las notas elegidas llegó al modelo (silenciadas o fuera del prompt).</translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %n note(s) at most - %1 were asked for, the rest is left out.</source>
        <translation>
            <numerusform>Una ejecución escribe como máximo unas %n nota - se pidieron %1, el resto se omite.</numerusform>
            <numerusform>Una ejecución escribe como máximo unas %n notas - se pidieron %1, el resto se omite.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>Descargando %n variante...</numerusform>
            <numerusform>Descargando %n variantes...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%1 de %n variante no se pudo descargar (%2) - las otras %3 se conservan.</numerusform>
            <numerusform>%1 de %n variantes no se pudieron descargar (%2) - las otras %3 se conservan.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus está componiendo en la tarjeta gráfica (%n variante)...</numerusform>
            <numerusform>Orpheus está componiendo en la tarjeta gráfica (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus está componiendo en este PC (%n variante)...</numerusform>
            <numerusform>Orpheus está componiendo en este PC (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%1 de %n variante se detuvo al final de los compases pedidos, tras %2 de hasta %3.</numerusform>
            <numerusform>%1 de %n variantes se detuvieron al final de los compases pedidos, tras %2 de hasta %3.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n token</numerusform>
            <numerusform>%n tokens</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>OrpheusConvert</name>
    <message>
        <source>Not a MIDI file.</source>
        <translation>No es un archivo MIDI.</translation>
    </message>
    <message>
        <source>SMPTE timing is not supported.</source>
        <translation>No se admite el tiempo SMPTE.</translation>
    </message>
    <message>
        <source>The variant does not repeat the end of the prompt - it cannot be placed.</source>
        <translation>La variante no repite el final del prompt - no se puede colocar.</translation>
    </message>
    <message>
        <source>The variant does not repeat the seed - it cannot be placed.</source>
        <translation>La variante no repite el seed - no se puede colocar.</translation>
    </message>
</context>
<context>
    <name>OrpheusGenerator</name>
    <message>
        <source>Not enough graphics card memory: the cache of %1 variants takes %2 MB, and the run needs about %3 MB beside it, but only %4 MB are left. A shorter prompt would fit. %5</source>
        <extracomment>%1 the variants, %2-%4 sizes in MB, %5 what to do (a whole sentence)</extracomment>
        <translation>No hay suficiente memoria de la tarjeta gráfica: la caché de %1 variantes ocupa %2 MB, y la ejecución necesita unos %3 MB además, pero solo quedan %4 MB. Un prompt más corto cabría. %5</translation>
    </message>
    <message>
        <source>No Orpheus model in &quot;%1&quot; (it needs orpheus.onnx).</source>
        <translation>No hay ningún modelo de Orpheus en “%1” (necesita orpheus.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not an Orpheus export for the editor (GroupQueryAttention with a cache buffer).</source>
        <translation>El modelo en “%1” no es una exportación de Orpheus para el editor (GroupQueryAttention con búfer de caché).</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - el generador nativo no está disponible.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>No hay ningún modelo cargado.</translation>
    </message>
    <message>
        <source>The passage is too long for the model (%1 tokens, at most %2).</source>
        <translation>El pasaje es demasiado largo para el modelo (%1 tokens, como máximo %2).</translation>
    </message>
</context>
<context>
    <name>OrtShared</name>
    <message>
        <source>The graphics card could not be used (%1) - running on the processor.</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>No se pudo usar la tarjeta gráfica (%1) - se ejecuta en el procesador.</translation>
    </message>
    <message>
        <source>The graphics card has not enough memory for the model&apos;s cache (%1 MB) - running on the processor.</source>
        <translation>La tarjeta gráfica no tiene memoria suficiente para la caché del modelo (%1 MB) - se ejecuta en el procesador.</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <source>ONNX Runtime does not start: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>ONNX Runtime no se inicia: %1</translation>
    </message>
    <message>
        <source>The beat tracker could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>No se pudo cargar el detector de pulso: %1</translation>
    </message>
    <message>
        <source>The model could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>No se pudo cargar el modelo: %1</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>No hay suficiente memoria de la tarjeta gráfica para la caché del modelo (%1 MB) - un prompt más corto cabría. %2</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>No hay suficiente memoria de la tarjeta gráfica para la caché del modelo (%1 MB). %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>No hay suficiente memoria principal para la caché del modelo (%1 MB) - un prompt más corto cabría. %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>No hay suficiente memoria principal para la caché del modelo (%1 MB). %2</translation>
    </message>
</context>
<context>
    <name>PasteSpecialDialog</name>
    <message>
        <source>Paste Special</source>
        <translation>Pegado especial</translation>
    </message>
    <message>
        <source>Where should the pasted events go?</source>
        <translation>¿Dónde deben ir los eventos pegados?</translation>
    </message>
    <message>
        <source>Create new tracks for pasted events  (recommended)</source>
        <translation>Crear pistas nuevas para los eventos pegados  (recomendado)</translation>
    </message>
    <message>
        <source>Adds one new track per source track. Channels are preserved. Best for cross-instance pastes — you can audition the pasted material in isolation before merging.</source>
        <translation>Añade una pista nueva por cada pista de origen. Los canales se conservan. Lo mejor para pegar entre instancias: puedes escuchar el material pegado por separado antes de combinarlo.</translation>
    </message>
    <message>
        <source>Preserve source track + channel mapping (1:1)</source>
        <translation>Conservar la asignación de pista y canal de origen (1:1)</translation>
    </message>
    <message>
        <source>Reuses an existing target track when its name matches a source track. Otherwise creates a new track with the source&apos;s name. Channels are preserved.</source>
        <translation>Reutiliza una pista de destino existente cuando su nombre coincide con una pista de origen. Si no, crea una pista nueva con el nombre del origen. Los canales se conservan.</translation>
    </message>
    <message>
        <source>Paste to current edit track + channel  (legacy)</source>
        <translation>Pegar en la pista y el canal de edición actuales  (heredado)</translation>
    </message>
    <message>
        <source>Collapses every regular event onto the current edit target. Meta events keep their dedicated channels (16/17/18).</source>
        <translation>Junta todos los eventos normales en el destino de edición actual. Los eventos meta mantienen sus canales propios (16/17/18).</translation>
    </message>
    <message>
        <source>Skip notes already present at the target (avoid duplicates)</source>
        <translation>Omitir las notas que ya existen en el destino (evitar duplicados)</translation>
    </message>
    <message>
        <source>When checked, note events that would land exactly on an identical existing note (same channel, position and pitch) are not pasted, so a repeated paste doesn&apos;t create invisible stacked duplicates.</source>
        <translation>Si está marcado, los eventos de nota que caerían exactamente sobre una nota idéntica ya existente (mismo canal, posición y altura) no se pegan, para que un pegado repetido no cree duplicados apilados e invisibles.</translation>
    </message>
    <message>
        <source>Don&apos;t ask again — use this for the rest of the session</source>
        <translation>No volver a preguntar — usar esto durante el resto de la sesión</translation>
    </message>
    <message>
        <source>Make this the new default (persists across launches)</source>
        <translation>Establecer como nuevo valor predeterminado (se mantiene entre inicios)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Pista %1</translation>
    </message>
    <message numerus="yes">
        <source>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</source>
        <translation>
            <numerusform>Portapapeles: %n evento, %1 (%2), %3 (%4), %5 de música.</numerusform>
            <numerusform>Portapapeles: %n eventos, %1 (%2), %3 (%4), %5 de música.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n source track(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n pista de origen</numerusform>
            <numerusform>%n pistas de origen</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n canal</numerusform>
            <numerusform>%n canales</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠  %n of these notes are already present here (they were pasted to this spot before). Paste again anyway?</source>
        <translation>
            <numerusform>⚠  %n de estas notas ya está aquí (se pegó antes en este punto). ¿Pegar de nuevo de todos modos?</numerusform>
            <numerusform>⚠  %n de estas notas ya están aquí (se pegaron antes en este punto). ¿Pegar de nuevo de todos modos?</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PerformanceSettingsWidget</name>
    <message>
        <source>System &amp; Performance</source>
        <translation>Sistema y rendimiento</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>Actualizaciones</translation>
    </message>
    <message>
        <source>Check for updates at startup</source>
        <translation>Buscar actualizaciones al iniciar</translation>
    </message>
    <message>
        <source>Automatically check for new versions when the application starts.</source>
        <translation>Busca automáticamente nuevas versiones al iniciar la aplicación.</translation>
    </message>
    <message>
        <source>If unchecked, MidiEditor AI will not contact the GitHub release API on startup.</source>
        <translation>Si no está marcado, MidiEditor AI no contactará con la API de versiones de GitHub al iniciar.</translation>
    </message>
    <message>
        <source>High DPI Scaling</source>
        <translation>Escalado de alta resolución</translation>
    </message>
    <message>
        <source>Ignore system UI scaling</source>
        <translation>Ignorar el escalado de la interfaz del sistema</translation>
    </message>
    <message>
        <source>Disable high DPI scaling for UI elements</source>
        <translation>Desactiva el escalado de alta resolución para los elementos de la interfaz</translation>
    </message>
    <message>
        <source>Provides smallest UI but may be hard to read on high DPI displays.
Changes apply on restart.</source>
        <translation>Ofrece la interfaz más pequeña, pero puede ser difícil de leer en pantallas de alta resolución.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Ignore system font scaling</source>
        <translation>Ignorar el escalado de fuentes del sistema</translation>
    </message>
    <message>
        <source>Keep fonts at their original sizes regardless of system DPI.</source>
        <translation>Mantiene las fuentes en su tamaño original sin importar el DPI del sistema.</translation>
    </message>
    <message>
        <source>Prevents fonts from scaling with system DPI.
Changes apply on restart.</source>
        <translation>Evita que las fuentes se escalen con el DPI del sistema.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Use rounded scaling behavior</source>
        <translation>Usar escalado redondeado</translation>
    </message>
    <message>
        <source>Use integer scaling instead of fractional.</source>
        <translation>Usa escalado entero en lugar de fraccionario.</translation>
    </message>
    <message>
        <source>Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.
Changes apply on restart.</source>
        <translation>El escalado entero (100%, 200%) puede dar un texto más nítido que el fraccionario (125%, 150%), pero produce una interfaz más grande.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Unlock widget minimum sizes</source>
        <translation>Desbloquear los tamaños mínimos de los widgets</translation>
    </message>
    <message>
        <source>When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts.</source>
        <translation>Si está activado, permite reducir las pestañas de los widgets a tamaños muy pequeños sin que se cierren de golpe. Útil para diseños compactos.</translation>
    </message>
    <message>
        <source>Allows resizing widgets smaller than their normal minimum size.
Changes apply on restart.</source>
        <translation>Permite redimensionar los widgets por debajo de su tamaño mínimo normal.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Rendering Quality</source>
        <translation>Calidad de renderizado</translation>
    </message>
    <message>
        <source>Enable software anti-aliasing</source>
        <translation>Activar suavizado por software</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing. Smoother edges but reduces performance.</source>
        <translation>Suavizado por CPU. Bordes más suaves, pero reduce el rendimiento.</translation>
    </message>
    <message>
        <source>Enable software smooth pixmap transforms</source>
        <translation>Activar transformaciones suaves de pixmap por software</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms. Smoother scaling but reduces performance.</source>
        <translation>Transformaciones suaves de pixmap por CPU. Escalado más suave, pero reduce el rendimiento.</translation>
    </message>
    <message>
        <source>Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application.</source>
        <translation>Nota: el tearing del renderizado por software lo controlan los drivers gráficos y el compositor, no esta aplicación.</translation>
    </message>
    <message>
        <source>Hardware Acceleration</source>
        <translation>Aceleración por hardware</translation>
    </message>
    <message>
        <source>Enable GPU acceleration for MIDI events</source>
        <translation>Activar la aceleración por GPU para los eventos MIDI</translation>
    </message>
    <message>
        <source>Use OpenGL for GPU-accelerated MIDI rendering.</source>
        <translation>Usa OpenGL para renderizar MIDI con aceleración por GPU.</translation>
    </message>
    <message>
        <source>GPU acceleration uses direct OpenGL widgets for maximum performance.
Changes apply on restart.</source>
        <translation>La aceleración por GPU usa widgets OpenGL directos para obtener el máximo rendimiento.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Hardware anti-aliasing (MSAA):</source>
        <translation>Suavizado por hardware (MSAA):</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>Desactivado</translation>
    </message>
    <message>
        <source>2x MSAA</source>
        <translation>MSAA 2x</translation>
    </message>
    <message>
        <source>4x MSAA</source>
        <translation>MSAA 4x</translation>
    </message>
    <message>
        <source>8x MSAA</source>
        <translation>MSAA 8x</translation>
    </message>
    <message>
        <source>GPU-based anti-aliasing. Higher values provide smoother edges but reduces performance.
Changes apply on restart.</source>
        <translation>Suavizado por GPU. Los valores más altos dan bordes más suaves, pero reducen el rendimiento.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Changes apply on restart.</source>
        <translation>Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Enable hardware smooth transforms</source>
        <translation>Activar transformaciones suaves por hardware</translation>
    </message>
    <message>
        <source>GPU-based texture filtering for smoother scaling but reduces performance.</source>
        <translation>Filtrado de texturas por GPU para un escalado más suave, pero reduce el rendimiento.</translation>
    </message>
    <message>
        <source>Enable VSync</source>
        <translation>Activar VSync</translation>
    </message>
    <message>
        <source>Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.
Changes apply on restart.</source>
        <translation>Sincroniza el renderizado de OpenGL con la frecuencia de actualización de la pantalla. Evita el tearing, pero puede reducir la capacidad de respuesta.
Los cambios se aplican al reiniciar.</translation>
    </message>
    <message>
        <source>Auto-Save</source>
        <translation>Guardado automático</translation>
    </message>
    <message>
        <source>Enable auto-save</source>
        <translation>Activar el guardado automático</translation>
    </message>
    <message>
        <source>Automatically save a backup copy after a period of inactivity.</source>
        <translation>Guarda automáticamente una copia de seguridad tras un periodo de inactividad.</translation>
    </message>
    <message>
        <source>Saves a backup copy (.autosave) alongside your file; documents without a file name are backed up in the editor&apos;s data folder.
Your original file is never overwritten. The backup is deleted on normal save/exit.</source>
        <translation>Guarda una copia de seguridad (.autosave) junto a tu archivo; los documentos sin nombre de archivo se copian en la carpeta de datos del editor.
Tu archivo original nunca se sobrescribe. La copia se elimina al guardar o salir con normalidad.</translation>
    </message>
    <message>
        <source>Save after idle (seconds):</source>
        <translation>Guardar tras inactividad (segundos):</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Auto-save triggers after this many seconds of no editing activity - and after twice that time at the latest while the editing never pauses.</source>
        <translation>El guardado automático se activa tras estos segundos sin actividad de edición - y, como máximo, tras el doble de ese tiempo si la edición no se detiene nunca.</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Reproducción</translation>
    </message>
    <message>
        <source>Lock side panels during playback</source>
        <translation>Bloquear los paneles laterales durante la reproducción</translation>
    </message>
    <message>
        <source>When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live.</source>
        <translation>Si está activado, los paneles Pistas, Canales, Evento y Protocolo se desactivan mientras se reproduce un archivo MIDI (comportamiento heredado). Desactívalo para mantenerlos interactivos y poder alternar la visibilidad de pistas y canales en directo.</translation>
    </message>
    <message>
        <source>Off (default): you can show/hide tracks and channels while the song is playing.
On: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier).</source>
        <translation>Desactivado (predeterminado): puedes mostrar u ocultar pistas y canales mientras suena la canción.
Activado: los paneles son de solo lectura durante la reproducción (como en MidiEditor 1.4.1 y anteriores).</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Restablecer valores predeterminados</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>Suavizado por CPU para la cuadrícula de notas. Bordes más suaves, pero reduce el rendimiento. Se aplica con y sin aceleración por GPU.</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>Transformaciones suaves de pixmap por CPU para la cuadrícula de notas. Escalado más suave, pero reduce el rendimiento. Se aplican con y sin aceleración por GPU.</translation>
    </message>
    <message>
        <source>Active now: OpenGL (GPU acceleration).</source>
        <translation>Activo ahora: OpenGL (aceleración por GPU).</translation>
    </message>
    <message>
        <source>Software rendering takes effect after a restart.</source>
        <translation>El renderizado por software se aplica tras reiniciar.</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration is ignored at %1% display scaling. Enable &apos;Ignore system UI scaling&apos; above to use it (restart required).</source>
        <translation>Activo ahora: renderizado por software - la aceleración por GPU se ignora con un escalado de pantalla del %1%. Activa “Ignorar el escalado de la interfaz del sistema” arriba para usarla (requiere reiniciar).</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration takes effect after a restart.</source>
        <translation>Activo ahora: renderizado por software - la aceleración por GPU se aplica tras reiniciar.</translation>
    </message>
    <message>
        <source>Active now: software rendering.</source>
        <translation>Activo ahora: renderizado por software.</translation>
    </message>
</context>
<context>
    <name>PostUpdateDialog</name>
    <message>
        <source>Update Successful</source>
        <translation>Actualización correcta</translation>
    </message>
    <message>
        <source>&lt;h2&gt;%1 Update Successful&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;Actualización a %1 correcta&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>MidiEditor AI has been updated to &lt;b&gt;version %1&lt;/b&gt;.</source>
        <translation>MidiEditor AI se ha actualizado a la &lt;b&gt;versión %1&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading patch notes...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Cargando notas de la versión...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>&lt;i&gt;No patch notes available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;No hay notas de la versión disponibles para esta versión.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Registro de cambios completo&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Sitio web&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load patch notes. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;No se pudieron cargar las notas de la versión. Consulta el &lt;a href=&apos;%1&apos;&gt;sitio web&lt;/a&gt; para más detalles.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>PrApply</name>
    <message>
        <source>Merge PR: %1</source>
        <translation>Combinar PR: %1</translation>
    </message>
    <message>
        <source>Merge PR from %1: %2</source>
        <translation>Combinar PR de %1: %2</translation>
    </message>
    <message>
        <source>Revert: %1</source>
        <translation>Revertir: %1</translation>
    </message>
    <message>
        <source>Revert from %1: %2</source>
        <translation>Revertir de %1: %2</translation>
    </message>
</context>
<context>
    <name>PrCreateDialog</name>
    <message>
        <source>Create PR</source>
        <translation>Crear PR</translation>
    </message>
    <message>
        <source>Describe what changed (visible to peers)</source>
        <translation>Describe qué cambió (visible para los participantes)</translation>
    </message>
    <message>
        <source>Message:</source>
        <translation>Mensaje:</translation>
    </message>
    <message>
        <source>Copy token</source>
        <translation>Copiar token</translation>
    </message>
    <message>
        <source>Save bundle...</source>
        <translation>Guardar bundle...</translation>
    </message>
    <message>
        <source>Post to Discord</source>
        <translation>Publicar en Discord</translation>
    </message>
    <message>
        <source>POST a Discord embed with the smart-paste token + bundle attachment.</source>
        <translation>Envía (POST) un embed de Discord con el token de pegado inteligente + el bundle adjunto.</translation>
    </message>
    <message>
        <source>Configure a webhook URL in Settings → Collaboration first.</source>
        <translation>Configura primero una URL de webhook en Configuración → Colaboración.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Nothing to share — no new commits since your last PR. Save some changes first, then come back here.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Nada que compartir — no hay commits nuevos desde tu último PR. Guarda algunos cambios primero y vuelve aquí.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Last-shared anchor not found in history — showing all commits (sidecar may have been restored or edited).&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ No se encontró en el historial el ancla de lo último compartido — se muestran todos los commits (puede que el sidecar se haya restaurado o editado).&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Token size: %1 — fits in a Discord embed code block. Recipient pastes with Ctrl+V.</source>
        <translation>Tamaño del token: %1 — cabe en un bloque de código de un embed de Discord. El destinatario lo pega con Ctrl+V.</translation>
    </message>
    <message>
        <source>Token size: %1 — too large for inline chat. Use Save bundle… and share the file, or Post to Discord (the bundle is uploaded as an attachment).</source>
        <translation>Tamaño del token: %1 — demasiado grande para un chat en línea. Usa Guardar bundle… y comparte el archivo, o Publicar en Discord (el bundle se sube como adjunto).</translation>
    </message>
    <message>
        <source>Token size: %1 — very large. Discord attachment limit is 25 MB; sharing should still work, but consider splitting the work into multiple smaller PRs.</source>
        <translation>Tamaño del token: %1 — muy grande. El límite de adjuntos de Discord es de 25 MB; compartir debería funcionar igualmente, pero considera dividir el trabajo en varios PR más pequeños.</translation>
    </message>
    <message>
        <source>✓ Token copied to clipboard (%1). Paste it anywhere — Discord, DM, email, …</source>
        <translation>✓ Token copiado al portapapeles (%1). Pégalo donde quieras — Discord, mensaje directo, correo, …</translation>
    </message>
    <message>
        <source>Save PR bundle</source>
        <translation>Guardar bundle de PR</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json)</source>
        <translation>Bundle de PR de MidiEditor (*.midiedit-pr.json)</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>Error al guardar</translation>
    </message>
    <message>
        <source>Could not write the bundle file. Check directory permissions.</source>
        <translation>No se pudo escribir el archivo del bundle. Comprueba los permisos del directorio.</translation>
    </message>
    <message>
        <source>✓ Bundle saved to %1</source>
        <translation>✓ Bundle guardado en %1</translation>
    </message>
    <message>
        <source>Posting to Discord webhook… (size: %1)</source>
        <translation>Publicando en el webhook de Discord… (tamaño: %1)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;From session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Author:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit(s) since last share &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 added &amp;nbsp; ⋅%5 removed &amp;nbsp; ~%6 modified</source>
        <translation>
            <numerusform>&lt;b&gt;De la sesión&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Autor:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit desde la última vez que se compartió &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 añadidos &amp;nbsp; ⋅%5 eliminados &amp;nbsp; ~%6 modificados</numerusform>
            <numerusform>&lt;b&gt;De la sesión&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Autor:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commits desde la última vez que se compartió &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 añadidos &amp;nbsp; ⋅%5 eliminados &amp;nbsp; ~%6 modificados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n hunk(s)</source>
        <comment>%n commit(s) since last share - %3:</comment>
        <translation>
            <numerusform>%n hunk</numerusform>
            <numerusform>%n hunks</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrReviewDialog</name>
    <message>
        <source>Review AI changes — %1</source>
        <translation>Revisar cambios de la IA — %1</translation>
    </message>
    <message>
        <source>Review PR — %1</source>
        <translation>Revisar PR — %1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>c. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>c. %1–%2</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>(desconocido)</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your file ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;coincide con tu archivo ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different session ⚠&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;sesión distinta ⚠&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: gray;&apos;&gt;(initial commit)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: gray;&apos;&gt;(commit inicial)&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your current head ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;coincide con tu head actual ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different from your current head ⚠ — bundle is from an older or diverged version&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;distinto de tu head actual ⚠ — el bundle es de una versión anterior o divergente&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;From:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Created:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message:&lt;/b&gt; %8</source>
        <translation>&lt;b&gt;De:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Creado:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Sesión:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Padre:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Mensaje:&lt;/b&gt; %8</translation>
    </message>
    <message>
        <source>&lt;i&gt;Some hunks may not apply cleanly because the file has changed since this PR was created. Hunks marked &lt;b&gt;⚠ N/M found&lt;/b&gt; reference events that no longer exist; the rest will still apply.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Puede que algunos hunks no se apliquen limpiamente porque el archivo ha cambiado desde que se creó este PR. Los hunks marcados con &lt;b&gt;⚠ N/M encontrados&lt;/b&gt; hacen referencia a eventos que ya no existen; el resto se aplicará igualmente.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR was created in a different collaboration session than your current file. Applying it will mix events from another session into this file. Proceed only if you know what you&apos;re doing.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Este PR se creó en una sesión de colaboración distinta a la de tu archivo actual. Al aplicarlo se mezclarán eventos de otra sesión en este archivo. Continúa solo si sabes lo que haces.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR contains no hunks (initial commit or no event-level changes).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Este PR no contiene hunks (commit inicial o sin cambios a nivel de evento).&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Seleccionar todo</translation>
    </message>
    <message>
        <source>Select none</source>
        <translation>Deseleccionar todo</translation>
    </message>
    <message>
        <source>Invert</source>
        <translation>Invertir</translation>
    </message>
    <message>
        <source>Keep selected (revert rest)</source>
        <translation>Conservar los seleccionados (revertir el resto)</translation>
    </message>
    <message>
        <source>Apply selected hunks</source>
        <translation>Aplicar los hunks seleccionados</translation>
    </message>
    <message>
        <source>Revert all</source>
        <translation>Revertir todo</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Nothing selected</source>
        <translation>Nada seleccionado</translation>
    </message>
    <message>
        <source>Select at least one hunk to apply, or click Cancel.</source>
        <translation>Selecciona al menos un hunk para aplicar o haz clic en Cancelar.</translation>
    </message>
    <message>
        <source>Apply failed</source>
        <translation>Error al aplicar</translation>
    </message>
    <message>
        <source>The PR could not be applied. %1</source>
        <translation>No se pudo aplicar el PR. %1</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified</source>
        <translation>Combinado: +%1 añadidos, ⋅%2 eliminados, ~%3 modificados</translation>
    </message>
    <message>
        <source>PR merged</source>
        <translation>PR combinado</translation>
    </message>
    <message>
        <source>All changes kept</source>
        <translation>Todos los cambios conservados</translation>
    </message>
    <message>
        <source>Revert failed</source>
        <translation>Error al revertir</translation>
    </message>
    <message>
        <source>Some hunks could not be reverted. %1</source>
        <translation>No se pudieron revertir algunos hunks. %1</translation>
    </message>
    <message>
        <source>AI changes reviewed</source>
        <translation>Cambios de la IA revisados</translation>
    </message>
    <message>
        <source>revert all AI changes</source>
        <translation>revertir todos los cambios de la IA</translation>
    </message>
    <message numerus="yes">
        <source>Kept all %n hunk(s). The AI&apos;s changes remain in the file.</source>
        <translation>
            <numerusform>Se conservó %n hunk. Los cambios de la IA permanecen en el archivo.</numerusform>
            <numerusform>Se conservaron los %n hunks. Los cambios de la IA permanecen en el archivo.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>rejected %1 of %n hunk(s)</source>
        <translation>
            <numerusform>se rechazó %1 de %n hunk</numerusform>
            <numerusform>se rechazaron %1 de %n hunks</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Kept %1 of %n hunk(s).</source>
        <translation>
            <numerusform>Se conservó %1 de %n hunk.</numerusform>
            <numerusform>Se conservaron %1 de %n hunks.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified (%5 skipped)</source>
        <translation>%1 Revertido: -%2 añadidos, +%3 eliminados, ~%4 modificados (%5 omitidos)</translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified</source>
        <translation>%1 Revertido: -%2 añadidos, +%3 eliminados, ~%4 modificados</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified (%4 skipped — see details below)</source>
        <translation>Combinado: +%1 añadidos, ⋅%2 eliminados, ~%3 modificados (%4 omitidos — consulta los detalles abajo)</translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>can %1  pista %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
    <message>
        <source>⚠ %1/%2 found</source>
        <comment>PR review: of the events the change expects, this many are in the file</comment>
        <translation>⚠ %1/%2 encontrados</translation>
    </message>
</context>
<context>
    <name>PromptProfilesDialog</name>
    <message>
        <source>Prompt Profiles</source>
        <translation>Perfiles de prompt</translation>
    </message>
    <message>
        <source>Bind a system prompt override to one or more models. The
&apos;GPT-5.5 Decisive&apos; built-in adds a short &apos;commit-after-one-
paragraph&apos; rule for the GPT-5.5 family without affecting any
other model. Built-in profiles are read-only — duplicate to
edit. Use &quot;name*&quot; patterns to bind to a model family.</source>
        <translation>Asocia un prompt del sistema alternativo a uno o más modelos. El perfil
integrado “GPT-5.5 Decisive” añade una regla breve de “decidir tras
un párrafo” para la familia GPT-5.5 sin afectar a ningún
otro modelo. Los perfiles integrados son de solo lectura — duplícalos
para editarlos. Usa patrones “nombre*” para asociar una familia de modelos.</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>Añadir</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <translation>Duplicar</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Eliminar</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>Nombre:</translation>
    </message>
    <message>
        <source>Append to default prompt (instead of replacing)</source>
        <translation>Añadir al prompt predeterminado (en lugar de reemplazarlo)</translation>
    </message>
    <message>
        <source>Checked: the editor&apos;s default system prompt is sent first, then
this profile&apos;s text is appended. Unchecked: this profile fully
replaces the default — use with care.</source>
        <translation>Marcado: el prompt del sistema predeterminado del editor se envía primero y después
se añade el texto de este perfil. Sin marcar: este perfil reemplaza
por completo el predeterminado — úsalo con cuidado.</translation>
    </message>
    <message>
        <source>Hide pitch-bend events from this model (schema-level)</source>
        <translation>Ocultar los eventos de pitch bend a este modelo (a nivel de esquema)</translation>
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
        <translation>Quita el tipo de evento pitch_bend del esquema de herramientas en modo
agente para los modelos a los que está asociado este perfil, de modo que un
modelo que escribe un bend de relleno en lugar de las notas que planeó
ya no pueda hacerlo.
No tiene efecto en el modo simple (allí no hay esquema de herramientas) ni
en los clientes MCP, que siempre reciben el esquema completo.
Desactívalo si quieres que este modelo escriba pitch bends reales o
vibrato.</translation>
    </message>
    <message>
        <source>System prompt body...
Tip: keep it short and rule-based. The AI sees this on every turn.</source>
        <translation>Cuerpo del prompt del sistema...
Consejo: mantenlo breve y basado en reglas. La IA lo ve en cada turno.</translation>
    </message>
    <message>
        <source>Bind to models:</source>
        <translation>Asociar a modelos:</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modelo</translation>
    </message>
    <message>
        <source>Provider:Model pattern</source>
        <translation>Patrón Proveedor:Modelo</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>(All models)</source>
        <translation>(Todos los modelos)</translation>
    </message>
    <message>
        <source>New Profile</source>
        <translation>Perfil nuevo</translation>
    </message>
    <message numerus="yes">
        <source>%n char(s) / ~%1</source>
        <translation>
            <numerusform>%n carácter / ~%1</numerusform>
            <numerusform>%n caracteres / ~%1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>%n char(s) / ~%1</comment>
        <translation>
            <numerusform>%n token</numerusform>
            <numerusform>%n tokens</numerusform>
        </translation>
    </message>
    <message>
        <source>Built-in profile bindings are read-only. Duplicate the profile to edit them.</source>
        <translation>Las asociaciones de los perfiles integrados son de solo lectura. Duplica el perfil para editarlas.</translation>
    </message>
    <message>
        <source>%1  (custom)</source>
        <translation>%1  (personalizado)</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copia)</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (suscripción de ChatGPT)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personalizado</translation>
    </message>
    <message>
        <source>A profile can also be a task: instructions for a job that comes up again and again. Choose the task in the MidiPilot panel, and from then on a short request is enough. The text may tell the AI to ask you something first.</source>
        <translation>Un perfil también puede ser una tarea: instrucciones para un trabajo que surge una y otra vez. Elige la tarea en el panel de MidiPilot y, a partir de entonces, basta con una petición breve. El texto puede indicar a la IA que te pregunte algo primero.</translation>
    </message>
    <message>
        <source>Applies:</source>
        <translation>Se aplica:</translation>
    </message>
    <message>
        <source>For the chosen models</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>A los modelos elegidos</translation>
    </message>
    <message>
        <source>When I choose it as the task</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>Cuando lo elija como tarea</translation>
    </message>
    <message>
        <source>For the chosen models: added on its own whenever one of them is used.
When I choose it as the task: added while it is the chosen task, whatever
the model - for MidiPilot and for connected MCP clients.</source>
        <translation>A los modelos elegidos: se añade por sí solo cada vez que se usa uno de ellos.
Cuando lo elija como tarea: se añade mientras sea la tarea elegida, sea cual sea
el modelo, tanto para MidiPilot como para los clientes MCP conectados.</translation>
    </message>
    <message>
        <source>Turn on FFXIV mode when this task is chosen</source>
        <translation>Activar el modo FFXIV cuando se elija esta tarea</translation>
    </message>
    <message>
        <source>Leaving the task does not turn FFXIV mode off again.</source>
        <translation>Dejar la tarea no vuelve a desactivar el modo FFXIV.</translation>
    </message>
    <message>
        <source>(task)</source>
        <comment>mark behind a prompt profile&apos;s name</comment>
        <translation>(tarea)</translation>
    </message>
</context>
<context>
    <name>RecordDialog</name>
    <message>
        <source>Add to track: </source>
        <translation>Añadir a la pista: </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Igual que el seleccionado para eventos nuevos</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Mantener canal</translation>
    </message>
    <message>
        <source>Select events to add:</source>
        <translation>Elige los eventos que añadir:</translation>
    </message>
    <message>
        <source>Note on/off Events</source>
        <translation>Eventos de Note on/off</translation>
    </message>
    <message>
        <source>Control Change Events</source>
        <translation>Eventos de Control Change</translation>
    </message>
    <message>
        <source>Pitch Bend Events</source>
        <translation>Eventos de pitch bend</translation>
    </message>
    <message>
        <source>Channel Pressure Events</source>
        <translation>Eventos de presión de canal</translation>
    </message>
    <message>
        <source>Key Pressure Events</source>
        <translation>Eventos de presión de tecla</translation>
    </message>
    <message>
        <source>Program Change Events</source>
        <translation>Eventos de cambio de programa</translation>
    </message>
    <message>
        <source>System Exclusive Events</source>
        <translation>Eventos de System Exclusive</translation>
    </message>
    <message>
        <source>Tempo Change Events</source>
        <translation>Eventos de cambio de tempo</translation>
    </message>
    <message>
        <source>Time Signature Events</source>
        <translation>Eventos de indicación de compás</translation>
    </message>
    <message>
        <source>Key Signature Events</source>
        <translation>Eventos de armadura</translation>
    </message>
    <message>
        <source>Text Events</source>
        <translation>Eventos de texto</translation>
    </message>
    <message>
        <source>Unknown Events</source>
        <translation>Eventos desconocidos</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Added recorded events</source>
        <translation>Eventos grabados añadidos</translation>
    </message>
    <message>
        <source>Cancel?</source>
        <translation>¿Cancelar?</translation>
    </message>
    <message>
        <source>Do you really want to cancel? The recorded events will be lost.</source>
        <translation>¿Seguro que quieres cancelar? Se perderán los eventos grabados.</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>Sí</translation>
    </message>
    <message>
        <source>No</source>
        <translation>No</translation>
    </message>
    <message numerus="yes">
        <source>Add %n recorded event(s)</source>
        <translation>
            <numerusform>Añadir %n evento grabado</numerusform>
            <numerusform>Añadir %n eventos grabados</numerusform>
        </translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Add to channel: </source>
        <translation>Añadir al canal: </translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
</context>
<context>
    <name>ResourceMonitorWidget</name>
    <message>
        <source>A task manager for local models. Light area: the whole machine - strong area: the local models (the servers below, and the editor itself while one of its models is loaded or running).</source>
        <translation>Un administrador de tareas para modelos locales. Zona clara: todo el equipo - zona intensa: los modelos locales (los servidores de abajo y el propio editor mientras uno de sus modelos está cargado o en ejecución).</translation>
    </message>
    <message>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
    <message>
        <source>Memory</source>
        <translation>Memoria</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Dedicated GPU memory</source>
        <translation>Memoria de GPU dedicada</translation>
    </message>
    <message>
        <source>Shared GPU memory</source>
        <translation>Memoria de GPU compartida</translation>
    </message>
    <message>
        <source>The busiest GPU engine, like the Task Manager counts it. Depending on the driver, CUDA work (the models) shows up as &quot;3D&quot;, &quot;Compute&quot; or &quot;CUDA&quot;.</source>
        <translation>El motor de GPU más ocupado, tal como lo cuenta el Administrador de tareas. Según el driver, el trabajo de CUDA (los modelos) aparece como “3D”, “Compute” o “CUDA”.</translation>
    </message>
    <message>
        <source>Video memory on the graphics card (VRAM). Models that do not fit spill into shared GPU memory, which is much slower.</source>
        <translation>Memoria de vídeo de la tarjeta gráfica (VRAM). Los modelos que no caben pasan a la memoria de GPU compartida, que es mucho más lenta.</translation>
    </message>
    <message>
        <source>System memory the GPU borrows when its own memory is full.</source>
        <translation>Memoria del sistema que la GPU toma prestada cuando la suya está llena.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Model servers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Servidores de modelos&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Free Model Memory</source>
        <translation>Liberar memoria de modelos</translation>
    </message>
    <message>
        <source>The models that run inside the editor (MidiCreator, Song Plan) keep their memory for the next run. This lets go of it - the graphics card&apos;s too, apart from a small part the driver keeps until the editor is closed. The next run loads the model again. The transcriber gives its memory back after every job by itself.</source>
        <translation>Los modelos que se ejecutan dentro del editor (MidiCreator, Song Plan) conservan su memoria para la siguiente ejecución. Esto la libera - también la de la tarjeta gráfica, salvo una pequeña parte que el driver retiene hasta que se cierra el editor. La siguiente ejecución vuelve a cargar el modelo. El transcriptor devuelve su memoria por sí solo tras cada tarea.</translation>
    </message>
    <message>
        <source>A generation is running - its model lets go of the memory when it ends.</source>
        <translation>Hay una generación en curso - su modelo libera la memoria cuando termina.</translation>
    </message>
    <message>
        <source>The models let go of their memory. The next run loads them again.</source>
        <translation>Los modelos han liberado su memoria. La siguiente ejecución los vuelve a cargar.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Video memory by process&lt;/b&gt;</source>
        <translation>&lt;b&gt;Memoria de vídeo por proceso&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Resource monitoring is only available on Windows for now.</source>
        <translation>La supervisión de recursos solo está disponible en Windows por ahora.</translation>
    </message>
    <message>
        <source>Starts when this tab is shown.</source>
        <translation>Se inicia cuando se muestra esta pestaña.</translation>
    </message>
    <message>
        <source>Paused while this tab is not shown.</source>
        <translation>En pausa mientras no se muestra esta pestaña.</translation>
    </message>
    <message>
        <source>Updated every second while this tab is shown - the graphs show the last two minutes.</source>
        <translation>Se actualiza cada segundo mientras se muestra esta pestaña - los gráficos muestran los últimos dos minutos.</translation>
    </message>
    <message>
        <source>midi-composer</source>
        <translation>midi-composer</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>Servidor midi-composer</translation>
    </message>
    <message>
        <source>Orpheus</source>
        <translation>Orpheus</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Servidor Orpheus</translation>
    </message>
    <message>
        <source>its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC</source>
        <translation>sus modelos Space usan el Space de Hugging Face (%1 = %2) - se ejecutan allí, no en este PC</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Predeterminado</translation>
    </message>
    <message>
        <source>its Space models use %1 - a server on another machine</source>
        <translation>sus modelos Space usan %1 - un servidor en otro equipo</translation>
    </message>
    <message>
        <source>%1 (local, not in use)</source>
        <translation>%1 (local, sin usar)</translation>
    </message>
    <message>
        <source>To use it: Settings &gt; MIDI Models &gt; %1 = http://127.0.0.1:%2</source>
        <translation>Para usarlo: Configuración &gt; Modelos MIDI &gt; %1 = http://127.0.0.1:%2</translation>
    </message>
    <message>
        <source>MidiPilot (%1)</source>
        <translation>MidiPilot (%1)</translation>
    </message>
    <message>
        <source>a remote service</source>
        <extracomment>shown after MidiPilot&apos;s name when its AI provider is not on this machine: &quot;MidiPilot (OpenAI) - a remote service&quot;</extracomment>
        <translation>un servicio remoto</translation>
    </message>
    <message>
        <source>Ollama (profile &quot;%1&quot;)</source>
        <translation>Ollama (perfil “%1”)</translation>
    </message>
    <message>
        <source>transcribing</source>
        <translation>transcribiendo</translation>
    </message>
    <message>
        <source>generating with %1</source>
        <translation>generando con %1</translation>
    </message>
    <message>
        <source>a model stays loaded for the next run (Free Model Memory lets go of it)</source>
        <translation>un modelo permanece cargado para la siguiente ejecución (Liberar memoria de modelos lo libera)</translation>
    </message>
    <message>
        <source>no model loaded - the models marked (native) and the transcriber run here while they are used</source>
        <translation>ningún modelo cargado - los modelos marcados (nativo) y el transcriptor se ejecutan aquí mientras se usan</translation>
    </message>
    <message>
        <source>%1 (models %2)</source>
        <translation>%1 (modelos %2)</translation>
    </message>
    <message>
        <source>%1%2 (models %3)</source>
        <translation>%1%2 (modelos %3)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory</source>
        <translation>Tarjeta gráfica: %1, %2 de memoria de vídeo</translation>
    </message>
    <message>
        <source>No GPU counters on this system (Windows 10 1709 or later reports them).</source>
        <translation>No hay contadores de GPU en este sistema (los notifica Windows 10 1709 o posterior).</translation>
    </message>
    <message>
        <source>%1, PID %2</source>
        <translation>%1, PID %2</translation>
    </message>
    <message>
        <source>process</source>
        <translation>proceso</translation>
    </message>
    <message>
        <source>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</source>
        <translation>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</translation>
    </message>
    <message>
        <source>Inside the editor</source>
        <translation>Dentro del editor</translation>
    </message>
    <message>
        <source>this window</source>
        <translation>esta ventana</translation>
    </message>
    <message>
        <source>A local copy runs on %1:%2 but is not in use</source>
        <translation>Hay una copia local en %1:%2 que no se está usando</translation>
    </message>
    <message>
        <source>on this PC</source>
        <extracomment>after a local server&apos;s address: &quot;127.0.0.1:7860 - on this PC&quot;</extracomment>
        <translation>en este PC</translation>
    </message>
    <message>
        <source>not running - start the local server</source>
        <translation>no se está ejecutando - inicia el servidor local</translation>
    </message>
    <message>
        <source>no model loaded</source>
        <translation>ningún modelo cargado</translation>
    </message>
    <message>
        <source>%1% on the GPU</source>
        <translation>%1% en la GPU</translation>
    </message>
    <message>
        <source>No process reports video memory.</source>
        <translation>Ningún proceso informa de memoria de vídeo.</translation>
    </message>
    <message>
        <source>another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)</source>
        <translation>otra ventana de MidiEditor AI (Liberar memoria de modelos en su pestaña Monitor libera sus modelos)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every card; the graphs show the card that holds most of the models&apos; memory)</source>
        <translation>Tarjeta gráfica: %1, %2 de memoria de vídeo (también: %3 - la memoria de vídeo por proceso cuenta todas las tarjetas; los gráficos muestran la tarjeta que contiene la mayor parte de la memoria de los modelos)</translation>
    </message>
    <message numerus="yes">
        <source>%1, PID %2 + %n child process(es)</source>
        <translation>
            <numerusform>%1, PID %2 + %n proceso hijo</numerusform>
            <numerusform>%1, PID %2 + %n procesos hijos</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ReturningPeerDialog</name>
    <message>
        <source>Returning peer</source>
        <translation>Participante que regresa</translation>
    </message>
    <message>
        <source>&lt;i&gt;Latest commit:&lt;/i&gt; %1</source>
        <translation>&lt;i&gt;Último commit:&lt;/i&gt; %1</translation>
    </message>
    <message>
        <source>• &lt;b&gt;Accept all&lt;/b&gt; merges every hunk and broadcasts the result to the peer.&lt;br&gt;• &lt;b&gt;Review…&lt;/b&gt; lets you cherry-pick which hunks to keep (rejected ones are reverted on the peer side).&lt;br&gt;• &lt;b&gt;Reject&lt;/b&gt; disconnects %1 — their changes stay on their machine only.</source>
        <translation>• &lt;b&gt;Aceptar todo&lt;/b&gt; combina todos los hunks y difunde el resultado al participante.&lt;br&gt;• &lt;b&gt;Revisar…&lt;/b&gt; te permite elegir qué hunks conservar (los rechazados se revierten en el lado del participante).&lt;br&gt;• &lt;b&gt;Rechazar&lt;/b&gt; desconecta a %1 — sus cambios solo quedan en su equipo.</translation>
    </message>
    <message>
        <source>Reject</source>
        <translation>Rechazar</translation>
    </message>
    <message>
        <source>Review…</source>
        <translation>Revisar…</translation>
    </message>
    <message>
        <source>Accept all</source>
        <translation>Aceptar todo</translation>
    </message>
    <message>
        <source>Reject merge</source>
        <translation>Rechazar combinación</translation>
    </message>
    <message>
        <source>Reason (optional, shown to %1):</source>
        <translation>Motivo (opcional, se muestra a %1):</translation>
    </message>
    <message>
        <source>Host dismissed the merge prompt.</source>
        <translation>El anfitrión descartó el aviso de combinación.</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1 wants to merge their changes into your session.&lt;/b&gt;&lt;br&gt;While they were away they made changes that you don&apos;t have:&lt;br&gt;&lt;b&gt;%n hunk(s)&lt;/b&gt; across the file.</source>
        <translation>
            <numerusform>&lt;b&gt;%1 quiere combinar sus cambios en tu sesión.&lt;/b&gt;&lt;br&gt;Mientras estaba ausente hizo cambios que tú no tienes:&lt;br&gt;&lt;b&gt;%n hunk&lt;/b&gt; en todo el archivo.</numerusform>
            <numerusform>&lt;b&gt;%1 quiere combinar sus cambios en tu sesión.&lt;/b&gt;&lt;br&gt;Mientras estaba ausente hizo cambios que tú no tienes:&lt;br&gt;&lt;b&gt;%n hunks&lt;/b&gt; en todo el archivo.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RtcRendezvousClient</name>
    <message>
        <source>Unsupported HTTP method: %1</source>
        <translation>Método HTTP no admitido: %1</translation>
    </message>
    <message>
        <source>invalid JSON response from rendezvous</source>
        <translation>respuesta JSON no válida del rendezvous</translation>
    </message>
    <message>
        <source>rendezvous returned no code</source>
        <translation>el rendezvous no devolvió ningún código</translation>
    </message>
    <message>
        <source>session record expired on rendezvous</source>
        <translation>el registro de la sesión caducó en el rendezvous</translation>
    </message>
    <message>
        <source>session expired on rendezvous</source>
        <translation>la sesión caducó en el rendezvous</translation>
    </message>
    <message>
        <source>code expired or not found</source>
        <translation>código caducado o no encontrado</translation>
    </message>
    <message>
        <source>code not found / session expired</source>
        <translation>código no encontrado / sesión caducada</translation>
    </message>
    <message>
        <source>joinerId collision (retry with a fresh ID)</source>
        <translation>colisión de joinerId (reintenta con un ID nuevo)</translation>
    </message>
    <message>
        <source>session is full — host has reached the peer cap</source>
        <translation>la sesión está llena — el anfitrión alcanzó el límite de participantes</translation>
    </message>
    <message>
        <source>timeout waiting for host answer (code %1)</source>
        <translation>tiempo de espera agotado esperando la respuesta del anfitrión (código %1)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms (no response)</source>
        <translation>Tiempo de espera agotado tras %1 ms (sin respuesta)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms — %2</source>
        <translation>Tiempo de espera agotado tras %1 ms — %2</translation>
    </message>
    <message>
        <source>Aborted</source>
        <translation>Interrumpido</translation>
    </message>
    <message>
        <source>Rendezvous returned HTTP %1</source>
        <translation>El rendezvous devolvió HTTP %1</translation>
    </message>
</context>
<context>
    <name>ScissorsTool</name>
    <message>
        <source>Split notes</source>
        <translation>Dividir notas</translation>
    </message>
</context>
<context>
    <name>SelectTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Selección modificada</translation>
    </message>
</context>
<context>
    <name>SelectionNavigator</name>
    <message>
        <source>Tweak selection</source>
        <translation>Ajustar selección</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
</context>
<context>
    <name>SidImporter</name>
    <message>
        <source>SID Import - No Loop Detected</source>
        <translation>Importación de SID - no se detectó ningún bucle</translation>
    </message>
    <message>
        <source>No loop was detected in this tune, so it has no natural end (a SID plays forever).

How many seconds should be imported?
Tip: you can read the length from your SID player.</source>
        <translation>No se detectó ningún bucle en esta melodía, así que no tiene un final natural (un SID suena para siempre).

¿Cuántos segundos se deben importar?
Consejo: puedes consultar la duración en tu reproductor de SID.</translation>
    </message>
</context>
<context>
    <name>SizeChangeTool</name>
    <message>
        <source>Change Event Duration</source>
        <translation>Cambiar duración del evento</translation>
    </message>
</context>
<context>
    <name>SongBuilder</name>
    <message>
        <source>a second run</source>
        <extracomment>the run that fills a section&apos;s empty end (after the section&apos;s own run); inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;, as %3 into &quot;%1 - filled %2 with %3&quot;, as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>una segunda ejecución</translation>
    </message>
    <message>
        <source>a third run</source>
        <extracomment>the second run that fills a section&apos;s empty end; inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;</extracomment>
        <translation>una tercera ejecución</translation>
    </message>
    <message>
        <source>The run that filled a section&apos;s end was cancelled - the section stays as it is; Resume continues with the next one.</source>
        <translation>Se canceló la ejecución que rellenaba el final de una sección - la sección se queda como está; Reanudar continúa con la siguiente.</translation>
    </message>
    <message>
        <source>The generation was cancelled - Resume builds the section again.</source>
        <translation>Se canceló la generación - Reanudar crea la sección de nuevo.</translation>
    </message>
    <message>
        <source>A song is being built - its next section needs the MIDI model. Wait until it is done, or stop it in the Song Plan tab.</source>
        <translation>Se está creando una canción - su siguiente sección necesita el modelo MIDI. Espera a que termine o detén la creación en la pestaña Song Plan.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.</source>
        <translation>El planificador está ocupado con una solicitud de la pestaña Song Plan - espera a que termine o cancélala allí.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.</source>
        <translation>El planificador está ocupado con una solicitud de %1 - espera a que termine o cancélala en la pestaña Song Plan.</translation>
    </message>
    <message>
        <source>Describe the style or the song first.</source>
        <translation>Describe primero el estilo o la canción.</translation>
    </message>
    <message>
        <source>No language model - choose one in the Song Plan tab or set up MidiPilot&apos;s provider in the Settings.</source>
        <translation>No hay ningún modelo de lenguaje - elige uno en la pestaña Song Plan o configura el proveedor de MidiPilot en Configuración.</translation>
    </message>
    <message>
        <source>Planning the song with %1...</source>
        <translation>Planificando la canción con %1...</translation>
    </message>
    <message>
        <source>Say what should change.</source>
        <translation>Indica qué debe cambiar.</translation>
    </message>
    <message>
        <source>Changing the plan with %1...</source>
        <translation>Cambiando el plan con %1...</translation>
    </message>
    <message>
        <source>A song is already being built.</source>
        <translation>Ya se está creando una canción.</translation>
    </message>
    <message>
        <source>The plan is not valid.</source>
        <translation>El plan no es válido.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Ventana principal no disponible.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Hay una generación en curso - espera a que termine.</translation>
    </message>
    <message>
        <source>Song: %1</source>
        <translation>Canción: %1</translation>
    </message>
    <message>
        <source>you pick the variants, the language model suggests</source>
        <translation>tú eliges las variantes, el modelo de lenguaje sugiere</translation>
    </message>
    <message>
        <source>you pick the variants</source>
        <translation>tú eliges las variantes</translation>
    </message>
    <message>
        <source>the language model picks the variants</source>
        <translation>el modelo de lenguaje elige las variantes</translation>
    </message>
    <message>
        <source>the score picks the variants</source>
        <translation>la puntuación elige las variantes</translation>
    </message>
    <message>
        <source>the Song Builder</source>
        <translation>el Song Builder</translation>
    </message>
    <message>
        <source>MIDI model: %1.</source>
        <translation>Modelo MIDI: %1.</translation>
    </message>
    <message>
        <source>MIDI model: %1; new material and bars with drums only: %2.</source>
        <translation>Modelo MIDI: %1; material nuevo y compases solo con batería: %2.</translation>
    </message>
    <message>
        <source>There is no stopped song to continue.</source>
        <translation>No hay ninguna canción detenida que continuar.</translation>
    </message>
    <message>
        <source>Resumed with another MIDI model: %1.</source>
        <translation>Reanudado con otro modelo MIDI: %1.</translation>
    </message>
    <message>
        <source>score %1: %2</source>
        <translation>puntuación %1: %2</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>Se cerró la pestaña de la canción.</translation>
    </message>
    <message>
        <source>A band track of the song was removed - the build cannot continue.</source>
        <translation>Se quitó una pista de la banda de la canción - la creación no puede continuar.</translation>
    </message>
    <message>
        <source>Song: %1 (repeat of %2)</source>
        <translation>Canción: %1 (repetición de %2)</translation>
    </message>
    <message>
        <source>repeat of %1</source>
        <translation>repetición de %1</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1: %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 with %5...</source>
        <translation>Sección %1/%2: %3 - %4 con %5...</translation>
    </message>
    <message>
        <source>new material</source>
        <translation>material nuevo</translation>
    </message>
    <message>
        <source>continued</source>
        <translation>continuado</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - waits until this PC&apos;s processor or graphics card is free (%4)</source>
        <translation>Sección %1/%2: %3 - espera hasta que el procesador o la tarjeta gráfica de este PC esté libre (%4)</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the run for its last bars could not start (%4).</source>
        <translation>Sección %1/%2: %3 - la ejecución para sus últimos compases no pudo iniciarse (%4).</translation>
    </message>
    <message>
        <source>no variants</source>
        <translation>sin variantes</translation>
    </message>
    <message>
        <source>score %1 (the only variant that fills the section): %2</source>
        <translation>puntuación %1 (la única variante que rellena la sección): %2</translation>
    </message>
    <message>
        <source>score %1 (no AI pick - no language model): %2</source>
        <translation>puntuación %1 (sin elección de la IA - sin modelo de lenguaje): %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the language model picks a variant...</source>
        <translation>Sección %1/%2: %3 - el modelo de lenguaje elige una variante...</translation>
    </message>
    <message>
        <source>The plan could not be read: %1</source>
        <translation>No se pudo leer el plan: %1</translation>
    </message>
    <message>
        <source>The language model&apos;s answer could not be read - no suggestion.</source>
        <translation>No se pudo leer la respuesta del modelo de lenguaje - sin sugerencia.</translation>
    </message>
    <message>
        <source>AI: %1</source>
        <translation>IA: %1</translation>
    </message>
    <message>
        <source>score %1 (AI answer unusable): %2</source>
        <translation>puntuación %1 (respuesta de la IA inutilizable): %2</translation>
    </message>
    <message>
        <source>The language model could not suggest a variant: %1</source>
        <translation>El modelo de lenguaje no pudo sugerir una variante: %1</translation>
    </message>
    <message>
        <source>score %1 (AI error: %2)</source>
        <translation>puntuación %1 (error de la IA: %2)</translation>
    </message>
    <message>
        <source>score %1 (v%2 had nothing to place): %3</source>
        <translation>puntuación %1 (v%2 no tenía nada que colocar): %3</translation>
    </message>
    <message>
        <source>%1: no variant had notes for the section - Resume generates it again.</source>
        <translation>%1: ninguna variante tenía notas para la sección - Reanudar la genera de nuevo.</translation>
    </message>
    <message>
        <source>Song: %1 (start of %2)</source>
        <translation>Canción: %1 (inicio de %2)</translation>
    </message>
    <message>
        <source>Song: %1 (marker)</source>
        <translation>Canción: %1 (marcador)</translation>
    </message>
    <message>
        <source>Song: %1 (v%2)</source>
        <translation>Canción: %1 (v%2)</translation>
    </message>
    <message>
        <source>another generation is running</source>
        <translation>hay otra generación en curso</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - no run for its empty end: %4</source>
        <translation>Sección %1/%2: %3 - ninguna ejecución para su final vacío: %4</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.</source>
        <translation>Sección %1/%2: %3 - %4 para sus últimos compases falló (%5); la sección se queda como está.</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 had nothing for its last bars.</source>
        <translation>Sección %1/%2: %3 - %4 no tenía nada para sus últimos compases.</translation>
    </message>
    <message>
        <source>filled %1 with %2</source>
        <translation>%2 rellenó %1</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4</source>
        <translation>Sección %1/%2: %3 - %4</translation>
    </message>
    <message>
        <source>Song: %1 (end, v%2)</source>
        <translation>Canción: %1 (final, v%2)</translation>
    </message>
    <message>
        <source>two more runs</source>
        <extracomment>inserted as %3 into &quot;%1 - filled %2 with %3&quot; and as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>dos ejecuciones más</translation>
    </message>
    <message>
        <source>a variation of %1</source>
        <translation>una variación de %1</translation>
    </message>
    <message>
        <source>continues the song</source>
        <translation>continúa la canción</translation>
    </message>
    <message>
        <source>Keeps the selected variant for this section - the next section is built on it.</source>
        <translation>Conserva la variante seleccionada para esta sección - la siguiente sección se construye sobre ella.</translation>
    </message>
    <message>
        <source>Let the Language Model Pick the Rest</source>
        <translation>Que el modelo de lenguaje elija el resto</translation>
    </message>
    <message>
        <source>Let the Score Pick the Rest</source>
        <translation>Que la puntuación elija el resto</translation>
    </message>
    <message>
        <source>The language model picks this section and the remaining ones - the build no longer waits.</source>
        <translation>El modelo de lenguaje elige esta sección y las restantes - la creación ya no espera.</translation>
    </message>
    <message>
        <source>The score picks this section and the remaining ones - the build no longer waits.</source>
        <translation>La puntuación elige esta sección y las restantes - la creación ya no espera.</translation>
    </message>
    <message>
        <source>No section waits for a pick.</source>
        <translation>Ninguna sección espera una elección.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>No existe la variante %1.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the section&apos;s instruments - pick another one.</source>
        <translation>v%1 no tiene nada para los instrumentos de la sección - elige otra.</translation>
    </message>
    <message>
        <source>your pick</source>
        <extracomment>why a variant was kept: the user chose it; inserted as the last argument into &quot;compose (%1) v%2 - %3&quot;, &quot;variation of %1 (%2) v%3 - %4&quot; and &quot;continue (%1) v%2 - %3&quot;</extracomment>
        <translation>tu elección</translation>
    </message>
    <message>
        <source>New variants could not be made (%1); the earlier ones wait for your pick again.</source>
        <translation>No se pudieron crear variantes nuevas (%1); las anteriores esperan de nuevo tu elección.</translation>
    </message>
    <message>
        <source>The language model picks the remaining sections.</source>
        <translation>El modelo de lenguaje elige las secciones restantes.</translation>
    </message>
    <message>
        <source>The score picks the remaining sections.</source>
        <translation>La puntuación elige las secciones restantes.</translation>
    </message>
    <message numerus="yes">
        <source>the last %n bar(s)</source>
        <translation>
            <numerusform>el último compás (%n)</numerusform>
            <numerusform>los últimos %n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Building &quot;%1&quot; for %2: %n section(s), %3 (weirdness %4%, accuracy %5%, %6).</source>
        <translation>
            <numerusform>Creando “%1” para %2: %n sección, %3 (rareza %4%, precisión %5%, %6).</numerusform>
            <numerusform>Creando “%1” para %2: %n secciones, %3 (rareza %4%, precisión %5%, %6).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Building &quot;%1&quot; for %2: %n section(s), %3</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 (%n bar(s))...</source>
        <translation>
            <numerusform>Sección %1/%2: %3 (%n compás)...</numerusform>
            <numerusform>Sección %1/%2: %3 (%n compases)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; more runs continue it to the end.</source>
        <translation>
            <numerusform>Sección %1/%2: %3 - una ejecución del modelo escribe unos %4 de su %n compás para %5; más ejecuciones la continúan hasta el final.</numerusform>
            <numerusform>Sección %1/%2: %3 - una ejecución del modelo escribe unos %4 de sus %n compases para %5; más ejecuciones la continúan hasta el final.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>one run of the model writes about %4 of its %n bar(s) for %5</comment>
        <translation>
            <numerusform>%n voz</numerusform>
            <numerusform>%n voces</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; the last bars may stay empty (shorter sections or fewer instruments fill them).</source>
        <translation>
            <numerusform>Sección %1/%2: %3 - una ejecución del modelo escribe unos %4 de su %n compás para %5; los últimos compases pueden quedar vacíos (los rellenan secciones más cortas o menos instrumentos).</numerusform>
            <numerusform>Sección %1/%2: %3 - una ejecución del modelo escribe unos %4 de sus %n compases para %5; los últimos compases pueden quedar vacíos (los rellenan secciones más cortas o menos instrumentos).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it from bar %5 with %6...</source>
        <translation>
            <numerusform>Sección %1/%2: %3 - su último compás (%n) quedó vacío; %4 la continúa desde el compás %5 con %6...</numerusform>
            <numerusform>Sección %1/%2: %3 - sus últimos %n compases quedaron vacíos; %4 la continúa desde el compás %5 con %6...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 filled %2 of its %n empty bar(s) at the end</source>
        <translation>
            <numerusform>%1 rellenó %2 de su %n compás vacío del final</numerusform>
            <numerusform>%1 rellenó %2 de sus %n compases vacíos del final</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - %n variant(s) wait for your pick (listen to them in the pick window).</source>
        <translation>
            <numerusform>Sección %1/%2: %3 - %n variante espera tu elección (escúchala en la ventana de elección).</numerusform>
            <numerusform>Sección %1/%2: %3 - %n variantes esperan tu elección (escúchalas en la ventana de elección).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Section %1/%2: %3&lt;/b&gt; - %n bar(s) from bar %4, %5. Listen to the variants, then use one.</source>
        <translation>
            <numerusform>&lt;b&gt;Sección %1/%2: %3&lt;/b&gt; - %n compás desde el compás %4, %5. Escucha las variantes y usa una.</numerusform>
            <numerusform>&lt;b&gt;Sección %1/%2: %3&lt;/b&gt; - %n compases desde el compás %4, %5. Escucha las variantes y usa una.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1. %2 (bars %3-%4, %n note(s)): %5</source>
        <translation>
            <numerusform>%1. %2 (compases %3-%4, %n nota): %5</numerusform>
            <numerusform>%1. %2 (compases %3-%4, %n notas): %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot; is done: %n section(s), %2, about %3:%4.</source>
        <translation>
            <numerusform>“%1” está listo: %n sección, %2, unos %3:%4.</numerusform>
            <numerusform>“%1” está listo: %n secciones, %2, unos %3:%4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>&quot;%1&quot; is done: %n section(s), %2</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>desde su compás %1 (sin la cuenta previa), %2</translation>
    </message>
    <message>
        <source>compose (%1) v%2 - %3</source>
        <translation>componer (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>variation of %1 (%2) v%3 - %4</source>
        <translation>variación de %1 (%2) v%3 - %4</translation>
    </message>
    <message>
        <source>continue (%1) v%2 - %3</source>
        <translation>continuar (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>%1 - left out (no track of the band for it): %2</source>
        <translation>%1 - omitido (no hay pista de la banda para él): %2</translation>
    </message>
    <message>
        <source>%1 (an undo step of its own: the song was edited meanwhile)</source>
        <translation>%1 (un paso de deshacer propio: la canción se editó entretanto)</translation>
    </message>
    <message>
        <source>%1 - filled %2 with %3</source>
        <translation>%1 - relleno: %2, con %3</translation>
    </message>
    <message numerus="yes">
        <source>%1 - %2 filled %n more bar(s)</source>
        <translation>
            <numerusform>%1 - con %2 se rellenó %n compás más</numerusform>
            <numerusform>%1 - con %2 se rellenaron %n compases más</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty: one run of the model writes about %3 for this band</source>
        <translation>
            <numerusform>%1 - los últimos %2 de su %n compás están vacíos: una ejecución del modelo escribe unos %3 para esta banda</numerusform>
            <numerusform>%1 - los últimos %2 de sus %n compases están vacíos: una ejecución del modelo escribe unos %3 para esta banda</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>one run of the model writes about %3 for this band</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty</source>
        <translation>
            <numerusform>%1 - los últimos %2 de su %n compás están vacíos</numerusform>
            <numerusform>%1 - los últimos %2 de sus %n compases están vacíos</numerusform>
        </translation>
    </message>
    <message>
        <source>your pick - the language model&apos;s too: %1</source>
        <translation>tu elección - la del modelo de lenguaje también: %1</translation>
    </message>
    <message>
        <source>your pick (the language model suggested v%1: %2)</source>
        <translation>tu elección (el modelo de lenguaje sugirió v%1: %2)</translation>
    </message>
    <message>
        <source>your pick (the score&apos;s: v%1)</source>
        <translation>tu elección (la de la puntuación: v%1)</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) were filled to their end by more runs.</source>
        <translation>
            <numerusform>%n sección se rellenó hasta el final con más ejecuciones.</numerusform>
            <numerusform>%n secciones se rellenaron hasta el final con más ejecuciones.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) end with empty bars - the list says which.</source>
        <translation>
            <numerusform>%n sección termina con compases vacíos - la lista indica cuál.</numerusform>
            <numerusform>%n secciones terminan con compases vacíos - la lista indica cuáles.</numerusform>
        </translation>
    </message>
    <message>
        <source>repeat of %1 (%2)</source>
        <translation>repetición de %1 (%2)</translation>
    </message>
</context>
<context>
    <name>SongPlan</name>
    <message>
        <source>no notes</source>
        <translation>sin notas</translation>
    </message>
    <message>
        <source>no notes for the section&apos;s instruments</source>
        <translation>sin notas para los instrumentos de la sección</translation>
    </message>
    <message>
        <source>drums no</source>
        <translation>sin batería</translation>
    </message>
    <message>
        <source>no kick</source>
        <extracomment>one thing the drums of a variant lack; these items form the list in &quot;drums %1&quot;</extracomment>
        <translation>sin bombo</translation>
    </message>
    <message>
        <source>no snare</source>
        <translation>sin caja</translation>
    </message>
    <message>
        <source>no hats/cymbals</source>
        <translation>sin hi-hats ni platillos</translation>
    </message>
    <message>
        <source>drums yes</source>
        <translation>con batería</translation>
    </message>
    <message>
        <source>drums %1</source>
        <comment>what the drums of a variant lack: a list</comment>
        <translation>batería %1</translation>
    </message>
    <message>
        <source>channel %1</source>
        <translation>canal %1</translation>
    </message>
    <message>
        <source>%1 doubles %2 %3%</source>
        <translation>%1 dobla a %2 %3%</translation>
    </message>
    <message>
        <source>lead missing</source>
        <extracomment>the requested lead instrument plays nothing; one item of a variant&apos;s score summary (the list that starts with &quot;covers %1/%2 bars, %3/%4 instruments&quot;)</extracomment>
        <translation>falta el lead</translation>
    </message>
    <message>
        <source>no lead</source>
        <translation>sin lead</translation>
    </message>
    <message>
        <source>lead plays chords, in %1/%2 bars</source>
        <translation>el lead toca acordes, en %1/%2 compases</translation>
    </message>
    <message>
        <source>lead plays chords</source>
        <translation>el lead toca acordes</translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure, in %3/%4 bars)</source>
        <translation>
            <numerusform>melodía del lead %1% (%n altura, repite una figura de %2 notas, en %3/%4 compases)</numerusform>
            <numerusform>melodía del lead %1% (%n alturas, repite una figura de %2 notas, en %3/%4 compases)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure)</source>
        <translation>
            <numerusform>melodía del lead %1% (%n altura, repite una figura de %2 notas)</numerusform>
            <numerusform>melodía del lead %1% (%n alturas, repite una figura de %2 notas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), in %2/%3 bars)</source>
        <translation>
            <numerusform>melodía del lead %1% (%n altura, en %2/%3 compases)</numerusform>
            <numerusform>melodía del lead %1% (%n alturas, en %2/%3 compases)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es))</source>
        <translation>
            <numerusform>melodía del lead %1% (%n altura)</numerusform>
            <numerusform>melodía del lead %1% (%n alturas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive, loops a %1-note figure</source>
        <translation>
            <numerusform>lead de %n altura, repetitivo, repite una figura de %1 notas</numerusform>
            <numerusform>lead de %n alturas, repetitivo, repite una figura de %1 notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive</source>
        <translation>
            <numerusform>lead de %n altura, repetitivo</numerusform>
            <numerusform>lead de %n alturas, repetitivo</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), loops a %1-note figure</source>
        <translation>
            <numerusform>lead de %n altura, repite una figura de %1 notas</numerusform>
            <numerusform>lead de %n alturas, repite una figura de %1 notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es)</source>
        <translation>
            <numerusform>lead de %n altura</numerusform>
            <numerusform>lead de %n alturas</numerusform>
        </translation>
    </message>
    <message>
        <source>first section: the lead is missing</source>
        <translation>primera sección: falta el lead</translation>
    </message>
    <message>
        <source>first section: the lead plays chords</source>
        <translation>primera sección: el lead toca acordes</translation>
    </message>
    <message numerus="yes">
        <source>first section: the lead has only %n pitch(es)</source>
        <translation>
            <numerusform>primera sección: el lead tiene solo %n altura</numerusform>
            <numerusform>primera sección: el lead tiene solo %n alturas</numerusform>
        </translation>
    </message>
    <message>
        <source>covers %1/%2 bars, %3/%4 instruments</source>
        <translation>cubre %1/%2 compases, %3/%4 instrumentos</translation>
    </message>
    <message>
        <source>%1% in key</source>
        <translation>%1% en tonalidad</translation>
    </message>
    <message>
        <source>fits the song %1%</source>
        <translation>encaja con la canción: %1%</translation>
    </message>
    <message>
        <source>%1% off the grid</source>
        <translation>%1% fuera de la cuadrícula</translation>
    </message>
    <message>
        <source>a list</source>
        <extracomment>a value of the plan that was a list (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>una lista</translation>
    </message>
    <message>
        <source>an object</source>
        <extracomment>a value of the plan that was an object (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>un objeto</translation>
    </message>
    <message>
        <source>%1 %2 is not a number - %3</source>
        <translation>%1 %2 no es un número - %3</translation>
    </message>
    <message>
        <source>%1 %2 read as %3</source>
        <translation>%1 %2 leído como %3</translation>
    </message>
    <message>
        <source>%1 %2 is not true or false - %3</source>
        <translation>%1 %2 no es verdadero ni falso - %3</translation>
    </message>
    <message>
        <source>%1 %2 clamped to %3</source>
        <translation>%1 %2 limitado a %3</translation>
    </message>
    <message>
        <source>No JSON object found in the plan.</source>
        <translation>No se encontró ningún objeto JSON en el plan.</translation>
    </message>
    <message>
        <source>The plan is not valid JSON: %1</source>
        <translation>El plan no es un JSON válido: %1</translation>
    </message>
    <message>
        <source>time signature &quot;%1&quot; not available - 4/4</source>
        <translation>indicación de compás “%1” no disponible - 4/4</translation>
    </message>
    <message>
        <source>key &quot;%1&quot; not understood - auto</source>
        <translation>tonalidad “%1” no reconocida - auto</translation>
    </message>
    <message>
        <source>band entry %1 is not a GM program 0-127 - dropped</source>
        <translation>la entrada de banda %1 no es un programa GM de 0-127 - descartada</translation>
    </message>
    <message>
        <source>instrument %1 listed twice - once is kept</source>
        <translation>instrumento %1 indicado dos veces - se conserva una</translation>
    </message>
    <message>
        <source>more than %1 band instruments - the rest dropped</source>
        <translation>más de %1 instrumentos de banda - el resto se descarta</translation>
    </message>
    <message>
        <source>The plan needs a band: &quot;band&quot;: [GM program numbers].</source>
        <translation>El plan necesita una banda: &quot;band&quot;: [números de programa GM].</translation>
    </message>
    <message>
        <source>lead %1 is not a GM program 0-127 - no lead</source>
        <translation>el lead %1 no es un programa GM de 0-127 - sin lead</translation>
    </message>
    <message>
        <source>lead %1 was not in the band - added</source>
        <translation>el lead %1 no estaba en la banda - añadido</translation>
    </message>
    <message>
        <source>lead %1 is not in the full band - no lead</source>
        <translation>el lead %1 no está en la banda completa - sin lead</translation>
    </message>
    <message>
        <source>drum kit &quot;%1&quot; not available - Standard</source>
        <translation>kit de batería “%1” no disponible - Estándar</translation>
    </message>
    <message>
        <source>The plan has no sections.</source>
        <translation>El plan no tiene secciones.</translation>
    </message>
    <message>
        <source>more than %1 sections - the rest dropped</source>
        <translation>más de %1 secciones - el resto se descarta</translation>
    </message>
    <message>
        <source>%1: source &quot;%2&quot; unknown - compose</source>
        <translation>%1: origen “%2” desconocido - componer</translation>
    </message>
    <message>
        <source>%1: instrument %2 is not in the band - dropped</source>
        <translation>%1: el instrumento %2 no está en la banda - descartado</translation>
    </message>
    <message>
        <source>%1 repeats &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 repite “%2”, que no es una sección anterior - continuar</translation>
    </message>
    <message>
        <source>%1 varies &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 varía “%2”, que no es una sección anterior - continuar</translation>
    </message>
    <message>
        <source>%1 is the first section - compose (nothing to continue yet)</source>
        <translation>%1 es la primera sección - componer (aún no hay nada que continuar)</translation>
    </message>
    <message numerus="yes">
        <source>the plan has %1 bars - at most %2: the last %n section(s) dropped</source>
        <translation>
            <numerusform>el plan tiene %1 compases - como máximo %2: se descartó la última sección (%n)</numerusform>
            <numerusform>el plan tiene %1 compases - como máximo %2: se descartaron las últimas %n secciones</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SongPlanWidget</name>
    <message>
        <source>The fields show what %1 asked for. &lt;a href=&quot;restore&quot;&gt;Restore your description&lt;/a&gt;</source>
        <translation>Los campos muestran lo que pidió %1. &lt;a href=&quot;restore&quot;&gt;Restaurar tu descripción&lt;/a&gt;</translation>
    </message>
    <message>
        <source>A song is being built from the plan on screen - the new plan waits in &lt;b&gt;Recent plans&lt;/b&gt;; load it from there after the build.</source>
        <translation>Se está creando una canción a partir del plan en pantalla - el plan nuevo espera en &lt;b&gt;Planes recientes&lt;/b&gt;; cárgalo desde allí tras la creación.</translation>
    </message>
    <message>
        <source>Plan ready. Check it, change it in the chat line or the JSON, then build.</source>
        <translation>Plan listo. Revísalo, cámbialo en la línea de chat o en el JSON y luego crea la canción.</translation>
    </message>
    <message>
        <source>Planner failed: %1</source>
        <translation>Error del planificador: %1</translation>
    </message>
    <message>
        <source>Planner: the plan request was cancelled.</source>
        <translation>Planificador: la solicitud del plan se canceló.</translation>
    </message>
    <message>
        <source>The plan request was cancelled - the plan on screen is unchanged.</source>
        <translation>La solicitud del plan se canceló - el plan en pantalla no ha cambiado.</translation>
    </message>
    <message>
        <source>the Song Plan tab</source>
        <translation>la pestaña Song Plan</translation>
    </message>
    <message>
        <source>Stopped: %1</source>
        <translation>Detenido: %1</translation>
    </message>
    <message>
        <source>Build stopped: %1</source>
        <translation>Creación detenida: %1</translation>
    </message>
    <message>
        <source>
For your own GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models, then Resume - or choose a model on this PC as MIDI model and Resume.</source>
        <translation>
Para tu propia cuota de GPU, añade un perfil de Hugging Face en Configuración &gt; MidiPilot AI (URL base https://router.huggingface.co/v1) y elígelo en Configuración &gt; Modelos MIDI; después, Reanudar - o elige un modelo de este PC como modelo MIDI y Reanudar.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now. Resume goes on once it is back, or at once with a model on this PC chosen as MIDI model - while the song&apos;s tab stays open (a build cannot be resumed after the editor restarts).</source>
        <translation>
La cuota de GPU de tu cuenta de Hugging Face está agotada por ahora. Reanudar continúa cuando vuelva, o de inmediato con un modelo de este PC elegido como modelo MIDI - mientras la pestaña de la canción siga abierta (una creación no se puede reanudar tras reiniciar el editor).</translation>
    </message>
    <message>
        <source>Stopped by you.</source>
        <translation>Detenido por ti.</translation>
    </message>
    <message>
        <source>Stopped. Resume goes on from there: a section that was being generated is generated again, a waiting pick offers the same variants again.</source>
        <translation>Detenido. Reanudar continúa desde ahí: una sección que se estaba generando se genera de nuevo, y una elección en espera ofrece de nuevo las mismas variantes.</translation>
    </message>
    <message>
        <source>Describe a song: a language model plans it, the MIDI model composes it section by section.</source>
        <translation>Describe una canción: un modelo de lenguaje la planifica y el modelo MIDI la compone sección por sección.</translation>
    </message>
    <message>
        <source>Song</source>
        <translation>Canción</translation>
    </message>
    <message>
        <source>The language model that plans the song, changes the plan and picks the variants - independent of MidiPilot&apos;s. The list shows the provider profiles of Settings &gt; MidiPilot AI with their model and favourites; the keys stay there.</source>
        <translation>El modelo de lenguaje que planifica la canción, cambia el plan y elige las variantes - independiente del de MidiPilot. La lista muestra los perfiles de proveedor de Configuración &gt; MidiPilot AI con su modelo y favoritos; las claves se quedan allí.</translation>
    </message>
    <message>
        <source>Language model:</source>
        <translation>Modelo de lenguaje:</translation>
    </message>
    <message>
        <source>pirate metal, accordion and fiddle, fast shanty feel</source>
        <translation>metal pirata, acordeón y violín, aire rápido de shanty</translation>
    </message>
    <message>
        <source>Style:</source>
        <translation>Estilo:</translation>
    </message>
    <message>
        <source>An upbeat anthem about a storm at sea: a lonely accordion intro, a big singalong chorus, a heavy breakdown before the last chorus.</source>
        <translation>Un himno animado sobre una tormenta en el mar: una intro de acordeón en solitario, un gran estribillo para cantar en coro y un breakdown pesado antes del último estribillo.</translation>
    </message>
    <message>
        <source>Song:</source>
        <translation>Canción:</translation>
    </message>
    <message>
        <source>no synths, no slow ballad parts</source>
        <translation>sin sintetizadores, sin partes de balada lenta</translation>
    </message>
    <message>
        <source>The planner leaves these out, and the variant picker avoids them. The MIDI model itself reads no text.</source>
        <translation>El planificador los deja fuera y el selector de variantes los evita. El modelo MIDI en sí no lee texto.</translation>
    </message>
    <message>
        <source>Exclude:</source>
        <translation>Excluir:</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Longitud</translation>
    </message>
    <message>
        <source> min</source>
        <translation> min</translation>
    </message>
    <message>
        <source>About how long the song should be.</source>
        <translation>Más o menos cuánto debe durar la canción.</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>Weirdness</source>
        <translation>Rareza</translation>
    </message>
    <message>
        <source>How adventurous the generator is: its temperature, top-p and top-k per section (and how unusual the planner may get).</source>
        <translation>Cuán aventurero es el generador: su temperatura, top-p y top-k por sección (y cuán inusual puede ser el planificador).</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Precisión</translation>
    </message>
    <message>
        <source>How strictly each section must have the wanted instruments, stay in key and fit the style when one of its variants is picked.</source>
        <translation>Con qué rigor debe tener cada sección los instrumentos deseados, mantenerse en la tonalidad y ajustarse al estilo cuando se elige una de sus variantes.</translation>
    </message>
    <message>
        <source>Create plan</source>
        <translation>Crear plan</translation>
    </message>
    <message>
        <source>Planner</source>
        <translation>Planificador</translation>
    </message>
    <message>
        <source>What the language model is asked and what it answers: your request, its thinking (when the provider sends a summary) and every section as soon as it is written</source>
        <translation>Lo que se le pide al modelo de lenguaje y lo que responde: tu solicitud, su razonamiento (cuando el proveedor envía un resumen) y cada sección en cuanto se escribe</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Borrar</translation>
    </message>
    <message>
        <source>Empties the planner&apos;s conversation (the plan stays) - not while the planner writes</source>
        <translation>Vacía la conversación del planificador (el plan se conserva) - no mientras el planificador escribe</translation>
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
        <translation>Sección</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>Compases</translation>
    </message>
    <message>
        <source>Result</source>
        <extracomment>column header: what a built section came out as (its bars and notes)</extracomment>
        <translation>Resultado</translation>
    </message>
    <message>
        <source>How</source>
        <extracomment>column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)</extracomment>
        <translation>Cómo</translation>
    </message>
    <message>
        <source>Change the plan, e.g. &quot;longer chorus, add a breakdown after chorus 2&quot;</source>
        <translation>Cambia el plan, p. ej. “estribillo más largo, añadir un breakdown después del estribillo 2”</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <source>Plan as JSON (editable)</source>
        <translation>Plan como JSON (editable)</translation>
    </message>
    <message>
        <source>The last plans - created, changed, built here or by MidiPilot or an MCP client. Picking one loads it; the plan on screen is kept in the list, also an edit that is not finished.</source>
        <translation>Los últimos planes - creados, cambiados, construidos aquí o por MidiPilot o un cliente MCP. Al elegir uno se carga; el plan en pantalla se conserva en la lista, también una edición sin terminar.</translation>
    </message>
    <message>
        <source>Loaded the plan &quot;%1&quot; from the recent plans.</source>
        <translation>Se cargó el plan “%1” de los planes recientes.</translation>
    </message>
    <message>
        <source>Loaded an unfinished edit from the recent plans.</source>
        <translation>Se cargó una edición sin terminar de los planes recientes.</translation>
    </message>
    <message>
        <source>Build</source>
        <translation>Crear</translation>
    </message>
    <message>
        <source>Variant pick:</source>
        <translation>Elección de variante:</translation>
    </message>
    <message>
        <source>The score picks</source>
        <translation>La puntuación elige</translation>
    </message>
    <message>
        <source>The language model picks</source>
        <translation>El modelo de lenguaje elige</translation>
    </message>
    <message>
        <source>You pick - listen first</source>
        <translation>Tú eliges - escucha primero</translation>
    </message>
    <message>
        <source>You pick - the language model suggests</source>
        <translation>Tú eliges - el modelo de lenguaje sugiere</translation>
    </message>
    <message>
        <source>Who picks each section&apos;s variant from the ones the MIDI model wrote:
- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - fast, no language-model calls;
- the language model: from the variants&apos; summaries and the section&apos;s intent;
- you: the build waits after every section and a window lists the variants - each one goes into the song for listening, on its own or with the song before it. The next section is built on the one you use. With &quot;the language model suggests&quot; its pick is marked.</source>
        <translation>Quién elige la variante de cada sección entre las que escribió el modelo MIDI:
- la puntuación: una heurística (compases cubiertos, instrumentos, batería, lead melódico, tonalidad) - rápida, sin llamadas al modelo de lenguaje;
- el modelo de lenguaje: a partir de los resúmenes de las variantes y la intención de la sección;
- tú: la creación espera tras cada sección y una ventana lista las variantes - cada una entra en la canción para escucharla, sola o con la canción anterior. La siguiente sección se construye sobre la que uses. Con “el modelo de lenguaje sugiere” se marca su elección.</translation>
    </message>
    <message>
        <source>Pick Variant...</source>
        <translation>Elegir variante...</translation>
    </message>
    <message>
        <source>Opens the pick window again - a section waits for your pick.</source>
        <translation>Vuelve a abrir la ventana de elección - una sección espera tu elección.</translation>
    </message>
    <message>
        <source>MIDI model:</source>
        <translation>Modelo MIDI:</translation>
    </message>
    <message>
        <source>The model that writes the notes. With Orpheus (asigalov61) every continue and variation comes from Orpheus (10 variants, the strongest continuation) while new material (compose) comes from midi-composer (skytnt), which takes tempo, meter, key and instruments natively. &quot;As in the plan&quot; uses the plan&apos;s &quot;model&quot; field. Models marked &quot;(native)&quot; run inside the editor - choose them with &quot;Models...&quot;. An Orpheus model on this PC composes with a midi-composer model on this PC: install one too. The build&apos;s first line names the models and where they run.</source>
        <translation>El modelo que escribe las notas. Con Orpheus (asigalov61) cada continuación y variación viene de Orpheus (10 variantes, la continuación más sólida), mientras que el material nuevo (componer) viene de midi-composer (skytnt), que admite de forma nativa tempo, compás, tonalidad e instrumentos. “Como en el plan” usa el campo “model” del plan. Los modelos marcados con “(nativo)” se ejecutan dentro del editor - elígelos con “Modelos...”. Un modelo Orpheus de este PC compone con un modelo midi-composer de este PC: instala también uno. La primera línea de la creación nombra los modelos y dónde se ejecutan.</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelos...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modelos que se ejecutan dentro del editor: descargar, buscar en Hugging Face, añadir tu propia carpeta</translation>
    </message>
    <message>
        <source>Build song</source>
        <translation>Crear canción</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Ends the build at once: the section being generated is dropped (a run on a Space still counts against its GPU quota). A section whose end is being filled keeps what it has. With no build running it ends a plan request that is being written.</source>
        <translation>Termina la creación de inmediato: la sección que se está generando se descarta (una ejecución en un Space sigue contando para su cuota de GPU). Una sección cuyo final se está rellenando conserva lo que tiene. Si no hay ninguna creación en curso, termina una solicitud de plan que se está escribiendo.</translation>
    </message>
    <message>
        <source>Resume</source>
        <translation>Reanudar</translation>
    </message>
    <message>
        <source>Goes on where the build stopped, with the build&apos;s own plan and the MIDI model, variant pick, weirdness and accuracy shown now: the section that was being generated is generated again; a waiting pick offers the same variants again. Works while the song&apos;s tab stays open - a build cannot be resumed after the editor restarts.</source>
        <translation>Continúa donde se detuvo la creación, con el plan propio de la creación y el modelo MIDI, la elección de variante, la rareza y la precisión que se muestran ahora: la sección que se estaba generando se genera de nuevo; una elección en espera ofrece de nuevo las mismas variantes. Funciona mientras la pestaña de la canción siga abierta - una creación no se puede reanudar tras reiniciar el editor.</translation>
    </message>
    <message>
        <source>Unfinished edit (not a valid plan): %1</source>
        <translation>Edición sin terminar (no es un plan válido): %1</translation>
    </message>
    <message>
        <source>Recent plans (%1)</source>
        <translation>Planes recientes (%1)</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>As in the plan (midi-composer by default)</source>
        <translation>Como en el plan (midi-composer de forma predeterminada)</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s connection (%1)</source>
        <translation>Conexión de MidiPilot (%1)</translation>
    </message>
    <message>
        <source>Your description is back in the fields.</source>
        <translation>Tu descripción ha vuelto a los campos.</translation>
    </message>
    <message>
        <source>Restored your description.</source>
        <translation>Se restauró tu descripción.</translation>
    </message>
    <message>
        <source>Planner (%1): planning &quot;%2&quot;...</source>
        <translation>Planificador (%1): planificando “%2”...</translation>
    </message>
    <message>
        <source>You: %1</source>
        <translation>Tú: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Not sent:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;No enviado:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Planner: %1</source>
        <translation>Planificador: %1</translation>
    </message>
    <message>
        <source>No plan yet - describe the song and click Create plan (or write the JSON).</source>
        <translation>Aún no hay plan - describe la canción y haz clic en Crear plan (o escribe el JSON).</translation>
    </message>
    <message>
        <source>&lt;b&gt;The plan has an error:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;El plan tiene un error:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Corrected: %1</source>
        <translation>Corregido: %1</translation>
    </message>
    <message>
        <source>repeat %1</source>
        <translation>repetir %1</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>continuar</translation>
    </message>
    <message>
        <source>Create plan sends your description to the language model - its answer shows here while it is written.</source>
        <translation>Crear plan envía tu descripción al modelo de lenguaje - su respuesta se muestra aquí mientras se escribe.</translation>
    </message>
    <message>
        <source>You</source>
        <translation>Tú</translation>
    </message>
    <message>
        <source>%1 %2 %3</source>
        <translation>%1 %2 %3</translation>
    </message>
    <message>
        <source>Thinking</source>
        <translation>Pensando</translation>
    </message>
    <message>
        <source>Nothing changed.</source>
        <translation>Nada cambió.</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) changed or new.</source>
        <translation>
            <numerusform>%n sección cambiada o nueva.</numerusform>
            <numerusform>%n secciones cambiadas o nuevas.</numerusform>
        </translation>
    </message>
    <message>
        <source>Removed: %1.</source>
        <translation>Quitado: %1.</translation>
    </message>
    <message>
        <source>Writing the plan... %1 s</source>
        <translation>Escribiendo el plan... %1 s</translation>
    </message>
    <message>
        <source>Thinking... %1 s</source>
        <translation>Pensando... %1 s</translation>
    </message>
    <message>
        <source>Waiting for the language model... %1 s (it may think a while before it writes)</source>
        <translation>Esperando al modelo de lenguaje... %1 s (puede pensar un rato antes de escribir)</translation>
    </message>
    <message>
        <source>The plan is not valid: %1</source>
        <translation>El plan no es válido: %1</translation>
    </message>
    <message>
        <source>Pick a Variant - Song Plan</source>
        <translation>Elegir variante - Song Plan</translation>
    </message>
    <message>
        <source>Resume continues the plan the build started with - the plan that was on screen is kept in Recent plans.</source>
        <translation>Reanudar continúa con el plan con el que empezó la creación - el plan que estaba en pantalla se conserva en Planes recientes.</translation>
    </message>
    <message>
        <source>Resumed.</source>
        <translation>Reanudado.</translation>
    </message>
    <message>
        <source>Cancel plan</source>
        <translation>Cancelar plan</translation>
    </message>
    <message>
        <source>Ends the plan request that is being written - the plan on screen stays.</source>
        <translation>Termina la solicitud de plan que se está escribiendo - el plan en pantalla se conserva.</translation>
    </message>
    <message>
        <source>Sends the description to the language model.</source>
        <translation>Envía la descripción al modelo de lenguaje.</translation>
    </message>
    <message>
        <source>Models on this PC run on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>Los modelos de este PC se ejecutan en: %1. &lt;a href=&quot;settings&quot;&gt;Configuración...&lt;/a&gt;</translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.</source>
        <translation>
            <numerusform>Planificador: plan listo - %n sección, %1; se conserva en los planes recientes mientras se crea la canción.</numerusform>
            <numerusform>Planificador: plan listo - %n secciones, %1; se conserva en los planes recientes mientras se crea la canción.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Planner: plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1.</source>
        <translation>
            <numerusform>Planificador: plan listo - %n sección, %1.</numerusform>
            <numerusform>Planificador: plan listo - %n secciones, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MIDI model: %n variant(s) in %1 s (seed %2).</source>
        <translation>
            <numerusform>Modelo MIDI: %n variante en %1 s (seed %2).</numerusform>
            <numerusform>Modelo MIDI: %n variantes en %1 s (seed %2).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - %n section(s), %2</source>
        <translation>
            <numerusform>%1 - %n sección, %2</numerusform>
            <numerusform>%1 - %n secciones, %2</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>%1 - %n section(s), %2</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>bars %1-%2, %n note(s)</source>
        <translation>
            <numerusform>compases %1-%2, %n nota</numerusform>
            <numerusform>compases %1-%2, %n notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n generator run(s) (one per compose, continue and vary section) - repeats are copied.</source>
        <translation>
            <numerusform>%n ejecución del generador (una por cada sección de componer, continuar y variar) - las repeticiones se copian.</numerusform>
            <numerusform>%n ejecuciones del generador (una por cada sección de componer, continuar y variar) - las repeticiones se copian.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s))</source>
        <translation>
            <numerusform>variar %1 (primer compás: %n)</numerusform>
            <numerusform>variar %1 (primeros %n compases)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Writing the plan...&lt;/b&gt; %1 - %2 BPM, %3, key %4, %n section(s) so far&lt;br&gt;Band: %5</source>
        <translation>
            <numerusform>&lt;b&gt;Escribiendo el plan...&lt;/b&gt; %1 - %2 BPM, %3, tonalidad %4, %n sección hasta ahora&lt;br&gt;Banda: %5</numerusform>
            <numerusform>&lt;b&gt;Escribiendo el plan...&lt;/b&gt; %1 - %2 BPM, %3, tonalidad %4, %n secciones hasta ahora&lt;br&gt;Banda: %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4, %n bar(s), about %5:%6&lt;br&gt;Band: %7</source>
        <translation>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalidad %4, %n compás, unos %5:%6&lt;br&gt;Banda: %7</numerusform>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalidad %4, %n compases, unos %5:%6&lt;br&gt;Banda: %7</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n compás</numerusform>
            <numerusform>%n compases</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the changed plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Escribiendo el plan cambiado - %n sección hasta ahora... %1 s</numerusform>
            <numerusform>Escribiendo el plan cambiado - %n secciones hasta ahora... %1 s</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Escribiendo el plan - %n sección hasta ahora... %1 s</numerusform>
            <numerusform>Escribiendo el plan - %n secciones hasta ahora... %1 s</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 + drums (%2) - lead: %3</source>
        <translation>%1 + batería (%2) - lead: %3</translation>
    </message>
    <message>
        <source>%1 + drums (%2)</source>
        <translation>%1 + batería (%2)</translation>
    </message>
    <message>
        <source>%1 - lead: %2</source>
        <translation>%1 - lead: %2</translation>
    </message>
    <message>
        <source>%1 Play it - every section is one undo step.</source>
        <comment>%1: what was built</comment>
        <translation>%1 Reprodúcela - cada sección es un paso de deshacer.</translation>
    </message>
    <message>
        <source>repeat %1 (%2)</source>
        <translation>repetir %1 (%2)</translation>
    </message>
    <message>
        <source>continue: %1 + drums</source>
        <translation>continuar: %1 + batería</translation>
    </message>
    <message>
        <source>continue: %1</source>
        <translation>continuar: %1</translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2 + drums</source>
        <translation>
            <numerusform>variar %1 (primer compás: %n): %2 + batería</numerusform>
            <numerusform>variar %1 (primeros %n compases): %2 + batería</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2</source>
        <translation>
            <numerusform>variar %1 (primer compás: %n): %2</numerusform>
            <numerusform>variar %1 (primeros %n compases): %2</numerusform>
        </translation>
    </message>
    <message>
        <source>compose: %1 + drums</source>
        <translation>componer: %1 + batería</translation>
    </message>
    <message>
        <source>compose: %1</source>
        <translation>componer: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4&lt;br&gt;Band: %5</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalidad %4&lt;br&gt;Banda: %5</translation>
    </message>
    <message numerus="yes">
        <source>%1. &lt;b&gt;%2&lt;/b&gt; - %n bar(s), %3</source>
        <translation>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n compás, %3</numerusform>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n compases, %3</numerusform>
        </translation>
    </message>
    <message>
        <source>changed: %1</source>
        <comment>a section of the plan</comment>
        <translation>cambiado: %1</translation>
    </message>
    <message>
        <source>new: %1</source>
        <comment>a section of the plan</comment>
        <translation>nuevo: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt; (%1 s)</source>
        <translation>&lt;b&gt;Cancelado&lt;/b&gt; (%1 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt;</source>
        <translation>&lt;b&gt;Cancelado&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1 (%2 s)</source>
        <translation>&lt;b&gt;Error:&lt;/b&gt; %1 (%2 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Error:&lt;/b&gt; %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3 (%4 s).</source>
        <translation>
            <numerusform>&lt;b&gt;Plan listo&lt;/b&gt; - %n sección, %1, unos %2:%3 (%4 s).</numerusform>
            <numerusform>&lt;b&gt;Plan listo&lt;/b&gt; - %n secciones, %1, unos %2:%3 (%4 s).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3.</source>
        <translation>
            <numerusform>&lt;b&gt;Plan listo&lt;/b&gt; - %n sección, %1, unos %2:%3.</numerusform>
            <numerusform>&lt;b&gt;Plan listo&lt;/b&gt; - %n secciones, %1, unos %2:%3.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SplitChannelsDialog</name>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Dividir canales en pistas</translation>
    </message>
    <message>
        <source>This will create a separate track for each MIDI channel.
Track names are derived from GM Program Change events.</source>
        <translation>Esto creará una pista independiente para cada canal MIDI.
Los nombres de pista se derivan de los eventos de cambio de programa GM.</translation>
    </message>
    <message>
        <source>Channels found</source>
        <translation>Canales encontrados</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Canal</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programa</translation>
    </message>
    <message>
        <source>Track Name</source>
        <translation>Nombre de pista</translation>
    </message>
    <message>
        <source>Notes</source>
        <extracomment>column header: the number of notes in the channel</extracomment>
        <translation>Notas</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Batería</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Opciones</translation>
    </message>
    <message>
        <source>Keep Channel 9 (Drums) on original track</source>
        <translation>Mantener el canal 9 (batería) en la pista original</translation>
    </message>
    <message>
        <source>When checked, drum events stay on the source track instead of getting their own track</source>
        <translation>Si está marcado, los eventos de batería permanecen en la pista de origen en lugar de tener su propia pista</translation>
    </message>
    <message>
        <source>Remove empty source track after split</source>
        <translation>Quitar la pista de origen vacía tras dividir</translation>
    </message>
    <message>
        <source>Deletes the original track if no events remain on it</source>
        <translation>Elimina la pista original si no le quedan eventos</translation>
    </message>
    <message>
        <source>New track position</source>
        <translation>Posición de las pistas nuevas</translation>
    </message>
    <message>
        <source>Insert after source track</source>
        <translation>Insertar después de la pista de origen</translation>
    </message>
    <message>
        <source>Insert at end of track list</source>
        <translation>Insertar al final de la lista de pistas</translation>
    </message>
    <message>
        <source>None (single drum track)</source>
        <translation>Ninguno (una sola pista de batería)</translation>
    </message>
    <message>
        <source>Drum Kit Preset</source>
        <translation>Preajuste de kit de batería</translation>
    </message>
    <message>
        <source>Split Channel 9 (Drums) into separate tracks by instrument group:</source>
        <translation>Dividir el canal 9 (batería) en pistas independientes por grupo de instrumentos:</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Dividir</translation>
    </message>
</context>
<context>
    <name>StandardTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Selección modificada</translation>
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
        <translation>Inicio (tiempo)</translation>
    </message>
    <message>
        <source>Strength (ms):</source>
        <translation>Intensidad (ms):</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the start of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Desfase en milisegundos aplicado al inicio de las notas.
Los valores positivos rasguean de la altura grave a la aguda.
Los valores negativos rasguean de la altura aguda a la grave.</translation>
    </message>
    <message>
        <source>Tension (-1.0 to 1.0):</source>
        <translation>Tensión (-1.0 a 1.0):</translation>
    </message>
    <message>
        <source>Controls the acceleration of the strum.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Controla la aceleración del rasgueo.
0 es lineal.
Los valores positivos aceleran (empieza lento, termina rápido).
Los valores negativos desaceleran (empieza rápido, termina lento).</translation>
    </message>
    <message>
        <source>End (Timing)</source>
        <translation>Final (tiempo)</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the end of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Desfase en milisegundos aplicado al final de las notas.
Los valores positivos rasguean de la altura grave a la aguda.
Los valores negativos rasguean de la altura aguda a la grave.</translation>
    </message>
    <message>
        <source>Controls the acceleration of the end offset.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Controla la aceleración del desfase del final.
0 es lineal.
Los valores positivos aceleran (empieza lento, termina rápido).
Los valores negativos desaceleran (empieza rápido, termina lento).</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Velocity</translation>
    </message>
    <message>
        <source>Strength:</source>
        <translation>Intensidad:</translation>
    </message>
    <message>
        <source>Velocity change applied across the strum.
Positive: increases velocity (crescendo).
Negative: decreases velocity (diminuendo).</source>
        <translation>Cambio de velocity aplicado a lo largo del rasgueo.
Positivo: aumenta la velocity (crescendo).
Negativo: disminuye la velocity (diminuendo).</translation>
    </message>
    <message>
        <source>Tension:</source>
        <translation>Tensión:</translation>
    </message>
    <message>
        <source>Controls the curve of velocity change.</source>
        <translation>Controla la curva del cambio de velocity.</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Opciones</translation>
    </message>
    <message>
        <source>Preserve end</source>
        <translation>Conservar el final</translation>
    </message>
    <message>
        <source>If checked, note endings are fixed, so changing start time changes note duration.
If unchecked, note duration is preserved (end moves with start).</source>
        <translation>Si está marcado, los finales de las notas quedan fijos, así que cambiar el inicio cambia la duración de la nota.
Si no, se conserva la duración (el final se mueve con el inicio).</translation>
    </message>
    <message>
        <source>Alternate direction</source>
        <translation>Alternar dirección</translation>
    </message>
    <message>
        <source>If checked, strum direction alternates (Up, Down, Up...) for consecutive chords.</source>
        <translation>Si está marcado, la dirección del rasgueo alterna (arriba, abajo, arriba...) en acordes consecutivos.</translation>
    </message>
    <message>
        <source>Relative strength (per note)</source>
        <translation>Intensidad relativa (por nota)</translation>
    </message>
    <message>
        <source>If checked, the strength value is applied per note step (e.g. 0, 1s, 2s...).
If unchecked, strength is the total range (e.g. 0, 0.33s, 0.66s, 1s).</source>
        <translation>Si está marcado, el valor de intensidad se aplica por paso de nota (p. ej. 0, 1s, 2s...).
Si no, la intensidad es el rango total (p. ej. 0, 0.33s, 0.66s, 1s).</translation>
    </message>
    <message>
        <source>Strum across tracks</source>
        <translation>Rasguear entre pistas</translation>
    </message>
    <message>
        <source>If checked, selected notes from different tracks are treated as a single chord.
Notes keep their original track assignment.</source>
        <translation>Si está marcado, las notas seleccionadas de pistas distintas se tratan como un único acorde.
Las notas conservan su pista original.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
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
        <translation>Rasguear notas</translation>
    </message>
</context>
<context>
    <name>SystemPromptDialog</name>
    <message>
        <source>Load Default</source>
        <translation>Cargar predeterminado</translation>
    </message>
    <message>
        <source>Restore the hardcoded default for the current tab</source>
        <translation>Restaura el valor predeterminado integrado de la pestaña actual</translation>
    </message>
    <message>
        <source>Export to JSON</source>
        <translation>Exportar a JSON</translation>
    </message>
    <message>
        <source>Save all prompts to a JSON file</source>
        <translation>Guarda todos los prompts en un archivo JSON</translation>
    </message>
    <message>
        <source>Import from JSON</source>
        <translation>Importar desde JSON</translation>
    </message>
    <message>
        <source>Load prompts from a JSON file</source>
        <translation>Carga prompts desde un archivo JSON</translation>
    </message>
    <message>
        <source>Reset All to Defaults</source>
        <translation>Restablecer todo a los valores predeterminados</translation>
    </message>
    <message>
        <source>Restore all prompts to hardcoded defaults and delete the JSON file</source>
        <translation>Restaura todos los prompts a los valores integrados y elimina el archivo JSON</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Guardar</translation>
    </message>
    <message>
        <source>Reset to Defaults</source>
        <translation>Restablecer valores predeterminados</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Error al exportar</translation>
    </message>
    <message>
        <source>Import Failed</source>
        <translation>Error al importar</translation>
    </message>
    <message>
        <source>Validation Error</source>
        <translation>Error de validación</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Error al guardar</translation>
    </message>
    <message>
        <source>System Prompt Editor</source>
        <translation>Editor de prompts del sistema</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Simple</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>Agente</translation>
    </message>
    <message>
        <source>FFXIV Compact</source>
        <translation>FFXIV compacto</translation>
    </message>
    <message>
        <source>Custom prompts active from: %1</source>
        <translation>Prompts personalizados activos desde: %1</translation>
    </message>
    <message>
        <source>Using hardcoded default prompts. Edit and save to create a custom system_prompts.json.</source>
        <translation>Se usan los prompts predeterminados integrados. Edita y guarda para crear un system_prompts.json personalizado.</translation>
    </message>
    <message>
        <source>This will restore all prompts to hardcoded defaults and delete the custom JSON file.

Continue?</source>
        <translation>Esto restaurará todos los prompts a los valores integrados y eliminará el archivo JSON personalizado.

¿Continuar?</translation>
    </message>
    <message>
        <source>Reset to defaults. Custom prompts file removed.</source>
        <translation>Valores predeterminados restablecidos. Archivo de prompts personalizados eliminado.</translation>
    </message>
    <message>
        <source>Export System Prompts</source>
        <translation>Exportar prompts del sistema</translation>
    </message>
    <message>
        <source>JSON Files (*.json)</source>
        <translation>Archivos JSON (*.json)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>No se pudo escribir en:
%1</translation>
    </message>
    <message>
        <source>Exported to: %1</source>
        <translation>Exportado a: %1</translation>
    </message>
    <message>
        <source>Import System Prompts</source>
        <translation>Importar prompts del sistema</translation>
    </message>
    <message>
        <source>Imported from: %1</source>
        <translation>Importado desde: %1</translation>
    </message>
    <message>
        <source>Could not load the JSON file. Make sure it has:
- Valid JSON syntax
- &quot;version&quot;: 1
- &quot;prompts&quot; object with prompt keys</source>
        <translation>No se pudo cargar el archivo JSON. Asegúrate de que tenga:
- Sintaxis JSON válida
- &quot;version&quot;: 1
- Objeto &quot;prompts&quot; con claves de prompt</translation>
    </message>
    <message>
        <source>All prompts must be non-empty. Use &apos;Load Default&apos; to restore a default prompt.</source>
        <extracomment>&apos;Load Default&apos; is the button of this dialog</extracomment>
        <translation>Todos los prompts deben tener contenido. Usa “Cargar predeterminado” para restaurar un prompt predeterminado.</translation>
    </message>
    <message>
        <source>Could not write to:
%1

Check file permissions.</source>
        <translation>No se pudo escribir en:
%1

Comprueba los permisos del archivo.</translation>
    </message>
</context>
<context>
    <name>TempoConversionDialog</name>
    <message>
        <source>Convert Tempo (Preserve Duration)</source>
        <translation>Convertir tempo (conservar la duración)</translation>
    </message>
    <message>
        <source>Source BPM (detected):</source>
        <translation>BPM de origen (detectado):</translation>
    </message>
    <message>
        <source>Target BPM:</source>
        <translation>BPM de destino:</translation>
    </message>
    <message>
        <source>Whole project</source>
        <translation>Todo el proyecto</translation>
    </message>
    <message>
        <source>Selected tracks</source>
        <translation>Pistas seleccionadas</translation>
    </message>
    <message>
        <source>Selected channels</source>
        <translation>Canales seleccionados</translation>
    </message>
    <message>
        <source>Selected events</source>
        <translation>Eventos seleccionados</translation>
    </message>
    <message>
        <source>Open this dialog from a track, channel or selection context menu to use this scope.</source>
        <translation>Abre este diálogo desde el menú contextual de una pista, un canal o una selección para usar este ámbito.</translation>
    </message>
    <message>
        <source>Apply to:</source>
        <translation>Aplicar a:</translation>
    </message>
    <message>
        <source>Pre-filled tracks: %1</source>
        <translation>Pistas rellenadas: %1</translation>
    </message>
    <message>
        <source>Pre-filled channels: %1</source>
        <translation>Canales rellenados: %1</translation>
    </message>
    <message>
        <source>Tempo map handling</source>
        <translation>Tratamiento del mapa de tempo</translation>
    </message>
    <message>
        <source>Replace with single fixed tempo at tick 0</source>
        <translation>Reemplazar por un único tempo fijo en el tick 0</translation>
    </message>
    <message>
        <source>Scale existing tempo map (preserve curves)</source>
        <translation>Escalar el mapa de tempo existente (conservar las curvas)</translation>
    </message>
    <message>
        <source>Scale events only (leave tempo map untouched)</source>
        <translation>Escalar solo los eventos (dejar intacto el mapa de tempo)</translation>
    </message>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope.</source>
        <translation>El mapa de tempo es compartido, así que cambiarlo desde un ámbito parcial modificaría el tiempo de todo lo que queda fuera del ámbito.</translation>
    </message>
    <message>
        <source>(preview)</source>
        <translation>(vista previa)</translation>
    </message>
    <message>
        <source>Convert</source>
        <translation>Convertir</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Error: %1</translation>
    </message>
    <message>
        <source>
Tempo events: −%1 / +%2</source>
        <translation>
Eventos de tempo: −%1 / +%2</translation>
    </message>
    <message numerus="yes">
        <source>Pre-filled with %n selected event(s).</source>
        <translation>
            <numerusform>Rellenado con %n evento seleccionado.</numerusform>
            <numerusform>Rellenado con %n eventos seleccionados.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Scale: %1× — %n event(s) affected
Duration: %2 → %3</source>
        <translation>
            <numerusform>Escala: %1× — %n evento afectado
Duración: %2 → %3</numerusform>
            <numerusform>Escala: %1× — %n eventos afectados
Duración: %2 → %3</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoConversionService</name>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope. Use &quot;%1&quot; for partial scopes.</source>
        <translation>El mapa de tempo es compartido, así que cambiarlo desde un ámbito parcial modificaría el tiempo de todo lo que queda fuera del ámbito. Usa “%1” para ámbitos parciales.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>Source and target BPM must be &gt; 0.</source>
        <translation>Los BPM de origen y de destino deben ser &gt; 0.</translation>
    </message>
    <message>
        <source>Source and target BPM must be between 1 and 999.</source>
        <translation>Los BPM de origen y de destino deben estar entre 1 y 999.</translation>
    </message>
    <message>
        <source>Source and target BPM are identical — nothing to convert.</source>
        <translation>Los BPM de origen y de destino son idénticos — no hay nada que convertir.</translation>
    </message>
    <message>
        <source>The scaled tick positions would leave the representable range. Use a smaller target BPM.</source>
        <translation>Las posiciones de tick escaladas saldrían del rango representable. Usa unos BPM de destino más bajos.</translation>
    </message>
    <message>
        <source>The tempo map stores whole BPM values: converting to %1 BPM instead of %2.</source>
        <translation>El mapa de tempo almacena valores enteros de BPM: se convierte a %1 BPM en lugar de %2.</translation>
    </message>
    <message>
        <source>Convert tempo (preserve duration): %1 → %2 BPM</source>
        <translation>Convertir tempo (conservar la duración): %1 → %2 BPM</translation>
    </message>
    <message numerus="yes">
        <source>%n tempo event(s) would scale beyond the 1-999 BPM range and are clamped, so those passages do NOT keep their duration.</source>
        <translation>
            <numerusform>%n evento de tempo se escalaría más allá del rango de 1-999 BPM y se limita, por lo que ese pasaje NO conserva su duración.</numerusform>
            <numerusform>%n eventos de tempo se escalarían más allá del rango de 1-999 BPM y se limitan, por lo que esos pasajes NO conservan su duración.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoDialog</name>
    <message>
        <source>Edit Tempo</source>
        <translation>Editar tempo</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Tempo&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Editar tempo&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Smooth Transition</source>
        <translation>Transición suave</translation>
    </message>
    <message>
        <source>Beats (Quarters) per Minute:</source>
        <translation>Pulsos (negras) por minuto:</translation>
    </message>
    <message>
        <source>Starting From:</source>
        <translation>A partir de:</translation>
    </message>
    <message>
        <source>New Tempo:</source>
        <translation>Nuevo tempo:</translation>
    </message>
    <message>
        <source>Curve:</source>
        <translation>Curva:</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>Lineal</translation>
    </message>
    <message>
        <source>Ease-in (gentle start)</source>
        <translation>Entrada suave (inicio gradual)</translation>
    </message>
    <message>
        <source>Ease-out (gentle end)</source>
        <translation>Salida suave (final gradual)</translation>
    </message>
    <message>
        <source>S-curve (gentle start and end)</source>
        <translation>Curva en S (inicio y final graduales)</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
</context>
<context>
    <name>TempoMapThinner</name>
    <message>
        <source>No file loaded.</source>
        <translation>Ningún archivo cargado.</translation>
    </message>
    <message>
        <source>This file has no tempo channel.</source>
        <translation>Este archivo no tiene canal de tempo.</translation>
    </message>
    <message numerus="yes">
        <source>Thin tempo map: %1 -&gt; %2 event(s)</source>
        <translation>
            <numerusform>Simplificar mapa de tempo: %1 -&gt; %2 eventos</numerusform>
            <numerusform>Simplificar mapa de tempo: %1 -&gt; %2 eventos</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TentativePlacement</name>
    <message>
        <source>%1 - taken back</source>
        <translation>%1 - retirado</translation>
    </message>
</context>
<context>
    <name>Terminal</name>
    <message>
        <source>Started process</source>
        <translation>Proceso iniciado</translation>
    </message>
    <message>
        <source>Trying to set Input Port to %1</source>
        <translation>Intentando establecer el puerto de entrada en %1</translation>
    </message>
    <message>
        <source>Found port %1</source>
        <translation>Puerto %1 encontrado</translation>
    </message>
    <message>
        <source>Trying to set Output Port to %1</source>
        <translation>Intentando establecer el puerto de salida en %1</translation>
    </message>
    <message>
        <source>Giving up: MIDI port not found</source>
        <translation>Se abandona: no se encontró el puerto MIDI</translation>
    </message>
</context>
<context>
    <name>TextEvent</name>
    <message>
        <source>General text</source>
        <translation>Texto general</translation>
    </message>
    <message>
        <source>Copyright</source>
        <translation>Copyright</translation>
    </message>
    <message>
        <source>Trackname</source>
        <translation>Nombre de pista</translation>
    </message>
    <message>
        <source>Instrument name</source>
        <translation>Nombre de instrumento</translation>
    </message>
    <message>
        <source>Lyric</source>
        <translation>Letra</translation>
    </message>
    <message>
        <source>Marker</source>
        <translation>Marcador</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>Comentario</translation>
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
        <translation>DUR</translation>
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
        <translation>COMP</translation>
    </message>
</context>
<context>
    <name>TimeDisplayWidget</name>
    <message>
        <source>Cursor / playback time.
Left-click: cycle readout (position, length, remaining, BPM, bar).
Right-click: cycle colour theme.</source>
        <translation>Tiempo del cursor / de reproducción.
Clic izquierdo: cambia la lectura (posición, duración, restante, BPM, compás).
Clic derecho: cambia el tema de color.</translation>
    </message>
</context>
<context>
    <name>TimeSignatureDialog</name>
    <message>
        <source>Change Meter</source>
        <translation>Cambiar compás</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Time Signature&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Editar indicación de compás&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Number of Beats:</source>
        <translation>Número de pulsos:</translation>
    </message>
    <message>
        <source>Beat Type:</source>
        <translation>Tipo de pulso:</translation>
    </message>
    <message>
        <source>Use new Time Signature...</source>
        <translation>Usar nueva indicación de compás...</translation>
    </message>
    <message>
        <source>... Until End of Song</source>
        <translation>... hasta el final de la canción</translation>
    </message>
    <message>
        <source>... Until Next Time Signature</source>
        <translation>... hasta la siguiente indicación de compás</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Error</translation>
    </message>
    <message>
        <source>Cannot read input field for number of beats.</source>
        <translation>No se puede leer el campo de entrada del número de pulsos.</translation>
    </message>
    <message>
        <source>The next Time Signature Event would not be on Downbeat.</source>
        <translation>El siguiente evento de indicación de compás no caería en un tiempo fuerte.</translation>
    </message>
    <message>
        <source>Change Time Signature</source>
        <translation>Cambiar indicación de compás</translation>
    </message>
</context>
<context>
    <name>ToolDefinitions</name>
    <message>
        <source>%1: Delete colliding notes</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client)</extracomment>
        <translation>%1: Eliminar notas que colisionan</translation>
    </message>
    <message>
        <source>%1: Agent setup channel pattern</source>
        <translation>%1: Agente configura patrón de canales</translation>
    </message>
    <message>
        <source>%1: Agent transpose notes - %2 semitones</source>
        <translation>%1: Agente transpone notas - %2 semitonos</translation>
    </message>
    <message>
        <source>%1: Agent split chords to tracks - Track %2</source>
        <translation>%1: Agente divide acordes en pistas - Pista %2</translation>
    </message>
    <message>
        <source>%1: Agent copy notes to track - Track %2 to Track %3</source>
        <translation>%1: Agente copia notas a una pista - Pista %2 a Pista %3</translation>
    </message>
</context>
<context>
    <name>ToolNames</name>
    <message>
        <source>Standard Tool</source>
        <translation>Herramienta estándar</translation>
    </message>
    <message>
        <source>Create new Events</source>
        <translation>Crear eventos nuevos</translation>
    </message>
    <message>
        <source>Eraser (remove Events)</source>
        <translation>Goma (quitar eventos)</translation>
    </message>
    <message>
        <source>Select single Events</source>
        <translation>Seleccionar eventos individuales</translation>
    </message>
    <message>
        <source>Select Events (Box)</source>
        <translation>Seleccionar eventos (recuadro)</translation>
    </message>
    <message>
        <source>Select all Events on the left side</source>
        <translation>Seleccionar todos los eventos del lado izquierdo</translation>
    </message>
    <message>
        <source>Select all Events on the right side</source>
        <translation>Seleccionar todos los eventos del lado derecho</translation>
    </message>
    <message>
        <source>Move Events (all directions)</source>
        <translation>Mover eventos (en todas direcciones)</translation>
    </message>
    <message>
        <source>Move Events (up and down)</source>
        <translation>Mover eventos (arriba y abajo)</translation>
    </message>
    <message>
        <source>Move Events (left and right)</source>
        <translation>Mover eventos (izquierda y derecha)</translation>
    </message>
    <message>
        <source>Change the duration of the selected event</source>
        <translation>Cambiar la duración del evento seleccionado</translation>
    </message>
    <message>
        <source>Insert or delete measures</source>
        <translation>Insertar o eliminar compases</translation>
    </message>
    <message>
        <source>Edit time signatures</source>
        <translation>Editar indicaciones de compás</translation>
    </message>
    <message>
        <source>Edit tempo</source>
        <translation>Editar tempo</translation>
    </message>
    <message>
        <source>Glue notes</source>
        <translation>Unir notas</translation>
    </message>
    <message>
        <source>Split notes</source>
        <translation>Dividir notas</translation>
    </message>
    <message>
        <source>Delete overlapping notes</source>
        <translation>Eliminar notas solapadas</translation>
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
        <translation>Nueva pista</translation>
    </message>
    <message>
        <source>Track visible</source>
        <translation>Pista visible</translation>
    </message>
    <message>
        <source>Track audible</source>
        <translation>Pista audible</translation>
    </message>
    <message>
        <source>Rename track</source>
        <translation>Cambiar nombre de pista</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Quitar pista</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Ocultar pista</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Mostrar pista</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Silenciar pista</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Pista %1</translation>
    </message>
</context>
<context>
    <name>TrackListWidget</name>
    <message>
        <source>Reorder tracks</source>
        <translation>Reordenar pistas</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Clonar pista</translation>
    </message>
    <message>
        <source>Merge Track Into</source>
        <translation>Combinar pista en</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Pista %1: %2</translation>
    </message>
    <message>
        <source>Move Track</source>
        <translation>Mover pista</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Subir</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Bajar</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Cuantizar pista</translation>
    </message>
    <message>
        <source>Transpose Track</source>
        <translation>Transponer pista</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transponer...</translation>
    </message>
    <message>
        <source>Octave Up</source>
        <translation>Subir una octava</translation>
    </message>
    <message>
        <source>Octave Down</source>
        <translation>Bajar una octava</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Separar acordes en pistas</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Dividir canales en pistas</translation>
    </message>
    <message>
        <source>Select All Events</source>
        <translation>Seleccionar todos los eventos</translation>
    </message>
    <message>
        <source>Move Events to Channel</source>
        <translation>Mover eventos al canal</translation>
    </message>
    <message>
        <source>Channel %1 (Drums)</source>
        <translation>Canal %1 (Batería)</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Quitar eventos</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir tempo conservando la duración...</translation>
    </message>
</context>
<context>
    <name>TranscribeCheck</name>
    <message>
        <source>No document is open.</source>
        <translation>No hay ningún documento abierto.</translation>
    </message>
    <message>
        <source>There is no reading of the recording to compare with.</source>
        <translation>No hay ninguna lectura de la grabación con la que comparar.</translation>
    </message>
    <message>
        <source>The document has no notes.</source>
        <translation>El documento no tiene notas.</translation>
    </message>
    <message>
        <source>%1: Check against the recording - %2 removed, %3 added</source>
        <translation>%1: Comprobación con la grabación - %2 quitadas, %3 añadidas</translation>
    </message>
    <message>
        <source>Nothing was changed: the document has no marker of its shift against the recording, and the shift that fits best (%1 s) fits hardly better than another one - music that repeats every beat or bar does that.</source>
        <translation>No se cambió nada: el documento no tiene ninguna marca de su desfase respecto a la grabación, y el desfase que mejor encaja (%1 s) apenas encaja mejor que otro - la música que se repite en cada pulso o compás hace eso.</translation>
    </message>
    <message>
        <source>Nothing was changed: none of the document&apos;s notes is of an instrument every reading could write, so nothing tells whether it lines up with the recording.</source>
        <translation>No se cambió nada: ninguna de las notas del documento es de un instrumento que todas las lecturas pudieran escribir, así que nada indica si encaja con la grabación.</translation>
    </message>
    <message numerus="yes">
        <source>Nothing was changed: %1 of this document&apos;s %n note(s) are in no reading, so it is not a transcription of this recording as it stands (the wrong document, or it does not line up).</source>
        <translation>
            <numerusform>No se cambió nada: %1 de la %n nota de este documento no está en ninguna lectura, así que no es una transcripción de esta grabación tal como está (el documento equivocado, o no encaja).</numerusform>
            <numerusform>No se cambió nada: %1 de las %n notas de este documento no están en ninguna lectura, así que no es una transcripción de esta grabación tal como está (el documento equivocado, o no encaja).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeCheckDialog</name>
    <message>
        <source>Check Against the Recording</source>
        <translation>Comprobar con la grabación</translation>
    </message>
    <message>
        <source>The recording the document is checked against. Empty: the one transcribed or checked last.</source>
        <translation>La grabación con la que se comprueba el documento. Vacío: la última transcrita o comprobada.</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Examinar...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Grabación:</translation>
    </message>
    <message>
        <source>How often the model reads the recording, cut at other places each time. Readings that exist from this session are used again; each new one takes as long as a transcription. One reading misses about half of the notes.</source>
        <translation>Cuántas veces lee el modelo la grabación, cortándola cada vez en lugares distintos. Las lecturas que ya existen de esta sesión se reutilizan; cada una nueva tarda lo mismo que una transcripción. Una sola lectura pasa por alto casi la mitad de las notas.</translation>
    </message>
    <message>
        <source>Readings:</source>
        <translation>Lecturas:</translation>
    </message>
    <message>
        <source>start</source>
        <extracomment>the &quot;from&quot; measure field at its lowest value: from the start of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>inicio</translation>
    </message>
    <message>
        <source>end</source>
        <extracomment>the &quot;to&quot; measure field at its lowest value: up to the end of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>fin</translation>
    </message>
    <message>
        <source>Measures</source>
        <translation>Compases</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>between the two measure fields: &quot;Measures 3 to 8&quot;</extracomment>
        <translation>a</translation>
    </message>
    <message>
        <source>Scope:</source>
        <translation>Ámbito:</translation>
    </message>
    <message>
        <source>Track:</source>
        <translation>Pista:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far a note&apos;s start may be from where a reading heard it. A transcription snapped to the grid here gets the extra room by itself.</source>
        <translation>Cuánto puede alejarse el inicio de una nota de donde lo oyó una lectura. Una transcripción ajustada a la cuadrícula obtiene este margen extra por sí sola.</translation>
    </message>
    <message>
        <source>Tolerance:</source>
        <translation>Tolerancia:</translation>
    </message>
    <message>
        <source>A note counts in any octave (for arrangements that moved parts)</source>
        <translation>Una nota cuenta en cualquier octava (para arreglos que cambiaron las partes de octava)</translation>
    </message>
    <message>
        <source>The document is later than the recording by</source>
        <translation>El documento va retrasado respecto a la grabación en</translation>
    </message>
    <message>
        <source>Off: the shift a transcription made here notes in its file, or else the one that fits the notes best.</source>
        <translation>Desactivado: el desfase que anotó en su archivo una transcripción hecha aquí o, si no, el que mejor encaja con las notas.</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Clean up (one undo step)</source>
        <translation>Limpiar (un solo paso de deshacer)</translation>
    </message>
    <message>
        <source>Remove the notes in scope that fewer readings have than</source>
        <translation>Quitar las notas del ámbito que aparecen en menos lecturas que</translation>
    </message>
    <message>
        <source>1 = the notes no reading has</source>
        <translation>1 = las notas que ninguna lectura tiene</translation>
    </message>
    <message>
        <source>Add the missing notes in scope that at least this many readings heard:</source>
        <translation>Añadir las notas que faltan en el ámbito y que oyeron al menos este número de lecturas:</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Comprobar</translation>
    </message>
    <message>
        <source>Cancel Listening</source>
        <translation>Cancelar escucha</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>Se canceló la escucha de la grabación.</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Se cerró el documento.</translation>
    </message>
    <message>
        <source>Every track</source>
        <translation>Todas las pistas</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sin nombre)</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1: %2</translation>
    </message>
    <message>
        <source>Recording to Check Against</source>
        <translation>Grabación con la que comprobar</translation>
    </message>
    <message>
        <source>Document: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Documento: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;The document was closed.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Se cerró el documento.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Check and Clean Up</source>
        <translation>Comprobar y limpiar</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>El archivo “%1” no existe.</translation>
    </message>
    <message>
        <source>The scope ends before it starts.</source>
        <translation>El ámbito termina antes de empezar.</translation>
    </message>
    <message>
        <source>Checking...</source>
        <translation>Comprobando...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Done - the clean-up is one undo step (Edit &gt; Undo). The numbers describe the document before it.</source>
        <translation>Listo - la limpieza es un solo paso de deshacer (Editar &gt; Deshacer). Los números describen el documento antes de ella.</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Listo.</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) removed</source>
        <translation>
            <numerusform>%n nota quitada</numerusform>
            <numerusform>%n notas quitadas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) added</source>
        <translation>
            <numerusform>%n nota añadida</numerusform>
            <numerusform>%n notas añadidas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: no track plays their instrument.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n nota que faltaba no se añadió: ninguna pista toca su instrumento.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notas que faltaban no se añadieron: ninguna pista toca su instrumento.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: a note of that pitch already starts there.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n nota que faltaba no se añadió: ya empieza ahí una nota de la misma altura.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notas que faltaban no se añadieron: ya empieza ahí una nota de la misma altura.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n held note(s) now end where an added note of the same pitch starts.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n nota sostenida ahora termina donde empieza una nota añadida de la misma altura.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notas sostenidas ahora terminan donde empieza una nota añadida de la misma altura.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>Notes in scope: %1 - heard by every reading: %2 - by none: %3</source>
        <translation>Notas en el ámbito: %1 - oídas por todas las lecturas: %2 - por ninguna: %3</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) not judged: some readings were limited to %1 and could not write their instrument.</source>
        <translation>
            <numerusform>%n nota sin juzgar: algunas lecturas se limitaron a %1 y no pudieron escribir su instrumento.</numerusform>
            <numerusform>%n notas sin juzgar: algunas lecturas se limitaron a %1 y no pudieron escribir su instrumento.</numerusform>
        </translation>
    </message>
    <message>
        <source>Missing (heard, not written): %1</source>
        <translation>Faltan (oídas, no escritas): %1</translation>
    </message>
    <message>
        <source>The document&apos;s shift against the recording is unclear: no shift was used. Give it above if you know it.</source>
        <translation>El desfase del documento respecto a la grabación no está claro: no se usó ningún desfase. Indícalo arriba si lo conoces.</translation>
    </message>
    <message>
        <source>The document is %1 s later than the recording (%2).</source>
        <translation>El documento va %1 s por detrás de la grabación (%2).</translation>
    </message>
    <message>
        <source>A snapped transcription: notes on the grid are compared with extra room.</source>
        <translation>Una transcripción ajustada: las notas de la cuadrícula se comparan con un margen extra.</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Per track&lt;/b&gt; (notes / heard by none / heard by all)&lt;br&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Por pista&lt;/b&gt; (notas / oídas por ninguna / oídas por todas)&lt;br&gt;</translation>
    </message>
    <message>
        <source>%1 %2: %3 / %4 / %5</source>
        <translation>%1 %2: %3 / %4 / %5</translation>
    </message>
    <message>
        <source>%1 (%2 unheard, %3 missing)</source>
        <translation>%1 (%2 sin oír, %3 faltan)</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Measures that fit worst:&lt;/b&gt; %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Compases que peor encajan:&lt;/b&gt; %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>drum %1</source>
        <translation>batería %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;One reading only misses about half of what is played: &quot;no reading has it&quot; means little.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Una sola lectura pasa por alto casi la mitad de lo que se toca: “ninguna lectura la tiene” significa poco.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;A note no reading has is probably not in the recording - but a reading misses notes too: keep one that the harmony, the rhythm or a repeat of the passage asks for.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Una nota que ninguna lectura tiene probablemente no está en la grabación - pero una lectura también pasa notas por alto: conserva la que pidan la armonía, el ritmo o una repetición del pasaje.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>argument</source>
        <extracomment>where the shift of the document came from: given in the dialog (or by the AI)</extracomment>
        <translation>argumento</translation>
    </message>
    <message>
        <source>the file&apos;s marker</source>
        <extracomment>where the shift of the document came from: a marker stored in the MIDI file</extracomment>
        <translation>la marca del archivo</translation>
    </message>
    <message>
        <source>estimated from the notes</source>
        <extracomment>where the shift of the document came from</extracomment>
        <translation>estimado a partir de las notas</translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(sin título)</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>programa %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s), used again.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; comprobado con &lt;b&gt;%2&lt;/b&gt; - %n lectura, reutilizada.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; comprobado con &lt;b&gt;%2&lt;/b&gt; - %n lecturas, reutilizadas.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s).&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; comprobado con &lt;b&gt;%2&lt;/b&gt; - %n lectura.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; comprobado con &lt;b&gt;%2&lt;/b&gt; - %n lecturas.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>%1; %2</source>
        <comment>notes in a list: the ones so far, the next one</comment>
        <translation>%1; %2</translation>
    </message>
    <message>
        <source>measure %1, %2 (track %3)</source>
        <translation>compás %1, %2 (pista %3)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Notas que ninguna lectura tiene&lt;/b&gt; (las primeras): %1 - y %n más&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Notas que ninguna lectura tiene&lt;/b&gt; (las primeras): %1 - y %n más&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Notas que ninguna lectura tiene&lt;/b&gt; (las primeras): %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>measure %1, %2 (%3, heard by %4)</source>
        <translation>compás %1, %2 (%3, oída por %4)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Notas que faltan&lt;/b&gt; (primero las de más lecturas): %1 - y %n más&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Notas que faltan&lt;/b&gt; (primero las de más lecturas): %1 - y %n más&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Notas que faltan&lt;/b&gt; (primero las de más lecturas): %1&lt;/p&gt;</translation>
    </message>
</context>
<context>
    <name>TranscribeService</name>
    <message>
        <source>Audio files (%1);;All files (*)</source>
        <translation>Archivos de audio (%1);;Todos los archivos (*)</translation>
    </message>
    <message>
        <source>The file&apos;s name does not say which audio format it is - this installation reads %1.</source>
        <translation>El nombre del archivo no indica de qué formato de audio es - esta instalación lee %1.</translation>
    </message>
    <message>
        <source>.%1 is not an audio format this installation reads - it reads %2.</source>
        <translation>.%1 no es un formato de audio que lea esta instalación - lee %2.</translation>
    </message>
    <message>
        <source>A transcription is already running.</source>
        <translation>Ya hay una transcripción en curso.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Esta versión no incluye ONNX Runtime - la transcripción no está disponible.</translation>
    </message>
    <message>
        <source>No transcription model is installed - add a folder with a MuScriptor export with &quot;Models...&quot;.</source>
        <translation>No hay ningún modelo de transcripción instalado - añade una carpeta con una exportación de MuScriptor con “Modelos...”.</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>El archivo “%1” no existe.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>La transcripción cancelada aún está terminando su último paso - inténtalo de nuevo en un momento.</translation>
    </message>
    <message>
        <source>Qt Multimedia has no audio decoder in this installation.</source>
        <translation>Qt Multimedia no tiene ningún decodificador de audio en esta instalación.</translation>
    </message>
    <message>
        <source>The audio file could not be read: %1</source>
        <translation>No se pudo leer el archivo de audio: %1</translation>
    </message>
    <message>
        <source>A cover picture inside the file can be the reason: save the recording without it, or convert it to WAV.</source>
        <translation>Una imagen de portada dentro del archivo puede ser el motivo: guarda la grabación sin ella o conviértela a WAV.</translation>
    </message>
    <message>
        <source>Reading %1...</source>
        <translation>Leyendo %1...</translation>
    </message>
    <message>
        <source>The recording&apos;s sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the file may be damaged.</source>
        <translation>La frecuencia de muestreo de la grabación, %1 Hz, no es una que pueda tener una grabación (%2 a %3 Hz) - puede que el archivo esté dañado.</translation>
    </message>
    <message>
        <source>Not enough memory for this recording.</source>
        <translation>No hay memoria suficiente para esta grabación.</translation>
    </message>
    <message>
        <source>Reading %1... %2 %</source>
        <translation>Leyendo %1... %2 %</translation>
    </message>
    <message>
        <source>bar %1 (at %2:%3) in %4/4</source>
        <translation>compás %1 (en %2:%3) en %4/4</translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the bar lines follow them: %1.</source>
        <translation>
            <numerusform>%n compás cambió de longitud, porque los tiempos fuertes pasaron a otro pulso del compás en ese punto y las barras de compás los siguen: %1.</numerusform>
            <numerusform>%n compases cambiaron de longitud, porque los tiempos fuertes pasaron a otro pulso del compás en ese punto y las barras de compás los siguen: %1.</numerusform>
        </translation>
    </message>
    <message>
        <source>The file holds no audio that could be read.</source>
        <translation>El archivo no contiene audio que se pueda leer.</translation>
    </message>
    <message>
        <source>%1:%2 min</source>
        <translation>%1:%2 min</translation>
    </message>
    <message>
        <source>Preparing %1 of audio...</source>
        <translation>Preparando %1 de audio...</translation>
    </message>
    <message>
        <source>Preparing %1 of audio... %2 %</source>
        <translation>Preparando %1 de audio... %2 %</translation>
    </message>
    <message>
        <source>No beat tracker is installed (download it with &quot;Models...&quot;) - written at %1 BPM in the recording&apos;s own time.</source>
        <translation>No hay ningún detector de pulso instalado (descárgalo con “Modelos...”) - se escribe a %1 BPM en el tiempo propio de la grabación.</translation>
    </message>
    <message>
        <source>Finding the beat...</source>
        <translation>Buscando el pulso...</translation>
    </message>
    <message>
        <source>%1 Written at %2 BPM in the recording&apos;s own time.</source>
        <translation>%1 Escrito a %2 BPM en el tiempo propio de la grabación.</translation>
    </message>
    <message>
        <source>No beat was found.</source>
        <translation>No se encontró ningún pulso.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Cargando el modelo...</translation>
    </message>
    <message>
        <source>on the graphics card</source>
        <translation>en la tarjeta gráfica</translation>
    </message>
    <message>
        <source>on the processor</source>
        <translation>en el procesador</translation>
    </message>
    <message>
        <source>The model found no notes in this recording.</source>
        <translation>El modelo no encontró notas en esta grabación.</translation>
    </message>
    <message>
        <source>The transcription failed: %1</source>
        <translation>La transcripción falló: %1</translation>
    </message>
    <message>
        <source>The transcription failed.</source>
        <translation>La transcripción falló.</translation>
    </message>
    <message numerus="yes">
        <source>The recording is longer than %n minute(s).</source>
        <translation>
            <numerusform>La grabación dura más de %n minuto.</numerusform>
            <numerusform>La grabación dura más de %n minutos.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Transcribing %1: %2 of %3 s, %n note(s)</source>
        <translation>
            <numerusform>Transcribiendo %1: %2 de %3 s, %n nota</numerusform>
            <numerusform>Transcribiendo %1: %2 de %3 s, %n notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)</source>
        <translation>
            <numerusform>Lectura %1 de %2 - transcribiendo %3: %4 de %5 s, %n nota</numerusform>
            <numerusform>Lectura %1 de %2 - transcribiendo %3: %4 de %5 s, %n notas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 and %n more</source>
        <comment>bars in a list: the listed ones, how many are not listed</comment>
        <translation>
            <numerusform>%1 y %n más</numerusform>
            <numerusform>%1 y %n más</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeTools</name>
    <message>
        <source>No recording was transcribed or compared in this session yet: choose the recording to compare with.</source>
        <translation>Todavía no se ha transcrito ni comparado ninguna grabación en esta sesión: elige la grabación con la que comparar.</translation>
    </message>
    <message>
        <source>The document was closed meanwhile.</source>
        <translation>El documento se cerró mientras tanto.</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>Se canceló la escucha de la grabación.</translation>
    </message>
</context>
<context>
    <name>TranscribeWidget</name>
    <message>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with the MuScriptor model, on this PC. The result opens as a new tab, one track per instrument.</source>
        <translation>Convierte una grabación en MIDI con el modelo MuScriptor, en este PC. El resultado se abre como una pestaña nueva, con una pista por instrumento.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC (it was built without ONNX Runtime): transcription is not available.</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC (se compiló sin ONNX Runtime): la transcripción no está disponible.</translation>
    </message>
    <message>
        <source>An audio file - or drop one here</source>
        <translation>Un archivo de audio - o suelta uno aquí</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Examinar...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Grabación:</translation>
    </message>
    <message>
        <source>None installed yet - see &quot;Models...&quot;</source>
        <translation>Ninguno instalado todavía - consulta “Modelos...”</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modelos...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download MuScriptor and the beat tracker, or add the folder of an export of your own</source>
        <translation>Modelos que se ejecutan dentro del editor: descarga MuScriptor y el detector de pulso, o añade la carpeta de una exportación propia</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message>
        <source>No transcription model is installed yet. &lt;a href=&quot;setup&quot;&gt;Set it up for me&lt;/a&gt; downloads what a transcription needs: &quot;MuScriptor medium&quot; (about 600 MB; or the lighter &quot;MuScriptor small&quot;) and, for tempo and bars, &quot;Beat This!&quot; (80 MB). &quot;Models...&quot; shows every model, or adds the folder of an export of your own.</source>
        <translation>Todavía no hay ningún modelo de transcripción instalado. &lt;a href=&quot;setup&quot;&gt;Prepáralo por mí&lt;/a&gt; descarga lo que necesita una transcripción: “MuScriptor medium” (unos 600 MB; o el más ligero “MuScriptor small”) y, para el tempo y los compases, “Beat This!” (80 MB). “Modelos...” muestra todos los modelos o añade la carpeta de una exportación propia.</translation>
    </message>
    <message>
        <source>Tempo and bars</source>
        <translation>Tempo y compases</translation>
    </message>
    <message>
        <source>Detect tempo, bars and time signature</source>
        <translation>Detectar tempo, compases e indicación de compás</translation>
    </message>
    <message>
        <source>A beat tracker listens for the beats: the file gets the song&apos;s tempo (a tempo map when the band speeds up or slows down), a time signature, and bar lines on the downbeats. For that the music is delayed by a part of a bar, and the notes are moved onto the beats by the few milliseconds they lag. Where the downbeats move to another beat of the bar later in the song, one bar gets another length so that the bar lines stay on them - the summary names these bars.</source>
        <translation>Un detector de pulso escucha los pulsos: el archivo recibe el tempo de la canción (un mapa de tempo cuando la banda acelera o frena), una indicación de compás y barras de compás en los tiempos fuertes. Para ello la música se retrasa una parte de un compás y las notas se mueven sobre los pulsos los pocos milisegundos que se adelantan o atrasan. Donde más adelante en la canción los tiempos fuertes pasan a otro pulso del compás, un compás cambia de longitud para que las barras de compás sigan en ellos - el resumen nombra esos compases.</translation>
    </message>
    <message>
        <source>Tempo changes: automatic</source>
        <translation>Cambios de tempo: automático</translation>
    </message>
    <message>
        <source>Follow the performance</source>
        <translation>Seguir la interpretación</translation>
    </message>
    <message>
        <source>One tempo for the song</source>
        <translation>Un solo tempo para la canción</translation>
    </message>
    <message>
        <source>Automatic writes one tempo for a steady song and a tempo map for one that drifts.</source>
        <translation>Automático escribe un solo tempo para una canción estable y un mapa de tempo para una que se desvía.</translation>
    </message>
    <message>
        <source>Time signature: detect</source>
        <translation>Indicación de compás: detectar</translation>
    </message>
    <message>
        <source>%1/4</source>
        <translation>%1/4</translation>
    </message>
    <message>
        <source>Detected from where the downbeats fall. When the bars come out with the wrong length, give the number of quarter beats in a bar here and transcribe again.</source>
        <translation>Se detecta según dónde caen los tiempos fuertes. Si los compases salen con una longitud incorrecta, indica aquí el número de negras de un compás y vuelve a transcribir.</translation>
    </message>
    <message>
        <source>Beat: as tracked</source>
        <translation>Pulso: tal como se detecta</translation>
    </message>
    <message>
        <source>Beat: half as fast</source>
        <translation>Pulso: a la mitad de velocidad</translation>
    </message>
    <message>
        <source>Beat: twice as fast</source>
        <translation>Pulso: al doble de velocidad</translation>
    </message>
    <message>
        <source>A beat tracker can count a song at twice or at half the tempo it is felt in. &quot;Half as fast&quot; takes every other tracked beat as the beat, &quot;twice as fast&quot; puts a beat between every two. The notes stay where they are: the tempo, the beat lines and the bars change. Set it when the tempo in the summary is twice or half the song&apos;s, and transcribe again.</source>
        <translation>Un detector de pulso puede contar una canción al doble o a la mitad del tempo con el que se siente. “A la mitad de velocidad” toma un pulso detectado de cada dos como el pulso, “al doble de velocidad” pone un pulso entre cada dos. Las notas se quedan donde están: cambian el tempo, las líneas de pulso y los compases. Actívalo cuando el tempo del resumen sea el doble o la mitad del de la canción y vuelve a transcribir.</translation>
    </message>
    <message>
        <source>Bar lines: on the downbeats</source>
        <translation>Barras de compás: en los tiempos fuertes</translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) later</source>
        <translation>
            <numerusform>Barras de compás: %n pulso después</numerusform>
            <numerusform>Barras de compás: %n pulsos después</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) earlier</source>
        <translation>
            <numerusform>Barras de compás: %n pulso antes</numerusform>
            <numerusform>Barras de compás: %n pulsos antes</numerusform>
        </translation>
    </message>
    <message>
        <source>The bar lines go where the beat tracker hears the downbeats, through the whole song. When every bar starts on the wrong beat, move the bar lines by whole beats here and transcribe again.</source>
        <translation>Las barras de compás van donde el detector de pulso oye los tiempos fuertes, durante toda la canción. Si todos los compases empiezan en el pulso equivocado, desplaza aquí las barras de compás en pulsos enteros y vuelve a transcribir.</translation>
    </message>
    <message>
        <source>No beat tracker is installed: &quot;Models...&quot; downloads &quot;Beat This!&quot; (80 MB), or adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, beat_this.json).</source>
        <translation>No hay ningún detector de pulso instalado: “Modelos...” descarga “Beat This!” (80 MB) o añade la carpeta de una exportación propia (beat_frontend.onnx, beat_model.onnx, beat_this.json).</translation>
    </message>
    <message>
        <source>The recording&apos;s own time at one tempo</source>
        <translation>El tiempo propio de la grabación con un solo tempo</translation>
    </message>
    <message>
        <source>Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the file. The tempo only decides where the bar lines fall.</source>
        <translation>No se mueve nada: una nota en el segundo 12.34 de la grabación queda en el segundo 12.34 del archivo. El tempo solo decide dónde caen las barras de compás.</translation>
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
        <translation>Ajustar a la cuadrícula</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>off</source>
        <translation>desactivado</translation>
    </message>
    <message>
        <source>Moves note starts and ends towards the subdivision of the beat they sit on (eighths, sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy for editing and notation, less of the performance&apos;s feel.</source>
        <translation>Mueve los inicios y finales de las notas hacia la subdivisión del pulso en la que están (corcheas, semicorcheas, tresillos - medida a partir de las notas): 100 % del todo, 50 % a medias. Ordenado para editar y para la notación, con menos del carácter de la interpretación.</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Precisión</translation>
    </message>
    <message>
        <source>Readings</source>
        <translation>Lecturas</translation>
    </message>
    <message>
        <source>How often the model reads the recording. Every reading cuts the music into its 5 s pieces at other places, so the readings miss and make up different notes - and a note most of them have is far more often right. On the test songs two readings (the first finding the instruments) found clearly more of the notes and far more of the drum hits; three and four free readings gave fewer wrong notes. Each reading takes as long as one transcription.</source>
        <translation>Cuántas veces lee el modelo la grabación. Cada lectura corta la música en sus trozos de 5 s en lugares distintos, así que las lecturas pasan por alto e inventan notas distintas - y una nota que tienen la mayoría es con mucha más frecuencia correcta. En las canciones de prueba, dos lecturas (la primera para encontrar los instrumentos) hallaron claramente más notas y muchos más golpes de batería; tres y cuatro lecturas libres dieron menos notas erróneas. Cada lectura tarda lo mismo que una transcripción.</translation>
    </message>
    <message>
        <source>Keep: automatic</source>
        <translation>Conservar: automático</translation>
    </message>
    <message>
        <source>Keep what any reading heard</source>
        <translation>Conservar lo que oyó cualquier lectura</translation>
    </message>
    <message>
        <source>Keep what two readings heard</source>
        <translation>Conservar lo que oyeron dos lecturas</translation>
    </message>
    <message>
        <source>Keep what three readings heard</source>
        <translation>Conservar lo que oyeron tres lecturas</translation>
    </message>
    <message>
        <source>Keep what all four heard</source>
        <translation>Conservar lo que oyeron las cuatro</translation>
    </message>
    <message>
        <source>Automatic keeps a note that two of three or four readings have (with two readings: that either has) and every drum hit any reading heard - drums are rarely made up and often missed. Fewer readings asked for = more notes, more wrong ones among them; more = fewer notes, nearly all of them right.</source>
        <translation>Automático conserva una nota que tienen dos de tres o cuatro lecturas (con dos lecturas: la que tenga cualquiera) y todos los golpes de batería que oyó alguna lectura - la batería rara vez se inventa y a menudo se pasa por alto. Pedir menos lecturas = más notas, con más erróneas entre ellas; más = menos notas, casi todas correctas.</translation>
    </message>
    <message>
        <source>Unsure notes quieter</source>
        <translation>Notas dudosas más suaves</translation>
    </message>
    <message>
        <source>A note that not every reading had gets a lower velocity: the unsure ones show in the velocity lane and can be picked out there.</source>
        <translation>Una nota que no tuvieron todas las lecturas recibe una velocity más baja: las dudosas se ven en el carril de velocity y se pueden elegir ahí.</translation>
    </message>
    <message>
        <source>First find the instruments</source>
        <translation>Encontrar primero los instrumentos</translation>
    </message>
    <message>
        <source>With two readings or more and &quot;Let the model decide&quot;: the first reading finds out which instruments play (those with at least 2 % of the notes), the others are limited to them. Without it the model spreads notes over instruments that are not there. On the test songs this was the strongest single lever - above all for the drums. Naming the instruments under &quot;Only these&quot; is more accurate still: an instrument the first reading missed cannot come back.</source>
        <translation>Con dos lecturas o más y “Dejar que decida el modelo”: la primera lectura averigua qué instrumentos suenan (los que tienen al menos el 2 % de las notas) y las demás se limitan a ellos. Sin esto, el modelo reparte notas entre instrumentos que no están. En las canciones de prueba fue el factor individual más fuerte - sobre todo para la batería. Nombrar los instrumentos en “Solo estas” es todavía más preciso: un instrumento que la primera lectura pasó por alto no puede volver.</translation>
    </message>
    <message>
        <source>Instruments</source>
        <translation>Instrumentos</translation>
    </message>
    <message>
        <source>Let the model decide</source>
        <translation>Dejar que decida el modelo</translation>
    </message>
    <message>
        <source>Only these:</source>
        <translation>Solo estas:</translation>
    </message>
    <message>
        <source>A hard limit: no other instrument can come out. Naming the instruments that really play helps a lot when the model hears everything as piano.</source>
        <translation>Un límite estricto: ningún otro instrumento puede aparecer. Nombrar los instrumentos que realmente suenan ayuda mucho cuando el modelo oye todo como piano.</translation>
    </message>
    <message>
        <source>Use Found Instruments</source>
        <translation>Usar instrumentos encontrados</translation>
    </message>
    <message>
        <source>After a run in which the model chose the instruments: checks the ones it found under &quot;Only these&quot;. Add what it missed - it often hears wind and string melodies as organ - and transcribe again: a list that names what plays gives the most accurate result.</source>
        <translation>Tras una ejecución en la que el modelo eligió los instrumentos: marca los que encontró en “Solo estas”. Añade lo que se le pasó - a menudo oye melodías de viento y de cuerda como órgano - y vuelve a transcribir: una lista que nombra lo que suena da el resultado más preciso.</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Open Again</source>
        <translation>Abrir de nuevo</translation>
    </message>
    <message>
        <source>Opens the last transcription as a new tab once more</source>
        <translation>Vuelve a abrir la última transcripción como una pestaña nueva</translation>
    </message>
    <message>
        <source>Select Unsure</source>
        <translation>Seleccionar dudosas</translation>
    </message>
    <message>
        <source>Selects the notes of the transcription that not every reading heard (the quieter ones) - to listen to them, check them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;. Needs several readings and &quot;Unsure notes quieter&quot;.</source>
        <translation>Selecciona las notas de la transcripción que no oyeron todas las lecturas (las más suaves) - para escucharlas, comprobarlas en el carril de velocity o preguntar a MidiPilot por “las notas seleccionadas”. Necesita varias lecturas y “Notas dudosas más suaves”.</translation>
    </message>
    <message>
        <source>Check...</source>
        <translation>Comprobar...</translation>
    </message>
    <message>
        <source>Checks the transcription (or, when its tab is closed, the document in front) against the recording: the notes no reading has and the notes several readings heard that are missing - and removes or adds them on request, one undo step. Needs no AI provider.</source>
        <translation>Comprueba la transcripción (o, si su pestaña está cerrada, el documento activo) con la grabación: las notas que ninguna lectura tiene y las notas que oyeron varias lecturas y faltan - y las quita o las añade a petición, en un solo paso de deshacer. No necesita ningún proveedor de IA.</translation>
    </message>
    <message>
        <source>MuScriptor&apos;s weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and Kyutai). Transcribe only recordings you have the rights to. The model hears no dynamics: the velocities say nothing about how loud a note was played.</source>
        <translation>Los pesos de MuScriptor son de uso libre no comercial (CC BY-NC 4.0, Mirelo y Kyutai). Transcribe solo grabaciones de las que tengas los derechos. El modelo no oye la dinámica: las velocities no dicen nada sobre lo fuerte que se tocó una nota.</translation>
    </message>
    <message>
        <source>Checked under &quot;Only these&quot;: %1. Add the instruments that play but are missing - the model often hears wind and string melodies as organ - and transcribe again.</source>
        <translation>Marcados en “Solo estas”: %1. Añade los instrumentos que suenan pero faltan - el modelo a menudo oye melodías de viento y de cuerda como órgano - y vuelve a transcribir.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Esta versión del editor no puede ejecutar modelos en este PC.</translation>
    </message>
    <message>
        <source>Used only when no beat can be found.</source>
        <translation>Se usa solo cuando no se puede encontrar ningún pulso.</translation>
    </message>
    <message>
        <source>The tempo the notes are written at: with the song&apos;s real tempo they sit near the grid.</source>
        <translation>El tempo al que se escriben las notas: con el tempo real de la canción quedan cerca de la cuadrícula.</translation>
    </message>
    <message>
        <source>Check at least one instrument, or let the model decide</source>
        <translation>Marca al menos un instrumento o deja que decida el modelo</translation>
    </message>
    <message>
        <source>Choose a Recording</source>
        <translation>Elegir una grabación</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>graphics card</source>
        <translation>tarjeta gráfica</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>procesador</translation>
    </message>
    <message>
        <source>no clear time signature (give one under &quot;Time signature&quot; if the bars matter)</source>
        <translation>sin indicación de compás clara (indica una en “Indicación de compás” si los compases importan)</translation>
    </message>
    <message>
        <source>%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)</source>
        <translation>%1/4 (probable: coincide el %2 % de los compases - ajústalo a mano si es incorrecto)</translation>
    </message>
    <message>
        <source>%1 BPM, %2.</source>
        <translation>%1 BPM, %2.</translation>
    </message>
    <message>
        <source>Every other tracked beat is counted as a beat (half as fast).</source>
        <translation>Se cuenta como pulso uno de cada dos pulsos detectados (a la mitad de velocidad).</translation>
    </message>
    <message>
        <source>A beat is counted between every two tracked beats (twice as fast).</source>
        <translation>Se cuenta un pulso entre cada dos pulsos detectados (al doble de velocidad).</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so bar lines fall on the downbeats.</source>
        <translation>La música empieza %1 s más tarde que en la grabación, para que las barras de compás caigan en los tiempos fuertes.</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so beat lines fall on the beats.</source>
        <translation>La música empieza %1 s más tarde que en la grabación, para que las líneas de pulso caigan en los pulsos.</translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) later than the tracked downbeats.</source>
        <translation>
            <numerusform>Las barras de compás se colocan %n pulso después de los tiempos fuertes detectados.</numerusform>
            <numerusform>Las barras de compás se colocan %n pulsos después de los tiempos fuertes detectados.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) earlier than the tracked downbeats.</source>
        <translation>
            <numerusform>Las barras de compás se colocan %n pulso antes de los tiempos fuertes detectados.</numerusform>
            <numerusform>Las barras de compás se colocan %n pulsos antes de los tiempos fuertes detectados.</numerusform>
        </translation>
    </message>
    <message>
        <source>Snapped %1 % of the way to 1/%2 of a beat.</source>
        <translation>Ajustado al %1 % del camino hacia 1/%2 de pulso.</translation>
    </message>
    <message>
        <source>Not snapped: the notes sit on no clear subdivision.</source>
        <translation>Sin ajustar: las notas no están en ninguna subdivisión clara.</translation>
    </message>
    <message numerus="yes">
        <source>Snapping put %n note(s) onto the next one of the same key: they are one note in the file.</source>
        <translation>
            <numerusform>Al ajustar, %n nota quedó sobre la siguiente de la misma tecla: son una sola nota en el archivo.</numerusform>
            <numerusform>Al ajustar, %n notas quedaron sobre la siguiente de la misma tecla: son una sola nota en el archivo.</numerusform>
        </translation>
    </message>
    <message>
        <source>The bars are %1/4, as asked.</source>
        <translation>Los compases son de %1/4, como se pidió.</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>programa %1</translation>
    </message>
    <message>
        <source>More instruments than MIDI channels: %1 share the track &quot;%2&quot;, which plays them all with one sound.</source>
        <translation>Hay más instrumentos que canales MIDI: %1 comparten la pista “%2”, que los toca todos con un mismo sonido.</translation>
    </message>
    <message numerus="yes">
        <source>The first reading found %1; the other %n reading(s) were limited to them.</source>
        <translation>
            <numerusform>La primera lectura encontró %1; %n lectura más se limitó a ellos.</numerusform>
            <numerusform>La primera lectura encontró %1; %n lecturas más se limitaron a ellos.</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;Use Found Instruments&quot; checks them under &quot;Only these&quot; - add what is missing and transcribe again for a more accurate result.</source>
        <translation>“Usar instrumentos encontrados” los marca en “Solo estas” - añade lo que falte y vuelve a transcribir para un resultado más preciso.</translation>
    </message>
    <message>
        <source>%1 in all %2</source>
        <translation>%1 en todas las %2</translation>
    </message>
    <message>
        <source>%1 in %2</source>
        <translation>%1 en %2</translation>
    </message>
    <message numerus="yes">
        <source>The %n note(s) not every reading had are quieter - &quot;Select Unsure&quot; picks them out.</source>
        <translation>
            <numerusform>La %n nota que no tuvieron todas las lecturas es más suave - “Seleccionar dudosas” la señala.</numerusform>
            <numerusform>Las %n notas que no tuvieron todas las lecturas son más suaves - “Seleccionar dudosas” las señala.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) were too dense for the model to finish.</source>
        <translation>
            <numerusform>%n pasaje era demasiado denso para que el modelo lo terminara.</numerusform>
            <numerusform>%n pasajes eran demasiado densos para que el modelo los terminara.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) gave the model no usable numbers and have no notes - the audio file may be damaged there.</source>
        <translation>
            <numerusform>%n pasaje no dio al modelo números utilizables y no tiene notas - puede que el archivo de audio esté dañado ahí.</numerusform>
            <numerusform>%n pasajes no dieron al modelo números utilizables y no tienen notas - puede que el archivo de audio esté dañado ahí.</numerusform>
        </translation>
    </message>
    <message>
        <source>Everything came out as piano. If other instruments play, check them under &quot;Only these&quot; and transcribe again.</source>
        <translation>Todo salió como piano. Si suenan otros instrumentos, márcalos en “Solo estas” y vuelve a transcribir.</translation>
    </message>
    <message>
        <source>The transcription is kept: &quot;Open Again&quot; opens it after the session.</source>
        <translation>La transcripción se conserva: “Abrir de nuevo” la abre después de la sesión.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab was closed - &quot;Open Again&quot; opens it once more.</source>
        <translation>La pestaña de la transcripción se cerró - “Abrir de nuevo” la abre otra vez.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab could not be brought to the front.</source>
        <translation>No se pudo traer al frente la pestaña de la transcripción.</translation>
    </message>
    <message numerus="yes">
        <source>The %n unsure note(s) are on hidden channels or tracks - show them to select them.</source>
        <translation>
            <numerusform>La %n nota dudosa está en un canal o una pista oculta - muéstrala para seleccionarla.</numerusform>
            <numerusform>Las %n notas dudosas están en canales o pistas ocultos - muéstralos para seleccionarlas.</numerusform>
        </translation>
    </message>
    <message>
        <source>No note of the transcription is below full velocity (%1) any more.</source>
        <translation>Ya ninguna nota de la transcripción está por debajo de la velocity máxima (%1).</translation>
    </message>
    <message>
        <source>Select unsure notes</source>
        <translation>Seleccionar notas dudosas</translation>
    </message>
    <message numerus="yes">
        <source>%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;.</source>
        <translation>
            <numerusform>%n nota dudosa seleccionada (velocity por debajo de %1) - reprodúcela, mírala en el carril de velocity o pregunta a MidiPilot por “las notas seleccionadas”.</numerusform>
            <numerusform>%n notas dudosas seleccionadas (velocity por debajo de %1) - reprodúcelas, míralas en el carril de velocity o pregunta a MidiPilot por “las notas seleccionadas”.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n more on hidden channels or tracks were left out.</source>
        <translation>
            <numerusform>Se omitió %n más en canales o pistas ocultos.</numerusform>
            <numerusform>Se omitieron %n más en canales o pistas ocultos.</numerusform>
        </translation>
    </message>
    <message>
        <source>Set up Transcribe</source>
        <translation>Configurar Transcribe</translation>
    </message>
    <message>
        <source>&lt;b&gt;Transcribe turns a recording into MIDI - with a model that runs on this PC.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Transcribe convierte una grabación en MIDI - con un modelo que se ejecuta en este PC.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Take the smaller model instead (MuScriptor small) - for an older PC</source>
        <translation>Usar en su lugar el modelo más pequeño (MuScriptor small) - para un PC más antiguo</translation>
    </message>
    <message>
        <source>A third of the size and clearly faster, a little less accurate. The larger one can be added later with &quot;Models...&quot;.</source>
        <translation>Un tercio del tamaño y claramente más rápido, un poco menos preciso. El más grande se puede añadir más tarde con “Modelos...”.</translation>
    </message>
    <message>
        <source>The editor can set it up for you now:&lt;ul&gt;%1&lt;/ul&gt;About %2 MB, downloaded once from Hugging Face. After that, transcribing needs no connection and no recording leaves this PC. Other models can be added or removed at any time with &quot;Models...&quot;.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;More information&lt;/a&gt;</source>
        <translation>El editor puede prepararlo por ti ahora:&lt;ul&gt;%1&lt;/ul&gt;Unos %2 MB, descargados una vez desde Hugging Face. Después, transcribir no necesita conexión y ninguna grabación sale de este PC. Se pueden añadir o quitar otros modelos en cualquier momento con “Modelos...”.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;Más información&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Descargar</translation>
    </message>
    <message>
        <source>Not now</source>
        <translation>Ahora no</translation>
    </message>
    <message>
        <source>Setting up Transcribe</source>
        <translation>Configurando Transcribe</translation>
    </message>
    <message>
        <source>Transcribe is ready: choose a recording - or drop one here - and press Transcribe.</source>
        <translation>Transcribe está listo: elige una grabación - o suelta una aquí - y pulsa Transcribe.</translation>
    </message>
    <message>
        <source>Runs on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>Se ejecuta en: %1. &lt;a href=&quot;settings&quot;&gt;Configuración...&lt;/a&gt;</translation>
    </message>
    <message>
        <source>%1 is not a recording - Transcribe takes audio files (%2).</source>
        <translation>%1 no es una grabación - Transcribe acepta archivos de audio (%2).</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>No se puede leer esta grabación</translation>
    </message>
    <message>
        <source>Not a recording</source>
        <translation>No es una grabación</translation>
    </message>
    <message>
        <source>A transcription is running - this recording is set for the next one.</source>
        <translation>Hay una transcripción en curso - esta grabación queda lista para la siguiente.</translation>
    </message>
    <message>
        <source>Release to set it as the recording, then click Transcribe.</source>
        <translation>Suelta para establecerla como la grabación y luego haz clic en Transcribe.</translation>
    </message>
    <message>
        <source>Drop the recording here</source>
        <translation>Suelta la grabación aquí</translation>
    </message>
    <message numerus="yes">
        <source>Listened to %1 (%n reading(s)) for a comparison.</source>
        <translation>
            <numerusform>Se escuchó %1 (%n lectura) para una comparación.</numerusform>
            <numerusform>Se escuchó %1 (%n lecturas) para una comparación.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on %1 in %2 s (%3 s of audio, %4): %5</source>
        <translation>
            <numerusform>%n nota en %1 en %2 s (%3 s de audio, %4): %5</numerusform>
            <numerusform>%n notas en %1 en %2 s (%3 s de audio, %4): %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n note(s) on %1 in %2 s</comment>
        <translation>
            <numerusform>%n pista</numerusform>
            <numerusform>%n pistas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 BPM on average, %2; the tempo follows the performance (%n change(s)).</source>
        <translation>
            <numerusform>%1 BPM de media, %2; el tempo sigue la interpretación (%n cambio).</numerusform>
            <numerusform>%1 BPM de media, %2; el tempo sigue la interpretación (%n cambios).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard: %2.</source>
        <translation>
            <numerusform>%n lectura combinada, se conserva lo que oyeron al menos %1: %2.</numerusform>
            <numerusform>%n lecturas combinadas, se conserva lo que oyeron al menos %1 de ellas: %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.</source>
        <translation>
            <numerusform>%n lectura combinada, se conserva lo que oyeron al menos %1 (golpes de batería: %2): %3.</numerusform>
            <numerusform>%n lecturas combinadas, se conserva lo que oyeron al menos %1 de ellas (golpes de batería: %2): %3.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - up to %n minute(s)</source>
        <translation>
            <numerusform>%1 - hasta %n minuto</numerusform>
            <numerusform>%1 - hasta %n minutos</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TransposeDialog</name>
    <message>
        <source>Transpose Selection</source>
        <translation>Transponer selección</translation>
    </message>
    <message>
        <source>Number of semitones: </source>
        <translation>Número de semitonos: </translation>
    </message>
    <message>
        <source>up</source>
        <translation>arriba</translation>
    </message>
    <message>
        <source>down</source>
        <translation>abajo</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Aceptar</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Transponer selección</translation>
    </message>
</context>
<context>
    <name>TweakTarget</name>
    <message>
        <source>Tweak</source>
        <comment>undo step: a value changed by the tweak keys</comment>
        <translation>Ajustar</translation>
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
        <translation>Actualización disponible</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Update Available&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;Actualización disponible&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Version %1&lt;/b&gt; is available &amp;nbsp; (current: %2)</source>
        <translation>&lt;b&gt;La versión %1&lt;/b&gt; está disponible &amp;nbsp; (actual: %2)</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading changelog...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Cargando el registro de cambios...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>The app will save your work and restart automatically.</source>
        <translation>La aplicación guardará tu trabajo y se reiniciará automáticamente.</translation>
    </message>
    <message>
        <source>Update Now</source>
        <translation>Actualizar ahora</translation>
    </message>
    <message>
        <source>After Exit</source>
        <translation>Al salir</translation>
    </message>
    <message>
        <source>Download Manual</source>
        <translation>Descargar manual</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>Omitir</translation>
    </message>
    <message>
        <source>&lt;i&gt;No changelog details available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;No hay detalles del registro de cambios para esta versión.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Registro de cambios completo&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Sitio web&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load changelog. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;No se pudo cargar el registro de cambios. Consulta el &lt;a href=&apos;%1&apos;&gt;sitio web&lt;/a&gt; para más detalles.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>UsageGraph</name>
    <message>
        <source>not available</source>
        <translation>no disponible</translation>
    </message>
</context>
<context>
    <name>VariantPickDialog</name>
    <message>
        <source>Pick a Variant</source>
        <translation>Elegir variante</translation>
    </message>
    <message>
        <source>Variant</source>
        <translation>Variante</translation>
    </message>
    <message>
        <source>Score</source>
        <extracomment>column header: the rating the editor gave a variant (a number, not sheet music)</extracomment>
        <translation>Puntuación</translation>
    </message>
    <message>
        <source>Notes</source>
        <translation>Notas</translation>
    </message>
    <message>
        <source>Pick</source>
        <extracomment>column header (a noun): who recommends the variant - the score, the language model or both</extracomment>
        <translation>Recomendación</translation>
    </message>
    <message>
        <source>What the score says</source>
        <translation>Lo que dice la puntuación</translation>
    </message>
    <message>
        <source>The variants in the score&apos;s order (the ones that fill the range first). The selected one is in the document for listening, exactly as it would be used. Double-click plays it.</source>
        <translation>Las variantes en el orden de la puntuación (primero las que llenan el rango). La variante seleccionada está en el documento para escucharla, tal como se usaría. Doble clic la reproduce.</translation>
    </message>
    <message>
        <source>Play Alone</source>
        <translation>Reproducir solo</translation>
    </message>
    <message>
        <source>Plays only the range with the selected variant. Space plays again (as the last Play) or stops.</source>
        <translation>Reproduce solo el rango con la variante seleccionada. Espacio vuelve a reproducir (como la última reproducción) o detiene.</translation>
    </message>
    <message>
        <source>Play in Context</source>
        <translation>Reproducir en contexto</translation>
    </message>
    <message>
        <source>Plays bars of the piece before the range, the range, and - where the piece goes on - bars after it: to hear whether the transitions fit.</source>
        <translation>Reproduce compases de la pieza antes del rango, el rango y - donde la pieza continúa - compases después: para oír si las transiciones encajan.</translation>
    </message>
    <message>
        <source>1 bar</source>
        <translation>1 compás</translation>
    </message>
    <message>
        <source>2 bars</source>
        <translation>2 compases</translation>
    </message>
    <message>
        <source>4 bars</source>
        <translation>4 compases</translation>
    </message>
    <message>
        <source>8 bars</source>
        <translation>8 compases</translation>
    </message>
    <message>
        <source>From the start</source>
        <translation>Desde el principio</translation>
    </message>
    <message>
        <source>How much of the piece around the range &quot;Play in Context&quot; plays</source>
        <translation>Cuánto de la pieza alrededor del rango reproduce “Reproducir en contexto”</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Detener</translation>
    </message>
    <message>
        <source>Play a variant when it is selected (compare them with the arrow keys)</source>
        <translation>Reproducir una variante al seleccionarla (compáralas con las teclas de flecha)</translation>
    </message>
    <message>
        <source>Use This Variant</source>
        <translation>Usar esta variante</translation>
    </message>
    <message>
        <source>Generate Again</source>
        <translation>Generar de nuevo</translation>
    </message>
    <message>
        <source>New variants for the same range</source>
        <translation>Variantes nuevas para el mismo rango</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Cerrar</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting; the panel that asked opens it again.</source>
        <translation>Oculta esta ventana - las variantes siguen esperando; el panel que las pidió la vuelve a abrir.</translation>
    </message>
    <message>
        <source>No variant is in the document right now - one that is only there for listening is not saved with it. Select or play a variant to put it in again.</source>
        <translation>Ahora no hay ninguna variante en el documento - una que solo está para escucharla no se guarda con él. Selecciona o reproduce una variante para ponerla de nuevo.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Waiting for the next variants...&lt;/b&gt;</source>
        <translation>&lt;b&gt;Esperando las siguientes variantes...&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;No variants wait for a pick.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Ninguna variante espera una elección.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>The language model suggests v%1: %2</source>
        <translation>El modelo de lenguaje sugiere v%1: %2</translation>
    </message>
    <message>
        <source>score</source>
        <translation>puntuación</translation>
    </message>
    <message>
        <source>language model</source>
        <translation>modelo de lenguaje</translation>
    </message>
    <message>
        <source>Keeps the selected variant.</source>
        <translation>Conserva la variante seleccionada.</translation>
    </message>
    <message>
        <source>none</source>
        <translation>ninguno</translation>
    </message>
    <message>
        <source>Known once it was put into the document</source>
        <translation>Se conoce una vez puesta en el documento</translation>
    </message>
    <message>
        <source>Nothing of it fits the range</source>
        <translation>Nada de ella encaja en el rango</translation>
    </message>
    <message>
        <source>Notes it places in the range</source>
        <translation>Notas que coloca en el rango</translation>
    </message>
    <message>
        <source>v%1 has nothing that fits the range - pick another one.</source>
        <translation>v%1 no tiene nada que encaje en el rango - elige otra.</translation>
    </message>
    <message>
        <source>v%1 plays in context - Space or Stop ends it.</source>
        <translation>v%1 se reproduce en contexto - Espacio o Detener lo termina.</translation>
    </message>
    <message>
        <source>v%1 plays - Space or Stop ends it.</source>
        <translation>v%1 se reproduce - Espacio o Detener lo termina.</translation>
    </message>
    <message>
        <source>New variants are being generated...</source>
        <translation>Se están generando variantes nuevas...</translation>
    </message>
    <message numerus="yes">
        <source>v%1 is in the document for listening: %n note(s). &quot;Use This Variant&quot; keeps it.</source>
        <translation>
            <numerusform>v%1 está en el documento para escucharla: %n nota. “Usar esta variante” la conserva.</numerusform>
            <numerusform>v%1 está en el documento para escucharla: %n notas. “Usar esta variante” la conserva.</numerusform>
        </translation>
    </message>
    <message>
        <source>score + language model</source>
        <translation>puntuación + modelo de lenguaje</translation>
    </message>
</context>
<context>
    <name>VariantPicker</name>
    <message>
        <source>Not available here.</source>
        <translation>No disponible aquí.</translation>
    </message>
</context>
<context>
    <name>VariantPreview</name>
    <message>
        <source>Nothing to play.</source>
        <translation>Nada que reproducir.</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>Se cerró la pestaña de la canción.</translation>
    </message>
    <message>
        <source>No MIDI output - choose one in the Settings (MIDI I/O).</source>
        <translation>Sin salida MIDI - elige una en la Configuración (Entrada/salida MIDI).</translation>
    </message>
    <message>
        <source>The song&apos;s tab could not be brought to the front.</source>
        <translation>No se pudo traer al frente la pestaña de la canción.</translation>
    </message>
    <message>
        <source>The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen to the variants.</source>
        <translation>La emulación de SID está activada (botón C64): Reproducir toca la melodía original. Desactívala para escuchar las variantes.</translation>
    </message>
    <message>
        <source>The comparison&apos;s sync lock plays the left document: unlock it, or show the song on the left.</source>
        <translation>El bloqueo de sincronización de la comparación reproduce el documento de la izquierda: desbloquéalo o muestra la canción a la izquierda.</translation>
    </message>
    <message>
        <source>Playback did not start - is a MIDI output chosen (Settings &gt; MIDI I/O)?</source>
        <translation>La reproducción no se inició - ¿hay una salida MIDI elegida (Configuración &gt; Entrada/salida MIDI)?</translation>
    </message>
    <message>
        <source>The variant could not be read.</source>
        <translation>No se pudo leer la variante.</translation>
    </message>
</context>
<context>
    <name>WanConnectionTest</name>
    <message>
        <source>Test exceeded the overall %1 s budget.</source>
        <translation>La prueba superó el presupuesto total de %1 s.</translation>
    </message>
    <message>
        <source>Probing rendezvous /health…</source>
        <translation>Sondeando /health del rendezvous…</translation>
    </message>
    <message>
        <source>Rendezvous /health failed: %1</source>
        <translation>Error en /health del rendezvous: %1</translation>
    </message>
    <message>
        <source>Posting session to rendezvous…</source>
        <translation>Publicando la sesión en el rendezvous…</translation>
    </message>
    <message>
        <source>Code %1 received — peer verifying…</source>
        <translation>Código %1 recibido — el participante está verificando…</translation>
    </message>
    <message>
        <source>Generating answer for joiner…</source>
        <translation>Generando la respuesta para quien se une…</translation>
    </message>
    <message>
        <source>ICE + DTLS handshake in progress…</source>
        <translation>Handshake de ICE + DTLS en curso…</translation>
    </message>
    <message>
        <source>Peer generating offer…</source>
        <translation>El participante está generando la oferta…</translation>
    </message>
    <message>
        <source>Connection up — measuring latency…</source>
        <translation>Conexión establecida — midiendo la latencia…</translation>
    </message>
    <message>
        <source>Starting host transport…</source>
        <translation>Iniciando el transporte del anfitrión…</translation>
    </message>
    <message>
        <source>Test cancelled.</source>
        <translation>Prueba cancelada.</translation>
    </message>
    <message>
        <source>timeout</source>
        <translation>tiempo de espera agotado</translation>
    </message>
    <message>
        <source>rendezvous (health)</source>
        <translation>rendezvous (health)</translation>
    </message>
    <message>
        <source>rendezvous (host %1)</source>
        <translation>rendezvous (anfitrión %1)</translation>
    </message>
    <message>
        <source>rendezvous (peer %1)</source>
        <translation>rendezvous (participante %1)</translation>
    </message>
    <message>
        <source>transport (host)</source>
        <translation>transporte (anfitrión)</translation>
    </message>
    <message>
        <source>transport (peer)</source>
        <translation>transporte (participante)</translation>
    </message>
    <message>
        <source>aborted</source>
        <translation>interrumpido</translation>
    </message>
</context>
<context>
    <name>WebRtcJoinDialog</name>
    <message>
        <source>Join WAN Live Session</source>
        <translation>Unirse a la sesión en vivo por WAN</translation>
    </message>
    <message>
        <source>Enter the 4-character code your peer shared with you. The connection runs directly between your machines once the rendezvous matches you up — your edits don&apos;t pass through any server.</source>
        <translation>Introduce el código de 4 caracteres que compartió contigo tu participante. La conexión funciona directamente entre vuestros equipos una vez que el rendezvous os empareja — tus ediciones no pasan por ningún servidor.</translation>
    </message>
    <message>
        <source>Session code:</source>
        <translation>Código de sesión:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Conectar</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>El código debe tener exactamente 4 caracteres.</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Buscando el código %1…</translation>
    </message>
    <message>
        <source>remote peer</source>
        <translation>participante remoto</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Conectado con %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message numerus="yes">
        <source>⚠ Could not connect within %n second(s). Double-check the code, or have your peer click Start again to mint a fresh one.</source>
        <translation>
            <numerusform>⚠ No se pudo conectar en %n segundo. Comprueba el código o pide a tu participante que pulse Iniciar de nuevo para generar uno nuevo.</numerusform>
            <numerusform>⚠ No se pudo conectar en %n segundos. Comprueba el código o pide a tu participante que pulse Iniciar de nuevo para generar uno nuevo.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>WebRtcStartDialog</name>
    <message>
        <source>WAN Live Session</source>
        <translation>Sesión en vivo por WAN</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a WAN Live Session.&lt;/b&gt;&lt;br&gt;Send the code to one peer over chat or voice. They paste it into &lt;i&gt;Join WAN Live Session…&lt;/i&gt; and you&apos;re connected — edits flow directly between your machines, no server in the middle.</source>
        <translation>&lt;b&gt;Estás alojando una sesión en vivo por WAN.&lt;/b&gt;&lt;br&gt;Envía el código a un participante por chat o por voz. Esa persona lo pega en &lt;i&gt;Unirse a la sesión en vivo por WAN…&lt;/i&gt; y quedáis conectados — las ediciones fluyen directamente entre vuestros equipos, sin ningún servidor en medio.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Copiar código</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Copia solo el código de 4 caracteres en el portapapeles.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Copiar invitación</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Copia un mensaje de invitación amistoso que puedes pegar en Discord / chat / correo.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peer&lt;/b&gt;</source>
        <translation>&lt;b&gt;Participante conectado&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Detener sesión</translation>
    </message>
    <message>
        <source>Contacting rendezvous…</source>
        <translation>Contactando con el rendezvous…</translation>
    </message>
    <message>
        <source>Share this code with your peer — waiting for them to join…</source>
        <translation>Comparte este código con tu participante — esperando a que se una…</translation>
    </message>
    <message>
        <source>(waiting for peer…)</source>
        <translation>(esperando al participante…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Código %1 copiado en el portapapeles.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI live session.

In MidiEditor: Collab → Join WAN Live Session…
Code: %1

(Code expires in 5 minutes.)</source>
        <translation>Únete a mi sesión en vivo de MidiEditor AI.

En MidiEditor: Colaboración → Unirse a la sesión en vivo por WAN…
Código: %1

(El código caduca en 5 minutos.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Invitación copiada — pégala en Discord, en el chat o en un correo.</translation>
    </message>
</context>
<context>
    <name>WebhookClient</name>
    <message>
        <source>Webhook URL is not a valid http(s) URL.</source>
        <translation>La URL del webhook no es una URL http(s) válida.</translation>
    </message>
    <message>
        <source>Posted to Discord webhook (HTTP %1).</source>
        <translation>Publicado en el webhook de Discord (HTTP %1).</translation>
    </message>
    <message>
        <source>Discord webhook returned HTTP %1.</source>
        <translation>El webhook de Discord devolvió HTTP %1.</translation>
    </message>
    <message>
        <source>Webhook error: %1 returned HTTP %2.</source>
        <translation>Error de webhook: %1 devolvió HTTP %2.</translation>
    </message>
    <message>
        <source>Webhook error: could not reach %1 (network error %2).</source>
        <translation>Error de webhook: no se pudo contactar con %1 (error de red %2).</translation>
    </message>
</context>
<context>
    <name>WelcomeBackDialog</name>
    <message>
        <source>Welcome back</source>
        <translation>Bienvenido de nuevo</translation>
    </message>
    <message>
        <source>&lt;b&gt;Welcome back to the session hosted by %1.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Bienvenido de nuevo a la sesión alojada por %1.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No host-side changes to apply.</source>
        <translation>No hay cambios del anfitrión que aplicar.</translation>
    </message>
    <message>
        <source>OK, got it</source>
        <translation>OK, entendido</translation>
    </message>
    <message numerus="yes">
        <source>Applied &lt;b&gt;%n change(s)&lt;/b&gt; from the host into your file.</source>
        <translation>
            <numerusform>Se aplicó &lt;b&gt;%n cambio&lt;/b&gt; del anfitrión a tu archivo.</numerusform>
            <numerusform>Se aplicaron &lt;b&gt;%n cambios&lt;/b&gt; del anfitrión a tu archivo.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;span style=&apos;color:#c66;&apos;&gt;The host turned down %n of your commit(s).&lt;/span&gt; Your pre-merge state has been saved to the same folder so you can recover any rejected work manually:</source>
        <translation>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;El anfitrión rechazó %n commit tuyo.&lt;/span&gt; Tu estado previo a la fusión se guardó en la misma carpeta para que puedas recuperar manualmente el trabajo rechazado:</numerusform>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;El anfitrión rechazó %n de tus commits.&lt;/span&gt; Tu estado previo a la fusión se guardó en la misma carpeta para que puedas recuperar manualmente el trabajo rechazado:</numerusform>
        </translation>
    </message>
</context>
</TS>
