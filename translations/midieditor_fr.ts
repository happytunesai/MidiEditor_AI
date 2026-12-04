<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr" sourcelanguage="en">
<context>
    <name>AboutDialog</name>
    <message>
        <source>About</source>
        <translation>À propos</translation>
    </message>
    <message>
        <source>Version: %1 (%2-Bit)</source>
        <extracomment>%1 = version number, %2 = 32 or 64</extracomment>
        <translation>Version&#xa0;: %1 (%2 bits)</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>MIT License - runs the models on this PC, downloaded on demand with its LICENSE.txt and ThirdPartyNotices.txt</source>
        <translation>Licence MIT - exécute les modèles sur ce PC, téléchargés à la demande avec ses fichiers LICENSE.txt et ThirdPartyNotices.txt</translation>
    </message>
    <message>
        <source>Models</source>
        <comment>About dialog: heading</comment>
        <translation>Modèles</translation>
    </message>
    <message>
        <source>The models for MidiCreator, Song Plan and Transcribe are downloaded on demand and are licensed by their authors. The Native models window (Models...) shows each model&apos;s license; its Hugging Face page button opens the model&apos;s page.</source>
        <translation>Les modèles de MidiCreator, Song Plan et Transcribe sont téléchargés à la demande et sont placés sous la licence choisie par leurs auteurs. La fenêtre Modèles natifs (Modèles...) affiche la licence de chaque modèle&#xa0;; son bouton de page Hugging Face ouvre la page du modèle.</translation>
    </message>
    <message>
        <source>AI-powered fork by %1</source>
        <translation>Fork propulsé par l&apos;IA, par %1</translation>
    </message>
    <message>
        <source>the models converted for the editor and its ONNX Runtime</source>
        <translation>les modèles convertis pour l&apos;éditeur et son ONNX Runtime</translation>
    </message>
    <message>
        <source>Based on MidiEditor by %1</source>
        <translation>Basé sur MidiEditor de %1</translation>
    </message>
    <message>
        <source>Original MidiEditor by</source>
        <comment>About dialog heading: the author&apos;s name follows</comment>
        <translation>MidiEditor original par</translation>
    </message>
    <message>
        <source>Website: %1</source>
        <translation>Site web&#xa0;: %1</translation>
    </message>
    <message>
        <source>Fork Heritage</source>
        <comment>About dialog heading: the projects this one comes from</comment>
        <translation>Origine du fork</translation>
    </message>
    <message>
        <source>Contributors</source>
        <comment>About dialog: heading</comment>
        <translation>Contributeurs</translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>About dialog: heading</comment>
        <translation>Crédits</translation>
    </message>
    <message>
        <source>3D icons by %1</source>
        <translation>Icônes 3D par %1</translation>
    </message>
    <message>
        <source>Flat icons designed by %1</source>
        <translation>Icônes plates conçues par %1</translation>
    </message>
    <message>
        <source>Metronome sound by %1</source>
        <translation>Son du métronome par %1</translation>
    </message>
    <message>
        <source>Third party Libraries</source>
        <comment>About dialog: heading</comment>
        <translation>Bibliothèques tierces</translation>
    </message>
</context>
<context>
    <name>AdditionalMidiSettingsWidget</name>
    <message>
        <source>Additional Midi Settings</source>
        <translation>Paramètres MIDI supplémentaires</translation>
    </message>
    <message>
        <source>Default ticks per quarter note:</source>
        <translation>Ticks par noire par défaut&#xa0;:</translation>
    </message>
    <message>
        <source>Note: There aren&apos;t many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files.</source>
        <translation>Remarque&#xa0;: il y a peu de raisons de modifier cette valeur. Les fichiers MIDI ont une résolution qui définit combien de ticks tiennent dans une noire. Valeur élevée = plus de précision. Une valeur plus faible peut être nécessaire pour la compatibilité. N&apos;affecte que les nouveaux fichiers.</translation>
    </message>
    <message>
        <source>Manually stop notes</source>
        <translation>Arrêter les notes manuellement</translation>
    </message>
    <message>
        <source>Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly).</source>
        <translation>Remarque&#xa0;: l&apos;option ci-dessus ne devrait pas être activée en général. Elle n&apos;est nécessaire que si le bouton Stop n&apos;arrête pas la lecture comme prévu (p. ex. lorsque certaines notes ne sont pas arrêtées correctement).</translation>
    </message>
    <message>
        <source>Smooth playback scrolling</source>
        <translation>Défilement fluide pendant la lecture</translation>
    </message>
    <message>
        <source>Modern grid snap (snap to the nearest grid line)</source>
        <translation>Aimantation moderne à la grille (à la ligne de grille la plus proche)</translation>
    </message>
    <message>
        <source>With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line).</source>
        <translation>Avec Magnétisme activé&#xa0;: le mode moderne aimante fermement les notes à la ligne de grille la plus proche (comme dans un DAW), y compris lors du dessin de nouvelles notes. Désactivez-le pour le comportement hérité (attraction magnétique seulement près d&apos;une ligne de grille).</translation>
    </message>
    <message>
        <source>Metronome loudness:</source>
        <translation>Volume du métronome&#xa0;:</translation>
    </message>
    <message>
        <source>Start command:</source>
        <translation>Commande de démarrage&#xa0;:</translation>
    </message>
    <message>
        <source>The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below.</source>
        <translation>La commande de démarrage permet de lancer des composants logiciels supplémentaires (p. ex. des synthétiseurs MIDI) à chaque démarrage de MidiEditor. Vous pouvez voir la sortie du logiciel ou du script lancé dans le champ ci-dessous.</translation>
    </message>
</context>
<context>
    <name>AgentRunner</name>
    <message>
        <source>Model does not support tool calling — pick a different model in Settings → AI, or switch to Simple mode for this request. (Provider response: %1)</source>
        <translation>Le modèle ne prend pas en charge les appels d&apos;outils — choisissez un autre modèle dans Paramètres → IA, ou passez en mode simple pour cette requête. (Réponse du fournisseur&#xa0;: %1)</translation>
    </message>
    <message>
        <source>Agent stopped because the model repeated the same write tool call without making progress. Try again with a shorter request or a different model.</source>
        <translation>Agent arrêté&#xa0;: le modèle a répété le même appel d&apos;outil d&apos;écriture sans progresser. Réessayez avec une requête plus courte ou un autre modèle.</translation>
    </message>
    <message>
        <source>Agent stopped: setup steps were applied but the model did not produce musical notes after repeated attempts. Try a different model (Claude, Gemini, GPT-5.4) or refine the prompt.</source>
        <translation>Agent arrêté&#xa0;: les étapes de préparation ont été appliquées, mais le modèle n&apos;a produit aucune note de musique après plusieurs tentatives. Essayez un autre modèle (Claude, Gemini, GPT-5.4) ou précisez le prompt.</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (après %n nouvelle tentative)</numerusform>
            <numerusform>%1 (après %n nouvelles tentatives)</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent is already running.</source>
        <translation>L&apos;agent est déjà en cours d&apos;exécution.</translation>
    </message>
    <message>
        <source>Agent cancelled by user.</source>
        <translation>Agent annulé par l&apos;utilisateur.</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step of the Agent Steps pane, %2 = the title of the tab the step works in</extracomment>
        <translation>%1 [dans %2]</translation>
    </message>
    <message>
        <source>%1 (dry run)</source>
        <extracomment>a step label of a tool call that only reports what it would change</extracomment>
        <translation>%1 (simulation)</translation>
    </message>
    <message>
        <source>New track</source>
        <translation>Nouvelle piste</translation>
    </message>
    <message>
        <source>New track — %1</source>
        <translation>Nouvelle piste — %1</translation>
    </message>
    <message>
        <source>Write — bars %1-%2 (pick a variant in the window)</source>
        <translation>Écriture — mesures %1-%2 (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Write: %1 — bars %2-%3 (pick a variant in the window)</source>
        <translation>Écriture&#xa0;: %1 — mesures %2-%3 (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Write — from bar %1 (pick a variant in the window)</source>
        <translation>Écriture — à partir de la mesure %1 (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Write: %1 — from bar %2 (pick a variant in the window)</source>
        <translation>Écriture&#xa0;: %1 — à partir de la mesure %2 (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Write (pick a variant in the window)</source>
        <translation>Écriture (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Write: %1 (pick a variant in the window)</source>
        <translation>Écriture&#xa0;: %1 (choisissez une variante dans la fenêtre)</translation>
    </message>
    <message>
        <source>Create track</source>
        <translation>Créer une piste</translation>
    </message>
    <message>
        <source>Create track — %1</source>
        <translation>Créer une piste — %1</translation>
    </message>
    <message numerus="yes">
        <source>Insert events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Insérer des événements — Piste %1 (%n événement)</numerusform>
            <numerusform>Insérer des événements — Piste %1 (%n événements)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Replace events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>Remplacer des événements — Piste %1 (%n événement)</numerusform>
            <numerusform>Remplacer des événements — Piste %1 (%n événements)</numerusform>
        </translation>
    </message>
    <message>
        <source>Delete events — Track %1</source>
        <translation>Supprimer des événements — Piste %1</translation>
    </message>
    <message numerus="yes">
        <source>Delete selected events — %n by index</source>
        <translation>
            <numerusform>Supprimer les événements sélectionnés — %n par index</numerusform>
            <numerusform>Supprimer les événements sélectionnés — %n par index</numerusform>
        </translation>
    </message>
    <message>
        <source>Rename track — Track %1 → %2</source>
        <translation>Renommer la piste — Piste %1 → %2</translation>
    </message>
    <message>
        <source>Set channel — Track %1 → Ch %2</source>
        <translation>Définir le canal — Piste %1 → Can %2</translation>
    </message>
    <message>
        <source>Remove track — Track %1</source>
        <translation>Supprimer la piste — Piste %1</translation>
    </message>
    <message>
        <source>Read selection</source>
        <translation>Consulter la sélection</translation>
    </message>
    <message>
        <source>Set tempo — %1 µs/quarter</source>
        <translation>Définir le tempo — %1 µs/noire</translation>
    </message>
    <message>
        <source>Set tempo — %1 BPM</source>
        <translation>Définir le tempo — %1 BPM</translation>
    </message>
    <message>
        <source>Set tempo</source>
        <translation>Définir le tempo</translation>
    </message>
    <message>
        <source>Read timing map</source>
        <translation>Consulter la carte temporelle</translation>
    </message>
    <message>
        <source>Set time signature — %1/%2</source>
        <translation>Définir la signature rythmique — %1/%2</translation>
    </message>
    <message>
        <source>Set time signature</source>
        <translation>Définir la signature rythmique</translation>
    </message>
    <message>
        <source>Move events — Track %1 → Track %2</source>
        <translation>Déplacer des événements — Piste %1 → Piste %2</translation>
    </message>
    <message>
        <source>Search manual</source>
        <translation>Rechercher dans le manuel</translation>
    </message>
    <message>
        <source>Search manual — &quot;%1&quot;</source>
        <translation>Rechercher dans le manuel — «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <source>Read manual — %1</source>
        <translation>Consulter le manuel — %1</translation>
    </message>
    <message>
        <source>Read MidiCreator guide — %1</source>
        <translation>Consulter le guide de MidiCreator — %1</translation>
    </message>
    <message>
        <source>Transpose %1 st + fold to C3-C6</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transposer de %1 dt + replier sur C3-C6</translation>
    </message>
    <message>
        <source>Transpose %1 st</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>Transposer de %1 dt</translation>
    </message>
    <message>
        <source>Split chords — Track %1 → voice tracks</source>
        <translation>Séparer les accords — Piste %1 → pistes de voix</translation>
    </message>
    <message>
        <source>Copy notes — Track %1 → Track %2</source>
        <translation>Copier les notes — Piste %1 → Piste %2</translation>
    </message>
    <message>
        <source>Convert tempo — %1 → %2 BPM</source>
        <translation>Convertir le tempo — %1 → %2 BPM</translation>
    </message>
    <message>
        <source>Convert tempo — to %1 BPM</source>
        <translation>Convertir le tempo — vers %1 BPM</translation>
    </message>
    <message>
        <source>Convert tempo</source>
        <translation>Convertir le tempo</translation>
    </message>
    <message>
        <source>Thin tempo map</source>
        <translation>Alléger la carte des tempos</translation>
    </message>
    <message>
        <source>Query events — Track %1</source>
        <translation>Interroger les événements — Piste %1</translation>
    </message>
    <message>
        <source>Get track info</source>
        <translation>Obtenir les infos de piste</translation>
    </message>
    <message>
        <source>Get editor state</source>
        <translation>Obtenir l&apos;état de l&apos;éditeur</translation>
    </message>
    <message>
        <source>List open documents</source>
        <translation>Lister les documents ouverts</translation>
    </message>
    <message>
        <source>Read document overview — #%1</source>
        <translation>Consulter l&apos;aperçu du document — #%1</translation>
    </message>
    <message numerus="yes">
        <source>Import %n track(s) — from document #%1</source>
        <translation>
            <numerusform>Importer %n piste — du document #%1</numerusform>
            <numerusform>Importer %n pistes — du document #%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Import tracks — from document #%1</source>
        <translation>Importer des pistes — du document #%1</translation>
    </message>
    <message>
        <source>Save document</source>
        <translation>Enregistrer le document</translation>
    </message>
    <message>
        <source>Save as new file</source>
        <translation>Enregistrer sous un nouveau fichier</translation>
    </message>
    <message>
        <source>Save as — %1</source>
        <translation>Enregistrer sous — %1</translation>
    </message>
    <message>
        <source>New document</source>
        <translation>Nouveau document</translation>
    </message>
    <message>
        <source>Open document</source>
        <translation>Ouvrir un document</translation>
    </message>
    <message>
        <source>Open document — %1</source>
        <translation>Ouvrir un document — %1</translation>
    </message>
    <message>
        <source>Close document — #%1</source>
        <translation>Fermer le document — #%1</translation>
    </message>
    <message>
        <source>⇄ SWITCH DOCUMENT → #%1</source>
        <extracomment>written in capitals on purpose - it stands out among the other steps</extracomment>
        <translation>⇄ CHANGER DE DOCUMENT → #%1</translation>
    </message>
    <message>
        <source>Validate FFXIV constraints</source>
        <translation>Valider les contraintes FFXIV</translation>
    </message>
    <message>
        <source>Delete colliding notes (FFXIV)</source>
        <translation>Supprimer les notes en collision (FFXIV)</translation>
    </message>
    <message>
        <source>Setup channel pattern &amp; guitar switches</source>
        <translation>Configurer le motif de canaux et les changements de guitare</translation>
    </message>
    <message>
        <source>Convert GM drums — Track %1</source>
        <translation>Convertir la batterie GM — Piste %1</translation>
    </message>
</context>
<context>
    <name>AiClient</name>
    <message>
        <source>No API key configured. Please set your API key in Settings.</source>
        <translation>Aucune clé d&apos;API configurée. Saisissez votre clé d&apos;API dans Paramètres.</translation>
    </message>
    <message>
        <source>A request is already in progress.</source>
        <translation>Une requête est déjà en cours.</translation>
    </message>
    <message>
        <source>No API key configured.</source>
        <translation>Aucune clé d&apos;API configurée.</translation>
    </message>
    <message>
        <source>Connection test timed out. The server did not answer in time - with a local model this can simply mean it is still loading.</source>
        <translation>Le test de connexion a dépassé le délai. Le serveur n&apos;a pas répondu à temps - avec un modèle local, cela peut simplement signifier qu&apos;il est encore en cours de chargement.</translation>
    </message>
    <message>
        <source>Request timed out. The prompt may be too complex for this model, or the provider is slow. Try a simpler prompt or a different model.</source>
        <translation>Délai de la requête dépassé. Le prompt est peut-être trop complexe pour ce modèle, ou le fournisseur est lent. Essayez un prompt plus simple ou un autre modèle.</translation>
    </message>
    <message>
        <source>Invalid API key. Please check your key in Settings.</source>
        <translation>Clé d&apos;API non valide. Vérifiez votre clé dans Paramètres.</translation>
    </message>
    <message>
        <source>You exceeded your current quota, please check your plan and billing details.</source>
        <translation>Vous avez dépassé votre quota actuel, vérifiez votre abonnement et vos informations de facturation.</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Please wait a moment and try again - if it keeps happening, check your provider quota or switch model.</source>
        <translation>Limite de débit atteinte pour %1. Patientez un instant puis réessayez - si cela persiste, vérifiez le quota de votre fournisseur ou changez de modèle.</translation>
    </message>
    <message>
        <source>The model produced a tool call that %1 could not parse - usually because one call tried to write too much and ran out of context. Ask for a smaller step (one track, a few bars at a time), or give the model a larger context window. Server said: %2</source>
        <translation>Le modèle a produit un appel d&apos;outil que %1 n&apos;a pas pu analyser - généralement parce qu&apos;un seul appel essayait d&apos;écrire trop de données et a manqué de contexte. Demandez une étape plus petite (une piste, quelques mesures à la fois) ou donnez au modèle une fenêtre de contexte plus grande. Réponse du serveur&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.</source>
        <translation>%1 est occupé ou temporairement indisponible (HTTP %2). Réessayez dans un instant.</translation>
    </message>
    <message>
        <source>Can&apos;t reach the Ollama server at %1. Is Ollama installed and running? Start it (run &quot;ollama serve&quot; or launch the Ollama app), then try again. See the manual for local-AI setup.</source>
        <translation>Impossible de joindre le serveur Ollama à %1. Ollama est-il installé et en cours d&apos;exécution&#xa0;? Lancez-le (exécutez «&#xa0;ollama serve&#xa0;» ou ouvrez l&apos;application Ollama), puis réessayez. Consultez le manuel pour la configuration de l&apos;IA locale.</translation>
    </message>
    <message>
        <source>Unable to connect to the API. Please check your internet connection.</source>
        <translation>Impossible de se connecter à l&apos;API. Vérifiez votre connexion Internet.</translation>
    </message>
    <message>
        <source>Network hiccup talking to %1. Please try again.</source>
        <translation>Problème réseau lors de la communication avec %1. Réessayez.</translation>
    </message>
    <message>
        <source>API error (HTTP %1): %2</source>
        <translation>Erreur d&apos;API (HTTP %1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Rate limited - retrying in %1 s (%2/%3)...</source>
        <translation>Limite de débit atteinte - nouvelle tentative dans %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Service busy - retrying in %1 s (%2/%3)...</source>
        <translation>Service occupé - nouvelle tentative dans %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Try again in about %2 s - this is your provider account&apos;s limit, not a bug. Check your quota or switch model if it persists.</source>
        <translation>Limite de débit atteinte pour %1. Réessayez dans environ %2 s - il s&apos;agit de la limite du compte chez votre fournisseur, pas d&apos;un bug. Vérifiez votre quota ou changez de modèle si cela persiste.</translation>
    </message>
    <message>
        <source>Invalid response from API.</source>
        <translation>Réponse non valide de l&apos;API.</translation>
    </message>
    <message>
        <source>Connection successful! Model: %1</source>
        <translation>Connexion réussie&#xa0;! Modèle&#xa0;: %1</translation>
    </message>
    <message>
        <source>Claude ended without output (stop_reason=%1) - the model returned no text and no tool call.</source>
        <translation>Claude s&apos;est arrêté sans produire de sortie (stop_reason=%1) - le modèle n&apos;a renvoyé ni texte ni appel d&apos;outil.</translation>
    </message>
    <message>
        <source>Empty response from API.</source>
        <translation>Réponse vide de l&apos;API.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). Try a simpler request, reduce the number of tracks/measures, or increase the token limit in Settings.</source>
        <translation>Réponse tronquée (limite de tokens de sortie atteinte). Essayez une requête plus simple, réduisez le nombre de pistes ou de mesures, ou augmentez la limite de tokens dans Paramètres.</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). This request may be too complex for Simple mode. Switch to Agent mode for large compositions.</source>
        <translation>Réponse tronquée (limite de tokens de sortie atteinte). Cette requête est peut-être trop complexe pour le mode simple. Passez en mode agent pour les grandes compositions.</translation>
    </message>
    <message>
        <source>Request timed out - no more data arrived from the server. With a local model the answer may simply need longer than the current limit; with a remote provider the connection dropped.</source>
        <translation>Délai dépassé - plus aucune donnée n&apos;est arrivée du serveur. Avec un modèle local, la réponse peut simplement demander plus de temps que la limite actuelle&#xa0;; avec un fournisseur distant, la connexion a été coupée.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection changed to the ChatGPT plan meanwhile. Please send the request again.</source>
        <translation>Échec du streaming (%1) et la connexion IA est passée entre-temps à l&apos;abonnement ChatGPT. Renvoyez la requête.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection settings changed meanwhile. Please send the request again.</source>
        <translation>Échec du streaming (%1) et les paramètres de connexion IA ont changé entre-temps. Renvoyez la requête.</translation>
    </message>
    <message>
        <source>Streaming failed (%1) — retrying without streaming…</source>
        <translation>Échec du streaming (%1) — nouvelle tentative sans streaming…</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2 %3</source>
        <translation>Erreur de streaming (HTTP %1)&#xa0;: %2 %3</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2</source>
        <translation>Erreur de streaming (HTTP %1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Gemini streaming error (HTTP %1): %2
%3</source>
        <translation>Erreur de streaming Gemini (HTTP %1)&#xa0;: %2
%3</translation>
    </message>
    <message>
        <source>The answer reached the output token limit before it was complete. Ask for less at once, raise or switch off the token limit in Settings, or use Agent mode for large compositions.</source>
        <translation>La réponse a atteint la limite de tokens de sortie avant d&apos;être complète. Demandez moins de choses à la fois, relevez ou désactivez la limite de tokens dans Paramètres, ou utilisez le mode agent pour les grandes compositions.</translation>
    </message>
    <message>
        <source>Streaming error: %1</source>
        <translation>Erreur de streaming&#xa0;: %1</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.</source>
        <translation>Claude s&apos;est arrêté en cours de réponse (%1, HTTP %2)&#xa0;: %3 Réessayez.</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1): %2</source>
        <translation>Claude s&apos;est arrêté en cours de réponse (%1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>No model selected for the ChatGPT plan. Pick one of your plan&apos;s models in Settings &gt; MidiPilot AI.</source>
        <translation>Aucun modèle sélectionné pour l&apos;abonnement ChatGPT. Choisissez l&apos;un des modèles de votre abonnement dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Please check your internet connection.</source>
        <translation>Impossible de joindre le service de connexion ChatGPT. Vérifiez votre connexion Internet.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1). The request was not sent on.</source>
        <translation>L&apos;API de l&apos;abonnement ChatGPT a répondu par une redirection inattendue (HTTP %1). La requête n&apos;a pas été transmise.</translation>
    </message>
    <message>
        <source>Unable to connect to the ChatGPT plan API. Please check your internet connection.</source>
        <translation>Impossible de se connecter à l&apos;API de l&apos;abonnement ChatGPT. Vérifiez votre connexion Internet.</translation>
    </message>
    <message>
        <source>Network error talking to the ChatGPT plan API: %1</source>
        <translation>Erreur réseau lors de la communication avec l&apos;API de l&apos;abonnement ChatGPT&#xa0;: %1</translation>
    </message>
    <message>
        <source>The model stopped its answer (content filter).</source>
        <translation>Le modèle a interrompu sa réponse (filtre de contenu).</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended incomplete (%1).</source>
        <translation>La réponse de l&apos;abonnement ChatGPT s&apos;est terminée de façon incomplète (%1).</translation>
    </message>
    <message>
        <source>no reason given</source>
        <translation>aucune raison donnée</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended without output - the model returned no text and no tool call.</source>
        <translation>La réponse de l&apos;abonnement ChatGPT s&apos;est terminée sans sortie - le modèle n&apos;a renvoyé ni texte ni appel d&apos;outil.</translation>
    </message>
    <message>
        <source>ChatGPT plan busy - retrying in %1 s (%2/%3)...</source>
        <translation>Abonnement ChatGPT occupé - nouvelle tentative dans %1 s (%2/%3)...</translation>
    </message>
    <message>
        <source>Signed out of ChatGPT - the test was stopped.</source>
        <translation>Déconnecté de ChatGPT - le test a été arrêté.</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Use &quot;Continue with ChatGPT&quot; first.</source>
        <translation>Non connecté avec ChatGPT. Utilisez d&apos;abord «&#xa0;Continuer avec ChatGPT&#xa0;».</translation>
    </message>
    <message>
        <source>Signed in, but plan usage was not granted for MidiEditor AI. Grant access in the account card.</source>
        <translation>Connecté, mais l&apos;utilisation de l&apos;abonnement n&apos;a pas été accordée à MidiEditor AI. Autorisez l&apos;accès dans la carte du compte.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Votre connexion à ChatGPT a expiré. Reconnectez-vous.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>Impossible de joindre le service de connexion ChatGPT.</translation>
    </message>
    <message>
        <source>Connection test timed out.</source>
        <translation>Le test de connexion a dépassé le délai.</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1).</source>
        <translation>L&apos;API de l&apos;abonnement ChatGPT a répondu par une redirection inattendue (HTTP %1).</translation>
    </message>
    <message>
        <source>Unable to reach the ChatGPT plan API: %1</source>
        <translation>Impossible de joindre l&apos;API de l&apos;abonnement ChatGPT&#xa0;: %1</translation>
    </message>
    <message>
        <source>Signed in, but your plan lists no models for MidiEditor AI.</source>
        <translation>Connecté, mais votre abonnement ne liste aucun modèle pour MidiEditor AI.</translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>Connecté - %n modèle disponible avec votre abonnement.</numerusform>
            <numerusform>Connecté - %n modèles disponibles avec votre abonnement.</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - non connecté. Connectez-vous avec ChatGPT dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - plan usage was not granted for this sign-in. Grant access in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - l&apos;utilisation de l&apos;abonnement n&apos;a pas été accordée pour cette connexion. Autorisez l&apos;accès dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - votre connexion a expiré. Reconnectez-vous dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - the request was stopped because you signed out of ChatGPT.</source>
        <translation>Abonnement ChatGPT - la requête a été arrêtée car vous vous êtes déconnecté de ChatGPT.</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (Gemini produced an invalid function call — try a different model or simpler prompt)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1) (Gemini a produit un appel de fonction non valide — essayez un autre modèle ou un prompt plus simple)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (response cut off — increase max tokens or reduce request size)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1) (réponse coupée — augmentez le nombre maximal de tokens ou réduisez la taille de la requête)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1) (bloqué par le filtre de sécurité de Gemini)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (model spent its budget on hidden thinking — try disabling thinking or lowering reasoning effort)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1) (le modèle a épuisé son budget en réflexion cachée — essayez de désactiver la réflexion ou de réduire l&apos;effort de raisonnement)</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (the model returned no text and no tool call — try rephrasing the prompt)</source>
        <translation>Gemini s&apos;est arrêté sans sortie (finishReason=%1) (le modèle n&apos;a renvoyé ni texte ni appel d&apos;outil — essayez de reformuler le prompt)</translation>
    </message>
    <message>
        <source>Your Hugging Face credits are used up (HTTP 402). Wait until the next month&apos;s free credits arrive, or add credits at %1</source>
        <translation>Vos crédits Hugging Face sont épuisés (HTTP 402). Attendez l&apos;arrivée des crédits gratuits du mois prochain ou ajoutez des crédits sur %1</translation>
    </message>
    <message>
        <source>Hugging Face refused the access token (HTTP 403). It needs the permission &quot;Make calls to Inference Providers&quot;. Edit the token at %1 and try again.</source>
        <translation>Hugging Face a refusé le jeton d&apos;accès (HTTP 403). Il lui faut l&apos;autorisation « Make calls to Inference Providers ». Modifiez le jeton sur %1 et réessayez.</translation>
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
        <translation>Configurations de point de terminaison nommées&#xa0;: fournisseur, URL de base, clé d&apos;API et modèle.
La sélection d&apos;une configuration remplit les champs ci-dessous - rien n&apos;est enregistré
tant que vous n&apos;avez pas appuyé sur OK. Modifier un champ ensuite revient à (Aucun profil).
À ne pas confondre avec les Profils de prompt, qui associent des prompts
système à des modèles.</translation>
    </message>
    <message>
        <source>Save as…</source>
        <translation>Enregistrer sous…</translation>
    </message>
    <message>
        <source>Store the current provider, base URL, API key and model under a name.
This is also how a profile is edited: the name of the profile on
screen is pre-filled - keep it to update that profile (you are
asked first), or type a new one to save a copy or rename it.</source>
        <translation>Enregistre le fournisseur, l&apos;URL de base, la clé d&apos;API et le modèle actuels sous un nom.
C&apos;est aussi ainsi qu&apos;on modifie un profil&#xa0;: le nom du profil affiché
est prérempli - conservez-le pour mettre à jour ce profil (une confirmation
vous est demandée) ou saisissez-en un nouveau pour enregistrer une copie ou le renommer.</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Delete the selected provider profile. The fields keep their values.</source>
        <translation>Supprime le profil de fournisseur sélectionné. Les champs conservent leurs valeurs.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider profile
appears as its own entry - picking one fills base URL, API key and
model from that profile, exactly like picking it in the row above.
The plain &quot;Custom&quot; entry is the unsaved, ad-hoc endpoint.</source>
        <translation>Où vont les requêtes. Sous le séparateur, chaque profil de fournisseur enregistré
apparaît comme une entrée distincte - en choisir une remplit l&apos;URL de base, la clé d&apos;API et le
modèle à partir de ce profil, exactement comme dans la ligne ci-dessus.
L&apos;entrée simple «&#xa0;Personnalisé&#xa0;» est le point de terminaison ad hoc non enregistré.</translation>
    </message>
    <message>
        <source>Use:</source>
        <extracomment>label before the choice how OpenAI is paid for: &quot;ChatGPT plan&quot; or &quot;API key&quot;</extracomment>
        <translation>Utiliser&#xa0;:</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Abonnement ChatGPT</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>Clé d&apos;API</translation>
    </message>
    <message>
        <source>Sign in with your ChatGPT account. Eligible usage counts toward your
ChatGPT plan instead of being billed to an API key.</source>
        <translation>Connectez-vous avec votre compte ChatGPT. L&apos;utilisation éligible est décomptée de votre
abonnement ChatGPT au lieu d&apos;être facturée à une clé d&apos;API.</translation>
    </message>
    <message>
        <source>Use your OpenAI API key. Requests are billed to your OpenAI API account.</source>
        <translation>Utilise votre clé d&apos;API OpenAI. Les requêtes sont facturées à votre compte d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>Not available on this system: signing in with ChatGPT needs a
system signature check that this platform does not provide.</source>
        <translation>Indisponible sur ce système&#xa0;: la connexion avec ChatGPT nécessite une
vérification de signature du système que cette plateforme ne fournit pas.</translation>
    </message>
    <message>
        <source>Account:</source>
        <translation>Compte&#xa0;:</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Actualiser la liste des modèles depuis le fournisseur</translation>
    </message>
    <message>
        <source>Streaming OK</source>
        <translation>Streaming OK</translation>
    </message>
    <message>
        <source>Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request.</source>
        <translation>Efface le blocage temporaire du streaming pour le modèle sélectionné et réessaie le streaming en direct à la requête suivante.</translation>
    </message>
    <message>
        <source>Manage favourites…</source>
        <translation>Gérer les favoris…</translation>
    </message>
    <message>
        <source>Pick the models that should appear in the dropdowns.
Image / audio / video / embedding models are filtered out automatically.</source>
        <translation>Choisissez les modèles qui doivent apparaître dans les listes déroulantes.
Les modèles d&apos;image, d&apos;audio, de vidéo et d&apos;embedding sont filtrés automatiquement.</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Profils de prompt…</translation>
    </message>
    <message>
        <source>Bind a custom system prompt to specific models.
Useful when one model needs different rules than others
(e.g. the shipped &apos;GPT-5.5 Decisive&apos; built-in).</source>
        <translation>Associe un prompt système personnalisé à des modèles précis.
Utile lorsqu&apos;un modèle demande d&apos;autres règles que les autres
(p. ex. le profil intégré «&#xa0;GPT-5.5 Decisive&#xa0;» fourni).</translation>
    </message>
    <message>
        <source>Automatic (the model&apos;s maximum)</source>
        <translation>Automatique (le maximum du modèle)</translation>
    </message>
    <message>
        <source>The most tokens one answer may use - thinking counts toward it.
Automatic lets the model use its full output capacity (recommended).
A step caps the cost of a single answer; a step above what the selected
model can write is lowered to the model&apos;s maximum.
Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic.</source>
        <translation>Le nombre maximal de tokens qu&apos;une réponse peut utiliser - la réflexion en fait partie.
Automatique laisse le modèle utiliser toute sa capacité de sortie (recommandé).
Un palier plafonne le coût d&apos;une seule réponse&#xa0;; un palier supérieur à ce que le modèle
sélectionné peut écrire est ramené au maximum du modèle.
Le mode agent avec les modèles OpenAI GPT-5 et GPT-6 fonctionne toujours en Automatique.</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Échec de l&apos;actualisation&#xa0;: %1</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Une connexion ChatGPT ne peut pas être enregistrée comme profil de fournisseur.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT first (Continue with ChatGPT above).</source>
        <translation>Connectez-vous d&apos;abord avec ChatGPT (Continuer avec ChatGPT ci-dessus).</translation>
    </message>
    <message>
        <source>Already loading your plan&apos;s models...</source>
        <translation>Chargement des modèles de votre abonnement déjà en cours...</translation>
    </message>
    <message>
        <source>Checking your ChatGPT sign-in (loads the model list, uses no plan usage)...</source>
        <translation>Vérification de votre connexion ChatGPT (charge la liste des modèles, n&apos;utilise pas l&apos;abonnement)...</translation>
    </message>
    <message>
        <source>Loading your plan&apos;s models…</source>
        <translation>Chargement des modèles de votre abonnement…</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Votre connexion à ChatGPT a expiré. Reconnectez-vous.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>Impossible de joindre le service de connexion ChatGPT.</translation>
    </message>
    <message>
        <source>ChatGPT plan: %1</source>
        <translation>Abonnement ChatGPT&#xa0;: %1</translation>
    </message>
    <message>
        <source>ChatGPT plan check failed: %1</source>
        <translation>Échec de la vérification de l&apos;abonnement ChatGPT&#xa0;: %1</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.</source>
        <translation>Le streaming en direct a échoué pour ce modèle en modes simple et agent pendant cette session. Sélectionnez-le et cliquez sur Forcer le streaming pour réessayer.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.</source>
        <translation>Le streaming en direct a échoué en mode simple pendant cette session. Le mode agent diffuse toujours. Sélectionnez-le et cliquez sur Forcer le streaming pour réessayer le mode simple.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.</source>
        <translation>Le streaming en direct a échoué en mode agent pendant cette session. Le mode simple diffuse toujours. Sélectionnez-le et cliquez sur Forcer le streaming pour réessayer le mode agent.</translation>
    </message>
    <message>
        <source>(click refresh to load your plan&apos;s models)</source>
        <translation>(cliquez sur actualiser pour charger les modèles de votre abonnement)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(connectez-vous pour charger les modèles de votre abonnement)</translation>
    </message>
    <message>
        <source>Force Streaming (Simple + Agent blocked)</source>
        <translation>Forcer le streaming (modes simple + agent bloqués)</translation>
    </message>
    <message>
        <source>Streaming was disabled for this model in both Simple and Agent mode this session.</source>
        <translation>Le streaming a été désactivé pour ce modèle en modes simple et agent pendant cette session.</translation>
    </message>
    <message>
        <source>Force Streaming (Simple Mode blocked)</source>
        <translation>Forcer le streaming (mode simple bloqué)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Simple Mode this session. Agent Mode still streams.</source>
        <translation>Le streaming a été désactivé pour le mode simple pendant cette session. Le mode agent diffuse toujours.</translation>
    </message>
    <message>
        <source>Force Streaming (Agent Mode blocked)</source>
        <translation>Forcer le streaming (mode agent bloqué)</translation>
    </message>
    <message>
        <source>Streaming was disabled for Agent Mode this session. Simple Mode still streams.</source>
        <translation>Le streaming a été désactivé pour le mode agent pendant cette session. Le mode simple diffuse toujours.</translation>
    </message>
    <message>
        <source>Not used with the ChatGPT plan</source>
        <translation>Non utilisé avec l&apos;abonnement ChatGPT</translation>
    </message>
    <message>
        <source>This model: up to %1 - used instead</source>
        <translation>Ce modèle&#xa0;: jusqu&apos;à %1 - utilisé à la place</translation>
    </message>
    <message>
        <source>This model: up to %1</source>
        <translation>Ce modèle&#xa0;: jusqu&apos;à %1</translation>
    </message>
    <message>
        <source>Models: enter a base URL, then click 🔄 to fetch them</source>
        <translation>Modèles&#xa0;: saisissez une URL de base, puis cliquez sur 🔄 pour les récupérer</translation>
    </message>
    <message>
        <source>Models: sign in, then click 🔄 to load your plan&apos;s models</source>
        <translation>Modèles&#xa0;: connectez-vous, puis cliquez sur 🔄 pour charger les modèles de votre abonnement</translation>
    </message>
    <message>
        <source>Models: built-in list (click 🔄 to fetch from provider)</source>
        <translation>Modèles&#xa0;: liste intégrée (cliquez sur 🔄 pour la récupérer auprès du fournisseur)</translation>
    </message>
    <message>
        <source>today</source>
        <translation>aujourd&apos;hui</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>hier</translation>
    </message>
    <message>
        <source>Enter the endpoint&apos;s base URL first.</source>
        <translation>Saisissez d&apos;abord l&apos;URL de base du point de terminaison.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Récupération des modèles depuis %1…</translation>
    </message>
    <message>
        <source>(not used with the ChatGPT plan)</source>
        <translation>(non utilisé avec l&apos;abonnement ChatGPT)</translation>
    </message>
    <message>
        <source>(not required for Ollama)</source>
        <translation>(non requis pour Ollama)</translation>
    </message>
    <message>
        <source>(not required for a local endpoint)</source>
        <translation>(non requis pour un point de terminaison local)</translation>
    </message>
    <message>
        <source>(No profile)</source>
        <translation>(Aucun profil)</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>Modèles MIDI</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile&apos;s token - chosen on the %1 page.</source>
        <translation>Les modèles MIDI (MidiCreator, Song Plan) s&apos;exécutent sur les Spaces avec le token de ce profil - choisi sur la page %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this profile&apos;s token: choose it on the %1 page.</source>
        <translation>Les modèles MIDI (MidiCreator, Song Plan) peuvent s&apos;exécuter sur les Spaces avec le token de ce profil&#xa0;: choisissez-le sur la page %1.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; loaded into the fields.</source>
        <translation>Profil de fournisseur «&#xa0;%1&#xa0;» chargé dans les champs.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Enregistrer le profil de fournisseur</translation>
    </message>
    <message>
        <source>Save or update provider profile</source>
        <translation>Enregistrer ou mettre à jour le profil de fournisseur</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model).
Keep the name to update that profile, or type a new one to save a copy:</source>
        <translation>Nom de ce point de terminaison (fournisseur, URL de base, clé d&apos;API et modèle).
Conservez le nom pour mettre à jour ce profil, ou saisissez-en un nouveau pour enregistrer une copie&#xa0;:</translation>
    </message>
    <message>
        <source>Please enter a name for the profile.</source>
        <translation>Saisissez un nom pour le profil.</translation>
    </message>
    <message>
        <source>Update provider profile</source>
        <translation>Mettre à jour le profil de fournisseur</translation>
    </message>
    <message>
        <source>Update the provider profile &quot;%1&quot;?

Its provider, base URL, API key and model are replaced by what the fields show now.</source>
        <translation>Mettre à jour le profil de fournisseur «&#xa0;%1&#xa0;»&#xa0;?

Son fournisseur, son URL de base, sa clé d&apos;API et son modèle sont remplacés par ce que les champs affichent actuellement.</translation>
    </message>
    <message>
        <source>Could not store the profile.</source>
        <translation>Impossible d&apos;enregistrer le profil.</translation>
    </message>
    <message>
        <source>Rename provider profile</source>
        <translation>Renommer le profil de fournisseur</translation>
    </message>
    <message>
        <source>&quot;%1&quot; was saved, and the profile &quot;%2&quot; still describes the same endpoint.

Delete &quot;%2&quot; as well, so &quot;%1&quot; simply replaces it? Answer No to keep both.</source>
        <translation>«&#xa0;%1&#xa0;» a été enregistré, et le profil «&#xa0;%2&#xa0;» décrit toujours le même point de terminaison.

Supprimer aussi «&#xa0;%2&#xa0;», pour que «&#xa0;%1&#xa0;» le remplace simplement&#xa0;? Répondez Non pour conserver les deux.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; saved.</source>
        <translation>Profil de fournisseur «&#xa0;%1&#xa0;» enregistré.</translation>
    </message>
    <message>
        <source>Delete provider profile</source>
        <translation>Supprimer le profil de fournisseur</translation>
    </message>
    <message>
        <source>Delete the provider profile &quot;%1&quot;? The fields keep their current values.</source>
        <translation>Supprimer le profil de fournisseur «&#xa0;%1&#xa0;»&#xa0;? Les champs conservent leurs valeurs actuelles.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; deleted.</source>
        <translation>Profil de fournisseur «&#xa0;%1&#xa0;» supprimé.</translation>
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
            <numerusform>Connecté - %n modèle disponible avec votre abonnement.</numerusform>
            <numerusform>Connecté - %n modèles disponibles avec votre abonnement.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>il y a %n jour</numerusform>
            <numerusform>il y a %n jours</numerusform>
        </translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1 — refresh recommended</source>
        <translation>Modèles de votre abonnement ChatGPT, mis à jour %1 — actualisation recommandée</translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1</source>
        <translation>Modèles de votre abonnement ChatGPT, mis à jour %1</translation>
    </message>
    <message>
        <source>Models updated %1 — refresh recommended</source>
        <translation>Modèles mis à jour %1 — actualisation recommandée</translation>
    </message>
    <message>
        <source>Models updated %1</source>
        <translation>Modèles mis à jour %1</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Plan usage is not granted yet - use &quot;Grant access&quot; above.</source>
        <translation>L&apos;utilisation de l&apos;abonnement n&apos;est pas encore accordée - utilisez «&#xa0;Autoriser l&apos;accès&#xa0;» ci-dessus.</translation>
    </message>
    <message>
        <source>The selected model &quot;%1&quot; is not on your plan&apos;s list.</source>
        <translation>Le modèle sélectionné «&#xa0;%1&#xa0;» ne figure pas dans la liste de votre abonnement.</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Simple+Agent)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Simple)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agent)</translation>
    </message>
    <message>
        <source>Ollama (local)</source>
        <translation>Ollama (local)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personnalisé</translation>
    </message>
    <message>
        <source>Provider profile:</source>
        <translation>Profil de fournisseur&#xa0;:</translation>
    </message>
    <message>
        <source>Provider:</source>
        <translation>Fournisseur&#xa0;:</translation>
    </message>
    <message>
        <source>Base URL:</source>
        <translation>URL de base&#xa0;:</translation>
    </message>
    <message>
        <source>API Key:</source>
        <translation>Clé d&apos;API&#xa0;:</translation>
    </message>
    <message>
        <source>Show</source>
        <extracomment>button: show the API key in plain text</extracomment>
        <translation>Afficher</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message>
        <source>Token Limit:</source>
        <translation>Limite de tokens&#xa0;:</translation>
    </message>
    <message>
        <source>Thinking:</source>
        <translation>Réflexion&#xa0;:</translation>
    </message>
    <message>
        <source>Enable reasoning (for o-series and GPT-5.x models)</source>
        <translation>Activer le raisonnement (pour les modèles de la série o et GPT-5.x)</translation>
    </message>
    <message>
        <source>Reasoning Effort:</source>
        <translation>Effort de raisonnement&#xa0;:</translation>
    </message>
    <message>
        <source>None (no reasoning, fastest)</source>
        <translation>Aucun (sans raisonnement, le plus rapide)</translation>
    </message>
    <message>
        <source>Low (fast, less thorough)</source>
        <translation>Faible (rapide, moins approfondi)</translation>
    </message>
    <message>
        <source>Medium (balanced)</source>
        <translation>Moyen (équilibré)</translation>
    </message>
    <message>
        <source>High (thorough, slower)</source>
        <translation>Élevé (approfondi, plus lent)</translation>
    </message>
    <message>
        <source>Extra High (most thorough)</source>
        <translation>Très élevé (le plus approfondi)</translation>
    </message>
    <message>
        <source>Max (GPT-6 Astra, Claude; other models use Extra High)</source>
        <translation>Max (GPT-6 Astra, Claude&#xa0;; les autres modèles utilisent Très élevé)</translation>
    </message>
    <message>
        <source>Live Streaming:</source>
        <translation>Streaming en direct&#xa0;:</translation>
    </message>
    <message>
        <source>Context Range:</source>
        <translation>Plage de contexte&#xa0;:</translation>
    </message>
    <message>
        <source>FFXIV Mode:</source>
        <translation>Mode FFXIV&#xa0;:</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode</source>
        <translation>Activer le mode Performance de barde FFXIV</translation>
    </message>
    <message>
        <source>System Prompts:</source>
        <translation>Prompts système&#xa0;:</translation>
    </message>
    <message>
        <source>Edit System Prompts...</source>
        <translation>Modifier les prompts système...</translation>
    </message>
    <message>
        <source>Open the system prompt editor to customize AI behavior</source>
        <translation>Ouvre l&apos;éditeur de prompts système pour personnaliser le comportement de l&apos;IA</translation>
    </message>
    <message>
        <source>Agent Max Steps:</source>
        <translation>Étapes max. de l&apos;agent&#xa0;:</translation>
    </message>
    <message>
        <source>Limit steps per request</source>
        <translation>Limiter les étapes par requête</translation>
    </message>
    <message>
        <source>AI saves your file:</source>
        <translation>L&apos;IA enregistre votre fichier&#xa0;:</translation>
    </message>
    <message>
        <source>Ask each time</source>
        <translation>Demander à chaque fois</translation>
    </message>
    <message>
        <source>Always save a copy</source>
        <translation>Toujours enregistrer une copie</translation>
    </message>
    <message>
        <source>Always overwrite</source>
        <translation>Toujours écraser</translation>
    </message>
    <message>
        <source>No extra context</source>
        <translation>Aucun contexte supplémentaire</translation>
    </message>
    <message>
        <source>&lt;b&gt;MCP Server&lt;/b&gt;</source>
        <translation>&lt;b&gt;Serveur MCP&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Enable:</source>
        <translation>Activer&#xa0;:</translation>
    </message>
    <message>
        <source>Start MCP server on launch</source>
        <translation>Démarrer le serveur MCP au lancement</translation>
    </message>
    <message>
        <source>Port:</source>
        <translation>Port&#xa0;:</translation>
    </message>
    <message>
        <source>TCP port for the MCP server (localhost only).</source>
        <translation>Port TCP du serveur MCP (localhost uniquement).</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Arrêté</translation>
    </message>
    <message>
        <source>Auth Token:</source>
        <translation>Token d&apos;authentification&#xa0;:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Générer</translation>
    </message>
    <message>
        <source>Client Config:</source>
        <translation>Configuration du client&#xa0;:</translation>
    </message>
    <message>
        <source>Copy MCP Config to Clipboard</source>
        <translation>Copier la configuration MCP dans le presse-papiers</translation>
    </message>
    <message>
        <source>Copied!</source>
        <translation>Copié&#xa0;!</translation>
    </message>
    <message>
        <source>Test Connection</source>
        <translation>Tester la connexion</translation>
    </message>
    <message>
        <source>Please enter an API key first.</source>
        <translation>Saisissez d&apos;abord une clé d&apos;API.</translation>
    </message>
    <message>
        <source>Testing connection...</source>
        <translation>Test de la connexion...</translation>
    </message>
    <message>
        <source>Hide</source>
        <extracomment>button: hide the API key again</extracomment>
        <translation>Masquer</translation>
    </message>
    <message>
        <source>MidiPilot AI</source>
        <translation>MidiPilot AI</translation>
    </message>
    <message>
        <source>Configure the AI API connection for MidiPilot. Select your provider, enter an API key (if required), and choose a model.</source>
        <translation>Configurez la connexion à l&apos;API d&apos;IA pour MidiPilot. Choisissez votre fournisseur, saisissez une clé d&apos;API (si nécessaire) et choisissez un modèle.</translation>
    </message>
    <message>
        <source>Stream agent responses live (text + tool-call arguments)</source>
        <translation>Diffuser en direct les réponses de l&apos;agent</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot streams the AI&apos;s response token-by-token instead of waiting for the full reply. Recommended; turn off only if your network is flaky or your provider&apos;s SSE implementation is buggy.
The ChatGPT plan always streams - OpenAI requires it for plan requests - whatever this setting says.</source>
        <translation>Si cette option est activée, MidiPilot diffuse la réponse de l&apos;IA token par token au lieu d&apos;attendre la réponse complète. Recommandé&#xa0;; désactivez-la seulement si votre réseau est instable ou si l&apos;implémentation SSE de votre fournisseur est boguée.
L&apos;abonnement ChatGPT diffuse toujours - OpenAI l&apos;exige pour les requêtes d&apos;abonnement - quel que soit ce paramètre.</translation>
    </message>
    <message numerus="yes">
        <source> measure(s)</source>
        <comment>spin box suffix</comment>
        <extracomment>spin box suffix after the number of measures (with its leading space)</extracomment>
        <translation>
            <numerusform> mesure</numerusform>
            <numerusform> mesures</numerusform>
        </translation>
    </message>
    <message>
        <source>Off (no surrounding context)</source>
        <translation>Désactivé (aucun contexte environnant)</translation>
    </message>
    <message>
        <source>Number of measures before and after the cursor to include as context.
Higher values give the AI more musical context but cost more tokens.
Set to 0 to disable surrounding context.</source>
        <translation>Nombre de mesures avant et après le curseur à inclure comme contexte.
Des valeurs plus élevées donnent plus de contexte musical à l&apos;IA mais coûtent plus de tokens.
Mettez 0 pour désactiver le contexte environnant.</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:
- All notes in C3-C6 (MIDI 48-84), player auto-transposes
- Monophonic per track (one note at a time)
- Track names must match valid instrument names
- Drums are separate tonal tracks (no GM drum kit)
- Each track needs its own channel with program_change at tick 0</source>
        <translation>Lorsque cette option est activée, MidiPilot limite la sortie aux règles de la Performance de barde FFXIV&#xa0;:
- Toutes les notes dans C3-C6 (MIDI 48-84), le lecteur transpose automatiquement
- Monophonique par piste (une note à la fois)
- Les noms de piste doivent correspondre à des noms d&apos;instruments valides
- Les percussions sont des pistes tonales séparées (pas de kit de batterie GM)
- Chaque piste a besoin de son propre canal avec un program_change au tick 0</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>system prompts: customised</comment>
        <translation>Personnalisé</translation>
    </message>
    <message>
        <source>Default</source>
        <comment>system prompts: the built-in ones</comment>
        <translation>Par défaut</translation>
    </message>
    <message>
        <source>Off: the Agent keeps working until the task is done - Stop in the panel
ends a run at any time. On: at the number set, the Agent asks whether
to continue.</source>
        <translation>Désactivé&#xa0;: l&apos;agent travaille jusqu&apos;à la fin de la tâche - Stop dans le panneau
arrête une exécution à tout moment. Activé&#xa0;: au nombre défini, l&apos;agent demande s&apos;il
faut continuer.</translation>
    </message>
    <message>
        <source>Steps (rounds of tool calls) per request before the Agent asks whether
to continue (1-999).</source>
        <translation>Étapes (tours d&apos;appels d&apos;outils) par requête avant que l&apos;agent demande s&apos;il
faut continuer (1-999).</translation>
    </message>
    <message>
        <source>When MidiPilot or an MCP client saves a document you opened from a MIDI file:
- Ask each time: the AI asks you whether to overwrite the file or save a copy
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); your answer counts for that tab.
- Always save a copy: the file stays untouched, the tab continues on the copy.
- Always overwrite: the file itself is saved, like Ctrl+S.
Other files are never overwritten by the AI.</source>
        <extracomment>the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)</extracomment>
        <translation>Quand MidiPilot ou un client MCP enregistre un document que vous avez ouvert depuis un fichier MIDI&#xa0;:
- Demander à chaque fois&#xa0;: l&apos;IA vous demande s&apos;il faut écraser le fichier ou enregistrer une copie
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid)&#xa0;; votre réponse vaut pour cet onglet.
- Toujours enregistrer une copie&#xa0;: le fichier reste intact, l&apos;onglet continue sur la copie.
- Toujours écraser&#xa0;: le fichier lui-même est enregistré, comme avec Ctrl+S.
Les autres fichiers ne sont jamais écrasés par l&apos;IA.</translation>
    </message>
    <message numerus="yes">
        <source>±%n measure(s) around cursor</source>
        <translation>
            <numerusform>±%n mesure autour du curseur</numerusform>
            <numerusform>±%n mesures autour du curseur</numerusform>
        </translation>
    </message>
    <message>
        <source>When enabled, MidiEditor exposes its MIDI editing tools via the
Model Context Protocol (MCP). Any MCP-compatible AI client
(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect
and use the tools to edit MIDI files.</source>
        <translation>Si cette option est activée, MidiEditor expose ses outils d&apos;édition MIDI via le
Model Context Protocol (MCP). Tout client d&apos;IA compatible MCP
(Claude Desktop, VS Code Copilot, Cursor, etc.) peut se connecter
et utiliser les outils pour modifier des fichiers MIDI.</translation>
    </message>
    <message>
        <source>(optional - leave empty for no auth)</source>
        <translation>(facultatif - laisser vide pour aucune authentification)</translation>
    </message>
    <message>
        <source>Optional Bearer token for authentication.
If set, MCP clients must include it in the Authorization header.</source>
        <translation>Token Bearer facultatif pour l&apos;authentification.
S&apos;il est défini, les clients MCP doivent l&apos;inclure dans l&apos;en-tête Authorization.</translation>
    </message>
    <message>
        <source>Copies the JSON config snippet that MCP clients need.
Paste it into your client&apos;s MCP configuration file.</source>
        <translation>Copie l&apos;extrait de configuration JSON dont les clients MCP ont besoin.
Collez-le dans le fichier de configuration MCP de votre client.</translation>
    </message>
    <message>
        <source>Running on port %1</source>
        <translation>En cours sur le port %1</translation>
    </message>
    <message>
        <source>(enter model name)</source>
        <translation>(saisissez un nom de modèle)</translation>
    </message>
    <message>
        <source>Enter a Hugging Face access token. Create one at %1 and give it the permission &quot;Make calls to Inference Providers&quot;.</source>
        <translation>Saisissez un jeton d&apos;accès Hugging Face. Créez-en un sur %1 et donnez-lui l&apos;autorisation « Make calls to Inference Providers ».</translation>
    </message>
    <message>
        <source>Task:</source>
        <translation>Tâche :</translation>
    </message>
    <message>
        <source>Instructions you write once for a recurring job. Choose a task, and from then on a
short request is enough - MidiPilot and connected MCP clients know the rest.
Tasks are written in the prompt profiles.</source>
        <translation>Des instructions que vous écrivez une seule fois pour un travail récurrent. Choisissez une tâche, et
une courte demande suffira ensuite - MidiPilot et les clients MCP connectés savent le reste.
Les tâches s&apos;écrivent dans les profils de prompt.</translation>
    </message>
    <message>
        <source>None</source>
        <comment>task</comment>
        <extracomment>no task chosen</extracomment>
        <translation>Aucune</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered below - chosen on the %1 page.</source>
        <translation>Les modèles MIDI (MidiCreator, Song Plan) s&apos;exécutent sur les Spaces avec le token saisi ci-dessous - choisi sur la page %1.</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token entered below: choose it on the %1 page.</source>
        <translation>Les modèles MIDI (MidiCreator, Song Plan) peuvent s&apos;exécuter sur les Spaces avec le token saisi ci-dessous : choisissez-le sur la page %1.</translation>
    </message>
</context>
<context>
    <name>AnthropicMessages</name>
    <message>
        <source>Claude: %1 With the API credits of a Max or Team plan, the key must belong to the Console organization linked to the plan (platform.claude.com, Settings &gt; Billing).</source>
        <translation>Claude&#xa0;: %1 Avec les crédits d&apos;API d&apos;un abonnement Max ou Team, la clé doit appartenir à l&apos;organisation Console liée à l&apos;abonnement (platform.claude.com, Paramètres &gt; Facturation).</translation>
    </message>
    <message>
        <source>Claude API error (HTTP 404): %1 - check the model name.</source>
        <translation>Erreur de l&apos;API Claude (HTTP 404)&#xa0;: %1 - vérifiez le nom du modèle.</translation>
    </message>
    <message>
        <source>Claude API error (HTTP %1): %2</source>
        <translation>Erreur de l&apos;API Claude (HTTP %1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Claude declined this request (refusal, category: %1). Rephrase the request or pick another model.</source>
        <translation>Claude a refusé cette requête (refus, catégorie&#xa0;: %1). Reformulez la requête ou choisissez un autre modèle.</translation>
    </message>
    <message>
        <source>The connection closed before the answer was complete.</source>
        <translation>La connexion s&apos;est fermée avant la fin de la réponse.</translation>
    </message>
    <message>
        <source>Claude produced a tool call with invalid JSON arguments (%1) - usually because one call tried to write too much at once.</source>
        <translation>Claude a produit un appel d&apos;outil avec des arguments JSON non valides (%1) - généralement parce qu&apos;un seul appel essayait d&apos;écrire trop de données à la fois.</translation>
    </message>
</context>
<context>
    <name>Appearance</name>
    <message>
        <source>Default</source>
        <comment>colour preset</comment>
        <translation>Par défaut</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <comment>colour preset</comment>
        <translation>Arc-en-ciel</translation>
    </message>
    <message>
        <source>Neon</source>
        <comment>colour preset</comment>
        <translation>Neon</translation>
    </message>
    <message>
        <source>Fire</source>
        <comment>colour preset</comment>
        <translation>Feu</translation>
    </message>
    <message>
        <source>Ocean</source>
        <comment>colour preset</comment>
        <translation>Océan</translation>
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
        <translation>Inconnu</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsWidget</name>
    <message>
        <source>Theme Change</source>
        <translation>Changement de thème</translation>
    </message>
    <message>
        <source>Changing the theme requires restarting the application.
Your current file will be saved and reopened automatically.</source>
        <translation>Le changement de thème nécessite de redémarrer l&apos;application.
Votre fichier actuel sera enregistré et rouvert automatiquement.</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>Redémarrer</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Langue</translation>
    </message>
    <message>
        <source>The language changes at the next start.</source>
        <translation>La langue change au prochain démarrage.</translation>
    </message>
    <message>
        <source>Languages...</source>
        <translation>Langues...</translation>
    </message>
    <message>
        <source>Download or remove interface languages</source>
        <translation>Télécharger ou supprimer des langues d&apos;interface</translation>
    </message>
    <message>
        <source>The interface changes to %1 when the editor restarts.</source>
        <translation>L&apos;interface passe en %1 au redémarrage de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>%1 is installed and chosen as the interface language. It is used when the editor restarts.</source>
        <translation>La langue %1 est installée et choisie comme langue de l&apos;interface. Elle est utilisée au redémarrage de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>The interface returns to English when the editor restarts.</source>
        <translation>L&apos;interface repasse en anglais au redémarrage de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Restart now</source>
        <translation>Redémarrer maintenant</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>Plus tard</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Apparence</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>Thème</translation>
    </message>
    <message>
        <source>System (Auto)</source>
        <translation>Système (auto)</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>Sombre</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>Clair</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>Classique</translation>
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
        <translation>MidiEditor AI (par défaut)</translation>
    </message>
    <message>
        <source>Application Style</source>
        <translation>Style de l&apos;application</translation>
    </message>
    <message>
        <source>Color Preset</source>
        <translation>Préréglage de couleurs</translation>
    </message>
    <message>
        <source>Strip Style</source>
        <translation>Style des bandes</translation>
    </message>
    <message>
        <source>Highlight between octaves</source>
        <translation>Mettre en évidence entre les octaves</translation>
    </message>
    <message>
        <source>Highlight notes by keys</source>
        <translation>Mettre en évidence les notes par touche</translation>
    </message>
    <message>
        <source>Highlight alternatively</source>
        <translation>Mettre en évidence en alternance</translation>
    </message>
    <message>
        <source>Event Opacity</source>
        <translation>Opacité des événements</translation>
    </message>
    <message>
        <source>Show C3/C6 Range Lines</source>
        <translation>Afficher les lignes de plage C3/C6</translation>
    </message>
    <message>
        <source>Smooth Playback Scrolling</source>
        <translation>Défilement fluide pendant la lecture</translation>
    </message>
    <message>
        <source>Show Program Change Markers</source>
        <translation>Afficher les marqueurs de changement de programme</translation>
    </message>
    <message>
        <source>Show Control Change Markers</source>
        <translation>Afficher les marqueurs de Control Change</translation>
    </message>
    <message>
        <source>Show Text/Marker Events</source>
        <translation>Afficher les événements texte/marqueur</translation>
    </message>
    <message>
        <source>Auto-show Lyric Timeline</source>
        <translation>Afficher automatiquement la chronologie des paroles</translation>
    </message>
    <message>
        <source>Lyric Color Mode</source>
        <translation>Mode de couleur des paroles</translation>
    </message>
    <message>
        <source>Fixed Color</source>
        <translation>Couleur fixe</translation>
    </message>
    <message>
        <source>Track Color</source>
        <translation>Couleur de la piste</translation>
    </message>
    <message>
        <source>Lyric Block Color</source>
        <translation>Couleur du bloc de paroles</translation>
    </message>
    <message>
        <source>Marker Color Mode</source>
        <translation>Mode de couleur des marqueurs</translation>
    </message>
    <message>
        <source>By Track</source>
        <translation>Par piste</translation>
    </message>
    <message>
        <source>By Channel</source>
        <translation>Par canal</translation>
    </message>
    <message>
        <source>Channel Colors</source>
        <translation>Couleurs des canaux</translation>
    </message>
    <message>
        <source>Track Colors</source>
        <translation>Couleurs des pistes</translation>
    </message>
    <message>
        <source>Reset Colors</source>
        <translation>Réinitialiser les couleurs</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>General Events (affecting all channels)</source>
        <translation>Événements généraux (affectant tous les canaux)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Piste %1</translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadDialog</name>
    <message>
        <source>Auto-Fit Voice Load</source>
        <translation>Charge de voix Auto-Fit</translation>
    </message>
    <message>
        <source>Thin the selected range so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Allégez la plage sélectionnée pour qu&apos;elle respecte les limites du mixeur FFXIV. Les voix comptent les notes qui sonnent réellement en même temps.</translation>
    </message>
    <message>
        <source>Thin the selected range where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Allégez la plage sélectionnée là où trop de notes sonnent en même temps ou où les passages deviennent trop denses. Les voix comptent les notes qui sonnent réellement en même temps.</translation>
    </message>
    <message>
        <source>Thin the song so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>Allégez le morceau pour qu&apos;il respecte les limites du mixeur FFXIV. Les voix comptent les notes qui sonnent réellement en même temps.</translation>
    </message>
    <message>
        <source>Thin the song where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>Allégez le morceau là où trop de notes sonnent en même temps ou où les passages deviennent trop denses. Les voix comptent les notes qui sonnent réellement en même temps.</translation>
    </message>
    <message>
        <source>Density desaturation (per track)</source>
        <translation>Désaturation de la densité (par piste)</translation>
    </message>
    <message>
        <source>Thin passages that are too dense for one FFXIV performer</source>
        <translation>Alléger les passages trop denses pour un interprète FFXIV</translation>
    </message>
    <message>
        <source>Thin passages where the note rate is too dense</source>
        <translation>Alléger les passages dont le débit de notes est trop dense</translation>
    </message>
    <message>
        <source>mild</source>
        <translation>léger</translation>
    </message>
    <message>
        <source>aggressive</source>
        <translation>agressif</translation>
    </message>
    <message>
        <source>In dense runs skip:</source>
        <translation>Dans les passages denses, ignorer&#xa0;:</translation>
    </message>
    <message>
        <source>The higher voice of each group survives (in two-voice passages the upper voice carries the melody).</source>
        <translation>La voix la plus aiguë de chaque groupe est conservée (dans les passages à deux voix, la voix supérieure porte la mélodie).</translation>
    </message>
    <message>
        <source>Advanced</source>
        <translation>Avancé</translation>
    </message>
    <message>
        <source>Voice ceiling:</source>
        <translation>Plafond de voix&#xa0;:</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes. 16 is the documented in-game limit.</source>
        <translation>Nombre maximal de notes sonnant simultanément. 16 est la limite documentée dans le jeu.</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes.</source>
        <translation>Nombre maximal de notes sonnant simultanément.</translation>
    </message>
    <message>
        <source>simultaneous voices</source>
        <translation>voix simultanées</translation>
    </message>
    <message>
        <source>Limit chords to</source>
        <translation>Limiter les accords à</translation>
    </message>
    <message>
        <source>voices per channel (only in overflows)</source>
        <translation>voix par canal (seulement en cas de dépassement)</translation>
    </message>
    <message>
        <source>Prefer louder notes (accents) - for files WITHOUT normalized velocity</source>
        <translation>Privilégier les notes plus fortes (accents) - pour les fichiers SANS vélocité normalisée</translation>
    </message>
    <message>
        <source>After Fix X|V Channels all velocities are 100, so loudness carries no information and the higher voice wins. Enable this only for raw files where accents should survive the thinning.</source>
        <translation>Après Corriger les canaux X|V, toutes les vélocités valent 100&#xa0;: le volume ne porte donc aucune information et la voix la plus aiguë l&apos;emporte. Activez cette option uniquement pour les fichiers bruts dont les accents doivent survivre à l&apos;allègement.</translation>
    </message>
    <message>
        <source>Live preview: highlight affected notes in the editor</source>
        <translation>Aperçu en direct&#xa0;: mettre en évidence les notes concernées dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>Preview as selection</source>
        <translation>Aperçu en sélection</translation>
    </message>
    <message>
        <source>Highlights the notes that would be removed. Only needed while &quot;Live preview&quot; is off - with it on the highlight already follows every change.</source>
        <translation>Met en évidence les notes qui seraient supprimées. Utile seulement quand «&#xa0;Aperçu en direct&#xa0;» est désactivé - activé, la mise en évidence suit déjà chaque changement.</translation>
    </message>
    <message>
        <source>Select in editor</source>
        <translation>Sélectionner dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>Closes the dialog and leaves these notes selected instead of removing them - then use any editor operation on them (transpose, move to another track, change velocity).</source>
        <translation>Ferme la boîte de dialogue et laisse ces notes sélectionnées au lieu de les supprimer - utilisez ensuite n&apos;importe quelle opération de l&apos;éditeur sur elles (transposer, déplacer vers une autre piste, changer la vélocité).</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Appliquer</translation>
    </message>
    <message>
        <source>Apply to tracks</source>
        <translation>Appliquer aux pistes</translation>
    </message>
    <message>
        <source>All</source>
        <translation>Toutes</translation>
    </message>
    <message>
        <source>Visible</source>
        <translation>Visibles</translation>
    </message>
    <message>
        <source>None</source>
        <translation>Aucune</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Show/hide this track in the editor (undoable)</source>
        <translation>Afficher/masquer cette piste dans l&apos;éditeur (annulable)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Afficher la piste</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Masquer la piste</translation>
    </message>
    <message>
        <source>Analysis failed: %1</source>
        <translation>Échec de l&apos;analyse&#xa0;: %1</translation>
    </message>
    <message>
        <source>Target: thin about %1% of each selected track (densest passages first) - overall removes %2% of the notes</source>
        <translation>Objectif&#xa0;: alléger environ %1% de chaque piste sélectionnée (passages les plus denses d&apos;abord) - supprime au total %2% des notes</translation>
    </message>
    <message>
        <source>Nothing to remove - the range already fits.</source>
        <translation>Rien à supprimer - la plage convient déjà.</translation>
    </message>
    <message>
        <source>Peak afterwards: %1. One Ctrl+Z restores everything.</source>
        <translation>Pic ensuite&#xa0;: %1. Un seul Ctrl+Z restaure tout.</translation>
    </message>
    <message>
        <source>not applied</source>
        <translation>non appliqué</translation>
    </message>
    <message>
        <source>no notes in range</source>
        <translation>aucune note dans la plage</translation>
    </message>
    <message>
        <source>Apply failed: %1</source>
        <translation>Échec de l&apos;application&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) so they fit the FFXIV mixer limits - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>Allégez UNIQUEMENT %n note sélectionnée pour qu&apos;elle respecte les limites du mixeur FFXIV - tout ce qui est hors de la sélection reste intact. Les voix comptent les notes qui sonnent réellement en même temps.</numerusform>
            <numerusform>Allégez UNIQUEMENT les %n notes sélectionnées pour qu&apos;elles respectent les limites du mixeur FFXIV - tout ce qui est hors de la sélection reste intact. Les voix comptent les notes qui sonnent réellement en même temps.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>Allégez UNIQUEMENT %n note sélectionnée - tout ce qui est hors de la sélection reste intact. Les voix comptent les notes qui sonnent réellement en même temps.</numerusform>
            <numerusform>Allégez UNIQUEMENT les %n notes sélectionnées - tout ce qui est hors de la sélection reste intact. Les voix comptent les notes qui sonnent réellement en même temps.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Skips %1 of every %n note(s) in a dense run (about %2% of the run)</source>
        <translation>
            <numerusform>Ignore %1 sur %n note dans un passage dense (environ %2% du passage)</numerusform>
            <numerusform>Ignore %1 sur %n notes dans un passage dense (environ %2% du passage)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Peak %1/%2 sounding voices, %n overflow range(s).</source>
        <translation>
            <numerusform>Pic de %1/%2 voix sonnantes, %n plage de dépassement.</numerusform>
            <numerusform>Pic de %1/%2 voix sonnantes, %n plages de dépassement.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.</source>
        <translation>
            <numerusform>Supprimera %1 sur %n note (%2%)&#xa0;: %3, %4 limite d&apos;accords, %5 plafond de voix, %6 débit de notes.</numerusform>
            <numerusform>Supprimera %1 sur %n notes (%2%)&#xa0;: %3, %4 limite d&apos;accords, %5 plafond de voix, %6 débit de notes.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n duplicate(s)</source>
        <comment>Will remove %1 of %n note(s) ...</comment>
        <extracomment>inserted as %3 into &quot;Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.&quot;</extracomment>
        <translation>
            <numerusform>%n doublon</numerusform>
            <numerusform>%n doublons</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>not applied (%n note(s))</source>
        <translation>
            <numerusform>non appliqué (%n note)</numerusform>
            <numerusform>non appliqué (%n notes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>no removals (%n note(s))</source>
        <translation>
            <numerusform>aucune suppression (%n note)</numerusform>
            <numerusform>aucune suppression (%n notes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>target %1% - -%2 of %n note(s) (%3%)</source>
        <translation>
            <numerusform>objectif %1% - -%2 sur %n note (%3%)</numerusform>
            <numerusform>objectif %1% - -%2 sur %n notes (%3%)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: %n note(s) selected - unchanged</source>
        <translation>
            <numerusform>Charge de voix Auto-Fit&#xa0;: %n note sélectionnée - inchangée</numerusform>
            <numerusform>Charge de voix Auto-Fit&#xa0;: %n notes sélectionnées - inchangées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: removed %n note(s), peak %1 -&gt; %2 voices</source>
        <translation>
            <numerusform>Charge de voix Auto-Fit&#xa0;: %n note supprimée, pic %1 -&gt; %2 voix</numerusform>
            <numerusform>Charge de voix Auto-Fit&#xa0;: %n notes supprimées, pic %1 -&gt; %2 voix</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadService</name>
    <message>
        <source>No MIDI file.</source>
        <translation>Aucun fichier MIDI.</translation>
    </message>
    <message>
        <source>Empty tick range.</source>
        <translation>Plage de ticks vide.</translation>
    </message>
    <message>
        <source>Auto-fit voice load</source>
        <translation>Charge de voix Auto-Fit</translation>
    </message>
</context>
<context>
    <name>AutoUpdater</name>
    <message>
        <source>In-place updates are available on Windows only - the releases page has been opened in your browser.</source>
        <translation>Les mises à jour sur place ne sont disponibles que sous Windows - la page des versions a été ouverte dans votre navigateur.</translation>
    </message>
    <message>
        <source>No download URL available for this release.</source>
        <translation>Aucune URL de téléchargement disponible pour cette version.</translation>
    </message>
    <message>
        <source>Could not create temporary file for download:
%1</source>
        <translation>Impossible de créer le fichier temporaire pour le téléchargement&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Downloading update...</source>
        <translation>Téléchargement de la mise à jour...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Mise à jour automatique</translation>
    </message>
    <message>
        <source>Downloading update (%1 MB)...</source>
        <translation>Téléchargement de la mise à jour (%1 MB)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Échec du téléchargement&#xa0;: %1</translation>
    </message>
    <message>
        <source>Update Error</source>
        <translation>Erreur de mise à jour</translation>
    </message>
    <message>
        <source>Update file not found. Please try again.</source>
        <translation>Fichier de mise à jour introuvable. Réessayez.</translation>
    </message>
    <message>
        <source>Could not rename the running application.

Make sure you have write permissions to:
%1</source>
        <translation>Impossible de renommer l&apos;application en cours d&apos;exécution.

Vérifiez que vous disposez des droits d&apos;écriture sur&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Failed to extract the update ZIP.

%1</source>
        <translation>Échec de l&apos;extraction du ZIP de mise à jour.

%1</translation>
    </message>
    <message>
        <source>Could not start the extractor (PowerShell).</source>
        <translation>Impossible de démarrer l&apos;extracteur (PowerShell).</translation>
    </message>
    <message>
        <source>The extractor timed out.</source>
        <translation>Délai dépassé pour l&apos;extracteur.</translation>
    </message>
    <message>
        <source>The update package did not contain %1.

The previous version was restored.</source>
        <translation>Le paquet de mise à jour ne contenait pas %1.

La version précédente a été restaurée.</translation>
    </message>
    <message>
        <source>Update extracted successfully but failed to restart.

Please start %1 manually.</source>
        <translation>La mise à jour a été extraite, mais le redémarrage a échoué.

Démarrez %1 manuellement.</translation>
    </message>
    <message numerus="yes">
        <source>Downloaded file is too small (%n byte(s)). The download may have failed.</source>
        <translation>
            <numerusform>Le fichier téléchargé est trop petit (%n octet). Le téléchargement a peut-être échoué.</numerusform>
            <numerusform>Le fichier téléchargé est trop petit (%n octets). Le téléchargement a peut-être échoué.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatGrid</name>
    <message numerus="yes">
        <source>Only %n beat(s) were found - too few to tell a tempo.</source>
        <translation>
            <numerusform>Seul %n temps a été trouvé - trop peu pour déterminer un tempo.</numerusform>
            <numerusform>Seuls %n temps ont été trouvés - trop peu pour déterminer un tempo.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatTracker</name>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 doit être un nombre positif</translation>
    </message>
    <message>
        <source>%1 must be at least the hop</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)</extracomment>
        <translation>%1 doit être au moins égal à hop</translation>
    </message>
    <message>
        <source>%1 must not be negative</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 ne doit pas être négatif</translation>
    </message>
    <message>
        <source>%1 must be longer than its two borders</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 doit être plus long que ses deux bords</translation>
    </message>
    <message>
        <source>No beat tracker in &quot;%1&quot; (it needs beat_frontend.onnx, beat_model.onnx and beat_this.json).</source>
        <translation>Aucun détecteur de temps dans «&#xa0;%1&#xa0;» (il faut beat_frontend.onnx, beat_model.onnx et beat_this.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor.</source>
        <translation>«&#xa0;%1&#xa0;» ne décrit pas un export beat-this pour l&apos;éditeur.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor: %2.</source>
        <extracomment>%1 the file beat_this.json, %2 what is wrong in it (&quot;hop must be a positive number&quot;)</extracomment>
        <translation>«&#xa0;%1&#xa0;» ne décrit pas un export beat-this pour l&apos;éditeur&#xa0;: %2.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - tempo detection is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - la détection du tempo n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>The graphics card failed during tempo detection - it ran on the processor.</source>
        <translation>La carte graphique a échoué pendant la détection du tempo - le calcul s&apos;est exécuté sur le processeur.</translation>
    </message>
    <message>
        <source>No beat tracker loaded.</source>
        <translation>Aucun détecteur de temps chargé.</translation>
    </message>
    <message>
        <source>The recording is too short to tell a tempo.</source>
        <translation>L&apos;enregistrement est trop court pour déterminer un tempo.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s front end returned an unexpected shape.</source>
        <translation>Le frontal du détecteur de temps a renvoyé une forme inattendue.</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s model returned an unexpected shape.</source>
        <translation>Le modèle du détecteur de temps a renvoyé une forme inattendue.</translation>
    </message>
</context>
<context>
    <name>C64Mode</name>
    <message>
        <source>Commodore 64 Sound</source>
        <translation>Son Commodore 64</translation>
    </message>
    <message>
        <source>How should Commodore 64 tunes play?</source>
        <translation>Comment jouer les morceaux Commodore 64&#xa0;?</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with authentic C64 timbres.
Emulation — play the original .sid through the cycle-accurate engine.

You can switch anytime. The C64 SoundFont (~11 MB) is downloaded in the background so either choice works instantly later.</source>
        <translation>SoundFont — joue le MIDI converti avec des timbres C64 authentiques.
Émulation — joue le .sid d&apos;origine avec le moteur précis au cycle près.

Vous pouvez changer à tout moment. Le SoundFont C64 (~11 MB) est téléchargé en arrière-plan, de sorte que l&apos;un ou l&apos;autre choix fonctionne ensuite instantanément.</translation>
    </message>
    <message>
        <source>C64 SoundFont</source>
        <translation>SoundFont C64</translation>
    </message>
    <message>
        <source>Emulation</source>
        <translation>Émulation</translation>
    </message>
</context>
<context>
    <name>C64ModeSwitchWidget</name>
    <message>
        <source>Emulation needs an imported .sid file — C64 stays on SoundFont (chiptune).</source>
        <translation>L&apos;émulation nécessite un fichier .sid importé — le C64 reste sur SoundFont (chiptune).</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Emulation is locked — it needs an imported .sid file.
Open a .sid to switch to authentic libsidplayfp playback.</source>
        <translation>Moteur C64&#xa0;: SoundFont (MIDI converti avec timbres C64).
L&apos;émulation est verrouillée — elle nécessite un fichier .sid importé.
Ouvrez un .sid pour passer à la lecture authentique libsidplayfp.</translation>
    </message>
    <message>
        <source>C64 engine: Emulation (plays the original .sid).
Click to switch to SoundFont (converted MIDI with C64 timbres).
The C64 toolbar button still activates playback.</source>
        <translation>Moteur C64&#xa0;: Émulation (joue le .sid d&apos;origine).
Cliquez pour passer à SoundFont (MIDI converti avec timbres C64).
Le bouton C64 de la barre d&apos;outils active toujours la lecture.</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Click to switch to Emulation (plays the original .sid).
The C64 toolbar button still activates playback.</source>
        <translation>Moteur C64&#xa0;: SoundFont (MIDI converti avec timbres C64).
Cliquez pour passer à Émulation (joue le .sid d&apos;origine).
Le bouton C64 de la barre d&apos;outils active toujours la lecture.</translation>
    </message>
</context>
<context>
    <name>C64SoundFontHelper</name>
    <message>
        <source>Download C64 SoundFont</source>
        <translation>Télécharger le SoundFont C64</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode needs a Commodore 64 SoundFont (Commodore_64.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>Le mode SoundFont C64 nécessite un SoundFont Commodore 64 (Commodore_64.sf2), qui n&apos;est pas encore installé.

Ouvrir maintenant la boîte de dialogue de téléchargement de SoundFont&#xa0;?</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Mode SoundFont C64</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the C64 SoundFont can be used.</source>
        <translation>Sortie MIDI basculée sur «&#xa0;%1&#xa0;» pour pouvoir utiliser le SoundFont C64.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot;.</source>
        <translation>Aucun SoundFont n&apos;est chargé. Sortie MIDI basculée sur «&#xa0;%1&#xa0;».</translation>
    </message>
</context>
<context>
    <name>C64ToggleWidget</name>
    <message>
        <source>Authentic SID mode: ARMED — click to disarm.
Use Play/Stop to play the original .sid (libsidplayfp) from
the cursor, instead of the converted MIDI.</source>
        <translation>Mode SID authentique&#xa0;: ARMÉ — cliquez pour désarmer.
Utilisez Lecture/Stop pour jouer le .sid d&apos;origine (libsidplayfp) à partir du
curseur, au lieu du MIDI converti.</translation>
    </message>
    <message>
        <source>Authentic SID mode: OFF — click to arm.
Then Play plays the original .sid via libsidplayfp.
(Mode set in Settings → MIDI I/O → Commodore 64 / SID.)</source>
        <translation>Mode SID authentique&#xa0;: DÉSACTIVÉ — cliquez pour armer.
Lecture joue alors le .sid d&apos;origine via libsidplayfp.
(Mode défini dans Paramètres → Entrées/sorties MIDI → Commodore 64 / SID.)</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: ON — click to disable.
Remaps to the C64 SoundFont&apos;s waveform presets. Load a C64 .sf2 in the SoundFont manager first.</source>
        <translation>Mode SoundFont C64&#xa0;: ACTIVÉ — cliquez pour désactiver.
Remappe vers les préréglages de forme d&apos;onde du SoundFont C64. Chargez d&apos;abord un .sf2 C64 dans le gestionnaire de SoundFont.</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: OFF — click to enable.
Plays imported SID tunes with real C64 timbres (needs a C64 .sf2 loaded).</source>
        <translation>Mode SoundFont C64&#xa0;: DÉSACTIVÉ — cliquez pour activer.
Joue les morceaux SID importés avec de vrais timbres C64 (nécessite un .sf2 C64 chargé).</translation>
    </message>
</context>
<context>
    <name>ChannelListItem</name>
    <message>
        <source>General Events</source>
        <translation>Événements généraux</translation>
    </message>
    <message>
        <source>Percussion</source>
        <translation>Percussions</translation>
    </message>
    <message>
        <source>none</source>
        <translation>aucun</translation>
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
        <translation>Mode solo</translation>
    </message>
    <message>
        <source>Select instrument</source>
        <translation>Choisir l&apos;instrument</translation>
    </message>
    <message>
        <source>Hide channel</source>
        <translation>Masquer le canal</translation>
    </message>
    <message>
        <source>Show channel</source>
        <translation>Afficher le canal</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Couper le son du canal</translation>
    </message>
    <message>
        <source>Events affecting all channels</source>
        <translation>Événements affectant tous les canaux</translation>
    </message>
    <message>
        <source>Drums and percussion events</source>
        <translation>Événements de batterie et de percussions</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>Enter solo mode</source>
        <translation>Entrer en mode solo</translation>
    </message>
    <message>
        <source>Exited solo mode</source>
        <translation>Sortie du mode solo</translation>
    </message>
</context>
<context>
    <name>ChannelListWidget</name>
    <message>
        <source>Select All Events</source>
        <translation>Sélectionner tous les événements</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Supprimer les événements</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir le tempo en conservant la durée...</translation>
    </message>
</context>
<context>
    <name>ChatGptAccountCard</name>
    <message>
        <source>&lt;b&gt;ChatGPT account&lt;/b&gt;</source>
        <translation>&lt;b&gt;Compte ChatGPT&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Counted by MidiEditor AI on this computer only - not your plan&apos;s limit or what is left of it. On ChatGPT Plus, a five-hour limit is shared across all apps that use your plan.</source>
        <translation>Comptabilisé par MidiEditor AI sur cet ordinateur uniquement - pas la limite de votre abonnement ni ce qu&apos;il en reste. Avec ChatGPT Plus, une limite de cinq heures est partagée entre toutes les applications qui utilisent votre abonnement.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Gérer l&apos;utilisation</translation>
    </message>
    <message>
        <source>Opens your ChatGPT usage settings in the browser.</source>
        <translation>Ouvre vos paramètres d&apos;utilisation ChatGPT dans le navigateur.</translation>
    </message>
    <message>
        <source>Open the sign-in page again</source>
        <translation>Rouvrir la page de connexion</translation>
    </message>
    <message>
        <source>Continue with ChatGPT</source>
        <translation>Continuer avec ChatGPT</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Se reconnecter</translation>
    </message>
    <message>
        <source>Grant access</source>
        <translation>Autoriser l&apos;accès</translation>
    </message>
    <message>
        <source>Sign in once more and allow MidiEditor AI to use your plan.</source>
        <translation>Reconnectez-vous et autorisez MidiEditor AI à utiliser votre abonnement.</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Réessayer avec l&apos;abonnement</translation>
    </message>
    <message>
        <source>MidiPilot paused plan requests when the usage limit was reached.
Resume them now - the next request tells whether usage is available again.</source>
        <translation>MidiPilot a suspendu les requêtes d&apos;abonnement lorsque la limite d&apos;utilisation a été atteinte.
Reprenez-les maintenant - la requête suivante indiquera si l&apos;utilisation est de nouveau disponible.</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Utiliser plutôt une clé d&apos;API</translation>
    </message>
    <message>
        <source>Switch the OpenAI entry to your API key. Requests are then billed to your
OpenAI API account. Takes effect when you press OK.</source>
        <translation>Bascule l&apos;entrée OpenAI sur votre clé d&apos;API. Les requêtes sont alors facturées à votre
compte d&apos;API OpenAI. Prend effet lorsque vous appuyez sur OK.</translation>
    </message>
    <message>
        <source>Use another account</source>
        <translation>Utiliser un autre compte</translation>
    </message>
    <message>
        <source>Sign out</source>
        <translation>Se déconnecter</translation>
    </message>
    <message>
        <source>On this system the sign-in is kept only in memory: you&apos;ll sign in again after restarting MidiEditor AI.</source>
        <translation>Sur ce système, la connexion est conservée uniquement en mémoire&#xa0;: vous devrez vous reconnecter après le redémarrage de MidiEditor AI.</translation>
    </message>
    <message>
        <source>Sign-in cancelled.</source>
        <translation>Connexion annulée.</translation>
    </message>
    <message>
        <source>Plan requests resumed.</source>
        <translation>Requêtes d&apos;abonnement reprises.</translation>
    </message>
    <message>
        <source>Sign-in did not complete.</source>
        <translation>La connexion n&apos;a pas abouti.</translation>
    </message>
    <message>
        <source>Signed out.</source>
        <translation>Déconnecté.</translation>
    </message>
    <message>
        <source>Signed out on this computer. To be sure, disconnect MidiEditor AI in your ChatGPT settings.</source>
        <translation>Déconnecté sur cet ordinateur. Par précaution, déconnectez MidiEditor AI dans vos paramètres ChatGPT.</translation>
    </message>
    <message>
        <source>%1, %2</source>
        <translation>%1, %2</translation>
    </message>
    <message>
        <source>Sign out of ChatGPT</source>
        <translation>Se déconnecter de ChatGPT</translation>
    </message>
    <message>
        <source>Sign out of your ChatGPT account?

MidiPilot stops using your ChatGPT plan, the sign-in is revoked and removed from this computer. Your OpenAI API key is not affected.</source>
        <translation>Se déconnecter de votre compte ChatGPT&#xa0;?

MidiPilot cesse d&apos;utiliser votre abonnement ChatGPT, la connexion est révoquée et supprimée de cet ordinateur. Votre clé d&apos;API OpenAI n&apos;est pas affectée.</translation>
    </message>
    <message>
        <source>Signing out...</source>
        <translation>Déconnexion...</translation>
    </message>
    <message>
        <source>Signing in with ChatGPT is not available on this system: it needs the system&apos;s signature check for OpenAI&apos;s sign-in, which this platform does not provide. Use an OpenAI API key instead.</source>
        <translation>La connexion avec ChatGPT n&apos;est pas disponible sur ce système&#xa0;: elle nécessite la vérification de signature du système pour la connexion d&apos;OpenAI, que cette plateforme ne fournit pas. Utilisez plutôt une clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan instead of an API key. Eligible usage counts toward your plan.</source>
        <translation>Utilisez votre abonnement ChatGPT au lieu d&apos;une clé d&apos;API. L&apos;utilisation éligible est décomptée de votre abonnement.</translation>
    </message>
    <message>
        <source>Waiting for your browser... Finish signing in on the ChatGPT page, then return here.</source>
        <translation>En attente de votre navigateur... Terminez la connexion sur la page ChatGPT, puis revenez ici.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired or was disconnected. Sign in again to keep using your plan, or use your OpenAI API key.</source>
        <translation>Votre connexion ChatGPT a expiré ou a été déconnectée. Reconnectez-vous pour continuer à utiliser votre abonnement, ou utilisez votre clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin - or use your OpenAI API key instead.</source>
        <translation>Ce compte ou cet espace de travail ChatGPT ne peut pas utiliser son abonnement dans MidiEditor AI. Vérifiez votre abonnement ou demandez à l&apos;administrateur de votre espace de travail - ou utilisez plutôt votre clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>Signed in with ChatGPT. MidiPilot uses your ChatGPT plan.</source>
        <translation>Connecté avec ChatGPT. MidiPilot utilise votre abonnement ChatGPT.</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>Signed-in ChatGPT account</source>
        <translation>Compte ChatGPT connecté</translation>
    </message>
    <message>
        <source>Plan usage: granted</source>
        <translation>Utilisation de l&apos;abonnement&#xa0;: accordée</translation>
    </message>
    <message>
        <source>Plan usage: not granted - MidiPilot can&apos;t use your plan until you allow it.</source>
        <translation>Utilisation de l&apos;abonnement&#xa0;: non accordée - MidiPilot ne peut pas utiliser votre abonnement tant que vous ne l&apos;autorisez pas.</translation>
    </message>
    <message>
        <source>The usage available to MidiEditor AI on your plan is used up for now. Manage usage in your ChatGPT settings, try the plan again later, or use your OpenAI API key.</source>
        <translation>L&apos;utilisation disponible pour MidiEditor AI sur votre abonnement est épuisée pour le moment. Gérez l&apos;utilisation dans vos paramètres ChatGPT, réessayez l&apos;abonnement plus tard ou utilisez votre clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>Models: not loaded yet - &lt;a href=&quot;refresh&quot;&gt;Load from your plan&lt;/a&gt;</source>
        <translation>Modèles&#xa0;: pas encore chargés - &lt;a href=&quot;refresh&quot;&gt;Charger depuis votre abonnement&lt;/a&gt;</translation>
    </message>
    <message>
        <source>today</source>
        <translation>aujourd&apos;hui</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>hier</translation>
    </message>
    <message>
        <source>Models: %1 from your ChatGPT plan, updated %2 - &lt;a href=&quot;refresh&quot;&gt;Refresh&lt;/a&gt;</source>
        <translation>Modèles&#xa0;: %1 de votre abonnement ChatGPT, mis à jour %2 - &lt;a href=&quot;refresh&quot;&gt;Actualiser&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Used by MidiEditor AI today: %1. This week: %2.</source>
        <translation>Utilisé par MidiEditor AI aujourd&apos;hui&#xa0;: %1. Cette semaine&#xa0;: %2.</translation>
    </message>
    <message numerus="yes">
        <source>%1 request(s)</source>
        <translation>
            <numerusform>%1 requête</numerusform>
            <numerusform>%1 requêtes</numerusform>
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
            <numerusform>il y a %n jour</numerusform>
            <numerusform>il y a %n jours</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Abonnement ChatGPT</translation>
    </message>
    <message>
        <source>You&apos;re using your ChatGPT plan</source>
        <translation>Vous utilisez votre abonnement ChatGPT</translation>
    </message>
    <message>
        <source>Eligible usage in this app uses your ChatGPT plan. Manage usage in your ChatGPT settings.</source>
        <translation>L&apos;utilisation éligible dans cette application passe par votre abonnement ChatGPT. Gérez l&apos;utilisation dans vos paramètres ChatGPT.</translation>
    </message>
    <message>
        <source>Got it</source>
        <translation>Compris</translation>
    </message>
</context>
<context>
    <name>ChatGptAuth</name>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - votre connexion a expiré. Reconnectez-vous dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - non connecté. Connectez-vous avec ChatGPT dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>Sign-in was cancelled.</source>
        <translation>La connexion a été annulée.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save your ChatGPT sign-in on this computer. You may need to sign in again after restarting MidiEditor AI.</source>
        <translation>Impossible d&apos;enregistrer votre connexion ChatGPT sur cet ordinateur. Vous devrez peut-être vous reconnecter après le redémarrage de MidiEditor AI.</translation>
    </message>
    <message>
        <source>The ChatGPT sign-in service couldn&apos;t renew your session right now (HTTP %1). Your sign-in is kept; please try again in a moment.</source>
        <translation>Le service de connexion ChatGPT n&apos;a pas pu renouveler votre session pour le moment (HTTP %1). Votre connexion est conservée&#xa0;; réessayez dans un instant.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT is not available on this system.</source>
        <translation>La connexion avec ChatGPT n&apos;est pas disponible sur ce système.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Check your connection and try again.</source>
        <translation>Impossible de joindre le service de connexion ChatGPT. Vérifiez votre connexion et réessayez.</translation>
    </message>
    <message>
        <source>Sign-in timed out. Please try again.</source>
        <translation>Délai de connexion dépassé. Réessayez.</translation>
    </message>
    <message>
        <source>Couldn&apos;t open your web browser for the sign-in.</source>
        <translation>Impossible d&apos;ouvrir votre navigateur web pour la connexion.</translation>
    </message>
    <message>
        <source>Sign-in did not complete (%1). Please try again.</source>
        <translation>La connexion n&apos;a pas abouti (%1). Réessayez.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed safely. Please try again.</source>
        <translation>La connexion n&apos;a pas pu être menée à bien en toute sécurité. Réessayez.</translation>
    </message>
    <message>
        <source>Sign-in could not be completed. Please try again.</source>
        <translation>La connexion n&apos;a pas pu être menée à bien. Réessayez.</translation>
    </message>
    <message>
        <source>Sign-in did not return a lasting session. Please try again.</source>
        <translation>La connexion n&apos;a pas renvoyé de session durable. Réessayez.</translation>
    </message>
    <message>
        <source>Sign-in could not be verified. Please try again.</source>
        <translation>La connexion n&apos;a pas pu être vérifiée. Réessayez.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service (network error). Please try again.</source>
        <translation>Impossible de joindre le service de connexion ChatGPT (erreur réseau). Réessayez.</translation>
    </message>
</context>
<context>
    <name>ChatGptResponses</name>
    <message>
        <source>ChatGPT plan usage is temporarily unavailable. Please try again in a moment.</source>
        <translation>L&apos;utilisation de l&apos;abonnement ChatGPT est temporairement indisponible. Réessayez dans un instant.</translation>
    </message>
    <message>
        <source>unknown capability</source>
        <translation>capacité inconnue</translation>
    </message>
    <message>
        <source>Rate limit reached for the ChatGPT plan. Please wait a moment and try again.</source>
        <translation>Limite de débit atteinte pour l&apos;abonnement ChatGPT. Patientez un instant puis réessayez.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). Please try again in a moment.</source>
        <translation>Le service de l&apos;abonnement ChatGPT est occupé ou temporairement indisponible (HTTP %1). Réessayez dans un instant.</translation>
    </message>
    <message>
        <source>The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.</source>
        <translation>Le service de l&apos;abonnement ChatGPT a échoué en cours de réponse (%1, HTTP 500). Réessayez.</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1).</source>
        <translation>Échec de la requête d&apos;abonnement ChatGPT (HTTP %1).</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1): %2</source>
        <translation>Échec de la requête d&apos;abonnement ChatGPT (HTTP %1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed.</source>
        <translation>La réponse de l&apos;abonnement ChatGPT a échoué.</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed: %1</source>
        <translation>La réponse de l&apos;abonnement ChatGPT a échoué&#xa0;: %1</translation>
    </message>
    <message>
        <source>The ChatGPT plan stream was interrupted before it completed (connection closed).</source>
        <translation>Le flux de l&apos;abonnement ChatGPT a été interrompu avant la fin (connexion fermée).</translation>
    </message>
    <message>
        <source>ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in your ChatGPT settings, or switch MidiPilot to your OpenAI API key.</source>
        <translation>Abonnement ChatGPT - l&apos;utilisation disponible pour MidiEditor AI est épuisée pour le moment. Gérez l&apos;utilisation dans vos paramètres ChatGPT ou faites passer MidiPilot sur votre clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - this account or workspace can&apos;t use its plan in MidiEditor AI (check your plan, or ask your workspace admin). You can switch to an OpenAI API key.</source>
        <translation>Abonnement ChatGPT - ce compte ou cet espace de travail ne peut pas utiliser son abonnement dans MidiEditor AI (vérifiez votre abonnement ou demandez à l&apos;administrateur de votre espace de travail). Vous pouvez passer à une clé d&apos;API OpenAI.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Remove the attachment and try again.</source>
        <translation>Abonnement ChatGPT - non pris en charge pour cette requête&#xa0;: %1. Retirez la pièce jointe et réessayez.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Pick another model.</source>
        <translation>Abonnement ChatGPT - non pris en charge pour cette requête&#xa0;: %1. Choisissez un autre modèle.</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1.</source>
        <translation>Abonnement ChatGPT - non pris en charge pour cette requête&#xa0;: %1.</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>Abonnement ChatGPT - votre connexion a expiré. Reconnectez-vous dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
</context>
<context>
    <name>CollabChatWidget</name>
    <message>
        <source>No chat yet. Type a message to start the conversation.</source>
        <translation>Aucun chat pour l&apos;instant. Saisissez un message pour démarrer la conversation.</translation>
    </message>
    <message>
        <source>Type a message — Enter to send</source>
        <translation>Saisissez un message — Entrée pour envoyer</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Envoyer</translation>
    </message>
    <message>
        <source>No live session. Start or join one to chat.</source>
        <translation>Aucune session en direct. Démarrez-en une ou rejoignez-en une pour chatter.</translation>
    </message>
</context>
<context>
    <name>CollabHistoryWidget</name>
    <message>
        <source>just now</source>
        <translation>à l&apos;instant</translation>
    </message>
    <message>
        <source>Show only my commits</source>
        <translation>Afficher uniquement mes commits</translation>
    </message>
    <message>
        <source>Hide commits from other authors. Useful in busy sessions to focus on your own contributions.</source>
        <translation>Masque les commits des autres auteurs. Utile dans les sessions chargées pour se concentrer sur ses propres contributions.</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Auteur</translation>
    </message>
    <message>
        <source>When</source>
        <extracomment>column header: when the entry was made (date and time)</extracomment>
        <translation>Quand</translation>
    </message>
    <message>
        <source>Message</source>
        <translation>Message</translation>
    </message>
    <message>
        <source>Hash</source>
        <translation>Hash</translation>
    </message>
    <message>
        <source>Collaboration features are disabled.
Enable them in Settings → Collaboration.</source>
        <translation>Les fonctions de collaboration sont désactivées.
Activez-les dans Paramètres → Collaboration.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>This file is not initialized for collaboration yet.

Use File → Collaboration → Initialize for this file…
to start tracking changes here.</source>
        <translation>Ce fichier n&apos;est pas encore initialisé pour la collaboration.

Utilisez Fichier → Collaboration → Initialiser pour ce fichier…
pour commencer à suivre les modifications ici.</translation>
    </message>
    <message>
        <source>No commits yet.</source>
        <translation>Aucun commit pour l&apos;instant.</translation>
    </message>
    <message>
        <source>Machine ID: %1</source>
        <translation>ID de l&apos;appareil&#xa0;: %1</translation>
    </message>
    <message>
        <source>Click to copy full hash:
%1</source>
        <translation>Cliquez pour copier le hash complet&#xa0;:
%1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>m. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>m. %1–%2</translation>
    </message>
    <message>
        <source>Tick range: %1–%2
Added: %3   Removed: %4   Modified: %5

Click to select these events on the piano roll.</source>
        <translation>Plage de ticks&#xa0;: %1–%2
Ajoutés&#xa0;: %3   Supprimés&#xa0;: %4   Modifiés&#xa0;: %5

Cliquez pour sélectionner ces événements dans le piano roll.</translation>
    </message>
    <message>
        <source>No commits by %1 in this file&apos;s history.

Uncheck &quot;Show only my commits&quot; to see contributions from other peers.</source>
        <translation>Aucun commit de %1 dans l&apos;historique de ce fichier.

Décochez «&#xa0;Afficher uniquement mes commits&#xa0;» pour voir les contributions des autres participants.</translation>
    </message>
    <message numerus="yes">
        <source>%n min ago</source>
        <translation>
            <numerusform>il y a %n min</numerusform>
            <numerusform>il y a %n min</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n h ago</source>
        <translation>
            <numerusform>il y a %n h</numerusform>
            <numerusform>il y a %n h</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n d ago</source>
        <translation>
            <numerusform>il y a %n j</numerusform>
            <numerusform>il y a %n j</numerusform>
        </translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>can %1  pst %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
</context>
<context>
    <name>CollabSettingsWidget</name>
    <message>
        <source>Collaboration</source>
        <translation>Collaboration</translation>
    </message>
    <message>
        <source>Collaboration features let you exchange named change-sets (&quot;PRs&quot;) with other MidiEditor users — GitHub-style. Phase 1 ships as file-bundle exchange (no network required); transport over P2P is planned for a later phase.&lt;br&gt;&lt;br&gt;&lt;b&gt;This feature is fully opt-in.&lt;/b&gt; Enabling it here unlocks the menu entries; nothing is written next to your MIDI files until you explicitly click &quot;Initialize for collaboration&quot; on a specific file.</source>
        <translation>Les fonctions de collaboration permettent d&apos;échanger des jeux de modifications nommés («&#xa0;PR&#xa0;») avec d&apos;autres utilisateurs de MidiEditor — à la manière de GitHub. La phase 1 prend la forme d&apos;un échange de bundles de fichiers (aucun réseau requis)&#xa0;; le transport en P2P est prévu pour une phase ultérieure.&lt;br&gt;&lt;br&gt;&lt;b&gt;Cette fonction est entièrement facultative.&lt;/b&gt; L&apos;activer ici débloque les entrées de menu&#xa0;; rien n&apos;est écrit à côté de vos fichiers MIDI tant que vous n&apos;avez pas cliqué explicitement sur «&#xa0;Initialiser pour la collaboration&#xa0;» pour un fichier précis.</translation>
    </message>
    <message>
        <source>Enable collaboration features</source>
        <translation>Activer les fonctions de collaboration</translation>
    </message>
    <message>
        <source>When off, no collaboration menu items appear, no signals are connected, and no sidecar files are written.</source>
        <translation>Si désactivé, aucune entrée de menu de collaboration n&apos;apparaît, aucun signal n&apos;est connecté et aucun fichier annexe n&apos;est écrit.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Your identity&lt;/b&gt;</source>
        <translation>&lt;b&gt;Votre identité&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Your display name and a per-machine ID are attached to every PR you create. No keys, no certificates, no pairing phrase — same trust model as a Git patch.</source>
        <translation>Votre nom d&apos;affichage et un ID propre à l&apos;appareil sont joints à chaque PR que vous créez. Pas de clés, pas de certificats, pas de phrase de jumelage — même modèle de confiance qu&apos;un patch Git.</translation>
    </message>
    <message>
        <source>Display name:</source>
        <translation>Nom d&apos;affichage&#xa0;:</translation>
    </message>
    <message>
        <source>Your display name</source>
        <translation>Votre nom d&apos;affichage</translation>
    </message>
    <message>
        <source>Machine ID:</source>
        <translation>ID de l&apos;appareil&#xa0;:</translation>
    </message>
    <message>
        <source>Regenerate</source>
        <translation>Régénérer</translation>
    </message>
    <message>
        <source>Generate a new machine ID. Existing PRs you already created keep their old ID; new PRs use the new one. Use only if you cloned a VM or want a fresh identity.</source>
        <translation>Génère un nouvel ID d&apos;appareil. Les PR déjà créées conservent leur ancien ID&#xa0;; les nouvelles PR utilisent le nouvel ID. À n&apos;utiliser que si vous avez cloné une VM ou souhaitez une nouvelle identité.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Discord webhook (optional)&lt;/b&gt;</source>
        <translation>&lt;b&gt;Webhook Discord (facultatif)&lt;/b&gt;</translation>
    </message>
    <message>
        <source>If set, every save will POST a Discord embed with the smart-paste token + bundle attachment to this URL. Peers in the channel can copy the token and paste it directly into MidiEditor (Ctrl+V).&lt;br&gt;Get one via Discord: &lt;i&gt;Server settings → Integrations → Webhooks&lt;/i&gt;.</source>
        <translation>Si défini, chaque enregistrement enverra en POST un embed Discord avec le token de collage intelligent + le bundle en pièce jointe à cette URL. Les participants du canal peuvent copier le token et le coller directement dans MidiEditor (Ctrl+V).&lt;br&gt;Obtenez-en un via Discord&#xa0;: &lt;i&gt;Paramètres du serveur → Intégrations → Webhooks&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>Webhook URL:</source>
        <translation>URL du webhook&#xa0;:</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Afficher</translation>
    </message>
    <message>
        <source>Hide</source>
        <translation>Masquer</translation>
    </message>
    <message>
        <source>&lt;b&gt;Hosting&lt;/b&gt;</source>
        <translation>&lt;b&gt;Hébergement&lt;/b&gt;</translation>
    </message>
    <message>
        <source>When you start a Live Session as host, save your file as a copy under &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; first and edit the copy — your original stays untouched. Joining peers always work on a copy; this option gives the host the same safety net.</source>
        <translation>Quand vous démarrez une session en direct en tant qu&apos;hôte, enregistrez d&apos;abord votre fichier en copie sous &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; et modifiez la copie — votre original reste intact. Les participants qui rejoignent travaillent toujours sur une copie&#xa0;; cette option offre le même filet de sécurité à l&apos;hôte.</translation>
    </message>
    <message>
        <source>Work on a copy when hosting (keeps the original safe)</source>
        <translation>Travailler sur une copie lors de l&apos;hébergement (protège l&apos;original)</translation>
    </message>
    <message>
        <source>On by default. Turn off if you want hosting to edit your original file directly (matches the pre-2026-05-07 behaviour).</source>
        <translation>Activé par défaut. Désactivez-le si l&apos;hébergement doit modifier directement votre fichier original (comme avant le 2026-05-07).</translation>
    </message>
    <message>
        <source>&lt;b&gt;WAN Live Session — rendezvous&lt;/b&gt;</source>
        <translation>&lt;b&gt;Session en direct WAN — rendezvous&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tiny stateless service that swaps a 4-character code for the WebRTC offer/answer. After the data channel opens it is no longer touched — your edits flow directly peer-to-peer over DTLS-encrypted WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;The bundled default URL is a shared Cloudflare Worker&lt;/b&gt; with the free-tier limit of ~250 sessions / day across all users of this build combined. Fine for casual use; for guilds / classrooms / heavy daily use deploy your own and paste its URL below. Setup walkthrough is in &lt;code&gt;cloudflare/README.md&lt;/code&gt; next to the source — Cloudflare&apos;s web UI deploy is ~5 minutes, no Node.js needed.</source>
        <translation>Minuscule service sans état qui échange un code de 4 caractères contre l&apos;offre/réponse WebRTC. Une fois le canal de données ouvert, il n&apos;est plus sollicité — vos modifications circulent directement de participant à participant via WebRTC chiffré en DTLS.&lt;br&gt;&lt;br&gt;&lt;b&gt;L&apos;URL par défaut fournie est un Cloudflare Worker partagé&lt;/b&gt; avec la limite de l&apos;offre gratuite d&apos;environ 250 sessions par jour pour tous les utilisateurs de cette version réunis. Suffisant pour un usage occasionnel&#xa0;; pour des guildes, des classes ou un usage quotidien intensif, déployez le vôtre et collez son URL ci-dessous. Le guide de configuration se trouve dans &lt;code&gt;cloudflare/README.md&lt;/code&gt; à côté des sources — le déploiement via l&apos;interface web de Cloudflare prend environ 5 minutes, sans Node.js.</translation>
    </message>
    <message>
        <source>Rendezvous URL:</source>
        <translation>URL du rendezvous&#xa0;:</translation>
    </message>
    <message>
        <source>ICE timeout (ms):</source>
        <translation>Délai ICE (ms)&#xa0;:</translation>
    </message>
    <message>
        <source>How long to wait for ICE candidate gathering before publishing the offer/answer. Default 8000 ms. Lower for faster connect on healthy networks; raise on slow / firewalled networks where STUN takes longer.</source>
        <translation>Durée d&apos;attente de la collecte des candidats ICE avant de publier l&apos;offre/la réponse. 8000 ms par défaut. Réduisez-la pour une connexion plus rapide sur des réseaux sains&#xa0;; augmentez-la sur les réseaux lents ou protégés par un pare-feu où STUN prend plus de temps.</translation>
    </message>
    <message>
        <source>Auto-reconnect on transport failure</source>
        <translation>Reconnexion automatique en cas d&apos;échec du transport</translation>
    </message>
    <message>
        <source>If enabled, the WAN session will automatically retry up to N times when the data channel fails (e.g. transient network blip). Host gets a NEW rendezvous code on each retry; peer reuses the old code (may need a fresh one).</source>
        <translation>Si activé, la session WAN réessaie automatiquement jusqu&apos;à N fois lorsque le canal de données échoue (p. ex. une brève coupure réseau). L&apos;hôte obtient un NOUVEAU code de rendezvous à chaque nouvel essai&#xa0;; le participant réutilise l&apos;ancien code (il peut en falloir un nouveau).</translation>
    </message>
    <message>
        <source>Max retry attempts:</source>
        <translation>Nombre max. de tentatives&#xa0;:</translation>
    </message>
    <message>
        <source>Test connection</source>
        <translation>Tester la connexion</translation>
    </message>
    <message>
        <source>Pairs two WebRTC transports in this process via the configured rendezvous, then connects them through local-network host candidates (no STUN required). Verifies rendezvous reachability and that the local WebRTC + DTLS stack is functional. It does NOT test STUN servers or your NAT — only an actual two-machine session can do that.</source>
        <translation>Jumelle deux transports WebRTC dans ce processus via le rendezvous configuré, puis les connecte par des candidats hôtes du réseau local (sans STUN). Vérifie l&apos;accessibilité du rendezvous et le bon fonctionnement de la pile WebRTC + DTLS locale. Il NE teste PAS les serveurs STUN ni votre NAT — seule une vraie session sur deux machines le peut.</translation>
    </message>
    <message>
        <source>End your live session before running the connection test — the test would close the active data channel.</source>
        <translation>Terminez votre session en direct avant de lancer le test de connexion — le test fermerait le canal de données actif.</translation>
    </message>
    <message>
        <source>Exercises the rendezvous + WebRTC stack with two transports paired in this process. Rendezvous reachability is meaningful here, but the in-process loopback can fail on routers without NAT hairpinning while real two-PC sessions still work — the test surfaces that as an Inconclusive result rather than Failed.</source>
        <translation>Exerce le rendezvous et la pile WebRTC avec deux transports jumelés dans ce processus. L&apos;accessibilité du rendezvous est significative ici, mais la boucle locale dans le processus peut échouer sur des routeurs sans hairpinning NAT alors que de vraies sessions entre deux PC fonctionnent — le test l&apos;indique comme résultat non concluant plutôt que comme échec.</translation>
    </message>
    <message>
        <source>Not run yet.</source>
        <translation>Pas encore exécuté.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Collaboration logging&lt;/b&gt;</source>
        <translation>&lt;b&gt;Journalisation de la collaboration&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Turn this on while reproducing a session issue (sync gap, disconnect, rendezvous error). Logs go to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. The general log level (Qt internals, MIDI engine, AI runner) is configured separately under &lt;i&gt;Settings → Logging&lt;/i&gt;.</source>
        <translation>Activez ceci pour reproduire un problème de session (écart de synchronisation, déconnexion, erreur de rendezvous). Les journaux vont dans &lt;i&gt;midieditor_ai.log&lt;/i&gt; à côté de l&apos;exécutable. Le niveau de journalisation général (internes de Qt, moteur MIDI, exécuteur IA) se règle séparément dans &lt;i&gt;Paramètres → Journalisation&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>Enable verbose collaboration logging</source>
        <translation>Activer la journalisation détaillée de la collaboration</translation>
    </message>
    <message>
        <source>Adds the `midieditor.collab.*=true` rule on top of your global logging level — every collab category logs at every severity, everything else stays at the level you picked in Settings → Logging.</source>
        <translation>Ajoute la règle `midieditor.collab.*=true` par-dessus votre niveau de journalisation global — chaque catégorie de collaboration journalise à tous les niveaux de gravité, tout le reste garde le niveau choisi dans Paramètres → Journalisation.</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Ouvrir le fichier journal</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor or file viewer.</source>
        <translation>Ouvre midieditor_ai.log dans votre éditeur de texte ou visionneuse de fichiers par défaut.</translation>
    </message>
    <message>
        <source>Regenerate machine ID?</source>
        <translation>Régénérer l&apos;ID de l&apos;appareil&#xa0;?</translation>
    </message>
    <message>
        <source>This generates a new machine ID for any future PRs you create.

Existing PR bundles you&apos;ve already exported will keep their original ID. Other peers who recognize you by your old ID will see new PRs as coming from a new (untrusted) machine.

Continue?</source>
        <translation>Ceci génère un nouvel ID d&apos;appareil pour toutes les futures PR que vous créerez.

Les bundles de PR déjà exportés conservent leur ID d&apos;origine. Les autres participants qui vous reconnaissent à votre ancien ID verront les nouvelles PR comme venant d&apos;un nouvel appareil (non fiable).

Continuer&#xa0;?</translation>
    </message>
    <message>
        <source>Testing…</source>
        <translation>Test en cours…</translation>
    </message>
    <message>
        <source>Starting…</source>
        <translation>Démarrage…</translation>
    </message>
    <message>
        <source>Connection works.</source>
        <translation>La connexion fonctionne.</translation>
    </message>
    <message>
        <source>Connection works, slower than expected.</source>
        <translation>La connexion fonctionne, mais plus lentement que prévu.</translation>
    </message>
    <message>
        <source>Test inconclusive — real two-PC sessions may still work.</source>
        <translation>Test non concluant — de vraies sessions entre deux PC peuvent tout de même fonctionner.</translation>
    </message>
    <message>
        <source>Connection failed: %1</source>
        <translation>Échec de la connexion&#xa0;: %1</translation>
    </message>
    <message>
        <source>code:        %1</source>
        <translation>code&#xa0;:       %1</translation>
    </message>
    <message>
        <source>rendezvous:  %1 ms</source>
        <translation>rendezvous&#xa0;: %1 ms</translation>
    </message>
    <message>
        <source>handshake:   %1 ms</source>
        <translation>handshake&#xa0;:  %1 ms</translation>
    </message>
    <message>
        <source>ping rtt:    %1 ms</source>
        <translation>ping rtt&#xa0;:   %1 ms</translation>
    </message>
    <message>
        <source>total:       %1 ms</source>
        <translation>total&#xa0;:      %1 ms</translation>
    </message>
    <message>
        <source>failed at:   %1</source>
        <translation>échec à&#xa0;:    %1</translation>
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
Le rendezvous a fonctionné, mais la boucle locale WebRTC
dans le processus n&apos;a pas abouti. Le test exécute les deux
transports sur la même machine et les connecte via des
candidats hôtes du réseau local — le pare-feu Windows, un antivirus ou un autre
produit de protection des points de terminaison qui bloque l&apos;UDP de l&apos;application
entre processus en est la cause la plus fréquente.
→ Les vraies sessions WAN utilisent un autre chemin réseau, donc
  elles peuvent tout de même fonctionner — vérifiez en hébergeant sur un PC et
  en rejoignant depuis un autre. Si vous voulez que le test dans le processus
  réussisse, autorisez le trafic UDP de cette application dans votre pare-feu.</translation>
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
L&apos;URL du rendezvous est joignable depuis votre navigateur mais pas
depuis cette application — c&apos;est la signature classique du «&#xa0;blocage silencieux
par le pare-feu&#xa0;»&#xa0;: HTTPS sortant abandonné sans invite «&#xa0;autoriser cette
application&#xa0;». Deux pistes à essayer&#xa0;:
  1) Sécurité Windows → Pare-feu et protection du réseau →
     «&#xa0;Autoriser une application via le pare-feu&#xa0;» → ajouter MidiEditorAI.exe
     (Privé + Public).
  2) Si vous avez un antivirus tiers (Bitdefender, Norton,
     Kaspersky, etc.), ajoutez une exception pour le .exe.
Astuce navigateur&#xa0;: ouvrez l&apos;URL ci-dessus dans votre navigateur. Si le
navigateur affiche du JSON mais que ce test échoue, il s&apos;agit presque
certainement d&apos;un blocage sortant visant précisément le .exe.</translation>
    </message>
    <message>
        <source>
Rendezvous service unreachable. Check the URL in
Settings → Collaboration → WAN Live Session — rendezvous,
or your firewall / proxy if the URL is correct.</source>
        <translation>
Service de rendezvous injoignable. Vérifiez l&apos;URL dans
Paramètres → Collaboration → Session en direct WAN — rendezvous,
ou votre pare-feu / proxy si l&apos;URL est correcte.</translation>
    </message>
    <message>
        <source>
Test exceeded its overall budget. If your network is
slow, raise ICE timeout in the WAN Live Session section
above and try again.</source>
        <translation>
Le test a dépassé son budget global. Si votre réseau est
lent, augmentez le délai ICE dans la section Session en direct WAN
ci-dessus et réessayez.</translation>
    </message>
</context>
<context>
    <name>CompleteMidiSetupDialog</name>
    <message>
        <source>No Sound?</source>
        <translation>Pas de son&#xa0;?</translation>
    </message>
    <message>
        <source>&lt;h1&gt;Complete MIDI Setup&lt;/h1&gt;</source>
        <translation>&lt;h1&gt;Terminer la configuration MIDI&lt;/h1&gt;</translation>
    </message>
    <message>
        <source>It appears that you did not complete your midi setup!</source>
        <translation>Il semble que vous n&apos;ayez pas terminé votre configuration MIDI&#xa0;!</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Output is not connected&lt;/h3&gt;&lt;p&gt;In order to play your music, you have to connect MidiEditor to a midi device (on your computer or externally) which can play your sounds.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;La sortie n&apos;est pas connectée&lt;/h3&gt;&lt;p&gt;Pour jouer votre musique, vous devez connecter MidiEditor à un périphérique MIDI (sur votre ordinateur ou externe) capable de jouer vos sons.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Input is not connected&lt;/h3&gt;&lt;p&gt;In order to record music, MidiEditor must be connected to a midi device that you will record music on.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;L&apos;entrée n&apos;est pas connectée&lt;/h3&gt;&lt;p&gt;Pour enregistrer de la musique, MidiEditor doit être connecté à un périphérique MIDI sur lequel vous jouerez.&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;Please refer to the manual for further instructions.&lt;p/&gt;</source>
        <translation>&lt;p&gt;Consultez le manuel pour plus d&apos;instructions.&lt;p/&gt;</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Paramètres</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
</context>
<context>
    <name>ComposeFrame</name>
    <message>
        <source>None</source>
        <comment>drum kit</comment>
        <translation>Aucun</translation>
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
        <translation>Électronique</translation>
    </message>
    <message>
        <source>Jazz</source>
        <comment>drum kit</comment>
        <translation>Jazz</translation>
    </message>
    <message>
        <source>Orchestra</source>
        <comment>drum kit</comment>
        <translation>Orchestre</translation>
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
        <translation>Balais</translation>
    </message>
</context>
<context>
    <name>ControlChangeSettingsWidget</name>
    <message>
        <source>Control Changes</source>
        <translation>Control Changes</translation>
    </message>
    <message>
        <source>Edit the names of Control Change (CC) messages.</source>
        <translation>Modifier les noms des messages Control Change (CC).</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Effacer la configuration</translation>
    </message>
    <message>
        <source>Reset to default names</source>
        <translation>Rétablir les noms par défaut</translation>
    </message>
    <message>
        <source>CC #</source>
        <translation>CC #</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nom</translation>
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
        <translation>Le Creator de MidiPilot travaille déjà sur des mesures (une génération ou un choix) - terminez d&apos;abord cela.</translation>
    </message>
    <message>
        <source>No document or no bars to write.</source>
        <translation>Aucun document ou aucune mesure à écrire.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Une génération est en cours - attendez qu&apos;elle se termine.</translation>
    </message>
    <message>
        <source>The meter changes inside these bars (at bar %1) - write the bars before and after the change separately.</source>
        <translation>La signature rythmique change dans ces mesures (à la mesure %1) - écrivez séparément les mesures avant et après le changement.</translation>
    </message>
    <message>
        <source>The bars before bar %1 cannot be the model&apos;s prompt: %2</source>
        <translation>Les mesures avant la mesure %1 ne peuvent pas servir de prompt au modèle&#xa0;: %2</translation>
    </message>
    <message>
        <source>Nothing plays before or in bar %1 - name the channels to write (a new track: add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.</source>
        <translation>Rien ne joue avant ou dans la mesure %1 - nommez les canaux à écrire (pour une nouvelle piste&#xa0;: add_instrument_track d&apos;abord), ou composez quelque chose de nouveau dans l&apos;onglet MidiCreator ou dans le Song Plan.</translation>
    </message>
    <message numerus="yes">
        <source>No track of the document plays the channel(s) %1 - nothing could be written there.</source>
        <translation>
            <numerusform>Aucune piste du document ne joue le canal %1 - rien n&apos;a pu y être écrit.</numerusform>
            <numerusform>Aucune piste du document ne joue les canaux %1 - rien n&apos;a pu y être écrit.</numerusform>
        </translation>
    </message>
    <message>
        <source>The MIDI model writes bars %1-%2 (%3) - %4...</source>
        <translation>Le modèle MIDI écrit les mesures %1-%2 (%3) - %4...</translation>
    </message>
    <message>
        <source>MidiPilot (Creator)</source>
        <translation>MidiPilot (Creator)</translation>
    </message>
    <message>
        <source>The model returned no variants.</source>
        <translation>Le modèle n&apos;a renvoyé aucune variante.</translation>
    </message>
    <message>
        <source>New variants could not be made (%1) - the earlier ones are on offer again.</source>
        <translation>Impossible de créer de nouvelles variantes (%1) - les précédentes sont de nouveau proposées.</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Le document a été fermé.</translation>
    </message>
    <message>
        <source>new bars</source>
        <translation>nouvelles mesures</translation>
    </message>
    <message>
        <source>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep none.</source>
        <translation>&lt;b&gt;MidiPilot Creator&#xa0;: %1&lt;/b&gt; - mesures %2-%3 (%4)%5. Écoutez les variantes, puis utilisez-en une ou n&apos;en gardez aucune.</translation>
    </message>
    <message>
        <source>, composed new (nothing plays before)</source>
        <translation>, composition nouvelle (rien ne joue avant)</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document - MidiPilot hears which one.</source>
        <translation>Conserve la variante sélectionnée dans le document - MidiPilot sait laquelle.</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document; more runs then write the bars it leaves empty at the end - MidiPilot hears which one.</source>
        <translation>Conserve la variante sélectionnée dans le document&#xa0;; d&apos;autres exécutions écrivent alors les mesures qu&apos;elle laisse vides à la fin - MidiPilot sait laquelle.</translation>
    </message>
    <message>
        <source>Keep None</source>
        <translation>Ne rien garder</translation>
    </message>
    <message>
        <source>Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.</source>
        <translation>Retire la variante&#xa0;: les mesures redeviennent comme avant. MidiPilot sait qu&apos;aucune n&apos;a été conservée.</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting and the selected one stays in the bars for listening. &quot;Show Pick Window&quot; (right-click the piano roll&apos;s ruler) opens it again; Keep None or MidiPilot&apos;s Stop ends the pick.</source>
        <translation>Masque cette fenêtre - les variantes restent en attente et la variante sélectionnée reste dans les mesures pour l&apos;écoute. «&#xa0;Afficher la fenêtre de choix&#xa0;» (clic droit sur la règle du piano roll) la rouvre&#xa0;; Ne rien garder ou Stop de MidiPilot met fin au choix.</translation>
    </message>
    <message>
        <source>Pick a Variant - MidiPilot Creator</source>
        <translation>Choisir une variante - MidiPilot Creator</translation>
    </message>
    <message>
        <source>The variants keep waiting for your pick - right-click the piano roll&apos;s ruler: Show Pick Window. Keep None there, or Stop in MidiPilot, ends the pick.</source>
        <translation>Les variantes attendent votre choix - clic droit sur la règle du piano roll&#xa0;: Afficher la fenêtre de choix. Ne rien garder là, ou Stop dans MidiPilot, met fin au choix.</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (v%4)</source>
        <translation>%1 Creator&#xa0;: mesures %2-%3 (v%4)</translation>
    </message>
    <message>
        <source>No variants wait for a pick.</source>
        <translation>Aucune variante n&apos;attend de choix.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>La variante %1 n&apos;existe pas.</translation>
    </message>
    <message>
        <source>The document&apos;s meter changed since the variants were made - they no longer fit bars %1-%2. Keep None, then ask again for the bars as they are now.</source>
        <translation>La signature rythmique du document a changé depuis la création des variantes - elles ne conviennent plus aux mesures %1-%2. Choisissez Ne rien garder, puis redemandez les mesures telles qu&apos;elles sont maintenant.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the written channels - pick another one.</source>
        <translation>v%1 ne contient rien pour les canaux écrits - choisissez-en une autre.</translation>
    </message>
    <message>
        <source>v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars %2-%3 (%4)...</source>
        <translation>v%1 est conservée&#xa0;; elle s&apos;arrête avant la mesure %2. Le modèle MIDI la prolonge à partir de là et écrit les mesures %2-%3 (%4)...</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (end, v%4)</source>
        <translation>%1 Creator&#xa0;: mesures %2-%3 (fin, v%4)</translation>
    </message>
    <message>
        <source>%1 Creator: remove empty track</source>
        <translation>%1 Creator&#xa0;: supprimer la piste vide</translation>
    </message>
    <message>
        <source>The MIDI model writes new variants for bars %1-%2...</source>
        <translation>Le modèle MIDI écrit de nouvelles variantes pour les mesures %1-%2...</translation>
    </message>
    <message numerus="yes">
        <source>MidiPilot&apos;s Creator stopped: the empty track(s) %1 made for this part were removed again (Undo brings them back).</source>
        <translation>
            <numerusform>Le Creator de MidiPilot s&apos;est arrêté&#xa0;: la piste vide %1 créée pour cette partie a été supprimée (Annuler la rétablit).</numerusform>
            <numerusform>Le Creator de MidiPilot s&apos;est arrêté&#xa0;: les pistes vides %1 créées pour cette partie ont été supprimées (Annuler les rétablit).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>the voices the model writes for</comment>
        <translation>
            <numerusform>%n voix</numerusform>
            <numerusform>%n voix</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model writes about %n bar(s) per run for %1</source>
        <translation>
            <numerusform>le modèle écrit environ %n mesure par exécution pour %1</numerusform>
            <numerusform>le modèle écrit environ %n mesures par exécution pour %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model continues every instrument that plays before the bars (%1), not only the written channels, and writes about %n bar(s) of that per run</source>
        <translation>
            <numerusform>le modèle prolonge chaque instrument qui joue avant les mesures (%1), pas seulement les canaux écrits, et écrit environ %n mesure de cela par exécution</numerusform>
            <numerusform>le modèle prolonge chaque instrument qui joue avant les mesures (%1), pas seulement les canaux écrits, et écrit environ %n mesures de cela par exécution</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, then for the next bars from there.</source>
        <translation>
            <numerusform>%n mesure est trop nombreuse&#xa0;: %1, et une plage s&apos;écrit en %2 au maximum. Demandez %3, puis les mesures suivantes à partir de là.</numerusform>
            <numerusform>%n mesures sont trop nombreuses&#xa0;: %1, et une plage s&apos;écrit en %2 au maximum. Demandez %3, puis les mesures suivantes à partir de là.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from there.</source>
        <translation>
            <numerusform>%n mesure est trop nombreuse pour une exécution&#xa0;: %1. Demandez %2, puis les mesures suivantes à partir de là.</numerusform>
            <numerusform>%n mesures sont trop nombreuses pour une exécution&#xa0;: %1. Demandez %2, puis les mesures suivantes à partir de là.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it to bar %2.</source>
        <translation>
            <numerusform>Une exécution écrit environ %1 de ces %n mesure&#xa0;: après que vous avez utilisé une variante, d&apos;autres exécutions la prolongent jusqu&apos;à la mesure %2.</numerusform>
            <numerusform>Une exécution écrit environ %1 de ces %n mesures&#xa0;: après que vous avez utilisé une variante, d&apos;autres exécutions la prolongent jusqu&apos;à la mesure %2.</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>à partir de sa mesure %1 (décompte ignoré), %2</translation>
    </message>
</context>
<context>
    <name>CreatorTools</name>
    <message>
        <source>%1 Creator: new track - %2</source>
        <translation>%1 Creator&#xa0;: nouvelle piste - %2</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsDialog</name>
    <message>
        <source>Delete Overlaps</source>
        <translation>Supprimer les chevauchements</translation>
    </message>
    <message>
        <source>Delete Mode</source>
        <translation>Mode de suppression</translation>
    </message>
    <message>
        <source>Delete Overlaps (Mono)</source>
        <translation>Supprimer les chevauchements (mono)</translation>
    </message>
    <message>
        <source>Delete Overlaps (Poly)</source>
        <translation>Supprimer les chevauchements (poly)</translation>
    </message>
    <message>
        <source>Delete Doubles</source>
        <translation>Supprimer les doublons</translation>
    </message>
    <message>
        <source>Boundary Options</source>
        <translation>Options de limites</translation>
    </message>
    <message>
        <source>Respect track boundaries</source>
        <translation>Respecter les limites des pistes</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same track.
When unchecked: Process overlaps across all selected tracks.</source>
        <translation>Si coché&#xa0;: ne traiter que les chevauchements au sein d&apos;une même piste.
Si décoché&#xa0;: traiter les chevauchements sur toutes les pistes sélectionnées.</translation>
    </message>
    <message>
        <source>Respect channel boundaries</source>
        <translation>Respecter les limites des canaux</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same MIDI channel.
When unchecked: Process overlaps across all channels.</source>
        <translation>Si coché&#xa0;: ne traiter que les chevauchements au sein d&apos;un même canal MIDI.
Si décoché&#xa0;: traiter les chevauchements sur tous les canaux.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Removes overlapping notes of the same pitch. When notes of the same pitch overlap, longer notes are preserved and shorter overlapping notes are removed or shortened. This is useful for cleaning up duplicate notes or notes hidden under long sustains.</source>
        <translation>Supprime les notes qui se chevauchent à la même hauteur. Quand des notes de même hauteur se chevauchent, les notes les plus longues sont conservées et les notes chevauchantes plus courtes sont supprimées ou raccourcies. Utile pour nettoyer des notes en double ou des notes cachées sous de longs sustains.</translation>
    </message>
    <message>
        <source>Makes the part monophonic by shortening all overlapping notes regardless of pitch. No two notes will overlap after this operation. This is useful for preparing parts for monophonic synthesizers or removing unwanted overlaps in solo lines.</source>
        <translation>Rend la partie monophonique en raccourcissant toutes les notes qui se chevauchent, quelle que soit leur hauteur. Aucune note ne se chevauchera après cette opération. Utile pour préparer des parties pour synthétiseurs monophoniques ou supprimer des chevauchements indésirables dans des lignes solo.</translation>
    </message>
    <message>
        <source>Removes notes that are exact duplicates (same pitch, start time, end time, and duration). This is useful for cleaning up accidentally duplicated notes or MIDI recording artifacts.</source>
        <translation>Supprime les notes qui sont des doublons exacts (même hauteur, même début, même fin et même durée). Utile pour nettoyer des notes dupliquées par accident ou des artefacts d&apos;enregistrement MIDI.</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsTool</name>
    <message>
        <source>Delete overlaps (mono)</source>
        <translation>Supprimer les chevauchements (mono)</translation>
    </message>
    <message>
        <source>Delete overlaps (poly)</source>
        <translation>Supprimer les chevauchements (poly)</translation>
    </message>
    <message>
        <source>Delete doubles</source>
        <translation>Supprimer les doublons</translation>
    </message>
</context>
<context>
    <name>DownloadSoundFontDialog</name>
    <message>
        <source>FFXIV Bard SoundFont (C3-C6 Fixed)</source>
        <translation>SoundFont de barde FFXIV (C3-C6 fixe)</translation>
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
        <translation>SoundFont de barde FFXIV (normal)</translation>
    </message>
    <message>
        <source>Commodore 64 / SID (C64 Mode)</source>
        <translation>Commodore 64 / SID (mode C64)</translation>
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
        <translation>MS Basic v2.0 (non compressé)</translation>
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
        <translation>MS Basic (non compressé)</translation>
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
        <translation>MuseScore_General (non compressé)</translation>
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
        <translation>Télécharger des SoundFonts</translation>
    </message>
    <message>
        <source>Select a SoundFont to download and install automatically.
Files will be saved to the soundfonts folder.</source>
        <translation>Choisissez un SoundFont à télécharger et à installer automatiquement.
Les fichiers seront enregistrés dans le dossier soundfonts.</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nom</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Taille</translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Format</translation>
    </message>
    <message>
        <source>Show Legacy SoundFonts</source>
        <translation>Afficher les SoundFonts anciens</translation>
    </message>
    <message>
        <source>Find More Online...</source>
        <translation>En trouver d&apos;autres en ligne...</translation>
    </message>
    <message>
        <source>Download Selected</source>
        <translation>Télécharger la sélection</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>Already Downloaded</source>
        <translation>Déjà téléchargé</translation>
    </message>
    <message>
        <source>This SoundFont is already downloaded.</source>
        <translation>Ce SoundFont est déjà téléchargé.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message>
        <source>Could not create file for writing:
%1</source>
        <translation>Impossible de créer le fichier en écriture&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Téléchargement de %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Télécharger</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Échec du téléchargement</translation>
    </message>
    <message>
        <source>Could not write to file:
%1

%2</source>
        <translation>Impossible d&apos;écrire dans le fichier&#xa0;:
%1

%2</translation>
    </message>
    <message>
        <source>Failed to download SoundFont: %1</source>
        <translation>Échec du téléchargement du SoundFont&#xa0;: %1</translation>
    </message>
    <message>
        <source>Extraction Complete</source>
        <translation>Extraction terminée</translation>
    </message>
    <message>
        <source>ZIP file extracted successfully. Proceeding to add SoundFont.</source>
        <translation>Fichier ZIP extrait avec succès. Poursuite de l&apos;ajout du SoundFont.</translation>
    </message>
    <message>
        <source>Extraction Failed</source>
        <translation>Échec de l&apos;extraction</translation>
    </message>
    <message>
        <source>Downloaded the ZIP, but could not extract the SF2 file automatically. You may need to unzip it manually.</source>
        <translation>ZIP téléchargé, mais le fichier SF2 n&apos;a pas pu être extrait automatiquement. Vous devrez peut-être le décompresser manuellement.</translation>
    </message>
    <message>
        <source>Download Complete</source>
        <translation>Téléchargement terminé</translation>
    </message>
    <message>
        <source>SoundFont saved successfully and added to your configuration.</source>
        <translation>SoundFont enregistré avec succès et ajouté à votre configuration.</translation>
    </message>
    <message>
        <source>%1 (Downloaded)</source>
        <translation>%1 (téléchargé)</translation>
    </message>
</context>
<context>
    <name>EraserTool</name>
    <message>
        <source>Remove event</source>
        <translation>Supprimer l&apos;événement</translation>
    </message>
</context>
<context>
    <name>EventMoveTool</name>
    <message>
        <source>Move events</source>
        <translation>Déplacer des événements</translation>
    </message>
</context>
<context>
    <name>EventTool</name>
    <message numerus="yes">
        <source>Paste %n event(s)</source>
        <translation>
            <numerusform>Coller %n événement</numerusform>
            <numerusform>Coller %n événements</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n event(s) from shared clipboard</source>
        <translation>
            <numerusform>Coller %n événement depuis le presse-papiers partagé</numerusform>
            <numerusform>Coller %n événements depuis le presse-papiers partagé</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto another channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n changement de programme non collé sur un autre canal - le canal garde son instrument</numerusform>
            <numerusform>%n changements de programme non collés sur un autre canal - le canal garde son instrument</numerusform>
        </translation>
    </message>
    <message>
        <source>All pasted notes are already present here - nothing pasted</source>
        <translation>Toutes les notes collées sont déjà présentes ici - rien n&apos;a été collé</translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n event(s) (%1 skipped)</source>
        <translation>
            <numerusform>%n événement collé (ignorés&#xa0;: %1)</numerusform>
            <numerusform>%n événements collés (ignorés&#xa0;: %1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n already-present note(s)</source>
        <comment>Pasted %n event(s) (%1 skipped)</comment>
        <translation>
            <numerusform>%n note déjà présente</numerusform>
            <numerusform>%n notes déjà présentes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto the edit channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n changement de programme non collé sur le canal d&apos;édition - le canal garde son instrument</numerusform>
            <numerusform>%n changements de programme non collés sur le canal d&apos;édition - le canal garde son instrument</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to track %1</source>
        <translation>
            <numerusform>Copier %n événement vers la piste %1</numerusform>
            <numerusform>Copier %n événements vers la piste %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to channel %1</source>
        <translation>
            <numerusform>Copier %n événement vers le canal %1</numerusform>
            <numerusform>Copier %n événements vers le canal %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>EventWidget</name>
    <message>
        <source>Property</source>
        <translation>Propriété</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valeur</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>Type</translation>
    </message>
    <message>
        <source>Midi Event</source>
        <translation>Événement MIDI</translation>
    </message>
    <message>
        <source>Channel Pressure Event</source>
        <translation>Événement Aftertouch de canal</translation>
    </message>
    <message>
        <source>Control Change Event</source>
        <translation>Événement Control Change</translation>
    </message>
    <message>
        <source>Key Pressure Event</source>
        <translation>Événement Aftertouch polyphonique</translation>
    </message>
    <message>
        <source>Key Signature Event</source>
        <translation>Événement Armure</translation>
    </message>
    <message>
        <source>Note On/Off Event</source>
        <translation>Événement Note On/Off</translation>
    </message>
    <message>
        <source>Pitch Bend Event</source>
        <translation>Événement Pitch Bend</translation>
    </message>
    <message>
        <source>Program Change Event</source>
        <translation>Événement de changement de programme</translation>
    </message>
    <message>
        <source>Sysex Event</source>
        <translation>Événement SysEx</translation>
    </message>
    <message>
        <source>Text Event</source>
        <translation>Événement texte</translation>
    </message>
    <message>
        <source>Time Signature Event</source>
        <translation>Événement de signature rythmique</translation>
    </message>
    <message>
        <source>Unknown Event</source>
        <translation>Événement inconnu</translation>
    </message>
    <message>
        <source>On Tick</source>
        <translation>Tick de début</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Canal</translation>
    </message>
    <message>
        <source>Control</source>
        <translation>Contrôle</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Note</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>Touche</translation>
    </message>
    <message>
        <source>Off Tick</source>
        <translation>Tick de fin</translation>
    </message>
    <message>
        <source>Duration</source>
        <translation>Durée</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Vélocité</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programme</translation>
    </message>
    <message>
        <source>Data</source>
        <translation>Données</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Texte</translation>
    </message>
    <message>
        <source>Numerator</source>
        <translation>Numérateur</translation>
    </message>
    <message>
        <source>Denominator</source>
        <translation>Dénominateur</translation>
    </message>
    <message>
        <source>Track</source>
        <translation>Piste</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Tempo Change Event</source>
        <translation>Événement de changement de tempo</translation>
    </message>
    <message>
        <source>Edited on tick</source>
        <translation>Tick de début modifié</translation>
    </message>
    <message>
        <source>Edited off tick</source>
        <translation>Tick de fin modifié</translation>
    </message>
    <message>
        <source>Edited duration</source>
        <translation>Durée modifiée</translation>
    </message>
    <message>
        <source>Edited value</source>
        <translation>Valeur modifiée</translation>
    </message>
    <message>
        <source>Edited channel</source>
        <translation>Canal modifié</translation>
    </message>
    <message>
        <source>Edited control</source>
        <translation>Contrôle modifié</translation>
    </message>
    <message>
        <source>Edited note</source>
        <translation>Note modifiée</translation>
    </message>
    <message>
        <source>Edited key</source>
        <translation>Touche modifiée</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Vélocité modifiée</translation>
    </message>
    <message>
        <source>Edited program</source>
        <translation>Programme modifié</translation>
    </message>
    <message>
        <source>Edited data</source>
        <translation>Données modifiées</translation>
    </message>
    <message>
        <source>Edited tempo</source>
        <translation>Tempo modifié</translation>
    </message>
    <message>
        <source>Edited type</source>
        <translation>Type modifié</translation>
    </message>
    <message>
        <source>Edited text</source>
        <translation>Texte modifié</translation>
    </message>
    <message>
        <source>Edited numerator</source>
        <translation>Numérateur modifié</translation>
    </message>
    <message>
        <source>Edited denominator</source>
        <translation>Dénominateur modifié</translation>
    </message>
    <message>
        <source>Edited track</source>
        <translation>Piste modifiée</translation>
    </message>
    <message>
        <source>Edited event</source>
        <translation>Événement modifié</translation>
    </message>
</context>
<context>
    <name>EventWidgetDelegate</name>
    <message>
        <source>The data must not contain byte 0xF7 (End of SysEx)</source>
        <translation>Les données ne doivent pas contenir l&apos;octet 0xF7 (fin de SysEx)</translation>
    </message>
    <message>
        <source>The entered type refers to known Meta Event (%1)</source>
        <extracomment>%1 is the event type&apos;s name as the MIDI file names it (English, e.g. &quot;Text Event&quot;)</extracomment>
        <translation>Le type saisi correspond à un méta-événement connu (%1)</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
</context>
<context>
    <name>ExplodeChordsDialog</name>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Séparer les accords en pistes</translation>
    </message>
    <message>
        <source>Chord Detection Strategy</source>
        <translation>Stratégie de détection des accords</translation>
    </message>
    <message>
        <source>Same start tick</source>
        <translation>Même tick de début</translation>
    </message>
    <message>
        <source>Same start tick &amp; note length</source>
        <translation>Même tick de début et même longueur de note</translation>
    </message>
    <message>
        <source>How to identify which notes belong to the same chord</source>
        <translation>Comment identifier les notes qui appartiennent au même accord</translation>
    </message>
    <message>
        <source>Grouping Mode</source>
        <translation>Mode de regroupement</translation>
    </message>
    <message>
        <source>Group equal parts (voices) into tracks</source>
        <translation>Regrouper les parties égales (voix) en pistes</translation>
    </message>
    <message>
        <source>Each chord into separate track</source>
        <translation>Chaque accord dans une piste distincte</translation>
    </message>
    <message>
        <source>All chords into single track</source>
        <translation>Tous les accords dans une seule piste</translation>
    </message>
    <message>
        <source>How to organize the separated chord notes into new tracks</source>
        <translation>Comment organiser les notes d&apos;accord séparées en nouvelles pistes</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Paramètres</translation>
    </message>
    <message>
        <source>Minimum simultaneous notes:</source>
        <translation>Nombre minimal de notes simultanées&#xa0;:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Options</translation>
    </message>
    <message>
        <source>Insert new tracks at end of track list</source>
        <translation>Insérer les nouvelles pistes à la fin de la liste des pistes</translation>
    </message>
    <message>
        <source>When unchecked, new tracks are inserted directly below the source track</source>
        <translation>Si décoché, les nouvelles pistes sont insérées juste sous la piste source</translation>
    </message>
    <message>
        <source>Keep original notes on source track</source>
        <translation>Conserver les notes d&apos;origine sur la piste source</translation>
    </message>
    <message>
        <source>When checked, chord notes are copied instead of moved</source>
        <translation>Si coché, les notes d&apos;accord sont copiées au lieu d&apos;être déplacées</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>Aperçu</translation>
    </message>
    <message>
        <source>Analysis: ...</source>
        <translation>Analyse&#xa0;: ...</translation>
    </message>
    <message>
        <source>No chords found matching the criteria.</source>
        <translation>Aucun accord trouvé correspondant aux critères.</translation>
    </message>
    <message numerus="yes">
        <source>Found %n chord group(s) with up to %1.
Will create %2.</source>
        <translation>
            <numerusform>%n groupe d&apos;accords trouvé avec jusqu&apos;à %1.
Créera %2.</numerusform>
            <numerusform>%n groupes d&apos;accords trouvés avec jusqu&apos;à %1.
Créera %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>Found %n chord group(s) with up to %1.</comment>
        <translation>
            <numerusform>%n voix</numerusform>
            <numerusform>%n voix</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n new track(s)</source>
        <comment>Will create %2.</comment>
        <translation>
            <numerusform>%n nouvelle piste</numerusform>
            <numerusform>%n nouvelles pistes</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ExportDialog</name>
    <message>
        <source>Export Audio</source>
        <translation>Exporter l&apos;audio</translation>
    </message>
    <message>
        <source>(no file)</source>
        <translation>(aucun fichier)</translation>
    </message>
    <message>
        <source>Source: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Source&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Duration: %1:%2</source>
        <translation>Durée&#xa0;: %1:%2</translation>
    </message>
    <message>
        <source>Exporting: &lt;b&gt;Original SID&lt;/b&gt; (authentic Commodore 64 emulation)</source>
        <translation>Exportation&#xa0;: &lt;b&gt;SID d&apos;origine&lt;/b&gt; (émulation Commodore 64 authentique)</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Plage</translation>
    </message>
    <message>
        <source>Full song</source>
        <translation>Morceau entier</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Sélection</translation>
    </message>
    <message>
        <source>Custom range (measures):</source>
        <translation>Plage personnalisée (mesures)&#xa0;:</translation>
    </message>
    <message>
        <source>From: </source>
        <translation>De&#xa0;: </translation>
    </message>
    <message>
        <source>To: </source>
        <translation>À&#xa0;: </translation>
    </message>
    <message>
        <source>Format</source>
        <translation>Format</translation>
    </message>
    <message>
        <source>Format:</source>
        <translation>Format&#xa0;:</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Qualité&#xa0;:</translation>
    </message>
    <message>
        <source>OGG Quality:</source>
        <translation>Qualité OGG&#xa0;:</translation>
    </message>
    <message>
        <source>Bitrate:</source>
        <translation>Débit binaire&#xa0;:</translation>
    </message>
    <message>
        <source>128 kbps (small file)</source>
        <translation>128 kbps (petit fichier)</translation>
    </message>
    <message>
        <source>192 kbps (recommended)</source>
        <translation>192 kbps (recommandé)</translation>
    </message>
    <message>
        <source>256 kbps (high quality)</source>
        <translation>256 kbps (haute qualité)</translation>
    </message>
    <message>
        <source>320 kbps (maximum)</source>
        <translation>320 kbps (maximum)</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Options</translation>
    </message>
    <message>
        <source>Include reverb tail (2s after last note)</source>
        <translation>Inclure la queue de réverbération (2 s après la dernière note)</translation>
    </message>
    <message>
        <source>&lt;i&gt;No SoundFont set - add one in Settings &amp;gt; Midi I/O&lt;/i&gt;</source>
        <translation>&lt;i&gt;Aucun SoundFont défini - ajoutez-en un dans Paramètres &amp;gt; Entrées/sorties MIDI&lt;/i&gt;</translation>
    </message>
    <message>
        <source>SoundFont: %1</source>
        <translation>SoundFont&#xa0;: %1</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;i&gt;Rendered with the built-in FluidSynth and these SoundFonts - the selected MIDI output only plays live.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;Rendu avec le FluidSynth intégré et ces SoundFonts - la sortie MIDI sélectionnée ne joue qu&apos;en direct.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Authentic SID render - no SoundFont needed&lt;/i&gt;</source>
        <translation>&lt;i&gt;Rendu SID authentique - aucun SoundFont nécessaire&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Export...</source>
        <translation>Exporter...</translation>
    </message>
    <message>
        <source>WAV — Uncompressed PCM (.wav)</source>
        <translation>WAV — PCM non compressé (.wav)</translation>
    </message>
    <message>
        <source>FLAC — Lossless Compressed (.flac)</source>
        <translation>FLAC — Compression sans perte (.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis — Lossy Compressed (.ogg)</source>
        <translation>OGG Vorbis — Compression avec perte (.ogg)</translation>
    </message>
    <message>
        <source>MP3 — Lossy Compressed (.mp3)</source>
        <translation>MP3 — Compression avec perte (.mp3)</translation>
    </message>
    <message>
        <source>Draft (16-bit, 22050 Hz)</source>
        <translation>Brouillon (16 bits, 22050 Hz)</translation>
    </message>
    <message>
        <source>CD Quality (16-bit, 44100 Hz)</source>
        <translation>Qualité CD (16 bits, 44100 Hz)</translation>
    </message>
    <message>
        <source>Studio (24-bit, 48000 Hz)</source>
        <translation>Studio (24 bits, 48000 Hz)</translation>
    </message>
    <message>
        <source>Hi-Res (24-bit, 96000 Hz)</source>
        <translation>Haute résolution (24 bits, 96000 Hz)</translation>
    </message>
    <message>
        <source>Estimated file size: ~%1</source>
        <translation>Taille de fichier estimée&#xa0;: ~%1</translation>
    </message>
    <message>
        <source>Invalid Range</source>
        <translation>Plage non valide</translation>
    </message>
    <message>
        <source>The first measure of the export range must not be after the last measure.</source>
        <translation>La première mesure de la plage d&apos;export ne doit pas être après la dernière mesure.</translation>
    </message>
    <message>
        <source>Add a SoundFont in Settings &gt; Midi I/O first</source>
        <translation>Ajoutez d&apos;abord un SoundFont dans Paramètres &gt; Entrées/sorties MIDI</translation>
    </message>
    <message>
        <source>Selection (Measure %1–%2, %3:%4–%5:%6)</source>
        <translation>Sélection (mesure %1–%2, %3:%4–%5:%6)</translation>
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
        <translation>Tous les fichiers (*)</translation>
    </message>
    <message numerus="yes">
        <source>SoundFont: %1 (+%n more)</source>
        <translation>
            <numerusform>SoundFont&#xa0;: %1 (+%n autre)</numerusform>
            <numerusform>SoundFont&#xa0;: %1 (+%n autres)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVChannelFixer</name>
    <message>
        <source>No FFXIV instrument names detected. Track names must match FFXIV instruments (e.g. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</source>
        <translation>Aucun nom d&apos;instrument FFXIV détecté. Les noms de piste doivent correspondre à des instruments FFXIV (p. ex. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>No tracks in file.</source>
        <translation>Aucune piste dans le fichier.</translation>
    </message>
    <message>
        <source>%1 and %2 more</source>
        <translation>%1 et %2 autres</translation>
    </message>
    <message>
        <source>Track %1 is not an FFXIV instrument - rename it first.</source>
        <translation>La piste %1 n&apos;est pas un instrument FFXIV - renommez-la d&apos;abord.</translation>
    </message>
    <message>
        <source>Tracks %1 are not FFXIV instruments - rename them first.</source>
        <translation>Les pistes %1 ne sont pas des instruments FFXIV - renommez-les d&apos;abord.</translation>
    </message>
    <message numerus="yes">
        <source>This file has melodic tracks with notes beyond track 16 (MIDI has only 16 channels) - %1 would merge them onto channel 15. Use %2 instead, or merge tracks first. (%n track(s) with notes)</source>
        <translation>
            <numerusform>Ce fichier contient des pistes mélodiques avec des notes au-delà de la piste 16 (MIDI n&apos;a que 16 canaux) - %1 les fusionnerait sur le canal 15. Utilisez plutôt %2, ou fusionnez d&apos;abord les pistes. (%n piste avec des notes)</numerusform>
            <numerusform>Ce fichier contient des pistes mélodiques avec des notes au-delà de la piste 16 (MIDI n&apos;a que 16 canaux) - %1 les fusionnerait sur le canal 15. Utilisez plutôt %2, ou fusionnez d&apos;abord les pistes. (%n pistes avec des notes)</numerusform>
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
        <translation>Séparation de batterie FFXIV</translation>
    </message>
    <message>
        <source>Split the drum kit (channel 10) into separate FFXIV percussion tracks.</source>
        <translation>Sépare le kit de batterie (canal 10) en pistes de percussions FFXIV distinctes.</translation>
    </message>
    <message>
        <source>Pitch mapping</source>
        <translation>Correspondance des hauteurs</translation>
    </message>
    <message>
        <source>Keep GM drum notes (tracks stay on channel 10)</source>
        <translation>Conserver les notes de batterie GM (les pistes restent sur le canal 10)</translation>
    </message>
    <message>
        <source>Edit kits...</source>
        <translation>Modifier les kits...</translation>
    </message>
    <message>
        <source>Duplicate a kit and change its note mappings</source>
        <translation>Dupliquer un kit et modifier ses correspondances de notes</translation>
    </message>
    <message>
        <source>Percussion groups</source>
        <translation>Groupes de percussions</translation>
    </message>
    <message>
        <source>Overlapping notes</source>
        <translation>Notes chevauchantes</translation>
    </message>
    <message>
        <source>Remove overlapping notes (recommended for FFXIV)</source>
        <translation>Supprimer les notes chevauchantes (recommandé pour FFXIV)</translation>
    </message>
    <message>
        <source>Move overlapping notes to a separate track</source>
        <translation>Déplacer les notes chevauchantes vers une piste distincte</translation>
    </message>
    <message>
        <source>Keep overlapping notes</source>
        <translation>Conserver les notes chevauchantes</translation>
    </message>
    <message>
        <source>Drum lines often stack same-pitch notes to reinforce a hit. FFXIV plays those sequentially instead of together, which changes the beat, so redundant overlaps are removed by default.</source>
        <translation>Les lignes de batterie empilent souvent des notes de même hauteur pour renforcer un coup. FFXIV les joue l&apos;une après l&apos;autre au lieu de les jouer ensemble, ce qui change le rythme, c&apos;est pourquoi les chevauchements redondants sont supprimés par défaut.</translation>
    </message>
    <message>
        <source>Remove the original drum track if it becomes empty</source>
        <translation>Supprimer la piste de batterie d&apos;origine si elle devient vide</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Séparer</translation>
    </message>
    <message>
        <source>Drums are transposed onto the kit&apos;s pitches. All tracks stay on the drum channel; the FFXIV instrument follows the track name. Drums the kit does not map (e.g. hi-hats) go to &quot;Other Percussion&quot; unchanged.</source>
        <translation>Les percussions sont transposées sur les hauteurs du kit. Toutes les pistes restent sur le canal de batterie&#xa0;; l&apos;instrument FFXIV suit le nom de la piste. Les percussions que le kit n&apos;associe pas (p. ex. charleys) vont dans «&#xa0;Autres percussions&#xa0;» sans changement.</translation>
    </message>
    <message>
        <source>Notes keep their GM pitches and stay on the drum channel - only the track layout changes.</source>
        <translation>Les notes gardent leurs hauteurs GM et restent sur le canal de batterie - seule la disposition des pistes change.</translation>
    </message>
    <message numerus="yes">
        <source>%1  (%n note(s))</source>
        <translation>
            <numerusform>%1  (%n note)</numerusform>
            <numerusform>%1  (%n notes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Other Percussion  (%n note(s), keeps channel 10)</source>
        <translation>
            <numerusform>Autres percussions  (%n note, garde le canal 10)</numerusform>
            <numerusform>Autres percussions  (%n notes, garde le canal 10)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVFixerDialog</name>
    <message>
        <source>FFXIV Channel Fixer</source>
        <translation>Correcteur de canaux FFXIV</translation>
    </message>
    <message>
        <source>File Analysis</source>
        <translation>Analyse du fichier</translation>
    </message>
    <message>
        <source>Preserve (Minimal Changes)</source>
        <translation>Conserver (modifications minimales)</translation>
    </message>
    <message>
        <source>Rebuild (Full Reassignment)</source>
        <translation>Reconstruire (réaffectation complète)</translation>
    </message>
    <message>
        <source>Select Action</source>
        <translation>Choisir une action</translation>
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
        <translation>Préservation à intervention minimale&#xa0;:
• Conserve toutes les affectations de canaux existantes
• Conserve les changements de programme des canaux hors guitare
• Actualise les changements de programme de guitare (tick 0 + points de bascule)
• Supprime les contrôleurs, le pitch bend, l&apos;aftertouch et les SysEx (FFXIV les ignore)
• Renomme automatiquement les pistes de guitare si la première note diffère du nom de la piste
• Normalise la vélocité de toutes les notes à 127 (max)
Idéal pour&#xa0;: les fichiers déjà configurés qui ont besoin d&apos;une retouche pour la guitare.</translation>
    </message>
    <message>
        <source>Re-sync non-guitar channel instruments from track names</source>
        <translation>Resynchroniser les instruments des canaux hors guitare d&apos;après les noms de piste</translation>
    </message>
    <message>
        <source>Rewrites a channel&apos;s program change at tick 0 when it no longer matches
the track name (e.g. after renaming Trumpet to Trombone). Only channels
with a mismatch are touched; program changes later in the song are kept,
and running the fixer again changes nothing.
A non-guitar track on a guitar channel (a guitar track renamed to Cello)
gets a free channel of its own and its notes move there; the guitar
tracks and their channels stay as they are.</source>
        <translation>Réécrit le changement de programme d&apos;un canal au tick 0 lorsqu&apos;il ne correspond plus
au nom de la piste (par ex. après avoir renommé Trumpet en Trombone). Seuls les canaux
avec une différence sont modifiés&#xa0;; les changements de programme plus loin dans le morceau sont conservés,
et relancer le correcteur ne change rien.
Une piste hors guitare sur un canal de guitare (une piste de guitare renommée en Cello)
reçoit un canal libre à elle et ses notes y sont déplacées&#xa0;; les pistes de guitare
et leurs canaux restent inchangés.</translation>
    </message>
    <message>
        <source>Abort</source>
        <translation>Abandonner</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Continuer</translation>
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
            <numerusform>Réaffectation complète des canaux&#xa0;:
• Associe chaque piste au canal correspondant (T0→CH0, T1→CH1, …)
• Pistes de percussions → CH9
• Supprime %n changement de programme existant
• Supprime les contrôleurs, le pitch bend, l&apos;aftertouch et les SysEx (FFXIV les ignore)
• Déplace tous les événements vers les bons canaux
• Insère de nouveaux changements de programme au tick 0
Idéal pour&#xa0;: les fichiers MIDI neufs ou non configurés.</numerusform>
            <numerusform>Réaffectation complète des canaux&#xa0;:
• Associe chaque piste au canal correspondant (T0→CH0, T1→CH1, …)
• Pistes de percussions → CH9
• Supprime les %n changements de programme existants
• Supprime les contrôleurs, le pitch bend, l&apos;aftertouch et les SysEx (FFXIV les ignore)
• Déplace tous les événements vers les bons canaux
• Insère de nouveaux changements de programme au tick 0
Idéal pour&#xa0;: les fichiers MIDI neufs ou non configurés.</numerusform>
        </translation>
    </message>
    <message>
        <source>Tracks detected: &lt;b&gt;%1&lt;/b&gt;, FFXIV instruments recognized: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Pistes détectées&#xa0;: &lt;b&gt;%1&lt;/b&gt;, instruments FFXIV reconnus&#xa0;: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tracks with notes: &lt;b&gt;%1&lt;/b&gt;, of them not FFXIV instruments: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>Pistes avec notes&#xa0;: &lt;b&gt;%1&lt;/b&gt;, dont non-instruments FFXIV&#xa0;: &lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Existing program changes: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Changements de programme existants&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Not FFXIV: &lt;b&gt;%1&lt;/b&gt;</source>
        <extracomment>%1 = track names</extracomment>
        <translation>Hors FFXIV&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>controller/pitch bend/aftertouch: %1</source>
        <comment>FFXIV fixer: a number of events</comment>
        <translation>contrôleurs/pitch bend/aftertouch&#xa0;: %1</translation>
    </message>
    <message>
        <source>SysEx: %1 (GM/GS/XG resets: %2)</source>
        <comment>FFXIV fixer: numbers of messages</comment>
        <translation>SysEx&#xa0;: %1 (réinitialisations GM/GS/XG&#xa0;: %2)</translation>
    </message>
    <message>
        <source>SysEx: %1</source>
        <comment>FFXIV fixer: a number of messages</comment>
        <translation>SysEx&#xa0;: %1</translation>
    </message>
    <message>
        <source>Events FFXIV ignores: &lt;b&gt;%1&lt;/b&gt; - both modes remove them</source>
        <translation>Événements ignorés par FFXIV&#xa0;: &lt;b&gt;%1&lt;/b&gt; - les deux modes les suppriment</translation>
    </message>
    <message>
        <source>Guitar variants: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Variantes de guitare&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3)</source>
        <comment>FFXIV fixer: track number, track name, channel</comment>
        <translation>%1 %2 (CH%3)</translation>
    </message>
    <message>
        <source>Guitar tracks without a guitar program: &lt;b&gt;%1&lt;/b&gt; - the program is taken from the track name</source>
        <translation>Pistes de guitare sans programme de guitare&#xa0;: &lt;b&gt;%1&lt;/b&gt; - le programme est repris du nom de la piste</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3, %4)</source>
        <comment>FFXIV fixer: track number, track name, channel, the other instrument</comment>
        <translation>%1 %2 (CH%3, %4)</translation>
    </message>
    <message>
        <source>Guitar tracks on another instrument&apos;s channel: &lt;b&gt;%1&lt;/b&gt; - Preserve leaves these channels to that instrument; move the guitar notes onto a guitar channel</source>
        <translation>Pistes de guitare sur le canal d&apos;un autre instrument&#xa0;: &lt;b&gt;%1&lt;/b&gt; - Conserver laisse ces canaux à cet instrument&#xa0;; déplacez les notes de guitare vers un canal de guitare</translation>
    </message>
    <message>
        <source>Percussion: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Percussions&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Auto-detected: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Détecté automatiquement&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitEditorDialog</name>
    <message>
        <source>Edit FFXIV Drum Kits</source>
        <translation>Modifier les kits de batterie FFXIV</translation>
    </message>
    <message>
        <source>A kit maps each GM drum onto a pitch of an FFXIV percussion instrument. The shipped kits cannot be changed - pick one and press Duplicate to start your own from it.</source>
        <translation>Un kit associe chaque instrument de batterie GM à une hauteur d&apos;un instrument de percussion FFXIV. Les kits fournis ne peuvent pas être modifiés - choisissez-en un et appuyez sur Dupliquer pour créer le vôtre à partir de celui-ci.</translation>
    </message>
    <message>
        <source>Kits</source>
        <translation>Kits</translation>
    </message>
    <message>
        <source>Duplicate...</source>
        <translation>Dupliquer...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Add mapping</source>
        <translation>Ajouter une association</translation>
    </message>
    <message>
        <source>Remove selected</source>
        <translation>Retirer la sélection</translation>
    </message>
    <message>
        <source>Preview group</source>
        <translation>Prévisualiser le groupe</translation>
    </message>
    <message>
        <source>Plays this instrument&apos;s mapped FFXIV pitches in drum order - hear whether the mapping makes musical sense as a run.</source>
        <translation>Joue les hauteurs FFXIV associées à cet instrument dans l&apos;ordre de la batterie - écoutez si l&apos;association a un sens musical comme enchaînement.</translation>
    </message>
    <message>
        <source>Save kit</source>
        <translation>Enregistrer le kit</translation>
    </message>
    <message>
        <source>GM drum (source)</source>
        <translation>Batterie GM (source)</translation>
    </message>
    <message>
        <source>FFXIV pitch (target)</source>
        <translation>Hauteur FFXIV (cible)</translation>
    </message>
    <message>
        <source>A/B</source>
        <translation>A/B</translation>
    </message>
    <message>
        <source>%1 (program %2)</source>
        <translation>%1 (programme %2)</translation>
    </message>
    <message>
        <source>Preview ready (FFXIV side only): no General MIDI drum kit is loaded, so the GM half of the A/B stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Aperçu prêt (côté FFXIV uniquement)&#xa0;: aucun kit de batterie General MIDI n&apos;est chargé, la moitié GM de l&apos;A/B reste donc silencieuse. Activez une SoundFont GM (par ex. GeneralUser GS via Paramètres &gt; Entrées/sorties MIDI &gt; Télécharger la SoundFont par défaut...) en plus de la SoundFont FFXIV pour entendre les deux.</translation>
    </message>
    <message>
        <source>Speaker button: plays the GM drum, then the FFXIV target. &quot;Preview group&quot; plays a tab&apos;s mapped pitches as a run.</source>
        <translation>Bouton haut-parleur&#xa0;: joue la batterie GM, puis la cible FFXIV. «&#xa0;Prévisualiser le groupe&#xa0;» joue les hauteurs associées d&apos;un onglet comme un enchaînement.</translation>
    </message>
    <message>
        <source>%1 (shipped)</source>
        <translation>%1 (fourni)</translation>
    </message>
    <message>
        <source>No kit selected</source>
        <translation>Aucun kit sélectionné</translation>
    </message>
    <message>
        <source>Editing: %1</source>
        <translation>Modification&#xa0;: %1</translation>
    </message>
    <message>
        <source>%1 - shipped kit, read-only</source>
        <translation>%1 - kit fourni, lecture seule</translation>
    </message>
    <message>
        <source>Play the GM drum, then the FFXIV target</source>
        <translation>Jouer la batterie GM, puis la cible FFXIV</translation>
    </message>
    <message>
        <source>Editing: %1 *</source>
        <translation>Modification&#xa0;: %1 *</translation>
    </message>
    <message>
        <source>Select a mapping row first.</source>
        <translation>Sélectionnez d&apos;abord une ligne d&apos;association.</translation>
    </message>
    <message>
        <source>Duplicate kit</source>
        <translation>Dupliquer le kit</translation>
    </message>
    <message>
        <source>Name for the copy:</source>
        <translation>Nom de la copie&#xa0;:</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copie)</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists. Replace it with a copy of &quot;%2&quot;?</source>
        <translation>Un kit nommé «&#xa0;%1&#xa0;» existe déjà. Le remplacer par une copie de «&#xa0;%2&#xa0;»&#xa0;?</translation>
    </message>
    <message>
        <source>Created &quot;%1&quot; - edit its mappings and press Save kit.</source>
        <translation>«&#xa0;%1&#xa0;» créé - modifiez ses associations puis appuyez sur Enregistrer le kit.</translation>
    </message>
    <message>
        <source>Replaced &quot;%1&quot; with a copy of &quot;%2&quot;.</source>
        <translation>«&#xa0;%1&#xa0;» remplacé par une copie de «&#xa0;%2&#xa0;».</translation>
    </message>
    <message>
        <source>Delete kit</source>
        <translation>Supprimer le kit</translation>
    </message>
    <message>
        <source>Delete the kit &quot;%1&quot;?</source>
        <translation>Supprimer le kit «&#xa0;%1&#xa0;»&#xa0;?</translation>
    </message>
    <message>
        <source>Deleted &quot;%1&quot;.</source>
        <translation>«&#xa0;%1&#xa0;» supprimé.</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Modifications non enregistrées</translation>
    </message>
    <message>
        <source>Save the changes to &quot;%1&quot; first?</source>
        <translation>Enregistrer d&apos;abord les modifications de «&#xa0;%1&#xa0;»&#xa0;?</translation>
    </message>
    <message>
        <source>Stop playback to hear previews.</source>
        <translation>Arrêtez la lecture pour entendre les aperçus.</translation>
    </message>
    <message>
        <source>This instrument is muted in the FFXIV SoundFont Equalizer - unmute it to hear the preview.</source>
        <translation>Cet instrument est coupé dans l&apos;égaliseur SoundFont FFXIV - réactivez son son pour entendre l&apos;aperçu.</translation>
    </message>
    <message>
        <source>FFXIV</source>
        <translation>FFXIV</translation>
    </message>
    <message>
        <source>FFXIV target only - no General MIDI drum kit is loaded, so the GM half of the comparison stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>Cible FFXIV uniquement - aucun kit de batterie General MIDI n&apos;est chargé, la moitié GM de la comparaison reste donc silencieuse. Activez une SoundFont GM (par ex. GeneralUser GS via Paramètres &gt; Entrées/sorties MIDI &gt; Télécharger la SoundFont par défaut...) en plus de la SoundFont FFXIV pour entendre les deux.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4 - note: no FFXIV SoundFont is loaded, the target may not use the in-game sound.</source>
        <translation>Lecture de GM %1 (%2), puis de %3 à %4 - remarque&#xa0;: aucune SoundFont FFXIV n&apos;est chargée, la cible peut ne pas utiliser le son du jeu.</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4.</source>
        <translation>Lecture de GM %1 (%2), puis de %3 à %4.</translation>
    </message>
    <message>
        <source>This instrument has no mappings to play.</source>
        <translation>Cet instrument n&apos;a aucune association à jouer.</translation>
    </message>
    <message numerus="yes">
        <source>Saved &quot;%1&quot; with %n mapping(s).</source>
        <translation>
            <numerusform>«&#xa0;%1&#xa0;» enregistré avec %n association.</numerusform>
            <numerusform>«&#xa0;%1&#xa0;» enregistré avec %n associations.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Playing %n mapped %1 pitch(es) in drum order.</source>
        <translation>
            <numerusform>Lecture de %n hauteur associée (%1) dans l&apos;ordre de la batterie.</numerusform>
            <numerusform>Lecture de %n hauteurs associées (%1) dans l&apos;ordre de la batterie.</numerusform>
        </translation>
    </message>
    <message>
        <source>The built-in synthesizer is not running - select &quot;%1&quot; as the MIDI output to hear previews.</source>
        <translation>Le synthétiseur intégré ne fonctionne pas - sélectionnez «&#xa0;%1&#xa0;» comme sortie MIDI pour entendre les aperçus.</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitStore</name>
    <message>
        <source>The kit needs a name.</source>
        <translation>Le kit a besoin d&apos;un nom.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be overwritten - save it under a different name.</source>
        <translation>«&#xa0;%1&#xa0;» est un kit fourni et ne peut pas être écrasé - enregistrez-le sous un autre nom.</translation>
    </message>
    <message>
        <source>The kit name cannot contain slashes.</source>
        <translation>Le nom du kit ne peut pas contenir de barres obliques.</translation>
    </message>
    <message>
        <source>Group %1 must stay &quot;%2&quot; with program %3.</source>
        <translation>Le groupe %1 doit rester «&#xa0;%2&#xa0;» avec le programme %3.</translation>
    </message>
    <message>
        <source>%1: source note %2 is outside the GM drum range %3-%4.</source>
        <translation>%1&#xa0;: la note source %2 est hors de la plage de batterie GM %3-%4.</translation>
    </message>
    <message>
        <source>%1: target pitch %2 is outside the playable range %3-%4.</source>
        <translation>%1&#xa0;: la hauteur cible %2 est hors de la plage jouable %3-%4.</translation>
    </message>
    <message>
        <source>Source note %1 is mapped more than once - every drum can only go to one place.</source>
        <translation>La note source %1 est associée plusieurs fois - chaque instrument de batterie ne peut aller qu&apos;à un seul endroit.</translation>
    </message>
    <message>
        <source>The kit has no mappings at all.</source>
        <translation>Le kit n&apos;a aucune association.</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists - kit names only differing in upper/lower case would share the same storage. Use that exact name to overwrite it, or pick a different one.</source>
        <translation>Un kit nommé «&#xa0;%1&#xa0;» existe déjà - des noms de kit qui ne diffèrent que par la casse partageraient le même stockage. Utilisez exactement ce nom pour l&apos;écraser, ou choisissez-en un autre.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be deleted.</source>
        <translation>«&#xa0;%1&#xa0;» est un kit fourni et ne peut pas être supprimé.</translation>
    </message>
    <message numerus="yes">
        <source>A kit must carry exactly the %n FFXIV percussion group(s).</source>
        <translation>
            <numerusform>Un kit doit contenir exactement %n groupe de percussions FFXIV.</numerusform>
            <numerusform>Un kit doit contenir exactement %n groupes de percussions FFXIV.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivEqualizerDialog</name>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>Égaliseur SoundFont FFXIV</translation>
    </message>
    <message>
        <source>Preset</source>
        <translation>Préréglage</translation>
    </message>
    <message>
        <source>Active:</source>
        <translation>Actif&#xa0;:</translation>
    </message>
    <message>
        <source>Save As...</source>
        <translation>Enregistrer sous...</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Reset to Built-in</source>
        <translation>Revenir au préréglage intégré</translation>
    </message>
    <message>
        <source>Master:</source>
        <translation>Master&#xa0;:</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>Filtre&#xa0;:</translation>
    </message>
    <message>
        <source>Type to filter instruments...</source>
        <translation>Saisissez pour filtrer les instruments...</translation>
    </message>
    <message>
        <source>Mute</source>
        <translation>Muet</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <source>▶ Preview</source>
        <translation>▶ Aperçu</translation>
    </message>
    <message>
        <source>Plays C-D-E-G with this instrument so you can audition the gain change live.</source>
        <translation>Joue Do-Ré-Mi-Sol avec cet instrument pour que vous puissiez écouter le changement de gain en direct.</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>Appliquer</translation>
    </message>
    <message>
        <source>Save Equalizer Preset</source>
        <translation>Enregistrer le préréglage d&apos;égaliseur</translation>
    </message>
    <message>
        <source>Preset name:</source>
        <translation>Nom du préréglage&#xa0;:</translation>
    </message>
    <message>
        <source>Reserved Name</source>
        <translation>Nom réservé</translation>
    </message>
    <message>
        <source>&apos;%1&apos; is reserved for the built-in preset.</source>
        <translation>«&#xa0;%1&#xa0;» est réservé au préréglage intégré.</translation>
    </message>
    <message>
        <source>Preset Saved</source>
        <translation>Préréglage enregistré</translation>
    </message>
    <message>
        <source>Preset &apos;%1&apos; has been saved.</source>
        <translation>Le préréglage «&#xa0;%1&#xa0;» a été enregistré.</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <source>Could not save preset &apos;%1&apos;. Please try a different name.</source>
        <translation>Impossible d&apos;enregistrer le préréglage «&#xa0;%1&#xa0;». Essayez un autre nom.</translation>
    </message>
    <message>
        <source>Delete Preset</source>
        <translation>Supprimer le préréglage</translation>
    </message>
    <message>
        <source>Delete preset &apos;%1&apos;?</source>
        <translation>Supprimer le préréglage «&#xa0;%1&#xa0;»&#xa0;?</translation>
    </message>
    <message>
        <source>Reset all instruments to the built-in FFXIV Default values?</source>
        <translation>Réinitialiser tous les instruments aux valeurs intégrées de FFXIV par défaut&#xa0;?</translation>
    </message>
    <message>
        <source>FFXIV Default</source>
        <translation>FFXIV par défaut</translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityDialog</name>
    <message>
        <source>Simultaneous notes (%1)</source>
        <translation>Notes simultanées (%1)</translation>
    </message>
    <message>
        <source>Stacked duplicates (%1)</source>
        <translation>Doublons superposés (%1)</translation>
    </message>
    <message>
        <source>Notes outside C3-C6 (%1)</source>
        <translation>Notes hors C3-C6 (%1)</translation>
    </message>
    <message>
        <source>Voice limit (%1)</source>
        <translation>Limite de voix (%1)</translation>
    </message>
    <message>
        <source>Note-rate hotspots (%1)</source>
        <translation>Points chauds de débit de notes (%1)</translation>
    </message>
    <message>
        <source>Channel spread - editor playback only (%1)</source>
        <translation>Répartition des canaux - lecture dans l&apos;éditeur uniquement (%1)</translation>
    </message>
    <message>
        <source>Track names (%1)</source>
        <translation>Noms de piste (%1)</translation>
    </message>
    <message>
        <source>Empty instrument tracks (%1)</source>
        <translation>Pistes d&apos;instrument vides (%1)</translation>
    </message>
    <message>
        <source>Tempo map (%1)</source>
        <translation>Carte des tempos (%1)</translation>
    </message>
    <message>
        <source>Events FFXIV ignores - editor playback only (%1)</source>
        <translation>Événements ignorés par FFXIV - lecture dans l&apos;éditeur uniquement (%1)</translation>
    </message>
    <message>
        <source>Mid-song program changes - editor playback only (%1)</source>
        <translation>Changements de programme en cours de morceau - lecture dans l&apos;éditeur uniquement (%1)</translation>
    </message>
    <message>
        <source>FFXIV Playability Check</source>
        <translation>Vérification de la jouabilité FFXIV</translation>
    </message>
    <message>
        <source>Chords</source>
        <translation>Accords</translation>
    </message>
    <message>
        <source>Several different pitches starting on the same tick on one performer. In game a performer plays one note at a time, so these play as a fast arpeggio. Often intentional - switch this off to hide them and look for real defects.</source>
        <translation>Plusieurs hauteurs différentes commençant au même tick sur un même interprète. Dans le jeu, un interprète joue une note à la fois&#xa0;: elles sont donc jouées comme un arpège rapide. Souvent voulu - désactivez cette option pour les masquer et repérer les vrais défauts.</translation>
    </message>
    <message>
        <source>Stacked notes</source>
        <translation>Notes superposées</translation>
    </message>
    <message>
        <source>The same pitch starting twice on the same tick on one performer. Almost always a MIDI defect (a doubled note) - the game plays it once and the duplicate is wasted.</source>
        <translation>La même hauteur commençant deux fois au même tick sur un même interprète. Presque toujours un défaut MIDI (une note doublée) - le jeu la joue une seule fois et le doublon est inutile.</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>Plage</translation>
    </message>
    <message>
        <source>Notes outside C3-C6</source>
        <translation>Notes hors C3-C6</translation>
    </message>
    <message>
        <source>Track names</source>
        <translation>Noms de piste</translation>
    </message>
    <message>
        <source>Names matching no FFXIV instrument (in game the track name selects the instrument)</source>
        <translation>Noms ne correspondant à aucun instrument FFXIV (dans le jeu, le nom de la piste choisit l&apos;instrument)</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Canaux</translation>
    </message>
    <message>
        <source>Non-guitar tracks with notes spread over several channels - affects editor playback only</source>
        <translation>Pistes hors guitare dont les notes sont réparties sur plusieurs canaux - n&apos;affecte que la lecture dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>Empty tracks</source>
        <translation>Pistes vides</translation>
    </message>
    <message>
        <source>Instrument-named tracks without any notes</source>
        <translation>Pistes nommées d&apos;après un instrument mais sans aucune note</translation>
    </message>
    <message>
        <source>Tempo map</source>
        <translation>Carte des tempos</translation>
    </message>
    <message>
        <source>Tempo maps dense enough to weigh the file down - a tempo ramp exported by a DAW can carry one event every few ticks, and both the editor and the game pay for every one of them.</source>
        <translation>Cartes des tempos assez denses pour alourdir le fichier - une rampe de tempo exportée par un DAW peut contenir un événement tous les quelques ticks, et l&apos;éditeur comme le jeu paient le prix de chacun d&apos;eux.</translation>
    </message>
    <message>
        <source>Voice limit</source>
        <translation>Limite de voix</translation>
    </message>
    <message>
        <source>Raw voice peak vs the 16-voice ceiling and notes/sec hotspots</source>
        <translation>Pic de voix brut par rapport au plafond de 16 voix et points chauds en notes/s</translation>
    </message>
    <message>
        <source>Editor-only events</source>
        <translation>Événements propres à l&apos;éditeur</translation>
    </message>
    <message>
        <source>Controllers, pitch bend, aftertouch and SysEx - FFXIV ignores them, the editor plays them (a GM/GS/XG reset turns every channel into a piano) - and program changes in the middle of the song on non-guitar channels. Affects editor playback only.</source>
        <translation>Contrôleurs, pitch bend, aftertouch et SysEx - FFXIV les ignore, l&apos;éditeur les joue (une réinitialisation GM/GS/XG transforme chaque canal en piano) - et changements de programme en cours de morceau sur les canaux hors guitare. N&apos;affecte que la lecture dans l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Run checks</source>
        <translation>Lancer les vérifications</translation>
    </message>
    <message>
        <source>Click a finding to select its notes; Ctrl/Shift for several; click a group to take all of it. Right-click for actions.</source>
        <translation>Cliquez sur un constat pour sélectionner ses notes&#xa0;; Ctrl/Maj pour plusieurs&#xa0;; cliquez sur un groupe pour le prendre en entier. Clic droit pour les actions.</translation>
    </message>
    <message>
        <source>Click an issue to select its notes and move the cursor there; double-click to jump to the spot with only the affected track shown (the previous visibility returns when this window closes). The buttons below offer the matching repair for what was found. Selecting findings - Ctrl/Shift for several, or a whole group row - limits the delete button and the right-click menu to exactly those.</source>
        <translation>Cliquez sur un problème pour sélectionner ses notes et y placer le curseur&#xa0;; double-cliquez pour aller à l&apos;endroit en n&apos;affichant que la piste concernée (la visibilité précédente revient à la fermeture de cette fenêtre). Les boutons ci-dessous proposent la réparation correspondant à ce qui a été trouvé. Sélectionner des constats - Ctrl/Maj pour plusieurs, ou une ligne de groupe entière - limite le bouton de suppression et le menu contextuel exactement à ceux-ci.</translation>
    </message>
    <message>
        <source>Select all offending notes</source>
        <translation>Sélectionner toutes les notes fautives</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Supprimer les notes en collision</translation>
    </message>
    <message>
        <source>Channel Fixer</source>
        <translation>Correcteur de canaux</translation>
    </message>
    <message>
        <source>Runs Fix X|V Channels: re-syncs the channels and programs of the tracks it recognises as FFXIV instruments. A rejected track name is not renamed for you - rename the track to an FFXIV instrument name instead.</source>
        <translation>Lance «&#xa0;Corriger les canaux X|V&#xa0;»&#xa0;: resynchronise les canaux et les programmes des pistes qu&apos;il reconnaît comme des instruments FFXIV. Un nom de piste rejeté n&apos;est pas renommé à votre place - renommez plutôt la piste avec un nom d&apos;instrument FFXIV.</translation>
    </message>
    <message>
        <source>Auto-Fit...</source>
        <translation>Auto-Fit...</translation>
    </message>
    <message>
        <source>Opens Auto-Fit Voice Load to thin the overloaded passages</source>
        <translation>Ouvre Auto-Fit (charge de voix) pour alléger les passages surchargés</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Alléger la carte des tempos...</translation>
    </message>
    <message>
        <source>Reduces the tempo map to the events that carry the timing, leaving the music where it is</source>
        <translation>Réduit la carte des tempos aux événements qui portent le timing, sans toucher à la musique</translation>
    </message>
    <message>
        <source>Analyze with MidiPilot</source>
        <translation>Analyser avec MidiPilot</translation>
    </message>
    <message>
        <source>Sends the findings to MidiPilot and shows its assessment here</source>
        <translation>Envoie les constats à MidiPilot et affiche ici son évaluation</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of every collision in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Supprime les notes en trop de chaque collision en une seule étape d&apos;annulation&#xa0;: les doublons gardent une copie, les accords simultanés gardent la note la plus haute</translation>
    </message>
    <message>
        <source>Delete selected (nothing to delete)</source>
        <translation>Supprimer la sélection (rien à supprimer)</translation>
    </message>
    <message>
        <source>The selected findings are not collisions, so there are no surplus notes to remove</source>
        <translation>Les constats sélectionnés ne sont pas des collisions, il n&apos;y a donc aucune note en trop à retirer</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of the selected findings only, in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>Supprime uniquement les notes en trop des constats sélectionnés, en une seule étape d&apos;annulation&#xa0;: les doublons gardent une copie, les accords simultanés gardent la note la plus haute</translation>
    </message>
    <message>
        <source>Select these notes in editor</source>
        <translation>Sélectionner ces notes dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>Delete surplus notes of selected (%1)</source>
        <translation>Supprimer les notes en trop de la sélection (%1)</translation>
    </message>
    <message>
        <source>Expand all</source>
        <translation>Tout développer</translation>
    </message>
    <message>
        <source>Collapse all</source>
        <translation>Tout réduire</translation>
    </message>
    <message>
        <source>Waiting for MidiPilot...</source>
        <translation>En attente de MidiPilot...</translation>
    </message>
    <message>
        <source>*Asking MidiPilot...*</source>
        <translation>*Question posée à MidiPilot...*</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;File is FFXIV-playable.&lt;/b&gt; %n note(s) on %1 checked with the selected checks - nothing found.</source>
        <translation>
            <numerusform>&lt;b&gt;Le fichier est jouable dans FFXIV.&lt;/b&gt; Vérification de %n note sur %1 avec les contrôles choisis - rien trouvé.</numerusform>
            <numerusform>&lt;b&gt;Le fichier est jouable dans FFXIV.&lt;/b&gt; Vérification de %n notes sur %1 avec les contrôles choisis - rien trouvé.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>File is FFXIV-playable. %n note(s) on %1 checked</comment>
        <translation>
            <numerusform>%n piste</numerusform>
            <numerusform>%n pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%n finding(s)&lt;/b&gt; in %1 on %2. A performer plays one note at a time: chords are rolled as a fast arpeggio, stacked notes waste the duplicate.</source>
        <translation>
            <numerusform>&lt;b&gt;%n constat&lt;/b&gt; dans %1 sur %2. Un interprète joue une note à la fois&#xa0;: les accords sont roulés en arpège rapide, les notes superposées gaspillent le doublon.</numerusform>
            <numerusform>&lt;b&gt;%n constats&lt;/b&gt; dans %1 sur %2. Un interprète joue une note à la fois&#xa0;: les accords sont roulés en arpège rapide, les notes superposées gaspillent le doublon.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n note</numerusform>
            <numerusform>%n notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n piste</numerusform>
            <numerusform>%n pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete selected (%n note(s))</source>
        <translation>
            <numerusform>Supprimer la sélection (%n note)</numerusform>
            <numerusform>Supprimer la sélection (%n notes)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityValidator</name>
    <message>
        <source>one tempo, repeated over and over</source>
        <translation>un seul tempo, répété en boucle</translation>
    </message>
    <message>
        <source>continuous ramp up</source>
        <translation>rampe continue croissante</translation>
    </message>
    <message>
        <source>continuous ramp down</source>
        <translation>rampe continue décroissante</translation>
    </message>
    <message>
        <source>dense automation</source>
        <translation>automation dense</translation>
    </message>
    <message>
        <source>%1, %2 distinct tempos</source>
        <translation>%1, %2 tempos distincts</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>Track name &apos;%1&apos; doesn&apos;t match any FFXIV instrument</source>
        <translation>Le nom de piste «&#xa0;%1&#xa0;» ne correspond à aucun instrument FFXIV</translation>
    </message>
    <message>
        <source>Track &apos;%1&apos; is named like an instrument but has no notes</source>
        <translation>La piste «&#xa0;%1&#xa0;» porte un nom d&apos;instrument mais n&apos;a aucune note</translation>
    </message>
    <message>
        <source>Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3</source>
        <translation>Note %1 (%2) hors C3-C6 (MIDI 48-84) au tick %3</translation>
    </message>
    <message>
        <source>Duplicate %1 stacked on tick %2</source>
        <translation>Doublon de %1 superposé au tick %2</translation>
    </message>
    <message>
        <source>%1 x%2 stacked on tick %3</source>
        <translation>%1 x%2 superposés au tick %3</translation>
    </message>
    <message>
        <source>%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels removes them</source>
        <translation>%1 - FFXIV les ignore, l&apos;éditeur les joue&#xa0;; «&#xa0;Corriger les canaux X|V&#xa0;» les supprime</translation>
    </message>
    <message>
        <source>Program change to %1 (%2) at tick %3 on CH%4 - the editor plays it from here, in game the track name stays the instrument</source>
        <translation>Changement de programme vers %1 (%2) au tick %3 sur CH%4 - l&apos;éditeur le joue à partir d&apos;ici, dans le jeu le nom de la piste reste l&apos;instrument</translation>
    </message>
    <message numerus="yes">
        <source>Track &apos;%1&apos; has notes on %n channel(s) - editor playback will use different sounds for them (in game the track name decides; run the channel fixer to tidy up)</source>
        <translation>
            <numerusform>La piste «&#xa0;%1&#xa0;» a des notes sur %n canal - la lecture dans l&apos;éditeur utilisera des sons différents pour elles (dans le jeu, le nom de la piste décide&#xa0;; lancez le correcteur de canaux pour remettre de l&apos;ordre)</numerusform>
            <numerusform>La piste «&#xa0;%1&#xa0;» a des notes sur %n canaux - la lecture dans l&apos;éditeur utilisera des sons différents pour elles (dans le jeu, le nom de la piste décide&#xa0;; lancez le correcteur de canaux pour remettre de l&apos;ordre)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n simultaneous note(s) at tick %1 (%2)</source>
        <translation>
            <numerusform>%n note simultanée au tick %1 (%2)</numerusform>
            <numerusform>%n notes simultanées au tick %1 (%2)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Tempo map: %1 event(s) (%2), about %3 per bar - every one of them costs time in the editor and in game; Thin Tempo Map reduces the map while keeping the timing</source>
        <translation>
            <numerusform>Carte des tempos&#xa0;: %1 événement(s) (%2), environ %3 par mesure - chacun coûte du temps dans l&apos;éditeur et dans le jeu&#xa0;; «&#xa0;Alléger la carte des tempos&#xa0;» réduit la carte tout en conservant le timing</numerusform>
            <numerusform>Carte des tempos&#xa0;: %1 événement(s) (%2), environ %3 par mesure - chacun coûte du temps dans l&apos;éditeur et dans le jeu&#xa0;; «&#xa0;Alléger la carte des tempos&#xa0;» réduit la carte tout en conservant le timing</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx (%1 - played from the start, every channel becomes a piano)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n SysEx (%1 - joués dès le début, chaque canal devient un piano)</numerusform>
            <numerusform>%n SysEx (%1 - joués dès le début, chaque canal devient un piano)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n GM/GS/XG reset(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n réinitialisation GM/GS/XG</numerusform>
            <numerusform>%n réinitialisations GM/GS/XG</numerusform>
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
            <numerusform>%n contrôleur (%1)</numerusform>
            <numerusform>%n contrôleurs (%1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bank select(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n bank select</numerusform>
            <numerusform>%n bank select</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n contrôleur</numerusform>
            <numerusform>%n contrôleurs</numerusform>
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
            <numerusform>%n événement d&apos;aftertouch</numerusform>
            <numerusform>%n événements d&apos;aftertouch</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivSoundFontHelper</name>
    <message>
        <source>Download FFXIV SoundFont</source>
        <translation>Télécharger la SoundFont FFXIV</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode needs the FFXIV bard SoundFont (FF14-c3c6-fixed.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>Le mode SoundFont FFXIV a besoin de la SoundFont de barde FFXIV (FF14-c3c6-fixed.sf2), qui n&apos;est pas encore installée.

Ouvrir maintenant la fenêtre de téléchargement de SoundFont&#xa0;?</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the FFXIV bard SoundFont can be used.</source>
        <translation>Sortie MIDI basculée sur «&#xa0;%1&#xa0;» pour pouvoir utiliser la SoundFont de barde FFXIV.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot; so playback keeps working.</source>
        <translation>Aucune SoundFont n&apos;est chargée. Sortie MIDI basculée sur «&#xa0;%1&#xa0;» pour que la lecture continue de fonctionner.</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded and the MIDI output could not be switched to &quot;%1&quot;. Playback will be silent until you pick another MIDI output or enable a SoundFont in the settings.</source>
        <translation>Aucune SoundFont n&apos;est chargée et la sortie MIDI n&apos;a pas pu être basculée sur «&#xa0;%1&#xa0;». La lecture restera silencieuse tant que vous ne choisissez pas une autre sortie MIDI ou n&apos;activez pas une SoundFont dans les paramètres.</translation>
    </message>
</context>
<context>
    <name>FfxivToggleWidget</name>
    <message>
        <source>FFXIV SoundFont Mode: ON — click to disable</source>
        <translation>Mode SoundFont FFXIV&#xa0;: ACTIVÉ — cliquez pour désactiver</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode: OFF — click to enable</source>
        <translation>Mode SoundFont FFXIV&#xa0;: DÉSACTIVÉ — cliquez pour activer</translation>
    </message>
</context>
<context>
    <name>FfxivVoiceGaugeWidget</name>
    <message>
        <source>FFXIV voices: 0 / %1</source>
        <translation>Voix FFXIV&#xa0;: 0 / %1</translation>
    </message>
    <message>
        <source>FFXIV voices: %1 / %2</source>
        <translation>Voix FFXIV&#xa0;: %1 / %2</translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s) (overflow: %1)</source>
        <translation>
            <numerusform>Max. dans le morceau&#xa0;: %n voix (dépassement&#xa0;: %1)</numerusform>
            <numerusform>Max. dans le morceau&#xa0;: %n voix (dépassement&#xa0;: %1)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Max in piece: %n voice(s) (overflow: %1)</comment>
        <translation>
            <numerusform>%n événement</numerusform>
            <numerusform>%n événements</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s)</source>
        <translation>
            <numerusform>Max. dans le morceau&#xa0;: %n voix</numerusform>
            <numerusform>Max. dans le morceau&#xa0;: %n voix</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivVoiceLaneWidget</name>
    <message>
        <source>FFXIV Voice Limiter is disabled</source>
        <translation>Le limiteur de voix FFXIV est désactivé</translation>
    </message>
    <message>
        <source>Auto-fit this overflow range...</source>
        <translation>Auto-Fit sur cette plage de dépassement...</translation>
    </message>
    <message>
        <source>Auto-fit this hotspot range...</source>
        <translation>Auto-Fit sur cette plage de point chaud...</translation>
    </message>
    <message>
        <source>Auto-fit whole file...</source>
        <translation>Auto-Fit sur tout le fichier...</translation>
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
        <translation>Durée du fichier (ms)&#xa0;: </translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
    <message>
        <source>File duration</source>
        <translation>Durée du fichier</translation>
    </message>
    <message>
        <source>Change file duration</source>
        <translation>Modifier la durée du fichier</translation>
    </message>
</context>
<context>
    <name>FluidSynthEngine</name>
    <message>
        <source>Failed to create FluidSynth settings</source>
        <translation>Échec de la création des paramètres FluidSynth</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth synthesizer</source>
        <translation>Échec de la création du synthétiseur FluidSynth</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth audio driver</source>
        <translation>Échec de la création du pilote audio FluidSynth</translation>
    </message>
</context>
<context>
    <name>GeneratedSplice</name>
    <message>
        <source>The variant could not be read.</source>
        <translation>La variante n&apos;a pas pu être lue.</translation>
    </message>
    <message>
        <source>The variant only added notes on instruments the prompt does not have.</source>
        <translation>La variante n&apos;a ajouté des notes que sur des instruments que le prompt ne contient pas.</translation>
    </message>
    <message>
        <source>The variant contains no new notes.</source>
        <translation>La variante ne contient aucune nouvelle note.</translation>
    </message>
</context>
<context>
    <name>GeneratorAccount</name>
    <message>
        <source>profile &quot;%1&quot;, shared</source>
        <translation>profil «&#xa0;%1&#xa0;», partagé</translation>
    </message>
</context>
<context>
    <name>GeneratorService</name>
    <message>
        <source>The variant is not a readable MIDI file.</source>
        <translation>La variante n&apos;est pas un fichier MIDI lisible.</translation>
    </message>
    <message>
        <source>this PC</source>
        <extracomment>where a model runs: on this computer; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>ce PC</translation>
    </message>
    <message>
        <source>the Orpheus server %1</source>
        <translation>le serveur Orpheus %1</translation>
    </message>
    <message>
        <source>the Orpheus Space</source>
        <extracomment>where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>le Space Orpheus</translation>
    </message>
    <message>
        <source>the midi-composer server %1</source>
        <translation>le serveur midi-composer %1</translation>
    </message>
    <message>
        <source>the midi-composer Space</source>
        <translation>le Space midi-composer</translation>
    </message>
    <message>
        <source>the default model of %1</source>
        <translation>le modèle par défaut (%1)</translation>
    </message>
    <message>
        <source>%1 on %2</source>
        <translation>%1 sur %2</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>Aucun document n&apos;est ouvert.</translation>
    </message>
    <message>
        <source>No notes are selected.</source>
        <translation>Aucune note n&apos;est sélectionnée.</translation>
    </message>
    <message>
        <source>The prompt range needs 0 &lt;= startTick &lt; endTick.</source>
        <translation>La plage du prompt exige 0 &lt;= startTick &lt; endTick.</translation>
    </message>
    <message>
        <source>Place the cursor (or give atTick) after the music to continue.</source>
        <translation>Placez le curseur (ou indiquez atTick) après la musique à prolonger.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches.</source>
        <translation>Sélectionnez les notes qui doivent recevoir de nouvelles hauteurs.</translation>
    </message>
    <message>
        <source>The selection is too long for one run - select fewer bars.</source>
        <translation>La sélection est trop longue pour une exécution - sélectionnez moins de mesures.</translation>
    </message>
    <message>
        <source>A generation is already running (started by %1). Wait for it, or cancel it in the MidiCreator tab.</source>
        <translation>Une génération est déjà en cours (lancée par %1). Attendez qu&apos;elle se termine ou annulez-la dans l&apos;onglet MidiCreator.</translation>
    </message>
    <message>
        <source>someone else</source>
        <extracomment>who started the running generation, when that is not known; inserted as %1 into &quot;A generation is already running (started by %1). ...&quot;</extracomment>
        <translation>quelqu&apos;un d&apos;autre</translation>
    </message>
    <message>
        <source>The cancelled generation is still stopping - try again in a moment.</source>
        <translation>La génération annulée est encore en cours d&apos;arrêt - réessayez dans un instant.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.</source>
        <translation>«&#xa0;%1&#xa0;» relève de l&apos;onglet Transcribe (enregistrements vers MIDI) - il ne peut pas composer.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - &quot;%1&quot; cannot run on this PC. Choose a Space model.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - «&#xa0;%1&#xa0;» ne peut pas s&apos;exécuter sur ce PC. Choisissez un modèle Space.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed on this PC - &quot;Models...&quot; in the MidiCreator tab downloads it, or choose another model.</source>
        <translation>Le modèle «&#xa0;%1&#xa0;» n&apos;est pas installé sur ce PC - «&#xa0;Modèles...&#xa0;» dans l&apos;onglet MidiCreator le télécharge, ou choisissez un autre modèle.</translation>
    </message>
    <message>
        <source>There is no prompt to continue.</source>
        <translation>Il n&apos;y a aucun prompt à prolonger.</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator &gt; Models... downloads one).</source>
        <translation>Le changement de hauteurs s&apos;exécute avec un modèle Orpheus natif&#xa0;: choisissez-en un comme modèle (MidiCreator &gt; Modèles... en télécharge un).</translation>
    </message>
    <message>
        <source>No notes to re-pitch.</source>
        <translation>Aucune note dont changer les hauteurs.</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot; - instruments are named as in General MIDI.</source>
        <translation>Instrument «&#xa0;%1&#xa0;» inconnu - les instruments sont nommés comme dans General MIDI.</translation>
    </message>
    <message>
        <source>At most 15 instruments (%1 were asked for, names and program numbers together).</source>
        <translation>15 instruments au maximum (%1 demandés, noms et numéros de programme confondus).</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Annulé.</translation>
    </message>
    <message>
        <source>Unknown jobId %1 (only the last %2 jobs of each caller are kept).</source>
        <translation>jobId %1 inconnu (seules les %2 dernières tâches de chaque appelant sont conservées).</translation>
    </message>
    <message>
        <source>Job %1 is still running.</source>
        <translation>La tâche %1 est encore en cours.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself - open the variant as a new document to look at it.</source>
        <translation>La tâche %1 relève du Song Plan ou du Creator de MidiPilot, qui a placé lui-même sa variante - ouvrez la variante comme nouveau document pour la consulter.</translation>
    </message>
    <message>
        <source>Insert is for continue jobs - open a compose variant as a new document.</source>
        <translation>Insérer concerne les tâches de prolongation - ouvrez une variante de composition comme nouveau document.</translation>
    </message>
    <message>
        <source>The source document of job %1 was closed - open the variant as a new document instead.</source>
        <translation>Le document source de la tâche %1 a été fermé - ouvrez plutôt la variante comme nouveau document.</translation>
    </message>
    <message>
        <source>Variant %1 of job %2 has no new pitches.</source>
        <translation>La variante %1 de la tâche %2 n&apos;a aucune nouvelle hauteur.</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself.</source>
        <translation>La tâche %1 relève du Song Plan ou du Creator de MidiPilot, qui a placé lui-même sa variante.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Fenêtre principale indisponible.</translation>
    </message>
    <message>
        <source>MidiCreator #%1 v%2</source>
        <translation>MidiCreator #%1 v%2</translation>
    </message>
    <message>
        <source>The MidiCreator is generating on this PC - wait for it or cancel it first.</source>
        <translation>Le MidiCreator génère sur ce PC - attendez ou annulez d&apos;abord.</translation>
    </message>
    <message>
        <source>A song is being built on this PC - wait for it or stop it first.</source>
        <translation>Un morceau est en cours de création sur ce PC - attendez ou arrêtez-le d&apos;abord.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>La transcription annulée termine encore sa dernière étape - réessayez dans un instant.</translation>
    </message>
    <message>
        <source>A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.</source>
        <translation>Une transcription est en cours sur ce PC - attendez ou annulez-la dans l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>The MidiCreator features are not available during a live collaboration session - end the session first.</source>
        <translation>Les fonctions du MidiCreator ne sont pas disponibles pendant une session de collaboration en direct - terminez d&apos;abord la session.</translation>
    </message>
    <message numerus="yes">
        <source>Invalid track index %1 (the document has %n track(s)).</source>
        <translation>
            <numerusform>Indice de piste %1 non valide (le document compte %n piste).</numerusform>
            <numerusform>Indice de piste %1 non valide (le document compte %n pistes).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Variant %1 does not exist (the job has %n variant(s)).</source>
        <translation>
            <numerusform>La variante %1 n&apos;existe pas (la tâche compte %n variante).</numerusform>
            <numerusform>La variante %1 n&apos;existe pas (la tâche compte %n variantes).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MidiCreator: re-pitch v%1 (%n note(s))</source>
        <translation>
            <numerusform>MidiCreator&#xa0;: changement de hauteurs v%1 (%n note)</numerusform>
            <numerusform>MidiCreator&#xa0;: changement de hauteurs v%1 (%n notes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1: MidiCreator re-pitch v%2 (%n note(s))</source>
        <translation>
            <numerusform>%1&#xa0;: MidiCreator, changement de hauteurs v%2 (%n note)</numerusform>
            <numerusform>%1&#xa0;: MidiCreator, changement de hauteurs v%2 (%n notes)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GlueTool</name>
    <message>
        <source>Glue notes</source>
        <translation>Lier les notes</translation>
    </message>
</context>
<context>
    <name>GradioClient</name>
    <message>
        <source>The server&apos;s answer is larger than %1 MB.</source>
        <translation>La réponse du serveur dépasse %1 MB.</translation>
    </message>
    <message>
        <source>The Space is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Le Space démarre (ou sa file d&apos;attente est pleine) - nouvel essai dans %1 s...</translation>
    </message>
    <message>
        <source>The server is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Le serveur démarre (ou sa file d&apos;attente est pleine) - nouvel essai dans %1 s...</translation>
    </message>
    <message>
        <source>No answer from the server for %1 s.</source>
        <translation>Aucune réponse du serveur depuis %1 s.</translation>
    </message>
    <message>
        <source>The connection failed.</source>
        <translation>La connexion a échoué.</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token)</source>
        <translation>HTTP %1 - le serveur a refusé le token Hugging Face (Paramètres &gt; Modèles MIDI &gt; compte Hugging Face&#xa0;: vérifiez le token du profil)</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login</source>
        <translation>HTTP %1 - le serveur refuse l&apos;accès sans connexion</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too)</source>
        <translation>HTTP 404 - introuvable (vérifiez l&apos;adresse du serveur&#xa0;; un Space renommé ou supprimé répond lui aussi ainsi)</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again</source>
        <translation>HTTP 429 - trop de requêtes&#xa0;; patientez un instant et réessayez</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly</source>
        <translation>HTTP %1 - le serveur est occupé ou en cours de démarrage (un Space en veille met environ une minute à se réveiller)&#xa0;; réessayez sous peu</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own</source>
        <translation>HTTP %1 - le serveur a rencontré une erreur interne</translation>
    </message>
    <message>
        <source>The server did not answer with JSON.</source>
        <translation>Le serveur n&apos;a pas répondu en JSON.</translation>
    </message>
    <message>
        <source>The server address %1 cannot be used: a server on another computer needs an https address (plain http works only for a server on this computer, for example http://127.0.0.1:7860).</source>
        <translation>L&apos;adresse de serveur %1 est inutilisable&#xa0;: un serveur sur un autre ordinateur exige une adresse https (http simple ne fonctionne que pour un serveur sur cet ordinateur, par exemple http://127.0.0.1:7860).</translation>
    </message>
    <message>
        <source>The Space did not accept the request.</source>
        <translation>Le Space n&apos;a pas accepté la requête.</translation>
    </message>
    <message>
        <source>The Space did not accept the request. %1</source>
        <translation>Le Space n&apos;a pas accepté la requête. %1</translation>
    </message>
    <message>
        <source>The server sent more than %1 MB without completing a message.</source>
        <translation>Le serveur a envoyé plus de %1 MB sans terminer un message.</translation>
    </message>
    <message>
        <source>The connection to the Space timed out (no data for %1 s).</source>
        <translation>La connexion au Space a expiré (aucune donnée depuis %1 s).</translation>
    </message>
    <message>
        <source>The Space closed the connection before the result arrived.</source>
        <translation>Le Space a fermé la connexion avant l&apos;arrivée du résultat.</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer. %1</source>
        <translation>Le serveur a indiqué une adresse de fichier qui n&apos;est pas récupérée. Les fichiers générés ne sont récupérés qu&apos;en https depuis le serveur lui-même, ou en http depuis un serveur sur cet ordinateur. %1</translation>
    </message>
    <message>
        <source>The file is larger than %1 MB.</source>
        <translation>Le fichier dépasse %1 MB.</translation>
    </message>
    <message>
        <source>Unexpected upload answer.</source>
        <translation>Réponse de téléversement inattendue.</translation>
    </message>
    <message>
        <source>Unexpected upload answer. %1</source>
        <translation>Réponse de téléversement inattendue. %1</translation>
    </message>
    <message>
        <source>The Space reported an error without a message (a wrong input or an exhausted GPU quota are the usual causes).</source>
        <translation>Le Space a signalé une erreur sans message (une entrée incorrecte ou un quota de GPU épuisé en sont les causes habituelles).</translation>
    </message>
    <message>
        <source>The Space reported an error. %1</source>
        <translation>Le Space a signalé une erreur. %1</translation>
    </message>
    <message>
        <source>The Space closed the stream before the result arrived.</source>
        <translation>Le Space a fermé le flux avant l&apos;arrivée du résultat.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error.</source>
        <translation>Le Space a signalé une erreur inattendue.</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error. %1</source>
        <translation>Le Space a signalé une erreur inattendue. %1</translation>
    </message>
    <message>
        <source>The Space stopped (restart or sleep). Try again in a minute.</source>
        <translation>Le Space s&apos;est arrêté (redémarrage ou veille). Réessayez dans une minute.</translation>
    </message>
    <message>
        <source>Server text: &quot;%1&quot;</source>
        <translation>Texte du serveur&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <source>The connection failed. %1</source>
        <translation>La connexion a échoué. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token). %2</source>
        <translation>HTTP %1 - le serveur a refusé le token Hugging Face (Paramètres &gt; Modèles MIDI &gt; compte Hugging Face&#xa0;: vérifiez le token du profil). %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login. %2</source>
        <translation>HTTP %1 - le serveur refuse l&apos;accès sans connexion. %2</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too). %1</source>
        <translation>HTTP 404 - introuvable (vérifiez l&apos;adresse du serveur&#xa0;; un Space renommé ou supprimé répond lui aussi ainsi). %1</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again. %1</source>
        <translation>HTTP 429 - trop de requêtes&#xa0;; patientez un instant et réessayez. %1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly. %2</source>
        <translation>HTTP %1 - le serveur est occupé ou en cours de démarrage (un Space en veille met environ une minute à se réveiller)&#xa0;; réessayez sous peu. %2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own. %2</source>
        <translation>HTTP %1 - le serveur a rencontré une erreur interne. %2</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer.</source>
        <translation>Le serveur a indiqué une adresse de fichier qui n&apos;est pas récupérée. Les fichiers générés ne sont récupérés qu&apos;en https depuis le serveur lui-même, ou en http depuis un serveur sur cet ordinateur.</translation>
    </message>
</context>
<context>
    <name>InstrumentChooser</name>
    <message>
        <source>Instrument: </source>
        <translation>Instrument&#xa0;: </translation>
    </message>
    <message>
        <source>&lt;b&gt;Warning:&lt;/b&gt; this will edit the event at tick 0 of the file.&lt;br&gt;If there is a Program Change Event after this tick,&lt;br&gt;the instrument selected there will be audible!&lt;br&gt;If you want all other Program Change Events to be&lt;br&gt;removed, select the box below.</source>
        <translation>&lt;b&gt;Avertissement&#xa0;:&lt;/b&gt; cela va modifier l&apos;événement au tick 0 du fichier.&lt;br&gt;S&apos;il existe un changement de programme après ce tick,&lt;br&gt;l&apos;instrument choisi à cet endroit sera audible&#xa0;!&lt;br&gt;Si vous voulez que tous les autres changements de programme soient&lt;br&gt;supprimés, cochez la case ci-dessous.</translation>
    </message>
    <message>
        <source>Remove other Program Change Events</source>
        <translation>Supprimer les autres changements de programme</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
    <message>
        <source>Edited instrument for channel</source>
        <translation>Instrument modifié pour le canal</translation>
    </message>
    <message>
        <source>Choose Instrument for Channel %1</source>
        <translation>Choisir l&apos;instrument du canal %1</translation>
    </message>
</context>
<context>
    <name>InstrumentSettingsWidget</name>
    <message>
        <source>Instruments</source>
        <translation>Instruments</translation>
    </message>
    <message>
        <source>Load an instrument definition file (.ins) to map MIDI program numbers to instrument names. You can also edit names in the table below.</source>
        <translation>Chargez un fichier de définition d&apos;instruments (.ins) pour associer les numéros de programme MIDI à des noms d&apos;instruments. Vous pouvez aussi modifier les noms dans le tableau ci-dessous.</translation>
    </message>
    <message>
        <source>Definition file:</source>
        <translation>Fichier de définition&#xa0;:</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>Effacer la configuration</translation>
    </message>
    <message>
        <source>Reset to default (no instrument definitions)</source>
        <translation>Revenir aux valeurs par défaut (aucune définition d&apos;instrument)</translation>
    </message>
    <message>
        <source>Instrument:</source>
        <translation>Instrument&#xa0;:</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programme</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>Nom</translation>
    </message>
    <message>
        <source>Open Instrument Definition</source>
        <translation>Ouvrir une définition d&apos;instruments</translation>
    </message>
    <message>
        <source>Instrument Definitions (*.ins);;All Files (*)</source>
        <translation>Définitions d&apos;instruments (*.ins);;Tous les fichiers (*)</translation>
    </message>
</context>
<context>
    <name>KeySignatureEvent</name>
    <message>
        <source>C major</source>
        <extracomment>a key: the root, then major or minor (a lower-case root is a minor key)</extracomment>
        <translation>Do majeur</translation>
    </message>
    <message>
        <source>G major</source>
        <translation>Sol majeur</translation>
    </message>
    <message>
        <source>D major</source>
        <translation>Ré majeur</translation>
    </message>
    <message>
        <source>A major</source>
        <translation>La majeur</translation>
    </message>
    <message>
        <source>E major</source>
        <translation>Mi majeur</translation>
    </message>
    <message>
        <source>B major</source>
        <translation>Si majeur</translation>
    </message>
    <message>
        <source>F sharp major</source>
        <translation>Fa dièse majeur</translation>
    </message>
    <message>
        <source>F major</source>
        <translation>Fa majeur</translation>
    </message>
    <message>
        <source>B flat major</source>
        <translation>Si bémol majeur</translation>
    </message>
    <message>
        <source>E flat major</source>
        <translation>Mi bémol majeur</translation>
    </message>
    <message>
        <source>A flat major</source>
        <translation>La bémol majeur</translation>
    </message>
    <message>
        <source>D flat major</source>
        <translation>Ré bémol majeur</translation>
    </message>
    <message>
        <source>G flat major</source>
        <translation>Sol bémol majeur</translation>
    </message>
    <message>
        <source>C sharp major</source>
        <translation>Do dièse majeur</translation>
    </message>
    <message>
        <source>C flat major</source>
        <translation>Do bémol majeur</translation>
    </message>
    <message>
        <source>a minor</source>
        <translation>la mineur</translation>
    </message>
    <message>
        <source>e minor</source>
        <translation>mi mineur</translation>
    </message>
    <message>
        <source>b minor</source>
        <translation>si mineur</translation>
    </message>
    <message>
        <source>f sharp minor</source>
        <translation>fa dièse mineur</translation>
    </message>
    <message>
        <source>c sharp minor</source>
        <translation>do dièse mineur</translation>
    </message>
    <message>
        <source>g sharp minor</source>
        <translation>sol dièse mineur</translation>
    </message>
    <message>
        <source>d sharp minor</source>
        <translation>ré dièse mineur</translation>
    </message>
    <message>
        <source>d minor</source>
        <translation>ré mineur</translation>
    </message>
    <message>
        <source>g minor</source>
        <translation>sol mineur</translation>
    </message>
    <message>
        <source>c minor</source>
        <translation>do mineur</translation>
    </message>
    <message>
        <source>f minor</source>
        <translation>fa mineur</translation>
    </message>
    <message>
        <source>b flat minor</source>
        <translation>si bémol mineur</translation>
    </message>
    <message>
        <source>e flat minor</source>
        <translation>mi bémol mineur</translation>
    </message>
    <message>
        <source>a sharp minor</source>
        <translation>la dièse mineur</translation>
    </message>
    <message>
        <source>a flat minor</source>
        <translation>la bémol mineur</translation>
    </message>
</context>
<context>
    <name>KeybindsSettingsWidget</name>
    <message>
        <source>Customize keyboard shortcuts for actions.</source>
        <translation>Personnalisez les raccourcis clavier des actions.</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>Action</translation>
    </message>
    <message>
        <source>Shortcut</source>
        <translation>Raccourci</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <source>Restore All Defaults</source>
        <translation>Restaurer toutes les valeurs par défaut</translation>
    </message>
    <message>
        <source>Duplicate shortcut</source>
        <translation>Raccourci en double</translation>
    </message>
    <message>
        <source>Shortcut &apos;%1&apos; assigned to: %2</source>
        <translation>Raccourci «&#xa0;%1&#xa0;» attribué à&#xa0;: %2</translation>
    </message>
    <message>
        <source>Duplicate Shortcuts</source>
        <translation>Raccourcis en double</translation>
    </message>
    <message>
        <source>The following shortcuts are assigned to multiple actions:

%1

Please resolve these conflicts before saving.</source>
        <translation>Les raccourcis suivants sont attribués à plusieurs actions&#xa0;:

%1

Résolvez ces conflits avant d&apos;enregistrer.</translation>
    </message>
    <message>
        <source>Keybinds</source>
        <translation>Raccourcis clavier</translation>
    </message>
</context>
<context>
    <name>KnobWidget</name>
    <message>
        <source>Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.</source>
        <translation>Faites glisser vers le haut ou le bas (Maj&#xa0;: plus fin), ou utilisez la molette. Double-clic&#xa0;: valeur par défaut. Entrée&#xa0;: saisir une valeur.</translation>
    </message>
</context>
<context>
    <name>LanLiveJoinDialog</name>
    <message>
        <source>Join LAN Live Session</source>
        <translation>Rejoindre une session en direct LAN</translation>
    </message>
    <message>
        <source>Enter the 4-character pairing code your host shared with you. Both peers must be on the same local network.</source>
        <translation>Saisissez le code de jumelage à 4 caractères que votre hôte a partagé avec vous. Les deux participants doivent être sur le même réseau local.</translation>
    </message>
    <message>
        <source>Pairing code:</source>
        <translation>Code de jumelage&#xa0;:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Connecter</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>Le code doit comporter exactement 4 caractères.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Recherche du code %1 sur le réseau local…</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Connecté à %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message>
        <source>⚠ No host with code %1 found in 30 seconds. Make sure both peers are on the same network and the host has clicked Start.</source>
        <translation>⚠ Aucun hôte avec le code %1 trouvé en 30 secondes. Vérifiez que les deux participants sont sur le même réseau et que l&apos;hôte a cliqué sur Démarrer.</translation>
    </message>
</context>
<context>
    <name>LanLiveSession</name>
    <message>
        <source>LAN session ended — file was closed.</source>
        <translation>Session LAN terminée — le fichier a été fermé.</translation>
    </message>
    <message>
        <source>Could not open a TCP port for the LAN session.</source>
        <translation>Impossible d&apos;ouvrir un port TCP pour la session LAN.</translation>
    </message>
    <message>
        <source>Could not bind multicast announce socket. Other peers in your LAN won&apos;t auto-discover this session.</source>
        <translation>Impossible de lier le socket d&apos;annonce multicast. Les autres participants de votre LAN ne découvriront pas automatiquement cette session.</translation>
    </message>
    <message>
        <source>Hosting LAN session — code %1, port %2.</source>
        <translation>Hébergement de la session LAN — code %1, port %2.</translation>
    </message>
    <message>
        <source>A pairing code is required.</source>
        <translation>Un code de jumelage est requis.</translation>
    </message>
    <message>
        <source>Could not bind to the multicast group. Try the manual-IP fallback if your network blocks UDP multicast.</source>
        <translation>Impossible de se lier au groupe multicast. Essayez le repli par IP manuelle si votre réseau bloque le multicast UDP.</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>Recherche du code %1 sur le réseau local…</translation>
    </message>
    <message>
        <source>Sharing code %1 — waiting for peer(s)…</source>
        <translation>Partage du code %1 — en attente de participants…</translation>
    </message>
    <message>
        <source>Peer joining — establishing connection…</source>
        <translation>Un participant se connecte — établissement de la connexion…</translation>
    </message>
    <message>
        <source>WAN session failed (%1): %2</source>
        <translation>Échec de la session WAN (%1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Reconnecting (attempt %1 of %2)…</source>
        <translation>Reconnexion (tentative %1 sur %2)…</translation>
    </message>
    <message>
        <source>WAN connection failed: %1</source>
        <translation>Échec de la connexion WAN&#xa0;: %1</translation>
    </message>
    <message>
        <source>Starting WAN session — contacting rendezvous…</source>
        <translation>Démarrage de la session WAN — contact du rendezvous…</translation>
    </message>
    <message>
        <source>A rendezvous code is required.</source>
        <translation>Un code de rendezvous est requis.</translation>
    </message>
    <message>
        <source>Code verified — gathering candidates…</source>
        <translation>Code vérifié — collecte des candidats…</translation>
    </message>
    <message>
        <source>Host answered — establishing connection…</source>
        <translation>L&apos;hôte a répondu — établissement de la connexion…</translation>
    </message>
    <message>
        <source>Rendezvous (%1): %2</source>
        <translation>Rendezvous (%1)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Transport: %1</source>
        <translation>Transport&#xa0;: %1</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Recherche du code %1…</translation>
    </message>
    <message>
        <source>LAN session ended.</source>
        <translation>Session LAN terminée.</translation>
    </message>
    <message>
        <source>Host-takeover is a host-only privilege.</source>
        <translation>La reprise par l&apos;hôte est un privilège réservé à l&apos;hôte.</translation>
    </message>
    <message>
        <source>Only the current presenter can transfer the hat.</source>
        <translation>Seul le présentateur actuel peut transmettre le droit d&apos;édition.</translation>
    </message>
    <message>
        <source>%1 has disconnected — the hat stays with you.</source>
        <translation>%1 s&apos;est déconnecté — le droit d&apos;édition reste avec vous.</translation>
    </message>
    <message>
        <source>the target peer</source>
        <translation>le participant cible</translation>
    </message>
    <message>
        <source>message too large</source>
        <translation>message trop volumineux</translation>
    </message>
    <message>
        <source>rate limit</source>
        <translation>limite de débit</translation>
    </message>
    <message>
        <source>Session is now in Show mode. You are the presenter.</source>
        <translation>La session est maintenant en mode présentation. Vous êtes le présentateur.</translation>
    </message>
    <message>
        <source>Session is now in Edit mode. All peers can edit again.</source>
        <translation>La session est maintenant en mode édition. Tous les participants peuvent de nouveau modifier.</translation>
    </message>
    <message>
        <source>Host switched the session to Show mode.</source>
        <translation>L&apos;hôte a passé la session en mode présentation.</translation>
    </message>
    <message>
        <source>Host switched the session back to Edit mode.</source>
        <translation>L&apos;hôte a remis la session en mode édition.</translation>
    </message>
    <message>
        <source>Live sync paused — last edit was too large to send. Save and split the change, or leave the session and rejoin.</source>
        <translation>Synchro en direct suspendue — la dernière modification était trop volumineuse pour être envoyée. Enregistrez et scindez la modification, ou quittez la session et rejoignez-la de nouveau.</translation>
    </message>
    <message>
        <source>Connecting to %1 (%2:%3)…</source>
        <translation>Connexion à %1 (%2:%3)…</translation>
    </message>
    <message>
        <source>Joined LAN session hosted by %1.</source>
        <translation>Session LAN hébergée par %1 rejointe.</translation>
    </message>
    <message>
        <source>Disconnected from host. LAN session ended.</source>
        <translation>Déconnecté de l&apos;hôte. Session LAN terminée.</translation>
    </message>
    <message>
        <source>Peer connected — %1 total.</source>
        <translation>Participant connecté — %1 au total.</translation>
    </message>
    <message>
        <source>Peer disconnected — %1 remaining.</source>
        <translation>Participant déconnecté — il en reste %1.</translation>
    </message>
    <message>
        <source>Peer %1 reconnected at the same commit — no merge needed.</source>
        <translation>Le participant %1 s&apos;est reconnecté au même commit — aucune fusion nécessaire.</translation>
    </message>
    <message>
        <source>Host file is too large for the LAN transport (over 24 MB). Save a slimmer .mid before sharing.</source>
        <translation>Le fichier de l&apos;hôte est trop volumineux pour le transport LAN (plus de 24 MB). Enregistrez un .mid plus léger avant de partager.</translation>
    </message>
    <message>
        <source>Host hasn&apos;t saved this file yet. Tell the host to save the .mid before joining.</source>
        <translation>L&apos;hôte n&apos;a pas encore enregistré ce fichier. Demandez à l&apos;hôte d&apos;enregistrer le .mid avant de rejoindre.</translation>
    </message>
    <message>
        <source>Joined LAN session — synced from %1</source>
        <translation>Session LAN rejointe — synchronisation depuis %1</translation>
    </message>
    <message>
        <source>Sync: extend file length</source>
        <translation>Synchro&#xa0;: allonger la durée du fichier</translation>
    </message>
    <message>
        <source>Sync: shrink file length</source>
        <translation>Synchro&#xa0;: raccourcir la durée du fichier</translation>
    </message>
    <message>
        <source>Host rejected the connection.</source>
        <translation>L&apos;hôte a refusé la connexion.</translation>
    </message>
    <message>
        <source>Couldn&apos;t build a merge bundle from your history.</source>
        <translation>Impossible de créer un bundle de fusion à partir de votre historique.</translation>
    </message>
    <message>
        <source>Merge was not applied - the peer is no longer connected.</source>
        <translation>La fusion n&apos;a pas été appliquée - le participant n&apos;est plus connecté.</translation>
    </message>
    <message>
        <source>Merge was not applied - the session has ended.</source>
        <translation>La fusion n&apos;a pas été appliquée - la session est terminée.</translation>
    </message>
    <message>
        <source>Merge from %1 was not applied - the session has ended.</source>
        <translation>La fusion de %1 n&apos;a pas été appliquée - la session est terminée.</translation>
    </message>
    <message>
        <source>Host doesn&apos;t want to merge your changes right now.</source>
        <translation>L&apos;hôte ne souhaite pas fusionner vos modifications pour le moment.</translation>
    </message>
    <message>
        <source>host</source>
        <translation>hôte</translation>
    </message>
    <message>
        <source>(anonymous)</source>
        <translation>(anonyme)</translation>
    </message>
    <message numerus="yes">
        <source>Peer %1 reconnected, fast-forwarded by %n commit(s).</source>
        <translation>
            <numerusform>Le participant %1 s&apos;est reconnecté, avance rapide de %n commit.</numerusform>
            <numerusform>Le participant %1 s&apos;est reconnecté, avance rapide de %n commits.</numerusform>
        </translation>
    </message>
    <message>
        <source>Peer %1 has unmerged commits — awaiting their bundle…</source>
        <translation>Le participant %1 a des commits non fusionnés — en attente de son bundle…</translation>
    </message>
    <message numerus="yes">
        <source>Live edits paused for review: %n hunk(s) waiting from %1.</source>
        <translation>
            <numerusform>Modifications en direct suspendues pour vérification&#xa0;: %n hunk en attente de %1.</numerusform>
            <numerusform>Modifications en direct suspendues pour vérification&#xa0;: %n hunks en attente de %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Live sync from %1: %n hunk(s) applied, %2 skipped.</source>
        <translation>
            <numerusform>Synchro en direct de %1&#xa0;: %n hunk appliqué, %2 ignorés.</numerusform>
            <numerusform>Synchro en direct de %1&#xa0;: %n hunks appliqués, %2 ignorés.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Warning: host&apos;s file has more tracks (%1) than yours (%2). %n event(s) will be skipped — open the same .mid on both PCs.</source>
        <translation>
            <numerusform>Avertissement&#xa0;: le fichier de l&apos;hôte compte plus de pistes (%1) que le vôtre (%2). %n événement sera ignoré — ouvrez le même .mid sur les deux PC.</numerusform>
            <numerusform>Avertissement&#xa0;: le fichier de l&apos;hôte compte plus de pistes (%1) que le vôtre (%2). %n événements seront ignorés — ouvrez le même .mid sur les deux PC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 accepted %n change(s).</source>
        <translation>
            <numerusform>✓ %1 a accepté %n modification.</numerusform>
            <numerusform>✓ %1 a accepté %n modifications.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ %1 a tout rejeté (%n modification) — voir le journal.</numerusform>
            <numerusform>⚠ %1 a tout rejeté (%n modifications) — voir le journal.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 accepted %2 of %n change(s) — %3 skipped.</source>
        <translation>
            <numerusform>⚠ %1 a accepté %2 sur %n modification — %3 ignorées.</numerusform>
            <numerusform>⚠ %1 a accepté %2 sur %n modifications — %3 ignorées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Collaboration history synced from host (%n entry(ies)).</source>
        <translation>
            <numerusform>Historique de collaboration synchronisé depuis l&apos;hôte (%n entrée).</numerusform>
            <numerusform>Historique de collaboration synchronisé depuis l&apos;hôte (%n entrées).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Host has %n collaboration entry(ies) but Collaboration is disabled in your Settings — entries not adopted.</source>
        <translation>
            <numerusform>L&apos;hôte a %n entrée de collaboration mais la collaboration est désactivée dans vos paramètres — entrées non adoptées.</numerusform>
            <numerusform>L&apos;hôte a %n entrées de collaboration mais la collaboration est désactivée dans vos paramètres — entrées non adoptées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Could not adopt host&apos;s %n collaboration entry(ies) — see midieditor_ai.log for details.</source>
        <translation>
            <numerusform>Impossible d&apos;adopter %n entrée de collaboration de l&apos;hôte — voir midieditor_ai.log pour les détails.</numerusform>
            <numerusform>Impossible d&apos;adopter %n entrées de collaboration de l&apos;hôte — voir midieditor_ai.log pour les détails.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Welcome back — fast-forwarded %n change(s) from %1.</source>
        <translation>
            <numerusform>Bon retour — avance rapide de %n modification depuis %1.</numerusform>
            <numerusform>Bon retour — avance rapide de %n modifications depuis %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ The peer accepted %n change(s).</source>
        <translation>
            <numerusform>✓ Le participant a accepté %n modification.</numerusform>
            <numerusform>✓ Le participant a accepté %n modifications.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ Le participant a tout rejeté (%n modification) — voir le journal.</numerusform>
            <numerusform>⚠ Le participant a tout rejeté (%n modifications) — voir le journal.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer accepted %1 of %n change(s) — %2 skipped.</source>
        <translation>
            <numerusform>⚠ Le participant a accepté %1 sur %n modification — %2 ignorées.</numerusform>
            <numerusform>⚠ Le participant a accepté %1 sur %n modifications — %2 ignorées.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LanLiveStartDialog</name>
    <message>
        <source>LAN Live Session</source>
        <translation>Session en direct LAN</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a LAN Live Session.&lt;/b&gt;&lt;br&gt;Share the code with peers on the same network. Their edits will flow into your file every second, and yours into theirs.</source>
        <translation>&lt;b&gt;Vous hébergez une session en direct LAN.&lt;/b&gt;&lt;br&gt;Partagez le code avec les participants du même réseau. Leurs modifications arriveront dans votre fichier chaque seconde, et les vôtres dans le leur.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Copier le code</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Copier uniquement le code à 4 caractères dans le presse-papiers.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Copier l&apos;invitation</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Copier un message d&apos;invitation convivial à coller dans Discord, un chat ou un e-mail.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Participants connectés&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Arrêter la session</translation>
    </message>
    <message>
        <source>(waiting for someone to join…)</source>
        <translation>(en attente que quelqu&apos;un rejoigne…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Code %1 copié dans le presse-papiers.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI LAN live session.

In MidiEditor: Collab → Join LAN Live Session…
Code: %1

(Both PCs must be on the same local network.)</source>
        <translation>Rejoignez ma session en direct LAN MidiEditor AI.

Dans MidiEditor&#xa0;: Collaboration → Rejoindre une session en direct LAN…
Code&#xa0;: %1

(Les deux PC doivent être sur le même réseau local.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Invitation copiée — collez-la dans Discord, un chat ou un e-mail.</translation>
    </message>
</context>
<context>
    <name>LanguagesDialog</name>
    <message>
        <source>Languages</source>
        <translation>Langues</translation>
    </message>
    <message>
        <source>English is built in. Other languages are downloaded here when you want them. A downloaded language is chosen in the Language list and is used after a restart of the editor.</source>
        <translation>L&apos;anglais est intégré. Les autres langues se téléchargent ici lorsque vous en avez besoin. Une langue téléchargée se choisit dans la liste Langue et s&apos;applique après un redémarrage de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>Langue</translation>
    </message>
    <message>
        <source>Texts</source>
        <translation>Textes</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Taille</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>État</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Télécharger</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Retirer</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ouvrir le dossier</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>annulé</translation>
    </message>
    <message>
        <source>This is a development build (version %1): languages are offered for released versions only. Languages put into the languages folder by hand are listed below.</source>
        <translation>Ceci est une version de développement (version %1)&#xa0;: les langues ne sont proposées que pour les versions publiées. Les langues placées à la main dans le dossier des langues sont listées ci-dessous.</translation>
    </message>
    <message>
        <source>Asking which languages version %1 offers...</source>
        <translation>Recherche des langues proposées par la version %1...</translation>
    </message>
    <message>
        <source>the list is larger than allowed</source>
        <translation>la liste dépasse la taille autorisée</translation>
    </message>
    <message>
        <source>the server sent the request on to a place that is not allowed</source>
        <translation>le serveur a redirigé la requête vers un emplacement non autorisé</translation>
    </message>
    <message>
        <source>No languages are offered for version %1 - a version that is not released, or a release without languages. Languages put into the languages folder by hand are listed below.</source>
        <translation>Aucune langue n&apos;est proposée pour la version %1 - version non publiée, ou publication sans langues. Les langues placées à la main dans le dossier des langues sont listées ci-dessous.</translation>
    </message>
    <message>
        <source>the server answered %1</source>
        <translation>le serveur a répondu %1</translation>
    </message>
    <message>
        <source>Version %1 offers no other language yet.</source>
        <translation>La version %1 ne propose pas encore d&apos;autre langue.</translation>
    </message>
    <message>
        <source>Languages offered for version %1:</source>
        <translation>Langues proposées pour la version %1&#xa0;:</translation>
    </message>
    <message>
        <source>the list of languages is not valid (%1)</source>
        <translation>la liste des langues n&apos;est pas valide (%1)</translation>
    </message>
    <message>
        <source>The list of languages could not be loaded: %1. Languages that are installed are listed below.</source>
        <translation>Impossible de charger la liste des langues&#xa0;: %1. Les langues installées sont listées ci-dessous.</translation>
    </message>
    <message>
        <source>%L1 of %L2 texts</source>
        <translation>%L1 sur %L2 textes</translation>
    </message>
    <message>
        <source>available</source>
        <translation>disponible</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>installé</translation>
    </message>
    <message>
        <source>update available</source>
        <translation>mise à jour disponible</translation>
    </message>
    <message>
        <source>installed by hand</source>
        <translation>installé à la main</translation>
    </message>
    <message>
        <source>%1, in use</source>
        <translation>%1, en cours d&apos;utilisation</translation>
    </message>
    <message>
        <source>Update</source>
        <translation>Mettre à jour</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Téléchargement de %1...</translation>
    </message>
    <message>
        <source>the languages folder %1 cannot be created</source>
        <translation>le dossier des langues %1 ne peut pas être créé</translation>
    </message>
    <message>
        <source>%1 cannot be replaced</source>
        <translation>%1 ne peut pas être remplacé</translation>
    </message>
    <message>
        <source>%1 cannot be written</source>
        <translation>%1 ne peut pas être écrit</translation>
    </message>
    <message>
        <source>not an allowed file name: %1</source>
        <translation>nom de fichier non autorisé&#xa0;: %1</translation>
    </message>
    <message>
        <source>%1 cannot be written: %2</source>
        <translation>%1 ne peut pas être écrit&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 is larger than the list says</source>
        <translation>%1 est plus volumineux que ne l&apos;indique la liste</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>écriture sur le disque impossible</translation>
    </message>
    <message>
        <source>%1 is not the expected file (%2)</source>
        <translation>%1 n&apos;est pas le fichier attendu (%2)</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 est installé.</translation>
    </message>
    <message>
        <source>%1 was not installed: %2</source>
        <translation>%1 n&apos;a pas été installé&#xa0;: %2</translation>
    </message>
    <message>
        <source>Remove language</source>
        <translation>Retirer la langue</translation>
    </message>
    <message>
        <source>Remove %1 from the languages folder?</source>
        <translation>Retirer %1 du dossier des langues&#xa0;?</translation>
    </message>
    <message>
        <source>%1 was removed.</source>
        <translation>%1 a été retiré.</translation>
    </message>
    <message>
        <source>%1 could not be removed completely: %2</source>
        <translation>%1 n&apos;a pas pu être retiré complètement&#xa0;: %2</translation>
    </message>
    <message>
        <source>The languages folder %1 cannot be created.</source>
        <translation>Impossible de créer le dossier des langues %1.</translation>
    </message>
</context>
<context>
    <name>LayoutSettingsWidget</name>
    <message>
        <source>%1 (Essential)</source>
        <extracomment>%1 = the name of a toolbar action that cannot be removed</extracomment>
        <translation>%1 (essentiel)</translation>
    </message>
    <message>
        <source>Customize Toolbar</source>
        <translation>Personnaliser la barre d&apos;outils</translation>
    </message>
    <message>
        <source>Enable Customize Toolbar</source>
        <translation>Activer la personnalisation de la barre d&apos;outils</translation>
    </message>
    <message>
        <source>Enable this to customize individual actions and their order. When disabled, uses ideal default layouts.</source>
        <translation>Activez cette option pour personnaliser chaque action et leur ordre. Désactivée, elle utilise les dispositions par défaut idéales.</translation>
    </message>
    <message>
        <source>Toolbar Layout</source>
        <translation>Disposition de la barre d&apos;outils</translation>
    </message>
    <message>
        <source>Single row (compact)</source>
        <translation>Une seule rangée (compact)</translation>
    </message>
    <message>
        <source>Double row (larger icons with text)</source>
        <translation>Deux rangées (icônes plus grandes avec texte)</translation>
    </message>
    <message>
        <source>Toolbar Icon Size:</source>
        <translation>Taille des icônes de la barre d&apos;outils&#xa0;:</translation>
    </message>
    <message>
        <source>Toolbar Actions (drag to reorder):</source>
        <translation>Actions de la barre d&apos;outils (glissez pour réorganiser)&#xa0;:</translation>
    </message>
    <message>
        <source>Row 1:</source>
        <translation>Rangée 1&#xa0;:</translation>
    </message>
    <message>
        <source>Row 2:</source>
        <translation>Rangée 2&#xa0;:</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Rétablir les valeurs par défaut</translation>
    </message>
    <message>
        <source>Standard Tool</source>
        <translation>Outil standard</translation>
    </message>
    <message>
        <source>Select Left</source>
        <translation>Sélectionner à gauche</translation>
    </message>
    <message>
        <source>Select Right</source>
        <translation>Sélectionner à droite</translation>
    </message>
    <message>
        <source>Select Single</source>
        <translation>Sélectionner seul</translation>
    </message>
    <message>
        <source>Select Box</source>
        <translation>Sélection par zone</translation>
    </message>
    <message>
        <source>--- Separator ---</source>
        <translation>--- Séparateur ---</translation>
    </message>
    <message>
        <source>New Note</source>
        <translation>Nouvelle note</translation>
    </message>
    <message>
        <source>Remove Notes</source>
        <translation>Supprimer des notes</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Coller</translation>
    </message>
    <message>
        <source>Glue Notes (Same Channel)</source>
        <translation>Lier les notes (même canal)</translation>
    </message>
    <message>
        <source>Glue Notes (All Channels)</source>
        <translation>Lier les notes (tous les canaux)</translation>
    </message>
    <message>
        <source>Scissors</source>
        <translation>Ciseaux</translation>
    </message>
    <message>
        <source>Delete Overlaps</source>
        <translation>Supprimer les chevauchements</translation>
    </message>
    <message>
        <source>Back to Begin</source>
        <translation>Retour au début</translation>
    </message>
    <message>
        <source>Back Marker</source>
        <translation>Marqueur précédent</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>Reculer</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pause</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Enregistrement</translation>
    </message>
    <message>
        <source>Forward</source>
        <translation>Avancer</translation>
    </message>
    <message>
        <source>Forward Marker</source>
        <translation>Marqueur suivant</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Métronome</translation>
    </message>
    <message>
        <source>Align Left</source>
        <translation>Aligner à gauche</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Égaliser</translation>
    </message>
    <message>
        <source>Align Right</source>
        <translation>Aligner à droite</translation>
    </message>
    <message>
        <source>Zoom Horizontal In</source>
        <translation>Zoomer horizontalement</translation>
    </message>
    <message>
        <source>Zoom Horizontal Out</source>
        <translation>Dézoomer horizontalement</translation>
    </message>
    <message>
        <source>Zoom Vertical In</source>
        <translation>Zoomer verticalement</translation>
    </message>
    <message>
        <source>Zoom Vertical Out</source>
        <translation>Dézoomer verticalement</translation>
    </message>
    <message>
        <source>Lock Screen</source>
        <translation>Verrouiller l&apos;affichage</translation>
    </message>
    <message>
        <source>Quantize</source>
        <translation>Quantifier</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Magnétisme</translation>
    </message>
    <message>
        <source>MIDI Thru</source>
        <translation>MIDI Thru</translation>
    </message>
    <message>
        <source>Measure</source>
        <translation>Mesure</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Signature rythmique</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Move All Directions</source>
        <translation>Déplacer dans toutes les directions</translation>
    </message>
    <message>
        <source>Move Left/Right</source>
        <translation>Déplacer horizontalement</translation>
    </message>
    <message>
        <source>Move Up/Down</source>
        <translation>Déplacer verticalement</translation>
    </message>
    <message>
        <source>Size Change</source>
        <translation>Changement de taille</translation>
    </message>
    <message>
        <source>MIDI Panic</source>
        <translation>Panique MIDI</translation>
    </message>
    <message>
        <source>Transpose Selection</source>
        <translation>Transposer la sélection</translation>
    </message>
    <message>
        <source>Transpose Up</source>
        <translation>Transposer vers le haut</translation>
    </message>
    <message>
        <source>Transpose Down</source>
        <translation>Transposer vers le bas</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Séparer les accords en pistes</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Répartir les canaux en pistes</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>Corriger les canaux X|V</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>Séparation de batterie FFXIV</translation>
    </message>
    <message>
        <source>Check FFXIV Playability</source>
        <translation>Vérifier la jouabilité FFXIV</translation>
    </message>
    <message>
        <source>MIDI Visualizer</source>
        <translation>Visualiseur MIDI</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Visualiseur de paroles</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>Serveur MCP</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Mode SoundFont C64</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>Changement de moteur C64 (SF2/EMU)</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>Indicateur de voix FFXIV</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Temps du curseur</translation>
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
        <translation>Nouveau</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Rétablir</translation>
    </message>
</context>
<context>
    <name>LoggingSettingsWidget</name>
    <message>
        <source>Logging</source>
        <translation>Journalisation</translation>
    </message>
    <message>
        <source>Controls how much detail the app writes to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. Pick the lowest level that still surfaces what you&apos;re investigating &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; can produce hundreds of lines per second on a busy session.&lt;br&gt;&lt;br&gt;These rules apply to the whole app (Qt internals, MIDI engine, AI runner, collaboration, &amp;hellip;). For just-collab verbose logging use &lt;i&gt;Settings &amp;rarr; Collaboration &amp;rarr; Enable verbose collaboration logging&lt;/i&gt; instead.</source>
        <translation>Détermine le niveau de détail que l&apos;application écrit dans &lt;i&gt;midieditor_ai.log&lt;/i&gt; à côté de l&apos;exécutable. Choisissez le niveau le plus bas qui fait encore apparaître ce que vous étudiez &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; peut produire des centaines de lignes par seconde lors d&apos;une session chargée.&lt;br&gt;&lt;br&gt;Ces règles s&apos;appliquent à toute l&apos;application (composants internes de Qt, moteur MIDI, exécuteur d&apos;IA, collaboration, &amp;hellip;). Pour une journalisation détaillée de la seule collaboration, utilisez plutôt &lt;i&gt;Paramètres &amp;rarr; Collaboration &amp;rarr; Activer la journalisation détaillée de la collaboration&lt;/i&gt;.</translation>
    </message>
    <message>
        <source>&lt;b&gt;What gets logged&lt;/b&gt;</source>
        <translation>&lt;b&gt;Ce qui est journalisé&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Désactivé</translation>
    </message>
    <message>
        <source>No logging. The file stops growing entirely.</source>
        <translation>Aucune journalisation. Le fichier cesse complètement de grossir.</translation>
    </message>
    <message>
        <source>Errors only</source>
        <translation>Erreurs uniquement</translation>
    </message>
    <message>
        <source>Critical / fatal entries. Catches crashes; misses everything else.</source>
        <translation>Entrées critiques / fatales. Détecte les plantages&#xa0;; rate tout le reste.</translation>
    </message>
    <message>
        <source>Warnings (default)</source>
        <translation>Avertissements (par défaut)</translation>
    </message>
    <message>
        <source>+ recoverable issues, suspect state, network warnings.</source>
        <translation>+ problèmes récupérables, état suspect, avertissements réseau.</translation>
    </message>
    <message>
        <source>Info (verbose)</source>
        <translation>Info (détaillé)</translation>
    </message>
    <message>
        <source>+ lifecycle events: session start/stop, file load, sync ticks.</source>
        <translation>+ événements de cycle de vie&#xa0;: démarrage/arrêt de session, chargement de fichier, ticks de synchro.</translation>
    </message>
    <message>
        <source>Debug (very verbose)</source>
        <translation>Debug (très détaillé)</translation>
    </message>
    <message>
        <source>+ per-frame trace, every tool call, ICE candidates, raw frames.</source>
        <translation>+ trace par image, chaque appel d&apos;outil, candidats ICE, trames brutes.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview&lt;/b&gt; &amp;mdash; sample lines you&apos;d see at the selected level</source>
        <translation>&lt;b&gt;Aperçu&lt;/b&gt; &amp;mdash; exemples de lignes que vous verriez au niveau sélectionné</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>Ouvrir le fichier journal</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor / file viewer.</source>
        <translation>Ouvre midieditor_ai.log dans votre éditeur de texte ou visionneuse de fichiers par défaut.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Rotates at 10 MB &amp;middot; .log.1 / .2 / .3 backups&lt;/i&gt;</source>
        <translation>&lt;i&gt;Rotation à 10 MB &amp;middot; sauvegardes .log.1 / .2 / .3&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Advanced &amp;mdash; per-category overrides (one Qt filter rule per line)&lt;/i&gt;</source>
        <translation>&lt;i&gt;Avancé &amp;mdash; remplacements par catégorie (une règle de filtre Qt par ligne)&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Standard Qt logging filter rules. Per-category overrides take precedence over the level above. One rule per line. Empty = no overrides.

Examples:
  midieditor.collab.diff=true        — enable a single category
  midieditor.collab.rtc.*.debug=false — silence rtc-only debug
  qt.*=false                          — silence all of Qt</source>
        <translation>Règles de filtrage de journalisation Qt standard. Les remplacements par catégorie l&apos;emportent sur le niveau ci-dessus. Une règle par ligne. Vide = aucun remplacement.

Exemples&#xa0;:
  midieditor.collab.diff=true        — activer une seule catégorie
  midieditor.collab.rtc.*.debug=false — masquer le debug rtc uniquement
  qt.*=false                          — masquer tout Qt</translation>
    </message>
    <message>
        <source>(no log lines emitted at any severity)</source>
        <translation>(aucune ligne de journal émise, quelle que soit la gravité)</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: none.&lt;/b&gt; No entries written. Pick this if you don&apos;t need a log at all.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Croissance du fichier&#xa0;: nulle.&lt;/b&gt; Aucune entrée écrite. Choisissez ceci si vous n&apos;avez pas besoin de journal.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: minimal.&lt;/b&gt; Only critical / fatal lines (~kilobytes per session). Best when you want to keep the log file tiny but still capture crashes.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Croissance du fichier&#xa0;: minime.&lt;/b&gt; Uniquement les lignes critiques / fatales (~quelques kilo-octets par session). Idéal pour garder un fichier journal minuscule tout en capturant les plantages.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: small.&lt;/b&gt; A few hundred lines per typical session (~tens of KB). The default and the right choice for normal use.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;Croissance du fichier&#xa0;: faible.&lt;/b&gt; Quelques centaines de lignes par session typique (~des dizaines de KB). La valeur par défaut et le bon choix pour un usage normal.</translation>
    </message>
    <message>
        <source>&amp;#x1F7E1; &lt;b&gt;File growth: moderate.&lt;/b&gt; Sync-tick summaries, session lifecycle, traffic counters &amp;mdash; roughly a few MB per hour of active editing. Useful when reproducing a Live-Mode issue.</source>
        <translation>&amp;#x1F7E1; &lt;b&gt;Croissance du fichier&#xa0;: modérée.&lt;/b&gt; Résumés des ticks de synchro, cycle de vie de la session, compteurs de trafic &amp;mdash; environ quelques MB par heure d&apos;édition active. Utile pour reproduire un problème en mode Live.</translation>
    </message>
    <message>
        <source>&amp;#x1F534; &lt;b&gt;File growth: large + perf hit.&lt;/b&gt; Every frame, every ICE candidate, every diff iteration &amp;mdash; tens to hundreds of MB per hour, can lag the editor while writing. Use only briefly while debugging; switch back to &lt;i&gt;Warnings&lt;/i&gt; afterwards. Files rotate at 10&amp;nbsp;MB so disk usage caps at ~40&amp;nbsp;MB.</source>
        <translation>&amp;#x1F534; &lt;b&gt;Croissance du fichier&#xa0;: importante + impact sur les performances.&lt;/b&gt; Chaque image, chaque candidat ICE, chaque itération de diff &amp;mdash; des dizaines à des centaines de MB par heure, peut ralentir l&apos;éditeur pendant l&apos;écriture. À n&apos;utiliser que brièvement pour déboguer&#xa0;; revenez ensuite à &lt;i&gt;Avertissements&lt;/i&gt;. Les fichiers tournent à 10&amp;nbsp;MB, l&apos;utilisation du disque est donc plafonnée à ~40&amp;nbsp;MB.</translation>
    </message>
</context>
<context>
    <name>LyricImportDialog</name>
    <message>
        <source>Import Lyrics</source>
        <translation>Importer les paroles</translation>
    </message>
    <message>
        <source>Paste or type your lyrics below (one line = one phrase):</source>
        <translation>Collez ou saisissez vos paroles ci-dessous (une ligne = une phrase)&#xa0;:</translation>
    </message>
    <message>
        <source>Verse 1:
I walk along the empty road
The only one that I have ever known

Chorus:
And the stars are shining bright</source>
        <translation>Couplet 1&#xa0;:
Je marche le long de la route déserte
La seule que j&apos;aie jamais connue

Refrain&#xa0;:
Et les étoiles brillent de mille feux</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Options</translation>
    </message>
    <message>
        <source>Skip empty lines (treat as phrase separators)</source>
        <translation>Ignorer les lignes vides (les traiter comme des séparateurs de phrases)</translation>
    </message>
    <message>
        <source>Skip lines starting with [ ] (section headers)</source>
        <translation>Ignorer les lignes commençant par [ ] (en-têtes de section)</translation>
    </message>
    <message>
        <source>Default phrase duration:</source>
        <translation>Durée de phrase par défaut&#xa0;:</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Start offset:</source>
        <translation>Décalage de début&#xa0;:</translation>
    </message>
    <message>
        <source>Preview: 0 phrases detected</source>
        <translation>Aperçu&#xa0;: 0 phrase détectée</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Later</source>
        <translation>Importer &amp;&amp; synchroniser plus tard</translation>
    </message>
    <message>
        <source>Creates blocks with placeholder timings.
Use Tap-to-Sync later to set precise timings.</source>
        <translation>Crée des blocs avec des durées provisoires.
Utilisez plus tard la synchronisation au tapotement pour régler des durées précises.</translation>
    </message>
    <message>
        <source>Import with Even Spacing</source>
        <translation>Importer avec espacement régulier</translation>
    </message>
    <message>
        <source>Distributes phrases evenly across the file duration.</source>
        <translation>Répartit les phrases uniformément sur la durée du fichier.</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Now</source>
        <translation>Importer &amp;&amp; synchroniser maintenant</translation>
    </message>
    <message>
        <source>Import with placeholder timings and immediately
open the Tap-to-Sync dialog.</source>
        <translation>Importe avec des durées provisoires et ouvre immédiatement
la fenêtre de synchronisation au tapotement.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message numerus="yes">
        <source>Preview: %n phrase(s) detected</source>
        <translation>
            <numerusform>Aperçu&#xa0;: %n phrase détectée</numerusform>
            <numerusform>Aperçu&#xa0;: %n phrases détectées</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricManager</name>
    <message>
        <source>Edit Lyric Metadata</source>
        <translation>Modifier les métadonnées des paroles</translation>
    </message>
    <message>
        <source>Add Lyric Block</source>
        <translation>Ajouter un bloc de paroles</translation>
    </message>
    <message>
        <source>Remove Lyric Block</source>
        <translation>Retirer un bloc de paroles</translation>
    </message>
    <message>
        <source>Move Lyric Block</source>
        <translation>Déplacer un bloc de paroles</translation>
    </message>
    <message>
        <source>Edit Lyric Text</source>
        <translation>Modifier le texte des paroles</translation>
    </message>
    <message>
        <source>Import Lyrics from Text</source>
        <translation>Importer des paroles depuis un texte</translation>
    </message>
    <message>
        <source>Import Lyrics from SRT</source>
        <translation>Importer des paroles depuis un SRT</translation>
    </message>
    <message>
        <source>Export Lyrics to MIDI</source>
        <translation>Exporter les paroles vers MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Effacer toutes les paroles</translation>
    </message>
</context>
<context>
    <name>LyricMetadataDialog</name>
    <message>
        <source>Lyric Settings</source>
        <translation>Paramètres des paroles</translation>
    </message>
    <message>
        <source>These fields are used when exporting to LRC format.
They correspond to standard LRC header tags.</source>
        <translation>Ces champs sont utilisés lors de l&apos;export au format LRC.
Ils correspondent aux balises d&apos;en-tête LRC standard.</translation>
    </message>
    <message>
        <source>e.g. Happy Tunes</source>
        <translation>par ex. Happy Tunes</translation>
    </message>
    <message>
        <source>Artist [ar]:</source>
        <translation>Artiste [ar]&#xa0;:</translation>
    </message>
    <message>
        <source>e.g. Saufen</source>
        <translation>par ex. Saufen</translation>
    </message>
    <message>
        <source>Title [ti]:</source>
        <translation>Titre [ti]&#xa0;:</translation>
    </message>
    <message>
        <source>e.g. Greatest Hits</source>
        <translation>par ex. Greatest Hits</translation>
    </message>
    <message>
        <source>Album [al]:</source>
        <translation>Album [al]&#xa0;:</translation>
    </message>
    <message>
        <source>e.g. John Doe</source>
        <translation>par ex. John Doe</translation>
    </message>
    <message>
        <source>Lyrics by [by]:</source>
        <translation>Auteur des paroles [by]&#xa0;:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>Positive = lyrics appear later, Negative = earlier</source>
        <translation>Positif = les paroles apparaissent plus tard, négatif = plus tôt</translation>
    </message>
    <message>
        <source>Offset [offset]:</source>
        <translation>Décalage [offset]&#xa0;:</translation>
    </message>
</context>
<context>
    <name>LyricSyncDialog</name>
    <message>
        <source>Sync Lyrics</source>
        <translation>Synchroniser les paroles</translation>
    </message>
    <message>
        <source>Stopped: 00:00 / %1</source>
        <translation>Arrêté&#xa0;: 00:00 / %1</translation>
    </message>
    <message>
        <source>Current phrase (%1 / %2):</source>
        <translation>Phrase actuelle (%1 / %2)&#xa0;:</translation>
    </message>
    <message>
        <source>Upcoming:</source>
        <translation>À venir&#xa0;:</translation>
    </message>
    <message>
        <source>HOLD [Space] while the phrase is being sung
Press = phrase starts    Release = phrase ends</source>
        <translation>MAINTENEZ [Espace] pendant que la phrase est chantée
Appui = la phrase commence    Relâchement = la phrase se termine</translation>
    </message>
    <message>
        <source>Scroll editor</source>
        <translation>Faire défiler l&apos;éditeur</translation>
    </message>
    <message>
        <source>Scroll the background editor during playback</source>
        <translation>Faire défiler l&apos;éditeur en arrière-plan pendant la lecture</translation>
    </message>
    <message>
        <source>Rewind 5s</source>
        <translation>Reculer de 5 s</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Undo Last</source>
        <translation>Annuler le dernier</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>Terminé</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Playing: %1 / %2</source>
        <translation>Lecture&#xa0;: %1 / %2</translation>
    </message>
    <message>
        <source>Stopped: %1 / %2</source>
        <translation>Arrêté&#xa0;: %1 / %2</translation>
    </message>
    <message>
        <source>All phrases synced!</source>
        <translation>Toutes les phrases sont synchronisées&#xa0;!</translation>
    </message>
    <message>
        <source>No lyrics available</source>
        <translation>Aucune parole disponible</translation>
    </message>
    <message>
        <source>--- end of lyrics ---</source>
        <translation>--- fin des paroles ---</translation>
    </message>
    <message>
        <source>All phrases synced! Press Done to apply timings.</source>
        <translation>Toutes les phrases sont synchronisées&#xa0;! Appuyez sur Terminé pour appliquer les durées.</translation>
    </message>
    <message numerus="yes">
        <source>Synced: %1 / %n phrase(s)</source>
        <translation>
            <numerusform>Synchronisé&#xa0;: %1 sur %n phrase</numerusform>
            <numerusform>Synchronisé&#xa0;: %1 sur %n phrases</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricTimelineWidget</name>
    <message>
        <source>Edit Text...</source>
        <translation>Modifier le texte...</translation>
    </message>
    <message>
        <source>Delete Block</source>
        <translation>Supprimer le bloc</translation>
    </message>
    <message>
        <source>Split at Cursor</source>
        <translation>Diviser au curseur</translation>
    </message>
    <message>
        <source>Merge with Next</source>
        <translation>Fusionner avec le suivant</translation>
    </message>
    <message>
        <source>Insert Block Before</source>
        <translation>Insérer un bloc avant</translation>
    </message>
    <message>
        <source>Insert Block After</source>
        <translation>Insérer un bloc après</translation>
    </message>
    <message>
        <source>Edit Lyric</source>
        <translation>Modifier la parole</translation>
    </message>
    <message>
        <source>Lyric text:</source>
        <translation>Texte de la parole&#xa0;:</translation>
    </message>
    <message>
        <source>Insert Block Here</source>
        <translation>Insérer un bloc ici</translation>
    </message>
    <message>
        <source>Lyric Settings...</source>
        <translation>Paramètres des paroles...</translation>
    </message>
    <message>
        <source>No lyrics — add Text or Lyric events to see them here</source>
        <translation>Aucune parole — ajoutez des événements Texte ou Parole pour les voir ici</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Paramètres</translation>
    </message>
    <message>
        <source>Edit Lyric Block</source>
        <translation>Modifier le bloc de paroles</translation>
    </message>
    <message>
        <source>Delete Lyric Blocks</source>
        <translation>Supprimer des blocs de paroles</translation>
    </message>
    <message>
        <source>Split Lyric Block</source>
        <translation>Diviser un bloc de paroles</translation>
    </message>
    <message>
        <source>Merge Lyric Blocks</source>
        <translation>Fusionner des blocs de paroles</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>MIDI Visualizer</source>
        <translation>Visualiseur MIDI</translation>
    </message>
    <message>
        <source>MIDI activity visualizer - shows per-channel velocity during playback</source>
        <translation>Visualiseur d&apos;activité MIDI - affiche la vélocité par canal pendant la lecture</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>Temps du curseur</translation>
    </message>
    <message>
        <source>Retro time display — cursor / playback time, length, remaining, BPM, bar; click to cycle</source>
        <translation>Affichage rétro du temps — temps du curseur / de lecture, durée, reste, BPM, mesure&#xa0;; cliquez pour changer</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>Visualiseur de paroles</translation>
    </message>
    <message>
        <source>Live lyric display — shows current lyrics during playback (karaoke-style)</source>
        <translation>Affichage des paroles en direct — montre les paroles actuelles pendant la lecture (style karaoké)</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>Serveur MCP</translation>
    </message>
    <message>
        <source>Toggle MCP Server on/off</source>
        <translation>Activer ou désactiver le serveur MCP</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>Toggle FFXIV SoundFont Mode on/off</source>
        <translation>Activer ou désactiver le mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>Mode SoundFont C64</translation>
    </message>
    <message>
        <source>Toggle C64 SoundFont Mode (SID waveform presets) on/off</source>
        <translation>Activer ou désactiver le mode SoundFont C64 (préréglages de formes d&apos;onde SID)</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>Changement de moteur C64 (SF2/EMU)</translation>
    </message>
    <message>
        <source>Retro toolbar switch to pick the C64 engine: SoundFont or Emulation</source>
        <translation>Commutateur rétro de la barre d&apos;outils pour choisir le moteur C64&#xa0;: SoundFont ou émulation</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>Indicateur de voix FFXIV</translation>
    </message>
    <message>
        <source>FFXIV voice-load gauge — shows how many of the 16 simultaneous voices are in use</source>
        <translation>Indicateur de charge de voix FFXIV — montre combien des 16 voix simultanées sont utilisées</translation>
    </message>
    <message>
        <source>New tab (new empty document)</source>
        <translation>Nouvel onglet (nouveau document vide)</translation>
    </message>
    <message>
        <source>A second editor group is collapsed here - click to restore it</source>
        <translation>Un second groupe d&apos;éditeurs est réduit ici - cliquez pour le restaurer</translation>
    </message>
    <message>
        <source>Close the collapsed second editor group and its tabs</source>
        <translation>Fermer le second groupe d&apos;éditeurs réduit et ses onglets</translation>
    </message>
    <message>
        <source>Lyrics</source>
        <translation>Paroles</translation>
    </message>
    <message>
        <source>FFXIV
Voices</source>
        <translation>FFXIV
Voix</translation>
    </message>
    <message>
        <source>Add track</source>
        <translation>Ajouter une piste</translation>
    </message>
    <message>
        <source>All tracks audible</source>
        <translation>Toutes les pistes audibles</translation>
    </message>
    <message>
        <source>Mute all tracks</source>
        <translation>Couper le son de toutes les pistes</translation>
    </message>
    <message>
        <source>Show all tracks</source>
        <translation>Afficher toutes les pistes</translation>
    </message>
    <message>
        <source>Hide all tracks</source>
        <translation>Masquer toutes les pistes</translation>
    </message>
    <message>
        <source>Tracks</source>
        <translation>Pistes</translation>
    </message>
    <message>
        <source>All channels audible</source>
        <translation>Tous les canaux audibles</translation>
    </message>
    <message>
        <source>Mute all channels</source>
        <translation>Couper le son de tous les canaux</translation>
    </message>
    <message>
        <source>Show all channels</source>
        <translation>Afficher tous les canaux</translation>
    </message>
    <message>
        <source>Hide all channels</source>
        <translation>Masquer tous les canaux</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>Canaux</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>Historique</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>Événement</translation>
    </message>
    <message>
        <source>Collaboration</source>
        <translation>Collaboration</translation>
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
        <translation>Votre dernier message de chat n&apos;a pas été remis (%1). Les autres participants ne l&apos;ont pas vu.</translation>
    </message>
    <message>
        <source>Add new events to ...</source>
        <translation>Ajouter les nouveaux événements à ...</translation>
    </message>
    <message>
        <source>Channel: </source>
        <translation>Canal&#xa0;: </translation>
    </message>
    <message>
        <source>Percussion channel</source>
        <translation>Canal de percussions</translation>
    </message>
    <message>
        <source>Track: </source>
        <translation>Piste&#xa0;: </translation>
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
        <translation>Un morceau entier à partir d&apos;une description - le modèle de langage planifie, le modèle MIDI compose</translation>
    </message>
    <message>
        <source>MIDI generation with music-generation models: continue, compose, re-pitch - several variants per run</source>
        <translation>Génération MIDI avec des modèles de génération musicale&#xa0;: prolonger, composer, changer les hauteurs - plusieurs variantes par exécution</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with a model that runs on this PC</source>
        <translation>Transforme un enregistrement en MIDI avec un modèle qui s&apos;exécute sur ce PC</translation>
    </message>
    <message>
        <source>CPU, memory, GPU and video memory, and what the local model servers use</source>
        <translation>Processeur, mémoire, GPU et mémoire vidéo, et ce qu&apos;utilisent les serveurs de modèles locaux</translation>
    </message>
    <message>
        <source>Auto-saved</source>
        <translation>Enregistré automatiquement</translation>
    </message>
    <message>
        <source>Undo history of the active document and the undo-snapshot memory of all open tabs (structural estimate; Task Manager shows more).
It is a running total: it does not drop on Undo (undone steps stay in memory so Redo can restore them) and it does not drop when redo steps are discarded by a new edit - read it as an upper bound. Closed tabs leave the figure, but their history stays in memory until the app closes.</source>
        <translation>Historique d&apos;annulation du document actif et mémoire des instantanés d&apos;annulation de tous les onglets ouverts (estimation structurelle&#xa0;; le Gestionnaire des tâches en montre davantage).
C&apos;est un total cumulé&#xa0;: il ne diminue pas lors d&apos;une annulation (les étapes annulées restent en mémoire pour que Rétablir puisse les restaurer) ni lorsque des étapes de rétablissement sont abandonnées par une nouvelle modification - lisez-le comme une borne supérieure. Les onglets fermés sortent du chiffre, mais leur historique reste en mémoire jusqu&apos;à la fermeture de l&apos;application.</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>Local</translation>
    </message>
    <message>
        <source>Online</source>
        <translation>En ligne</translation>
    </message>
    <message>
        <source>%1: hosting (%2) — waiting for peers</source>
        <translation>%1&#xa0;: hébergement (%2) — en attente de participants</translation>
    </message>
    <message>
        <source>%1: joined %2</source>
        <translation>%1&#xa0;: connecté à %2</translation>
    </message>
    <message>
        <source>Tabs are locked for the live collaboration session</source>
        <translation>Les onglets sont verrouillés pendant la session de collaboration en direct</translation>
    </message>
    <message>
        <source>%1 cannot be opened. %2</source>
        <translation>%1 ne peut pas être ouvert. %2</translation>
    </message>
    <message>
        <source>Tabs are locked</source>
        <translation>Onglets verrouillés</translation>
    </message>
    <message>
        <source>The live collaboration session keeps the editor on one document.</source>
        <translation>La session de collaboration en direct limite l&apos;éditeur à un seul document.</translation>
    </message>
    <message>
        <source>Drop to transcribe</source>
        <translation>Déposez pour transcrire</translation>
    </message>
    <message>
        <source>The recording goes to the Transcribe tab.</source>
        <translation>L&apos;enregistrement est envoyé à l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>Cet enregistrement ne peut pas être lu</translation>
    </message>
    <message>
        <source>Drop to open</source>
        <translation>Déposez pour ouvrir</translation>
    </message>
    <message>
        <source>Opens in a new tab in this group.</source>
        <translation>S&apos;ouvre dans un nouvel onglet de ce groupe.</translation>
    </message>
    <message>
        <source>Opens in a new tab.</source>
        <translation>S&apos;ouvre dans un nouvel onglet.</translation>
    </message>
    <message>
        <source>This file type cannot be opened</source>
        <translation>Ce type de fichier ne peut pas être ouvert</translation>
    </message>
    <message>
        <source>Presenter is using: %1</source>
        <translation>Le présentateur utilise&#xa0;: %1</translation>
    </message>
    <message>
        <source>New tab in this editor group</source>
        <translation>Nouvel onglet dans ce groupe d&apos;éditeurs</translation>
    </message>
    <message>
        <source>Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only</source>
        <translation>Synchroniser cette vue sur celle de gauche pour comparer&#xa0;: le défilement, le curseur et la lecture suivent la vue de gauche, et ce côté passe en lecture seule</translation>
    </message>
    <message>
        <source>Collapse this group (keep its tabs; Split restores it)</source>
        <translation>Réduire ce groupe (ses onglets sont conservés&#xa0;; Diviser le restaure)</translation>
    </message>
    <message>
        <source>Close this group and all its tabs</source>
        <translation>Fermer ce groupe et tous ses onglets</translation>
    </message>
    <message>
        <source>Editor Groups</source>
        <translation>Groupes d&apos;éditeurs</translation>
    </message>
    <message>
        <source>Open a second file in another tab, then split to move it into a second editor group.</source>
        <translation>Ouvrez un second fichier dans un autre onglet, puis divisez pour le déplacer dans un second groupe d&apos;éditeurs.</translation>
    </message>
    <message>
        <source>Moved %1 into a second editor group (click a pane to focus it)</source>
        <translation>%1 déplacé dans un second groupe d&apos;éditeurs (cliquez sur un volet pour lui donner le focus)</translation>
    </message>
    <message>
        <source>Group 2 (%1)</source>
        <translation>Groupe 2 (%1)</translation>
    </message>
    <message>
        <source>Second editor group collapsed - its tabs are kept (Split restores it)</source>
        <translation>Second groupe d&apos;éditeurs réduit - ses onglets sont conservés (Diviser le restaure)</translation>
    </message>
    <message>
        <source>Second editor group restored</source>
        <translation>Second groupe d&apos;éditeurs restauré</translation>
    </message>
    <message>
        <source>Second editor group closed</source>
        <translation>Second groupe d&apos;éditeurs fermé</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>Sans titre</translation>
    </message>
    <message>
        <source>New Tab</source>
        <translation>Nouvel onglet</translation>
    </message>
    <message>
        <source>Open a new empty document in a tab (in the focused group)</source>
        <translation>Ouvrir un nouveau document vide dans un onglet (dans le groupe actif)</translation>
    </message>
    <message>
        <source>Split into a second editor group / close it again</source>
        <translation>Diviser en un second groupe d&apos;éditeurs / le refermer</translation>
    </message>
    <message>
        <source>Duplicate the current document into a new tab</source>
        <translation>Dupliquer le document actuel dans un nouvel onglet</translation>
    </message>
    <message>
        <source>Close All Tabs</source>
        <translation>Fermer tous les onglets</translation>
    </message>
    <message>
        <source>Close all tabs in both editor groups (with save prompts), then start fresh</source>
        <translation>Fermer tous les onglets des deux groupes d&apos;éditeurs (avec invites d&apos;enregistrement), puis repartir de zéro</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copie)</translation>
    </message>
    <message>
        <source>Clone Tab</source>
        <translation>Cloner l&apos;onglet</translation>
    </message>
    <message>
        <source>Could not duplicate the current document.</source>
        <translation>Impossible de dupliquer le document actuel.</translation>
    </message>
    <message>
        <source>The editor is shutting down.</source>
        <translation>L&apos;éditeur est en cours de fermeture.</translation>
    </message>
    <message>
        <source>A live collaboration session keeps the editor on one document - the result can be opened as a tab when the session has ended.</source>
        <translation>Une session de collaboration en direct limite l&apos;éditeur à un seul document - le résultat peut être ouvert dans un onglet une fois la session terminée.</translation>
    </message>
    <message>
        <source>The generated file could not be read.</source>
        <translation>Le fichier généré n&apos;a pas pu être lu.</translation>
    </message>
    <message>
        <source>A live session began: what the generator had under way was stopped. A song build can be resumed after the session.</source>
        <translation>Une session en direct a commencé&#xa0;: ce que le générateur avait en cours a été arrêté. La création d&apos;un morceau peut être reprise après la session.</translation>
    </message>
    <message>
        <source>No variants of MidiPilot&apos;s Creator wait for a pick.</source>
        <translation>Aucune variante du Creator de MidiPilot n&apos;attend de choix.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus model running here.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime et ne peut donc pas exécuter de modèles sur ce PC&#xa0;: le changement de hauteurs nécessite un modèle Orpheus exécuté ici.</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - set one up in Settings &gt; MidiPilot AI.</source>
        <translation>MidiPilot n&apos;a pas encore de fournisseur d&apos;IA - configurez-en un dans Paramètres &gt; MidiPilot AI.</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator still works on other bars - pick a variant (or keep none) first.</source>
        <translation>Le Creator de MidiPilot travaille encore sur d&apos;autres mesures - choisissez d&apos;abord une variante (ou n&apos;en gardez aucune).</translation>
    </message>
    <message>
        <source>MidiPilot is still answering - wait for it, or click Stop.</source>
        <translation>MidiPilot est encore en train de répondre - attendez, ou cliquez sur Stop.</translation>
    </message>
    <message>
        <source>MidiPilot stays in its current chat (the Creator mode starts a new one), or it is busy.</source>
        <translation>MidiPilot reste dans son chat actuel (le mode Creator en démarre un nouveau), ou il est occupé.</translation>
    </message>
    <message>
        <source>Select notes of the bars to write anew first.</source>
        <translation>Sélectionnez d&apos;abord des notes des mesures à réécrire.</translation>
    </message>
    <message>
        <source>bar %1</source>
        <translation>mesure %1</translation>
    </message>
    <message>
        <source>bars %1-%2</source>
        <translation>mesures %1-%2</translation>
    </message>
    <message>
        <source>Write %1 anew: </source>
        <translation>Réécrire %1&#xa0;: </translation>
    </message>
    <message>
        <source>Creator mode: say how %1 should sound - e.g. &quot;more drive&quot;, &quot;calmer&quot;, &quot;like before but wilder&quot;. With only some instruments&apos; notes selected, only those are written anew; the MIDI model writes variants, you listen and keep one or none.</source>
        <translation>Mode Creator&#xa0;: dites comment %1 doit sonner - par ex. «&#xa0;plus de mordant&#xa0;», «&#xa0;plus calme&#xa0;», «&#xa0;comme avant mais plus sauvage&#xa0;». Si seules les notes de certains instruments sont sélectionnées, seules celles-ci sont réécrites&#xa0;; le modèle MIDI écrit des variantes, vous les écoutez et en gardez une ou aucune.</translation>
    </message>
    <message>
        <source>From bar %1, write 8 bars: </source>
        <translation>À partir de la mesure %1, écrire 8 mesures&#xa0;: </translation>
    </message>
    <message>
        <source>Creator mode: say what should come from bar %1 on - e.g. &quot;a calm interlude&quot;, &quot;4 bars, build up to the chorus&quot;. The MIDI model continues the music before it; you listen and keep one or none.</source>
        <translation>Mode Creator&#xa0;: dites ce qui doit venir à partir de la mesure %1 - par ex. «&#xa0;un interlude calme&#xa0;», «&#xa0;4 mesures, montée vers le refrain&#xa0;». Le modèle MIDI prolonge la musique qui précède&#xa0;; vous écoutez et en gardez une ou aucune.</translation>
    </message>
    <message>
        <source>A check against the recording is still listening - wait for it or cancel it.</source>
        <translation>Une vérification par rapport à l&apos;enregistrement est encore en cours d&apos;écoute - attendez ou annulez-la.</translation>
    </message>
    <message>
        <source>Closed all tabs</source>
        <translation>Tous les onglets ont été fermés</translation>
    </message>
    <message>
        <source>Collaboration session ended - tabs unlocked</source>
        <translation>Session de collaboration terminée - onglets déverrouillés</translation>
    </message>
    <message>
        <source>Sync on - the right view follows the left (scroll, cursor &amp; playback); right is read-only</source>
        <translation>Synchro activée - la vue de droite suit celle de gauche (défilement, curseur et lecture)&#xa0;; la droite est en lecture seule</translation>
    </message>
    <message>
        <source>Sync off - both views are independent again</source>
        <translation>Synchro désactivée - les deux vues sont de nouveau indépendantes</translation>
    </message>
    <message>
        <source>The primary group must keep at least one tab</source>
        <translation>Le groupe principal doit garder au moins un onglet</translation>
    </message>
    <message>
        <source>%1 overwrote %2</source>
        <translation>%1 a écrasé %2</translation>
    </message>
    <message>
        <source>%1 saved %2</source>
        <translation>%1 a enregistré %2</translation>
    </message>
    <message>
        <source>%1 created a new document</source>
        <translation>%1 a créé un nouveau document</translation>
    </message>
    <message>
        <source>%1 opened %2</source>
        <translation>%1 a ouvert %2</translation>
    </message>
    <message>
        <source>%1 closed %2</source>
        <translation>%1 a fermé %2</translation>
    </message>
    <message>
        <source>Could not start SID playback — check the audio output device.</source>
        <translation>Impossible de démarrer la lecture SID — vérifiez le périphérique de sortie audio.</translation>
    </message>
    <message>
        <source>Information</source>
        <translation>Information</translation>
    </message>
    <message>
        <source>No events recorded.</source>
        <translation>Aucun événement enregistré.</translation>
    </message>
    <message>
        <source>Save as MIDI</source>
        <translation>Enregistrer en MIDI</translation>
    </message>
    <message>
        <source>This file was imported from a format that can&apos;t be saved back in place (SID / Guitar Pro / MusicXML / MuseScore).

It will be saved as a Standard MIDI file (.mid). Your original file stays untouched.</source>
        <translation>Ce fichier a été importé depuis un format qui ne peut pas être réenregistré sur place (SID / Guitar Pro / MusicXML / MuseScore).

Il sera enregistré comme fichier MIDI standard (.mid). Votre fichier d&apos;origine reste intact.</translation>
    </message>
    <message>
        <source>Channels/Tracks mute</source>
        <translation>Canaux/pistes muets</translation>
    </message>
    <message>
        <source>One or more channels/tracks are not audible. They will be audible in the saved file.</source>
        <translation>Un ou plusieurs canaux/pistes ne sont pas audibles. Ils seront audibles dans le fichier enregistré.</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message>
        <source>The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.</source>
        <translation>Le fichier n&apos;a pas pu être enregistré. Vérifiez que le dossier de destination existe et que vous avez les droits d&apos;accès nécessaires pour y écrire.</translation>
    </message>
    <message>
        <source>Saved without the variant that was placed for listening - select it again in the pick window to hear it</source>
        <translation>Enregistré sans la variante placée pour l&apos;écoute - sélectionnez-la de nouveau dans la fenêtre de choix pour l&apos;entendre</translation>
    </message>
    <message>
        <source>Save file as...</source>
        <translation>Enregistrer le fichier sous...</translation>
    </message>
    <message>
        <source>MIDI files (*.mid *.midi);;All files (*)</source>
        <translation>Fichiers MIDI (*.mid *.midi);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Open file</source>
        <translation>Ouvrir un fichier</translation>
    </message>
    <message>
        <source>Auto-Save Recovery</source>
        <translation>Récupération de l&apos;enregistrement automatique</translation>
    </message>
    <message>
        <source>A more recent auto-saved backup was found for:
%1

Backup from: %2
Original from: %3

Would you like to recover the backup?</source>
        <translation>Une sauvegarde enregistrée automatiquement plus récente a été trouvée pour&#xa0;:
%1

Sauvegarde du&#xa0;: %2
Original du&#xa0;: %3

Voulez-vous récupérer la sauvegarde&#xa0;?</translation>
    </message>
    <message>
        <source>Rendering SID via the libsidplayfp engine…</source>
        <translation>Rendu du SID via le moteur libsidplayfp…</translation>
    </message>
    <message>
        <source>Importing SID</source>
        <translation>Importation du SID</translation>
    </message>
    <message>
        <source>Recovered from auto-save backup</source>
        <translation>Récupéré depuis la sauvegarde automatique</translation>
    </message>
    <message>
        <source>The MusicXML file could not be imported. It may be malformed, empty, or use unsupported features.</source>
        <translation>Le fichier MusicXML n&apos;a pas pu être importé. Il est peut-être mal formé, vide, ou utilise des fonctions non prises en charge.</translation>
    </message>
    <message>
        <source>The MuseScore file could not be imported. It may be malformed, password-protected, or use an unsupported version.</source>
        <translation>Le fichier MuseScore n&apos;a pas pu être importé. Il est peut-être mal formé, protégé par mot de passe, ou d&apos;une version non prise en charge.</translation>
    </message>
    <message>
        <source>The Guitar Pro file could not be imported. It may be damaged or use an unsupported version.</source>
        <translation>Le fichier Guitar Pro n&apos;a pas pu être importé. Il est peut-être endommagé ou d&apos;une version non prise en charge.</translation>
    </message>
    <message>
        <source>The MML file could not be imported. It may contain syntax errors.</source>
        <translation>Le fichier MML n&apos;a pas pu être importé. Il contient peut-être des erreurs de syntaxe.</translation>
    </message>
    <message>
        <source>The SID tune could not be imported. It may use a player the converter can&apos;t run yet (e.g. an RSID that installs its own IRQ with no play address).</source>
        <translation>Le morceau SID n&apos;a pas pu être importé. Il utilise peut-être un lecteur que le convertisseur ne sait pas encore exécuter (par ex. un RSID qui installe son propre IRQ sans adresse de lecture).</translation>
    </message>
    <message>
        <source>The file is damaged and cannot be opened.</source>
        <translation>Le fichier est endommagé et ne peut pas être ouvert.</translation>
    </message>
    <message>
        <source>All channels visible</source>
        <translation>Tous les canaux visibles</translation>
    </message>
    <message>
        <source>Untitled document</source>
        <translation>Document sans titre</translation>
    </message>
    <message>
        <source>Save file?</source>
        <translation>Enregistrer le fichier&#xa0;?</translation>
    </message>
    <message>
        <source>Save &quot;%1&quot; before closing?</source>
        <translation>Enregistrer «&#xa0;%1&#xa0;» avant de fermer&#xa0;?</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <source>Close without saving</source>
        <translation>Fermer sans enregistrer</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Scalefactor</source>
        <translation>Facteur d&apos;échelle</translation>
    </message>
    <message>
        <source>Scalefactor:</source>
        <translation>Facteur d&apos;échelle&#xa0;:</translation>
    </message>
    <message>
        <source>Scale events</source>
        <translation>Mettre les événements à l&apos;échelle</translation>
    </message>
    <message>
        <source>Align left</source>
        <translation>Aligner à gauche</translation>
    </message>
    <message>
        <source>Align right</source>
        <translation>Aligner à droite</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>Égaliser</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>Corriger les canaux X|V</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>Fixing channels...</source>
        <translation>Correction des canaux...</translation>
    </message>
    <message>
        <source>Fix X|V Channels - Result</source>
        <translation>Corriger les canaux X|V - Résultat</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>Égaliseur SoundFont FFXIV</translation>
    </message>
    <message>
        <source>FluidSynth support is not compiled in.</source>
        <translation>La prise en charge de FluidSynth n&apos;est pas incluse.</translation>
    </message>
    <message>
        <source>Remove event(s)</source>
        <translation>Supprimer des événements</translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) stayed on their channel - a channel keeps its instrument</source>
        <translation>
            <numerusform>%n changement de programme est resté sur son canal - un canal garde son instrument</numerusform>
            <numerusform>%n changements de programme sont restés sur leur canal - un canal garde son instrument</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not copied - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n changement de programme non copié - le canal garde son instrument</numerusform>
            <numerusform>%n changements de programme non copiés - le canal garde son instrument</numerusform>
        </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Comme sélectionné pour les nouveaux événements</translation>
    </message>
    <message>
        <source>Keep track</source>
        <translation>Conserver la piste</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>Couper le son du canal</translation>
    </message>
    <message>
        <source>Select solo channel</source>
        <translation>Sélectionner le canal solo</translation>
    </message>
    <message>
        <source>Channel visibility changed</source>
        <translation>Visibilité du canal modifiée</translation>
    </message>
    <message>
        <source>Set Track Name</source>
        <translation>Définir le nom de la piste</translation>
    </message>
    <message>
        <source>Edit Track Name</source>
        <translation>Modifier le nom de la piste</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Supprimer la piste</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed!
 It&apos;s the last track of the file.</source>
        <translation>La piste sélectionnée ne peut pas être supprimée&#xa0;!
 C&apos;est la dernière piste du fichier.</translation>
    </message>
    <message>
        <source>Track name (New Track)</source>
        <translation>Nom de la piste (Nouvelle piste)</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Afficher la piste</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Couper le son de la piste</translation>
    </message>
    <message>
        <source>±2 semitones (General MIDI default)</source>
        <translation>±2 demi-tons (par défaut General MIDI)</translation>
    </message>
    <message>
        <source>±12 semitones (Guitar/Bass VSTs)</source>
        <translation>±12 demi-tons (VST guitare/basse)</translation>
    </message>
    <message>
        <source>±24 semitones (Extreme pitch modulation)</source>
        <translation>±24 demi-tons (modulation de hauteur extrême)</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>Personnalisé...</translation>
    </message>
    <message>
        <source>Pitch Bend Range</source>
        <translation>Plage de Pitch Bend</translation>
    </message>
    <message>
        <source>Select pitch bend sensitivity range:</source>
        <translation>Choisissez la plage de sensibilité du pitch bend&#xa0;:</translation>
    </message>
    <message>
        <source>Custom Pitch Bend Range</source>
        <translation>Plage de Pitch Bend personnalisée</translation>
    </message>
    <message>
        <source>Enter pitch bend range in semitones (±):</source>
        <translation>Saisissez la plage de pitch bend en demi-tons (±)&#xa0;:</translation>
    </message>
    <message>
        <source>Convert pitch bends to notes</source>
        <translation>Convertir les pitch bends en notes</translation>
    </message>
    <message>
        <source>Explode chords to tracks</source>
        <translation>Séparer les accords en pistes</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Répartir les canaux en pistes</translation>
    </message>
    <message>
        <source>This track only uses one channel - nothing to split.</source>
        <translation>Cette piste n&apos;utilise qu&apos;un seul canal - rien à répartir.</translation>
    </message>
    <message>
        <source>Split channels to tracks</source>
        <translation>Répartir les canaux en pistes</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>Séparation de batterie FFXIV</translation>
    </message>
    <message>
        <source>This track looks like the result of a previous drum split. Splitting it again can re-map notes that are already correct.

Continue anyway?</source>
        <translation>Cette piste ressemble au résultat d&apos;une séparation de batterie précédente. La séparer de nouveau peut réaffecter des notes déjà correctes.

Continuer quand même&#xa0;?</translation>
    </message>
    <message>
        <source>The current track has no drum notes on channel 10 to split.</source>
        <translation>La piste actuelle n&apos;a aucune note de batterie à séparer sur le canal 10.</translation>
    </message>
    <message>
        <source>FFXIV drum split</source>
        <translation>Séparation de batterie FFXIV</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load: no notes selected</source>
        <translation>Auto-Fit (charge de voix)&#xa0;: aucune note sélectionnée</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - use &quot;Open Settings&quot; in the panel to set one up.</source>
        <translation>MidiPilot n&apos;a pas encore de fournisseur d&apos;IA - utilisez «&#xa0;Ouvrir les paramètres&#xa0;» dans le panneau pour en configurer un.</translation>
    </message>
    <message>
        <source>MidiPilot is busy - try again when the current request finishes.</source>
        <translation>MidiPilot est occupé - réessayez quand la requête en cours sera terminée.</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>Supprimer les notes en collision</translation>
    </message>
    <message>
        <source>MidiPilot could not take the request right now (busy or not configured). Try again in a moment.</source>
        <translation>MidiPilot n&apos;a pas pu prendre la requête en charge pour le moment (occupé ou non configuré). Réessayez dans un instant.</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Cloner la piste</translation>
    </message>
    <message>
        <source>Merge Track</source>
        <translation>Fusionner la piste</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed.</source>
        <translation>La piste sélectionnée ne peut pas être supprimée.</translation>
    </message>
    <message>
        <source>Move Track Up</source>
        <translation>Monter la piste</translation>
    </message>
    <message>
        <source>Move Track Down</source>
        <translation>Descendre la piste</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Quantifier la piste</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Transposer d&apos;une octave vers le haut</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Transposer d&apos;une octave vers le bas</translation>
    </message>
    <message>
        <source>Clear Track Events</source>
        <translation>Effacer les événements de la piste</translation>
    </message>
    <message>
        <source>Move Track Events to Channel</source>
        <translation>Déplacer les événements de la piste vers le canal</translation>
    </message>
    <message>
        <source>PR token</source>
        <translation>Token de PR</translation>
    </message>
    <message>
        <source>Could not decode the smart-paste token.

%1

Falling back to a regular paste.</source>
        <translation>Impossible de décoder le token de collage intelligent.

%1

Retour à un collage normal.</translation>
    </message>
    <message>
        <source>Smart-paste token</source>
        <translation>Token de collage intelligent</translation>
    </message>
    <message>
        <source>This PR was created against a different file you have locally:

%1

Switch to it and apply the PR there?</source>
        <translation>Cette PR a été créée pour un autre fichier que vous avez en local&#xa0;:

%1

Basculer vers celui-ci et y appliquer la PR&#xa0;?</translation>
    </message>
    <message>
        <source>Paste Special</source>
        <translation>Collage spécial</translation>
    </message>
    <message>
        <source>No cross-instance clipboard data is available.
Copy events in another MidiEditor window first.</source>
        <translation>Aucune donnée de presse-papiers inter-instances n&apos;est disponible.
Copiez d&apos;abord des événements dans une autre fenêtre MidiEditor.</translation>
    </message>
    <message>
        <source>Auto-saved - the variant that was placed for listening was taken out for the backup; select it again in the pick window to hear it</source>
        <translation>Enregistré automatiquement - la variante placée pour l&apos;écoute a été retirée de la sauvegarde&#xa0;; sélectionnez-la de nouveau dans la fenêtre de choix pour l&apos;entendre</translation>
    </message>
    <message numerus="yes">
        <source>... and %n more</source>
        <translation>
            <numerusform>... et %n autre</numerusform>
            <numerusform>... et %n autres</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-saved backups of %n document(s) that had not been saved to a file were found:</source>
        <translation>
            <numerusform>Sauvegardes automatiques trouvées pour %n document non enregistré dans un fichier&#xa0;:</numerusform>
            <numerusform>Sauvegardes automatiques trouvées pour %n documents non enregistrés dans un fichier&#xa0;:</numerusform>
        </translation>
    </message>
    <message>
        <source>Recover them? Each one opens in a tab of its own. &quot;No&quot; deletes the backups.</source>
        <translation>Les récupérer&#xa0;? Chacune s&apos;ouvre dans son propre onglet. «&#xa0;Non&#xa0;» supprime les sauvegardes.</translation>
    </message>
    <message numerus="yes">
        <source>%n backup(s) could not be read and were deleted.</source>
        <translation>
            <numerusform>%n sauvegarde n&apos;a pas pu être lue et a été supprimée.</numerusform>
            <numerusform>%n sauvegardes n&apos;ont pas pu être lues et ont été supprimées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Recovered %n document(s) from auto-save backups</source>
        <translation>
            <numerusform>%n document récupéré depuis les sauvegardes automatiques</numerusform>
            <numerusform>%n documents récupérés depuis les sauvegardes automatiques</numerusform>
        </translation>
    </message>
    <message>
        <source>Set spread-time</source>
        <translation>Définir le temps d&apos;étalement</translation>
    </message>
    <message>
        <source>Spread time [ms]</source>
        <translation>Temps d&apos;étalement [ms]</translation>
    </message>
    <message>
        <source>Spread events</source>
        <translation>Étaler les événements</translation>
    </message>
    <message>
        <source>Spreading done</source>
        <translation>Étalement terminé</translation>
    </message>
    <message>
        <source>File</source>
        <translation>Fichier</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>Édition</translation>
    </message>
    <message>
        <source>Tools</source>
        <translation>Outils</translation>
    </message>
    <message>
        <source>View</source>
        <translation>Affichage</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Midi</source>
        <translation>MIDI</translation>
    </message>
    <message>
        <source>Help</source>
        <translation>Aide</translation>
    </message>
    <message>
        <source>New</source>
        <translation>Nouveau</translation>
    </message>
    <message>
        <source>Open...</source>
        <translation>Ouvrir...</translation>
    </message>
    <message>
        <source>Open recent...</source>
        <translation>Ouvrir un fichier récent...</translation>
    </message>
    <message>
        <source>Save as...</source>
        <translation>Enregistrer sous...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Exporter l&apos;audio...</translation>
    </message>
    <message>
        <source>Export MusicXML...</source>
        <translation>Exporter en MusicXML...</translation>
    </message>
    <message>
        <source>Transcribe Audio...</source>
        <translation>Transcrire un enregistrement...</translation>
    </message>
    <message>
        <source>Turn a recording (wav, mp3, ...) into MIDI on this PC</source>
        <translation>Transformer un enregistrement (wav, mp3, ...) en MIDI sur ce PC</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it cannot transcribe recordings</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC, elle ne peut donc pas transcrire d&apos;enregistrements</translation>
    </message>
    <message>
        <source>Create PR...</source>
        <translation>Créer une PR...</translation>
    </message>
    <message>
        <source>Create a shareable PR from the current file&apos;s latest commit — copy as token or save as bundle file.</source>
        <translation>Créer une PR partageable à partir du dernier commit du fichier actuel — la copier comme token ou l&apos;enregistrer comme fichier bundle.</translation>
    </message>
    <message>
        <source>Save first</source>
        <translation>Enregistrez d&apos;abord</translation>
    </message>
    <message>
        <source>Save the file first — collaboration history is stored in a sidecar next to the .mid on disk.</source>
        <translation>Enregistrez d&apos;abord le fichier — l&apos;historique de collaboration est stocké dans un fichier annexe à côté du .mid sur le disque.</translation>
    </message>
    <message>
        <source>Could not initialize collaboration</source>
        <translation>Impossible d&apos;initialiser la collaboration</translation>
    </message>
    <message>
        <source>Could not write the collaboration sidecar. Check directory permissions for the folder containing the MIDI file.</source>
        <translation>Impossible d&apos;écrire le fichier annexe de collaboration. Vérifiez les autorisations du dossier contenant le fichier MIDI.</translation>
    </message>
    <message>
        <source>Compact history...</source>
        <translation>Compacter l&apos;historique...</translation>
    </message>
    <message>
        <source>Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved.</source>
        <translation>Supprime les données de diff des commits plus anciens pour réduire le fichier annexe. Les auteurs, les messages et la chaîne de hachage sont conservés.</translation>
    </message>
    <message>
        <source>Compact collaboration history?</source>
        <translation>Compacter l&apos;historique de collaboration&#xa0;?</translation>
    </message>
    <message>
        <source>This strips diff data (hunks) from commits older than the last %1.

Author, message, and hash chain are preserved — only the bulky before/after event arrays are dropped. This is one-way: removed hunks cannot be restored.

Continue?</source>
        <translation>Ceci supprime les données de diff (hunks) des commits antérieurs aux %1 derniers.

L&apos;auteur, le message et la chaîne de hachage sont conservés — seuls les volumineux tableaux d&apos;événements avant/après sont supprimés. C&apos;est irréversible&#xa0;: les hunks supprimés ne peuvent pas être restaurés.

Continuer&#xa0;?</translation>
    </message>
    <message>
        <source>Compact history</source>
        <translation>Compacter l&apos;historique</translation>
    </message>
    <message>
        <source>No older commits had hunk data — nothing to compact.</source>
        <translation>Aucun commit plus ancien n&apos;avait de données de hunk — rien à compacter.</translation>
    </message>
    <message>
        <source>Import PR...</source>
        <translation>Importer une PR...</translation>
    </message>
    <message>
        <source>Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging.</source>
        <translation>Importer un fichier bundle de PR (.midiedit-pr.json) et vérifier ses hunks avant la fusion.</translation>
    </message>
    <message>
        <source>Import PR bundle</source>
        <translation>Importer un bundle de PR</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)</source>
        <translation>Bundle de PR MidiEditor (*.midiedit-pr.json);;Tous les fichiers (*.*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>Échec de l&apos;importation</translation>
    </message>
    <message>
        <source>Could not load the PR bundle.

%1</source>
        <translation>Impossible de charger le bundle de PR.

%1</translation>
    </message>
    <message>
        <source>This file hasn&apos;t been saved yet. Save it first — &quot;work on a copy when hosting&quot; needs the original on disk to base the copy off.</source>
        <translation>Ce fichier n&apos;a pas encore été enregistré. Enregistrez-le d&apos;abord — «&#xa0;travailler sur une copie lors de l&apos;hébergement&#xa0;» a besoin de l&apos;original sur le disque pour en tirer la copie.</translation>
    </message>
    <message>
        <source>Could not write the session copy to %1. The session has not started.</source>
        <translation>Impossible d&apos;écrire la copie de session dans %1. La session n&apos;a pas démarré.</translation>
    </message>
    <message>
        <source>Wrote the session copy to %1 but couldn&apos;t open it. Try opening it manually.</source>
        <translation>Copie de session écrite dans %1 mais impossible de l&apos;ouvrir. Essayez de l&apos;ouvrir manuellement.</translation>
    </message>
    <message>
        <source>Hosting on a copy: %1 (original unchanged)</source>
        <translation>Hébergement sur une copie&#xa0;: %1 (original inchangé)</translation>
    </message>
    <message>
        <source>How should peers be able to edit?</source>
        <translation>Comment les participants doivent-ils pouvoir modifier&#xa0;?</translation>
    </message>
    <message>
        <source>Edit mode: every peer can edit and broadcast changes (the original co-editing behaviour).

Show mode: only you can edit; other peers see your edits live but cannot contribute. The hat (= editing rights) can be passed to a peer later, one at a time. Useful for tutorials, demos, and walkthroughs.</source>
        <translation>Mode édition&#xa0;: chaque participant peut modifier et diffuser des changements (le comportement de coédition d&apos;origine).

Mode présentation&#xa0;: vous seul pouvez modifier&#xa0;; les autres participants voient vos modifications en direct mais ne peuvent pas contribuer. Le droit d&apos;édition peut être transmis plus tard à un participant, un seul à la fois. Utile pour les tutoriels, les démos et les présentations pas à pas.</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>Présentation</translation>
    </message>
    <message>
        <source>Start LAN Live Session...</source>
        <translation>Démarrer une session en direct LAN...</translation>
    </message>
    <message>
        <source>Host a real-time co-editing session for peers on the same local network.</source>
        <translation>Héberger une session de coédition en temps réel pour des participants du même réseau local.</translation>
    </message>
    <message>
        <source>LAN Live Session</source>
        <translation>Session en direct LAN</translation>
    </message>
    <message>
        <source>Open a MIDI file first — there&apos;s nothing to sync yet.</source>
        <translation>Ouvrez d&apos;abord un fichier MIDI — il n&apos;y a encore rien à synchroniser.</translation>
    </message>
    <message>
        <source>Could not start the LAN session (TCP port or multicast bind failed).</source>
        <translation>Impossible de démarrer la session LAN (échec du port TCP ou de la liaison multicast).</translation>
    </message>
    <message>
        <source>Join LAN Live Session...</source>
        <translation>Rejoindre une session en direct LAN...</translation>
    </message>
    <message>
        <source>Connect to a peer on the same local network using their pairing code.</source>
        <translation>Se connecter à un participant du même réseau local avec son code de jumelage.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot; — your currently loaded file is not touched.
Choosing No ends the session.</source>
        <translation>L&apos;hôte souhaite partager ce fichier MIDI&#xa0;:

%1

L&apos;ouvrir&#xa0;? Il sera enregistré dans votre dossier partagé sous «&#xa0;&lt;name&gt;_shared.mid&#xa0;» — votre fichier actuellement chargé n&apos;est pas touché.
Choisir Non met fin à la session.</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file with you:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot;.
Choosing No ends the session — there&apos;s nothing to edit without a file.</source>
        <translation>L&apos;hôte souhaite partager ce fichier MIDI avec vous&#xa0;:

%1

L&apos;ouvrir&#xa0;? Il sera enregistré dans votre dossier partagé sous «&#xa0;&lt;name&gt;_shared.mid&#xa0;».
Choisir Non met fin à la session — il n&apos;y a rien à modifier sans fichier.</translation>
    </message>
    <message>
        <source>Could not write the received MIDI to %1.</source>
        <translation>Impossible d&apos;écrire le MIDI reçu dans %1.</translation>
    </message>
    <message>
        <source>Could not open the received MIDI file. The session has been ended.</source>
        <translation>Impossible d&apos;ouvrir le fichier MIDI reçu. La session a été terminée.</translation>
    </message>
    <message>
        <source>Opened local copy of session file before connecting</source>
        <translation>Copie locale du fichier de session ouverte avant la connexion</translation>
    </message>
    <message>
        <source>Leave Live Session</source>
        <translation>Quitter la session en direct</translation>
    </message>
    <message>
        <source>End the current Live Session.</source>
        <translation>Terminer la session en direct en cours.</translation>
    </message>
    <message>
        <source>Leave Local Live Session</source>
        <translation>Quitter la session en direct locale</translation>
    </message>
    <message>
        <source>End the current Local Live Session.</source>
        <translation>Terminer la session en direct locale en cours.</translation>
    </message>
    <message>
        <source>Leave Online Live Session</source>
        <translation>Quitter la session en direct en ligne</translation>
    </message>
    <message>
        <source>End the current Online Live Session.</source>
        <translation>Terminer la session en direct en ligne en cours.</translation>
    </message>
    <message>
        <source>Start WAN Live Session…</source>
        <translation>Démarrer une session en direct WAN…</translation>
    </message>
    <message>
        <source>Host a live session over the internet — share a 4-character code with one peer to connect.</source>
        <translation>Héberger une session en direct sur Internet — partagez un code à 4 caractères avec un participant pour le connecter.</translation>
    </message>
    <message>
        <source>Checking rendezvous…</source>
        <translation>Vérification du rendezvous…</translation>
    </message>
    <message>
        <source>Could not reach the rendezvous service.

Reason: %1
URL:    %2

Open Settings → Collaboration → WAN Live Session — rendezvous to switch to a different URL or clear the field to use the bundled default.</source>
        <translation>Impossible de joindre le service de rendezvous.

Raison&#xa0;: %1
URL&#xa0;:    %2

Ouvrez Paramètres → Collaboration → Session en direct WAN — rendezvous pour passer à une autre URL ou videz le champ afin d&apos;utiliser la valeur par défaut fournie.</translation>
    </message>
    <message>
        <source>WAN Live Session</source>
        <translation>Session en direct WAN</translation>
    </message>
    <message>
        <source>Could not start the WAN session (transport setup failed).</source>
        <translation>Impossible de démarrer la session WAN (échec de la configuration du transport).</translation>
    </message>
    <message>
        <source>Join WAN Live Session…</source>
        <translation>Rejoindre une session en direct WAN…</translation>
    </message>
    <message>
        <source>Connect to a peer over the internet using the 4-character code they shared with you.</source>
        <translation>Se connecter à un participant sur Internet avec le code à 4 caractères qu&apos;il a partagé avec vous.</translation>
    </message>
    <message>
        <source>Join WAN Live Session</source>
        <translation>Rejoindre une session en direct WAN</translation>
    </message>
    <message>
        <source>Pause incoming live edits for review</source>
        <translation>Suspendre les modifications en direct entrantes pour vérification</translation>
    </message>
    <message>
        <source>Queue incoming live edits (LAN and WAN) instead of applying them immediately. Use &apos;Review pending live edits…&apos; to inspect and apply.</source>
        <translation>Met en file d&apos;attente les modifications en direct entrantes (LAN et WAN) au lieu de les appliquer immédiatement. Utilisez «&#xa0;Vérifier les modifications en direct en attente…&#xa0;» pour les inspecter et les appliquer.</translation>
    </message>
    <message>
        <source>Review pending live edits…</source>
        <translation>Vérifier les modifications en direct en attente…</translation>
    </message>
    <message>
        <source>Open the cherry-pick review dialog for incoming live edits (LAN or WAN) that have been paused.</source>
        <translation>Ouvre la boîte de dialogue de sélection (cherry-pick) pour les modifications en direct entrantes (LAN ou WAN) qui ont été suspendues.</translation>
    </message>
    <message>
        <source>Review pending live edits</source>
        <translation>Vérifier les modifications en direct en attente</translation>
    </message>
    <message>
        <source>No queued live edits to review.</source>
        <translation>Aucune modification en direct en file d&apos;attente à vérifier.</translation>
    </message>
    <message>
        <source>Open a MIDI file first.</source>
        <translation>Ouvrez d&apos;abord un fichier MIDI.</translation>
    </message>
    <message>
        <source>Switch session mode</source>
        <translation>Changer de mode de session</translation>
    </message>
    <message>
        <source>Host-only: flip the active session between Edit (everyone edits) and Show (you become the presenter, others watch). Useful for ad-hoc demos in the middle of a co-edit session.</source>
        <translation>Réservé à l&apos;hôte&#xa0;: fait basculer la session active entre le mode édition (tout le monde modifie) et le mode présentation (vous devenez le présentateur, les autres regardent). Utile pour des démos improvisées au milieu d&apos;une session de coédition.</translation>
    </message>
    <message>
        <source>Pass the hat to...</source>
        <translation>Transmettre le droit d&apos;édition à...</translation>
    </message>
    <message>
        <source>Show Mode: hand editing rights to a peer. Only the current presenter can transfer the hat.</source>
        <translation>Mode présentation&#xa0;: transmettre les droits de modification à un participant. Seul le présentateur actuel peut transmettre le droit d&apos;édition.</translation>
    </message>
    <message>
        <source>Pass the hat</source>
        <translation>Transmettre le droit d&apos;édition</translation>
    </message>
    <message>
        <source>No peers are currently connected to pass the hat to.</source>
        <translation>Aucun participant n&apos;est connecté à qui transmettre le droit d&apos;édition.</translation>
    </message>
    <message>
        <source>Choose a peer to hand editing rights to:</source>
        <translation>Choisissez un participant à qui transmettre les droits de modification&#xa0;:</translation>
    </message>
    <message>
        <source>Yield the hat</source>
        <translation>Rendre le droit d&apos;édition</translation>
    </message>
    <message>
        <source>Show Mode: hand the hat back to the host without picking a specific successor. Useful when you&apos;re done presenting and have no particular next presenter in mind.</source>
        <translation>Mode présentation&#xa0;: rendre le droit d&apos;édition à l&apos;hôte sans désigner de successeur précis. Utile quand vous avez fini de présenter et n&apos;avez pas de prochain présentateur en tête.</translation>
    </message>
    <message>
        <source>Request the hat</source>
        <translation>Demander le droit d&apos;édition</translation>
    </message>
    <message>
        <source>Show Mode: ask the current presenter for editing rights. They will see a prompt and can accept or decline.</source>
        <translation>Mode présentation&#xa0;: demander les droits de modification au présentateur actuel. Il verra une invite et pourra accepter ou refuser.</translation>
    </message>
    <message>
        <source>Hat request sent to the presenter.</source>
        <translation>Demande de droit d&apos;édition envoyée au présentateur.</translation>
    </message>
    <message>
        <source>Take the hat</source>
        <translation>Prendre le droit d&apos;édition</translation>
    </message>
    <message>
        <source>Show Mode: host privilege — reclaim the hat when the current presenter has stopped responding.</source>
        <translation>Mode présentation&#xa0;: privilège de l&apos;hôte — reprendre le droit d&apos;édition quand le présentateur actuel ne répond plus.</translation>
    </message>
    <message>
        <source>Hat request</source>
        <translation>Demande de droit d&apos;édition</translation>
    </message>
    <message>
        <source>%1 is requesting the hat.</source>
        <translation>%1 demande le droit d&apos;édition.</translation>
    </message>
    <message>
        <source>Accept to hand them editing rights, or decline to keep the hat.</source>
        <translation>Acceptez pour lui transmettre les droits de modification, ou refusez pour garder le droit d&apos;édition.</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
    <message>
        <source>Decline</source>
        <translation>Refuser</translation>
    </message>
    <message>
        <source>Hat request from %1 declined.</source>
        <translation>Demande de droit d&apos;édition de %1 refusée.</translation>
    </message>
    <message>
        <source>Host took the hat (presenter was silent).</source>
        <translation>L&apos;hôte a pris le droit d&apos;édition (le présentateur ne répondait pas).</translation>
    </message>
    <message>
        <source>Presenter yielded the hat back to %1.</source>
        <translation>Le présentateur a rendu le droit d&apos;édition à %1.</translation>
    </message>
    <message>
        <source>Hat is now held by %1.</source>
        <translation>Le droit d&apos;édition est maintenant détenu par %1.</translation>
    </message>
    <message>
        <source>Older peer connected</source>
        <translation>Participant avec une ancienne version connecté</translation>
    </message>
    <message>
        <source>Peer %1 is on an older build (pre-%2).

They will not see chat messages, Show Mode locks, or version warnings on their side. Their local edits won&apos;t reach the rest of the session if you&apos;re in Show Mode.

Consider asking them to update and reconnect.</source>
        <translation>Le participant %1 utilise une version plus ancienne (antérieure à %2).

Il ne verra pas les messages de chat, les verrous du mode présentation ni les avertissements de version de son côté. Ses modifications locales n&apos;atteindront pas le reste de la session si vous êtes en mode présentation.

Pensez à lui demander de se mettre à jour et de se reconnecter.</translation>
    </message>
    <message>
        <source>Peer %1 is on v%2 — you are on v%3. Some features may behave differently between the two builds.</source>
        <translation>Le participant %1 est en v%2 — vous êtes en v%3. Certaines fonctions peuvent se comporter différemment d&apos;une version à l&apos;autre.</translation>
    </message>
    <message>
        <source>Host is on v%1 — you are on v%2. Some features may behave differently between the two builds.</source>
        <translation>L&apos;hôte est en v%1 — vous êtes en v%2. Certaines fonctions peuvent se comporter différemment d&apos;une version à l&apos;autre.</translation>
    </message>
    <message>
        <source>Host is on an older build</source>
        <translation>L&apos;hôte utilise une version plus ancienne</translation>
    </message>
    <message>
        <source>Host is on an older build (pre-%1).

Chat and Show Mode features won&apos;t work — they also can&apos;t see any warnings on their side.

Ask them to update and rejoin to get the full experience.</source>
        <translation>L&apos;hôte utilise une version plus ancienne (antérieure à %1).

Les fonctions de chat et de mode présentation ne fonctionneront pas — il ne peut pas non plus voir d&apos;avertissements de son côté.

Demandez-lui de se mettre à jour et de rejoindre de nouveau pour profiter de l&apos;expérience complète.</translation>
    </message>
    <message>
        <source>Switch to Edit mode</source>
        <translation>Passer en mode édition</translation>
    </message>
    <message>
        <source>Switch to Show mode</source>
        <translation>Passer en mode présentation</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>Quitter</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>Rétablir</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Tout sélectionner</translation>
    </message>
    <message>
        <source>Select all visible events</source>
        <translation>Sélectionner tous les événements visibles</translation>
    </message>
    <message>
        <source>Select all events from channel...</source>
        <translation>Sélectionner tous les événements du canal...</translation>
    </message>
    <message>
        <source>Select all events from track...</source>
        <translation>Sélectionner tous les événements de la piste...</translation>
    </message>
    <message>
        <source>Navigate selection up</source>
        <translation>Naviguer dans la sélection vers le haut</translation>
    </message>
    <message>
        <source>Navigate selection down</source>
        <translation>Naviguer dans la sélection vers le bas</translation>
    </message>
    <message>
        <source>Navigate selection left</source>
        <translation>Naviguer vers la gauche dans la sélection</translation>
    </message>
    <message>
        <source>Navigate selection right</source>
        <translation>Naviguer vers la droite dans la sélection</translation>
    </message>
    <message>
        <source>Copy events</source>
        <translation>Copier les événements</translation>
    </message>
    <message>
        <source>Paste events</source>
        <translation>Coller les événements</translation>
    </message>
    <message>
        <source>Paste events at cursor position</source>
        <translation>Coller les événements à la position du curseur</translation>
    </message>
    <message>
        <source>Paste to track...</source>
        <translation>Coller dans la piste...</translation>
    </message>
    <message>
        <source>Paste to channel...</source>
        <translation>Coller dans le canal...</translation>
    </message>
    <message>
        <source>Paste options...</source>
        <translation>Options de collage...</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Conserver le canal</translation>
    </message>
    <message>
        <source>Paste Special...</source>
        <translation>Collage spécial...</translation>
    </message>
    <message>
        <source>Choose how to map cross-instance clipboard tracks/channels</source>
        <translation>Choisir comment associer les pistes/canaux du presse-papiers d&apos;une autre instance</translation>
    </message>
    <message>
        <source>Ask MidiPilot...</source>
        <translation>Demander à MidiPilot...</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Paramètres</translation>
    </message>
    <message>
        <source>Current tool...</source>
        <translation>Outil actuel...</translation>
    </message>
    <message>
        <source>Tweak...</source>
        <translation>Ajuster finement...</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>Temps</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation>Temps de début</translation>
    </message>
    <message>
        <source>End time</source>
        <translation>Temps de fin</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>Note</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>Valeur</translation>
    </message>
    <message>
        <source>Small decrease</source>
        <translation>Petite diminution</translation>
    </message>
    <message>
        <source>Small increase</source>
        <translation>Petite augmentation</translation>
    </message>
    <message>
        <source>Medium decrease</source>
        <translation>Diminution moyenne</translation>
    </message>
    <message>
        <source>Medium increase</source>
        <translation>Augmentation moyenne</translation>
    </message>
    <message>
        <source>Large decrease</source>
        <translation>Grande diminution</translation>
    </message>
    <message>
        <source>Large increase</source>
        <translation>Grande augmentation</translation>
    </message>
    <message>
        <source>Note Duration...</source>
        <translation>Durée de note...</translation>
    </message>
    <message>
        <source>Drag Mode</source>
        <translation>Mode glissement</translation>
    </message>
    <message>
        <source>Whole Note (1/1)</source>
        <translation>Ronde (1/1)</translation>
    </message>
    <message>
        <source>Half Note (1/2)</source>
        <translation>Blanche (1/2)</translation>
    </message>
    <message>
        <source>Quarter Note (1/4)</source>
        <translation>Noire (1/4)</translation>
    </message>
    <message>
        <source>8th Note (1/8)</source>
        <translation>Croche (1/8)</translation>
    </message>
    <message>
        <source>16th Note (1/16)</source>
        <translation>Double croche (1/16)</translation>
    </message>
    <message>
        <source>32nd Note (1/32)</source>
        <translation>Triple croche (1/32)</translation>
    </message>
    <message>
        <source>64th Note (1/64)</source>
        <translation>Quadruple croche (1/64)</translation>
    </message>
    <message>
        <source>Triplet (1/3)</source>
        <translation>Triolet (1/3)</translation>
    </message>
    <message>
        <source>Quintuplet (1/5)</source>
        <translation>Quintolet (1/5)</translation>
    </message>
    <message>
        <source>Sextuplet (1/6)</source>
        <translation>Sextolet (1/6)</translation>
    </message>
    <message>
        <source>Septuplet (1/7)</source>
        <translation>Septolet (1/7)</translation>
    </message>
    <message>
        <source>Nonuplet (1/9)</source>
        <translation>Nonolet (1/9)</translation>
    </message>
    <message>
        <source>8th Triplet (1/12)</source>
        <translation>Triolet de croches (1/12)</translation>
    </message>
    <message>
        <source>16th Triplet (1/24)</source>
        <translation>Triolet de doubles croches (1/24)</translation>
    </message>
    <message>
        <source>32nd Triplet (1/48)</source>
        <translation>Triolet de triples croches (1/48)</translation>
    </message>
    <message>
        <source>Remove events</source>
        <translation>Retirer les événements</translation>
    </message>
    <message>
        <source>Remove selected events</source>
        <translation>Retirer les événements sélectionnés</translation>
    </message>
    <message>
        <source>Equalize selection</source>
        <translation>Égaliser la sélection</translation>
    </message>
    <message>
        <source>Glue notes (same channel)</source>
        <translation>Lier les notes (même canal)</translation>
    </message>
    <message>
        <source>Glue notes (all channels)</source>
        <translation>Lier les notes (tous les canaux)</translation>
    </message>
    <message>
        <source>Delete overlaps</source>
        <translation>Supprimer les chevauchements</translation>
    </message>
    <message>
        <source>Strum selection</source>
        <translation>Strummer la sélection</translation>
    </message>
    <message>
        <source>Check FFXIV Playability...</source>
        <translation>Vérifier la jouabilité FFXIV...</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load...</source>
        <translation>Auto-Fit de la charge de voix...</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer...</source>
        <translation>Égaliseur SoundFont FFXIV...</translation>
    </message>
    <message>
        <source>Lyrics...</source>
        <translation>Paroles...</translation>
    </message>
    <message>
        <source>Import Lyrics (SRT)...</source>
        <translation>Importer les paroles (SRT)...</translation>
    </message>
    <message>
        <source>Import Lyrics (Text)...</source>
        <translation>Importer les paroles (texte)...</translation>
    </message>
    <message>
        <source>Sync Lyrics (Tap-to-Sync)...</source>
        <translation>Synchroniser les paroles (Tap-to-Sync)...</translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)...</source>
        <translation>Importer les paroles (LRC)...</translation>
    </message>
    <message>
        <source>Export Lyrics (SRT)...</source>
        <translation>Exporter les paroles (SRT)...</translation>
    </message>
    <message>
        <source>Export Lyrics (LRC)...</source>
        <translation>Exporter les paroles (LRC)...</translation>
    </message>
    <message>
        <source>Embed Lyrics in MIDI</source>
        <translation>Intégrer les paroles dans le MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>Effacer toutes les paroles</translation>
    </message>
    <message>
        <source>Tempo Tools</source>
        <translation>Outils de tempo</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir le tempo en conservant la durée...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Alléger la carte des tempos...</translation>
    </message>
    <message>
        <source>Quantify selection</source>
        <translation>Quantifier la sélection</translation>
    </message>
    <message>
        <source>Quantization fractions...</source>
        <translation>Fractions de quantification...</translation>
    </message>
    <message>
        <source>Regular Notes</source>
        <translation>Notes régulières</translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Ronde</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Blanche</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Noire</translation>
    </message>
    <message>
        <source>32nd note</source>
        <translation>Triple croche</translation>
    </message>
    <message>
        <source>Triplets</source>
        <translation>Triolets</translation>
    </message>
    <message>
        <source>Whole note triplets</source>
        <translation>Triolets de rondes</translation>
    </message>
    <message>
        <source>Half note triplets</source>
        <translation>Triolets de blanches</translation>
    </message>
    <message>
        <source>Quarter note triplets</source>
        <translation>Triolets de noires</translation>
    </message>
    <message>
        <source>8th note triplets</source>
        <translation>Triolets de croches</translation>
    </message>
    <message>
        <source>16th note triplets</source>
        <translation>Triolets de doubles croches</translation>
    </message>
    <message>
        <source>32nd note triplets</source>
        <translation>Triolets de triples croches</translation>
    </message>
    <message>
        <source>Other Tuplets</source>
        <translation>Autres nolets</translation>
    </message>
    <message>
        <source>Quintuplets</source>
        <translation>Quintolets</translation>
    </message>
    <message>
        <source>Quarter quintuplets</source>
        <translation>Quintolets de noires</translation>
    </message>
    <message>
        <source>8th quintuplets</source>
        <translation>Quintolets de croches</translation>
    </message>
    <message>
        <source>16th quintuplets</source>
        <translation>Quintolets de doubles croches</translation>
    </message>
    <message>
        <source>Sextuplets</source>
        <translation>Sextolets</translation>
    </message>
    <message>
        <source>Quarter sextuplets</source>
        <translation>Sextolets de noires</translation>
    </message>
    <message>
        <source>8th sextuplets</source>
        <translation>Sextolets de croches</translation>
    </message>
    <message>
        <source>Dotted Notes</source>
        <translation>Notes pointées</translation>
    </message>
    <message>
        <source>Dotted quarter notes</source>
        <translation>Noires pointées</translation>
    </message>
    <message>
        <source>Dotted 8th notes</source>
        <translation>Croches pointées</translation>
    </message>
    <message>
        <source>Quantify tuplet</source>
        <translation>Quantifier un nolet</translation>
    </message>
    <message>
        <source>Repeat tuplet quantization</source>
        <translation>Répéter la quantification en nolets</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Transposer la sélection</translation>
    </message>
    <message>
        <source>Transpose octave up</source>
        <translation>Transposer d&apos;une octave vers le haut</translation>
    </message>
    <message>
        <source>Transpose octave down</source>
        <translation>Transposer d&apos;une octave vers le bas</translation>
    </message>
    <message>
        <source>Remove events from channel...</source>
        <translation>Retirer les événements du canal...</translation>
    </message>
    <message>
        <source>Move events to channel...</source>
        <translation>Déplacer les événements vers le canal...</translation>
    </message>
    <message>
        <source>Move events to track...</source>
        <translation>Déplacer les événements vers la piste...</translation>
    </message>
    <message>
        <source>Copy events to channel...</source>
        <translation>Copier les événements vers le canal...</translation>
    </message>
    <message>
        <source>Copy events to track...</source>
        <translation>Copier les événements vers la piste...</translation>
    </message>
    <message>
        <source>Set file duration</source>
        <translation>Définir la durée du fichier</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>Magnétisme</translation>
    </message>
    <message>
        <source>Zoom...</source>
        <translation>Zoom...</translation>
    </message>
    <message>
        <source>Horizontal out</source>
        <translation>Zoom arrière horizontal</translation>
    </message>
    <message>
        <source>Horizontal in</source>
        <translation>Zoom avant horizontal</translation>
    </message>
    <message>
        <source>Vertical out</source>
        <translation>Zoom arrière vertical</translation>
    </message>
    <message>
        <source>Vertical in</source>
        <translation>Zoom avant vertical</translation>
    </message>
    <message>
        <source>Restore default zoom</source>
        <translation>Restaurer le zoom par défaut</translation>
    </message>
    <message>
        <source>Zoom to fit</source>
        <translation>Ajuster à la fenêtre</translation>
    </message>
    <message>
        <source>Reset view</source>
        <translation>Réinitialiser la vue</translation>
    </message>
    <message>
        <source>Reset zoom, scroll position, and cursor to defaults</source>
        <translation>Réinitialiser le zoom, la position de défilement et le curseur</translation>
    </message>
    <message>
        <source>Compare View (side by side)</source>
        <translation>Vue comparative (côte à côte)</translation>
    </message>
    <message>
        <source>Show another open document next to the editor for comparison</source>
        <translation>Afficher un autre document ouvert à côté de l&apos;éditeur pour comparer</translation>
    </message>
    <message>
        <source>Show the Song Plan tab: a whole song from a description</source>
        <translation>Afficher l&apos;onglet Song Plan&#xa0;: un morceau entier à partir d&apos;une description</translation>
    </message>
    <message>
        <source>Show the MidiCreator tab: continue, compose and re-pitch with MIDI models</source>
        <translation>Afficher l&apos;onglet MidiCreator&#xa0;: prolonger, composer et changer les hauteurs avec des modèles MIDI</translation>
    </message>
    <message>
        <source>Show the Transcribe tab: a recording to MIDI on this PC</source>
        <translation>Afficher l&apos;onglet Transcribe&#xa0;: d&apos;un enregistrement vers du MIDI sur ce PC</translation>
    </message>
    <message>
        <source>Show the Monitor tab: processor, memory and graphics card, and what local models use</source>
        <translation>Afficher l&apos;onglet Monitor&#xa0;: processeur, mémoire et carte graphique, et ce qu&apos;utilisent les modèles locaux</translation>
    </message>
    <message>
        <source>Lyric Timeline</source>
        <translation>Chronologie des paroles</translation>
    </message>
    <message>
        <source>Toggle Lyric Timeline panel (Ctrl+L)</source>
        <translation>Afficher/masquer le panneau de la chronologie des paroles (Ctrl+L)</translation>
    </message>
    <message>
        <source>Show FFXIV Voice Lane</source>
        <translation>Afficher la bande de voix FFXIV</translation>
    </message>
    <message>
        <source>Always show the voice-load graph beneath the piano roll.
Plots the simultaneous voice count vs the FFXIV 16-voice ceiling.</source>
        <translation>Toujours afficher le graphique de charge de voix sous le piano roll.
Affiche le nombre de voix simultanées par rapport au plafond de 16 voix de FFXIV.</translation>
    </message>
    <message>
        <source>Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode</source>
        <translation>Afficher automatiquement la bande de voix FFXIV avec le mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>When enabled, the FFXIV Voice Lane appears automatically while
FFXIV SoundFont Mode is on and hides again when you turn it off.
Independent of the explicit &quot;Show FFXIV Voice Lane&quot; toggle above.</source>
        <translation>Lorsque cette option est activée, la bande de voix FFXIV apparaît automatiquement tant que
le mode SoundFont FFXIV est actif, et se masque de nouveau à sa désactivation.
Indépendant de l&apos;option explicite «&#xa0;Afficher la bande de voix FFXIV&#xa0;» ci-dessus.</translation>
    </message>
    <message>
        <source>Colors...</source>
        <translation>Couleurs...</translation>
    </message>
    <message>
        <source>From channels</source>
        <translation>D&apos;après les canaux</translation>
    </message>
    <message>
        <source>From tracks</source>
        <translation>D&apos;après les pistes</translation>
    </message>
    <message>
        <source>Raster...</source>
        <translation>Grille...</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Désactivé</translation>
    </message>
    <message>
        <source>16th sextuplets</source>
        <translation>Sextolets de doubles croches</translation>
    </message>
    <message>
        <source>Septuplets</source>
        <translation>Septolets</translation>
    </message>
    <message>
        <source>Quarter septuplets</source>
        <translation>Septolets de noires</translation>
    </message>
    <message>
        <source>8th septuplets</source>
        <translation>Septolets de croches</translation>
    </message>
    <message>
        <source>16th septuplets</source>
        <translation>Septolets de doubles croches</translation>
    </message>
    <message>
        <source>Dotted half notes</source>
        <translation>Blanches pointées</translation>
    </message>
    <message>
        <source>Double dotted quarters</source>
        <translation>Noires doublement pointées</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>Pause</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>Enregistrement</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Back to begin</source>
        <translation>Retour au début</translation>
    </message>
    <message>
        <source>Previous measure</source>
        <translation>Mesure précédente</translation>
    </message>
    <message>
        <source>Next measure</source>
        <translation>Mesure suivante</translation>
    </message>
    <message>
        <source>Previous marker</source>
        <translation>Marqueur précédent</translation>
    </message>
    <message>
        <source>Next marker</source>
        <translation>Marqueur suivant</translation>
    </message>
    <message>
        <source>Playback speed...</source>
        <translation>Vitesse de lecture...</translation>
    </message>
    <message>
        <source>Lock screen while playing</source>
        <translation>Verrouiller l&apos;affichage pendant la lecture</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>Métronome</translation>
    </message>
    <message>
        <source>Piano emulation</source>
        <translation>Émulation de piano</translation>
    </message>
    <message>
        <source>Connect Midi In/Out</source>
        <translation>Connecter l&apos;entrée/sortie MIDI</translation>
    </message>
    <message>
        <source>Midi panic</source>
        <translation>Panique MIDI</translation>
    </message>
    <message>
        <source>About MidiEditor</source>
        <translation>À propos de MidiEditor</translation>
    </message>
    <message>
        <source>Manual</source>
        <translation>Manuel</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>Rechercher des mises à jour</translation>
    </message>
    <message>
        <source>WebRTC STUN Test (debug)</source>
        <translation>Test STUN WebRTC (débogage)</translation>
    </message>
    <message>
        <source>WebRTC STUN Test</source>
        <translation>Test STUN WebRTC</translation>
    </message>
    <message>
        <source>ICE gathering started. Watch the log for &apos;midieditor.collab.rtc.smoke&apos; entries — a candidate with &apos;typ srflx&apos; confirms STUN works.</source>
        <translation>La collecte ICE a démarré. Surveillez le journal pour les entrées «&#xa0;midieditor.collab.rtc.smoke&#xa0;» — un candidat avec «&#xa0;typ srflx&#xa0;» confirme que STUN fonctionne.</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test (debug)</source>
        <translation>Test de bouclage WebRTC (débogage)</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test</source>
        <translation>Test de bouclage WebRTC</translation>
    </message>
    <message>
        <source>Two in-process transports started. Watch the log — look for &apos;ROUND-TRIP COMPLETE&apos; confirming framed messages flow bidirectionally over DTLS.</source>
        <translation>Deux transports internes au processus ont démarré. Surveillez le journal — cherchez «&#xa0;ROUND-TRIP COMPLETE&#xa0;», qui confirme que des messages encadrés circulent dans les deux sens via DTLS.</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>Mise à jour automatique</translation>
    </message>
    <message>
        <source>No downloadable ZIP found in this release.
Opening the release page instead.</source>
        <translation>Aucun ZIP téléchargeable dans cette version.
Ouverture de la page de la version à la place.</translation>
    </message>
    <message>
        <source>Update Scheduled</source>
        <translation>Mise à jour planifiée</translation>
    </message>
    <message>
        <source>The update will be applied when you close the application.</source>
        <translation>La mise à jour sera appliquée à la fermeture de l&apos;application.</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>Échec du téléchargement</translation>
    </message>
    <message>
        <source>Update Check</source>
        <translation>Recherche de mises à jour</translation>
    </message>
    <message>
        <source>You are using the latest version.</source>
        <translation>Vous utilisez la dernière version.</translation>
    </message>
    <message>
        <source>Update Check Failed</source>
        <translation>Échec de la recherche de mises à jour</translation>
    </message>
    <message>
        <source>Could not check for updates: %1</source>
        <translation>Impossible de rechercher les mises à jour&#xa0;: %1</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>Coller</translation>
    </message>
    <message>
        <source>Thin Tempo Map</source>
        <translation>Alléger la carte des tempos</translation>
    </message>
    <message>
        <source>This file&apos;s tempo map already holds a single event - there is nothing to thin.</source>
        <translation>La carte des tempos de ce fichier ne contient qu&apos;un seul événement - il n&apos;y a rien à alléger.</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far any point of the piece may end up from where it was when the file was opened. Smaller keeps more tempo events, larger keeps fewer.</source>
        <translation>Écart maximal que peut avoir n&apos;importe quel point du morceau par rapport à sa position à l&apos;ouverture du fichier. Une valeur plus petite conserve plus d&apos;événements de tempo, une valeur plus grande en conserve moins.</translation>
    </message>
    <message>
        <source>Allowed timing shift:</source>
        <translation>Décalage de timing autorisé&#xa0;:</translation>
    </message>
    <message>
        <source>Nothing to remove at this setting - every tempo event is carrying part of the timing.</source>
        <translation>Rien à retirer avec ce réglage - chaque événement de tempo porte une partie du timing.</translation>
    </message>
    <message>
        <source>Tempo map unchanged - every event carries part of the timing.</source>
        <translation>Carte des tempos inchangée - chaque événement porte une partie du timing.</translation>
    </message>
    <message>
        <source>Quantify events</source>
        <translation>Quantifier les événements</translation>
    </message>
    <message>
        <source>Undo %1 | ~%2 MB</source>
        <translation>Annuler %1 | ~%2 MB</translation>
    </message>
    <message>
        <source>Import Lyrics</source>
        <translation>Importer les paroles</translation>
    </message>
    <message>
        <source>Import SRT Lyrics</source>
        <translation>Importer des paroles SRT</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt);;All Files (*)</source>
        <translation>Fichiers de sous-titres SRT (*.srt);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Sync Lyrics</source>
        <translation>Synchroniser les paroles</translation>
    </message>
    <message>
        <source>No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text).</source>
        <translation>Aucune parole à synchroniser. Importez d&apos;abord des paroles avec Importer les paroles (SRT) ou Importer les paroles (texte).</translation>
    </message>
    <message>
        <source>Export Lyrics</source>
        <translation>Exporter les paroles</translation>
    </message>
    <message>
        <source>No lyrics to export.</source>
        <translation>Aucune parole à exporter.</translation>
    </message>
    <message>
        <source>Export SRT Lyrics</source>
        <translation>Exporter les paroles SRT</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt)</source>
        <translation>Fichiers de sous-titres SRT (*.srt)</translation>
    </message>
    <message>
        <source>Failed to export lyrics to SRT file.</source>
        <translation>Échec de l&apos;export des paroles vers le fichier SRT.</translation>
    </message>
    <message>
        <source>Import LRC Lyrics</source>
        <translation>Importer des paroles LRC</translation>
    </message>
    <message>
        <source>LRC Lyric Files (*.lrc)</source>
        <translation>Fichiers de paroles LRC (*.lrc)</translation>
    </message>
    <message>
        <source>No lyrics found in the LRC file.</source>
        <translation>Aucune parole trouvée dans le fichier LRC.</translation>
    </message>
    <message>
        <source>Export LRC Lyrics</source>
        <translation>Exporter les paroles LRC</translation>
    </message>
    <message>
        <source>Failed to export lyrics to LRC file.</source>
        <translation>Échec de l&apos;export des paroles vers le fichier LRC.</translation>
    </message>
    <message>
        <source>Export MusicXML</source>
        <translation>Exporter en MusicXML</translation>
    </message>
    <message>
        <source>Nothing to export — this file has no notes.</source>
        <translation>Rien à exporter — ce fichier ne contient aucune note.</translation>
    </message>
    <message>
        <source>MusicXML (*.musicxml)</source>
        <translation>MusicXML (*.musicxml)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>Impossible d&apos;écrire dans&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Embed Lyrics</source>
        <translation>Intégrer les paroles</translation>
    </message>
    <message>
        <source>No lyrics to embed.</source>
        <translation>Aucune parole à intégrer.</translation>
    </message>
    <message>
        <source>Clear Lyrics</source>
        <translation>Effacer les paroles</translation>
    </message>
    <message>
        <source>No lyrics to clear.</source>
        <translation>Aucune parole à effacer.</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Échec de l&apos;exportation</translation>
    </message>
    <message>
        <source>Could not prepare MIDI data for export.</source>
        <translation>Impossible de préparer les données MIDI pour l&apos;export.</translation>
    </message>
    <message>
        <source>Exporting audio...</source>
        <translation>Export de l&apos;audio...</translation>
    </message>
    <message>
        <source>Encoding MP3...</source>
        <translation>Encodage MP3...</translation>
    </message>
    <message>
        <source>Exporting SID audio...</source>
        <translation>Export de l&apos;audio SID...</translation>
    </message>
    <message>
        <source>Export Complete</source>
        <translation>Export terminé</translation>
    </message>
    <message>
        <source>Audio exported successfully to:
%1</source>
        <translation>Audio exporté avec succès vers&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <translation>Ouvrir le dossier</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>Failed to export audio to:
%1

Check that SoundFonts are loaded and the output path is writable.</source>
        <translation>Échec de l&apos;export de l&apos;audio vers&#xa0;:
%1

Vérifiez que des SoundFonts sont chargées et que le chemin de sortie est accessible en écriture.</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message numerus="yes">
        <source>%n pending review</source>
        <comment>live session status: hunks waiting for review</comment>
        <translation>
            <numerusform>%n en attente de vérification</numerusform>
            <numerusform>%n en attente de vérification</numerusform>
        </translation>
    </message>
    <message>
        <source>🎩 PRESENTING</source>
        <translation>🎩 PRÉSENTATION</translation>
    </message>
    <message>
        <source>👀 Watching %1</source>
        <translation>👀 Suivi de %1</translation>
    </message>
    <message>
        <source>%1  •  %2</source>
        <comment>live session status: two parts of the label</comment>
        <translation>%1  •  %2</translation>
    </message>
    <message numerus="yes">
        <source>%1: hosting (%2) — %n peer(s)</source>
        <translation>
            <numerusform>%1&#xa0;: hébergement (%2) — %n participant</numerusform>
            <numerusform>%1&#xa0;: hébergement (%2) — %n participants</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only the first of the %n files opens.</source>
        <translation>
            <numerusform>Seul le premier des %n fichier s&apos;ouvre.</numerusform>
            <numerusform>Seul le premier des %n fichiers s&apos;ouvre.</numerusform>
        </translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files, and recordings for Transcribe.</source>
        <translation>L&apos;éditeur ouvre les fichiers MIDI (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML et SID, ainsi que les enregistrements pour Transcribe.</translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files.</source>
        <translation>L&apos;éditeur ouvre les fichiers MIDI (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML et SID.</translation>
    </message>
    <message>
        <source>%1 v%2 - Untitled Document[*]</source>
        <translation>%1 v%2 - Document sans titre[*]</translation>
    </message>
    <message>
        <source>The file [%1] does not exist!</source>
        <translation>Le fichier [%1] n&apos;existe pas&#xa0;!</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Track name (Track %1)</source>
        <translation>Nom de la piste (Piste %1)</translation>
    </message>
    <message>
        <source>Split %1 into %2 (%3 moved)</source>
        <comment>split channels: channels, tracks, events</comment>
        <translation>Répartir %1 en %2 (déplacement&#xa0;: %3)</translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n canal</numerusform>
            <numerusform>%n canaux</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n piste</numerusform>
            <numerusform>%n pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n événement</numerusform>
            <numerusform>%n événements</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n percussion track(s)</source>
        <comment>FFXIV drum split: created ...</comment>
        <translation>
            <numerusform>%n piste de percussions</numerusform>
            <numerusform>%n pistes de percussions</numerusform>
        </translation>
    </message>
    <message>
        <source>FFXIV drum split: created %1</source>
        <translation>Séparation de batterie FFXIV&#xa0;: création de %1</translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, moved %n overlapping note(s)</source>
        <translation>
            <numerusform>Séparation de batterie FFXIV&#xa0;: création de %1, %n note chevauchante déplacée</numerusform>
            <numerusform>Séparation de batterie FFXIV&#xa0;: création de %1, %n notes chevauchantes déplacées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, removed %n overlapping note(s)</source>
        <translation>
            <numerusform>Séparation de batterie FFXIV&#xa0;: création de %1, %n note chevauchante retirée</numerusform>
            <numerusform>Séparation de batterie FFXIV&#xa0;: création de %1, %n notes chevauchantes retirées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Raw peak %1/16 voices in %n overflow range(s) - more notes sound at once than the game mixes; Auto-Fit can thin them</source>
        <translation>
            <numerusform>Pic brut de %1/16 voix dans %n plage de dépassement - plus de notes sonnent en même temps que le jeu n&apos;en mélange&#xa0;; Auto-Fit peut les alléger</numerusform>
            <numerusform>Pic brut de %1/16 voix dans %n plages de dépassement - plus de notes sonnent en même temps que le jeu n&apos;en mélange&#xa0;; Auto-Fit peut les alléger</numerusform>
        </translation>
    </message>
    <message>
        <source>Channel %1: %2 notes/sec around tick %3 (cap %4) - the game drops notes above the rate; Auto-Fit&apos;s density thinning helps</source>
        <translation>Canal %1&#xa0;: %2 notes/s autour du tick %3 (limite %4) - le jeu abandonne les notes au-delà de ce débit&#xa0;; l&apos;allègement de densité d&apos;Auto-Fit aide</translation>
    </message>
    <message numerus="yes">
        <source>Spread %n event(s)</source>
        <translation>
            <numerusform>Étaler %n événement</numerusform>
            <numerusform>Étaler %n événements</numerusform>
        </translation>
    </message>
    <message>
        <source>Note: %1</source>
        <translation>Note&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <source>Stripped hunk data from %n commit(s).</source>
        <translation>
            <numerusform>Données de hunk supprimées de %n commit.</numerusform>
            <numerusform>Données de hunk supprimées de %n commits.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>Note 1/%1</translation>
    </message>
    <message>
        <source>Toggle MidiPilot AI assistant panel (%1)</source>
        <translation>Afficher/masquer le panneau de l&apos;assistant IA MidiPilot (%1)</translation>
    </message>
    <message>
        <source>Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, Transcribe and Monitor tabs (%1)</source>
        <translation>Afficher/masquer le volet MidiPilot - le chat IA et les onglets Song Plan, MidiCreator, Transcribe et Monitor (%1)</translation>
    </message>
    <message numerus="yes">
        <source>Would keep &lt;b&gt;%1&lt;/b&gt; of %Ln event(s) (removing %2). Largest timing shift anywhere in the piece: %L3 ms, end of the file: %L4 ms.</source>
        <translation>
            <numerusform>Conserverait &lt;b&gt;%1&lt;/b&gt; sur %Ln événement (en retirant %2). Plus grand décalage de timing dans le morceau&#xa0;: %L3 ms, fin du fichier&#xa0;: %L4 ms.</numerusform>
            <numerusform>Conserverait &lt;b&gt;%1&lt;/b&gt; sur %Ln événements (en retirant %2). Plus grand décalage de timing dans le morceau&#xa0;: %L3 ms, fin du fichier&#xa0;: %L4 ms.</numerusform>
        </translation>
    </message>
    <message>
        <source>This tempo map has already been thinned in this session and sits %L1 ms away from the file as opened - the figures above count from there, not from now.</source>
        <translation>Cette carte des tempos a déjà été allégée pendant cette session et se trouve à %L1 ms du fichier tel qu&apos;ouvert - les chiffres ci-dessus se comptent à partir de là, pas à partir de maintenant.</translation>
    </message>
    <message>
        <source>The piece is already further away than %L1 ms and the earlier thinning cannot be taken back from here - undo it first if the timing has to stay closer than that.</source>
        <translation>Le morceau est déjà plus éloigné que %L1 ms et l&apos;allègement précédent ne peut pas être annulé d&apos;ici - annulez-le d&apos;abord si le timing doit rester plus proche.</translation>
    </message>
    <message numerus="yes">
        <source>Tempo map thinned: %1 -&gt; %Ln event(s), largest timing shift %L2 ms from the file as opened.</source>
        <translation>
            <numerusform>Carte des tempos allégée&#xa0;: %1 -&gt; %Ln événement, décalage de timing maximal de %L2 ms par rapport au fichier tel qu&apos;ouvert.</numerusform>
            <numerusform>Carte des tempos allégée&#xa0;: %1 -&gt; %Ln événements, décalage de timing maximal de %L2 ms par rapport au fichier tel qu&apos;ouvert.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from SRT file.</source>
        <translation>
            <numerusform>%n bloc de paroles importé depuis le fichier SRT.</numerusform>
            <numerusform>%n blocs de paroles importés depuis le fichier SRT.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric phrase(s).</source>
        <translation>
            <numerusform>%n phrase de paroles importée.</numerusform>
            <numerusform>%n phrases de paroles importées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to SRT file.</source>
        <translation>
            <numerusform>%n bloc de paroles exporté vers le fichier SRT.</numerusform>
            <numerusform>%n blocs de paroles exportés vers le fichier SRT.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from LRC file.</source>
        <translation>
            <numerusform>%n bloc de paroles importé depuis le fichier LRC.</numerusform>
            <numerusform>%n blocs de paroles importés depuis le fichier LRC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to LRC file.</source>
        <translation>
            <numerusform>%n bloc de paroles exporté vers le fichier LRC.</numerusform>
            <numerusform>%n blocs de paroles exportés vers le fichier LRC.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n part(s) to MusicXML: %1</source>
        <translation>
            <numerusform>%n partie exportée en MusicXML&#xa0;: %1</numerusform>
            <numerusform>%n parties exportées en MusicXML&#xa0;: %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Embedded %n lyric event(s) into the MIDI file.</source>
        <translation>
            <numerusform>%n événement de paroles intégré dans le fichier MIDI.</numerusform>
            <numerusform>%n événements de paroles intégrés dans le fichier MIDI.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Are you sure you want to remove all %n lyric block(s)?
This action can be undone with Ctrl+Z.</source>
        <translation>
            <numerusform>Voulez-vous vraiment supprimer tous les %n bloc de paroles&#xa0;?
Cette action peut être annulée avec Ctrl+Z.</numerusform>
            <numerusform>Voulez-vous vraiment supprimer tous les %n blocs de paroles&#xa0;?
Cette action peut être annulée avec Ctrl+Z.</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove all events from channel %1</source>
        <translation>Retirer tous les événements du canal %1</translation>
    </message>
    <message>
        <source>Move selected events to channel %1</source>
        <translation>Déplacer les événements sélectionnés vers le canal %1</translation>
    </message>
    <message>
        <source>Move selected events to track %1</source>
        <translation>Déplacer les événements sélectionnés vers la piste %1</translation>
    </message>
    <message numerus="yes">
        <source>This file&apos;s tempo map holds &lt;b&gt;%Ln&lt;/b&gt; tempo event(s). Thinning keeps the events that carry the timing and drops the rest, so the music stays where it is while the editor and the game have far less to read. The timing shift is counted from the file as it was opened, so running this tool a second time cannot move the music twice.</source>
        <translation>
            <numerusform>La carte des tempos de ce fichier contient &lt;b&gt;%Ln&lt;/b&gt; événement de tempo. L&apos;allègement conserve les événements qui portent le timing et supprime les autres&#xa0;: la musique reste où elle est, tandis que l&apos;éditeur et le jeu ont bien moins à lire. Le décalage de timing est compté à partir du fichier tel qu&apos;il a été ouvert, donc lancer cet outil une seconde fois ne peut pas déplacer la musique deux fois.</numerusform>
            <numerusform>La carte des tempos de ce fichier contient &lt;b&gt;%Ln&lt;/b&gt; événements de tempo. L&apos;allègement conserve les événements qui portent le timing et supprime les autres&#xa0;: la musique reste où elle est, tandis que l&apos;éditeur et le jeu ont bien moins à lire. Le décalage de timing est compté à partir du fichier tel qu&apos;il a été ouvert, donc lancer cet outil une seconde fois ne peut pas déplacer la musique deux fois.</numerusform>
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
        <translation>Synchroniser</translation>
    </message>
    <message>
        <source>Split</source>
        <comment>verb: split the editor area</comment>
        <translation>Séparer</translation>
    </message>
    <message>
        <source>Clone</source>
        <comment>verb: duplicate the document into a new tab</comment>
        <translation>Cloner</translation>
    </message>
    <message>
        <source>Thin</source>
        <comment>verb: thin out the tempo map</comment>
        <translation>Alléger</translation>
    </message>
    <message>
        <source>Single mode</source>
        <translation>Mode simple</translation>
    </message>
    <message>
        <source>Free-hand mode</source>
        <translation>Mode main levée</translation>
    </message>
    <message>
        <source>Line mode</source>
        <translation>Mode ligne</translation>
    </message>
    <message>
        <source>Action not yet implemented: %1</source>
        <extracomment>%1 = the identifier of an unknown toolbar action</extracomment>
        <translation>Action pas encore implémentée&#xa0;: %1</translation>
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
        <translation>Fichiers musicaux (%1 %2 %3 %4 %5 %6);;Fichiers MIDI (%1);;Fichiers Guitar Pro (%2);;Fichiers MML (%3);;Fichiers MusicXML (%4);;Fichiers MuseScore (%5);;Fichiers SID C64 (%6);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Success</source>
        <comment>Fix X|V Channels result: heading</comment>
        <translation>Succès</translation>
    </message>
    <message>
        <source>Mode:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Mode&#xa0;:</translation>
    </message>
    <message>
        <source>Tracks processed:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>Pistes traitées&#xa0;:</translation>
    </message>
    <message>
        <source>Track</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Piste</translation>
    </message>
    <message>
        <source>Instrument</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>Instrument</translation>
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
            <numerusform>&lt;b&gt;%n&lt;/b&gt; ancien changement de programme supprimé</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; anciens changements de programme supprimés</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; controller, pitch bend and aftertouch event(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; événement de contrôleur, de Pitch Bend et d&apos;aftertouch supprimé - FFXIV les ignore</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; événements de contrôleur, de Pitch Bend et d&apos;aftertouch supprimés - FFXIV les ignore</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; SysEx message(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; message SysEx supprimé - FFXIV l&apos;ignore</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; messages SysEx supprimés - FFXIV les ignore</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Moved the notes of &lt;b&gt;%n&lt;/b&gt; track(s) off guitar channels:</source>
        <translation>
            <numerusform>Notes de &lt;b&gt;%n&lt;/b&gt; piste déplacées hors des canaux de guitare&#xa0;:</numerusform>
            <numerusform>Notes de &lt;b&gt;%n&lt;/b&gt; pistes déplacées hors des canaux de guitare&#xa0;:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3 (new channel, was CH%4)</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels</extracomment>
        <translation>
            <numerusform>T%1 %2&#xa0;: %n note &amp;rarr; CH%3 (nouveau canal, auparavant CH%4)</numerusform>
            <numerusform>T%1 %2&#xa0;: %n notes &amp;rarr; CH%3 (nouveau canal, auparavant CH%4)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3</source>
        <translation>
            <numerusform>T%1 %2&#xa0;: %n note &amp;rarr; CH%3</numerusform>
            <numerusform>T%1 %2&#xa0;: %n notes &amp;rarr; CH%3</numerusform>
        </translation>
    </message>
    <message>
        <source>No free channel left for these tracks - they still play on a guitar channel:</source>
        <translation>Plus aucun canal libre pour ces pistes - elles jouent toujours sur un canal de guitare&#xa0;:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel</extracomment>
        <translation>
            <numerusform>T%1 %2&#xa0;: %n note sur CH%3</numerusform>
            <numerusform>T%1 %2&#xa0;: %n notes sur CH%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted &lt;b&gt;%n&lt;/b&gt; mid-song guitar switch(es)</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; changement de guitare inséré en cours de morceau</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; changements de guitare insérés en cours de morceau</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Set the velocity of &lt;b&gt;%n&lt;/b&gt; note(s) to 127</source>
        <translation>
            <numerusform>Vélocité de &lt;b&gt;%n&lt;/b&gt; note réglée à 127</numerusform>
            <numerusform>Vélocité de &lt;b&gt;%n&lt;/b&gt; notes réglée à 127</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Renamed &lt;b&gt;%n&lt;/b&gt; track(s):</source>
        <translation>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; piste renommée&#xa0;:</numerusform>
            <numerusform>&lt;b&gt;%n&lt;/b&gt; pistes renommées&#xa0;:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Program taken from the track name on &lt;b&gt;%n&lt;/b&gt; channel(s):</source>
        <translation>
            <numerusform>Programme repris du nom de la piste sur &lt;b&gt;%n&lt;/b&gt; canal&#xa0;:</numerusform>
            <numerusform>Programme repris du nom de la piste sur &lt;b&gt;%n&lt;/b&gt; canaux&#xa0;:</numerusform>
        </translation>
    </message>
    <message>
        <source>T%1 %2 &amp;rarr; CH%3 program %4</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number</extracomment>
        <translation>T%1 %2 &amp;rarr; CH%3 programme %4</translation>
    </message>
    <message>
        <source>Guitar notes on a channel without a guitar program - no switch was written for them; move them onto a guitar channel:</source>
        <translation>Notes de guitare sur un canal sans programme de guitare - aucun changement n&apos;a été écrit pour elles&#xa0;; déplacez-les vers un canal de guitare&#xa0;:</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3 (%4)</source>
        <translation>
            <numerusform>T%1 %2&#xa0;: %n note sur CH%3 (%4)</numerusform>
            <numerusform>T%1 %2&#xa0;: %n notes sur CH%3 (%4)</numerusform>
        </translation>
    </message>
    <message>
        <source>Press Ctrl+Z to undo all changes.</source>
        <translation>Appuyez sur Ctrl+Z pour annuler toutes les modifications.</translation>
    </message>
    <message>
        <source>Select all events from channel %1</source>
        <translation>Sélectionner tous les événements du canal %1</translation>
    </message>
    <message>
        <source>Select all events from track %1</source>
        <translation>Sélectionner tous les événements de la piste %1</translation>
    </message>
    <message>
        <source>M:%1 B:%2 | T:%3</source>
        <comment>status bar: measure, beat, tick</comment>
        <translation>M:%1 T:%2 | Tick:%3</translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>status bar: the selected events</comment>
        <translation>
            <numerusform>%n événement</numerusform>
            <numerusform>%n événements</numerusform>
        </translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)</source>
        <translation>Importer les paroles (LRC)</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Batterie)</translation>
    </message>
    <message numerus="yes">
        <source>All %n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: every removed message was a reset</extracomment>
        <translation>
            <numerusform>Tous (%n) étaient des resets GM/GS/XG qui faisaient passer chaque canal au piano à la lecture</numerusform>
            <numerusform>Tous (%n) étaient des resets GM/GS/XG qui faisaient passer chaque canal au piano à la lecture</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: %n of those messages were resets</extracomment>
        <translation>
            <numerusform>%n d&apos;entre eux était un reset GM/GS/XG qui faisait passer chaque canal au piano à la lecture</numerusform>
            <numerusform>%n d&apos;entre eux étaient des resets GM/GS/XG qui faisaient passer chaque canal au piano à la lecture</numerusform>
        </translation>
    </message>
    <message>
        <source>Play / Stop</source>
        <translation>Lecture / Arrêt</translation>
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
        <translation>Changement de tempo</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>Signature rythmique</translation>
    </message>
    <message>
        <source>Key Signature</source>
        <translation>Armure</translation>
    </message>
    <message>
        <source>Program Change</source>
        <translation>Changement de programme</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>Aftertouch polyphonique</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Aftertouch de canal</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>Texte</translation>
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
        <translation>(Inconnu)</translation>
    </message>
    <message>
        <source>From PR: %1</source>
        <translation>Depuis la PR&#xa0;: %1</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir le tempo en conservant la durée...</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>Alléger la carte des tempos...</translation>
    </message>
    <message>
        <source>Zoom to Fit</source>
        <translation>Ajuster à la fenêtre</translation>
    </message>
    <message>
        <source>Continue from Here with MidiCreator...</source>
        <translation>Prolonger à partir d&apos;ici avec MidiCreator...</translation>
    </message>
    <message>
        <source>Continue from Here with MidiPilot...</source>
        <translation>Prolonger à partir d&apos;ici avec MidiPilot...</translation>
    </message>
    <message>
        <source>Show Pick Window (MidiPilot Creator)</source>
        <translation>Afficher la fenêtre de choix (MidiPilot Creator)</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Sélectionner les notes incertaines</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Comparer à l&apos;enregistrement...</translation>
    </message>
    <message>
        <source>Quantize Selection</source>
        <translation>Quantifier la sélection</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load (selection)...</source>
        <translation>Auto-Fit de la charge de voix (sélection)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot about the selection</source>
        <translation>Interroger MidiPilot sur la sélection</translation>
    </message>
    <message>
        <source>Continue Selection with MidiCreator...</source>
        <translation>Prolonger la sélection avec MidiCreator...</translation>
    </message>
    <message>
        <source>Re-pitch Selection with Orpheus...</source>
        <translation>Changer les hauteurs de la sélection avec Orpheus...</translation>
    </message>
    <message>
        <source>Regenerate These Bars with MidiPilot...</source>
        <translation>Régénérer ces mesures avec MidiPilot...</translation>
    </message>
    <message>
        <source>Check Selection Against the Recording...</source>
        <translation>Vérifier la sélection par rapport à l&apos;enregistrement...</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transposer...</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>Transposer d&apos;une octave vers le haut</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>Transposer d&apos;une octave vers le bas</translation>
    </message>
    <message>
        <source>Move to Track</source>
        <translation>Déplacer vers la piste</translation>
    </message>
    <message>
        <source>Move to Channel</source>
        <translation>Déplacer vers le canal</translation>
    </message>
    <message>
        <source>Copy to Track</source>
        <translation>Copier vers la piste</translation>
    </message>
    <message>
        <source>Copy to Channel</source>
        <translation>Copier vers le canal</translation>
    </message>
    <message>
        <source>Scale Selection...</source>
        <translation>Mettre la sélection à l&apos;échelle...</translation>
    </message>
    <message>
        <source>Export Selection as Audio...</source>
        <translation>Exporter la sélection en audio...</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Mesure %1</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1 (Batterie)</translation>
    </message>
</context>
<context>
    <name>McpToggleWidget</name>
    <message>
        <source>MCP Server running on port %1 - click to stop</source>
        <translation>Serveur MCP en cours sur le port %1 - cliquez pour l&apos;arrêter</translation>
    </message>
    <message>
        <source>MCP Server stopped - click to start</source>
        <translation>Serveur MCP arrêté - cliquez pour le démarrer</translation>
    </message>
</context>
<context>
    <name>MeasureTool</name>
    <message>
        <source>Insert Measures</source>
        <translation>Insérer des mesures</translation>
    </message>
    <message>
        <source>Number of measures:</source>
        <translation>Nombre de mesures&#xa0;:</translation>
    </message>
    <message>
        <source>Insert measures</source>
        <translation>Insérer des mesures</translation>
    </message>
    <message>
        <source>Remove measures</source>
        <translation>Supprimer des mesures</translation>
    </message>
</context>
<context>
    <name>MidiComposerBackend</name>
    <message>
        <source>The Space no longer offers the expected functions (lambda, lambda_1, run, finish_run) - its API has changed.</source>
        <translation>L&apos;API du Space a changé&#xa0;: il n&apos;offre plus les fonctions attendues (lambda, lambda_1, run, finish_run).</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (%1 inputs, expected %2).</source>
        <translation>La fonction de génération du Space a changé (%1 entrées, %2 attendues).</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (input %1 is a %2, expected a %3).</source>
        <translation>La fonction de génération du Space a changé (l&apos;entrée %1 est de type %2, %3 attendu).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (%1 inputs, expected 2).</source>
        <translation>La fonction de résultat du Space a changé (%1 entrées, 2 attendues).</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (it returns no files).</source>
        <translation>La fonction de résultat du Space a changé (elle ne renvoie aucun fichier).</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>Le Space ne liste aucun modèle.</translation>
    </message>
    <message>
        <source>Unknown model &quot;%1&quot;. Models: %2.</source>
        <translation>Modèle inconnu «&#xa0;%1&#xa0;». Modèles&#xa0;: %2.</translation>
    </message>
    <message>
        <source>Instrument program %1 is out of range (0-%2, General MIDI order).</source>
        <translation>Le programme d&apos;instrument %1 est hors plage (0-%2, ordre General MIDI).</translation>
    </message>
    <message>
        <source>At most 15 instruments (got %1).</source>
        <translation>15 instruments au maximum (reçu&#xa0;: %1).</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot;.</source>
        <translation>Instrument inconnu «&#xa0;%1&#xa0;».</translation>
    </message>
    <message>
        <source>Unknown drum kit &quot;%1&quot;. Drum kits: %2.</source>
        <translation>Kit de batterie inconnu «&#xa0;%1&#xa0;». Kits de batterie&#xa0;: %2.</translation>
    </message>
    <message>
        <source>Unknown time signature &quot;%1&quot;. Accepted: %2.</source>
        <translation>Signature rythmique inconnue «&#xa0;%1&#xa0;». Valeurs acceptées&#xa0;: %2.</translation>
    </message>
    <message>
        <source>Unknown key &quot;%1&quot;. Accepted: %2.</source>
        <translation>Tonalité inconnue «&#xa0;%1&#xa0;». Valeurs acceptées&#xa0;: %2.</translation>
    </message>
    <message>
        <source>Could not read the Space&apos;s configuration: %1</source>
        <translation>Impossible de lire la configuration du Space&#xa0;: %1</translation>
    </message>
    <message>
        <source>Reading the Space&apos;s configuration...</source>
        <translation>Lecture de la configuration du Space...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>En attente du GPU...</translation>
    </message>
    <message>
        <source>Collecting the variants...</source>
        <translation>Collecte des variantes...</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>Il n&apos;y a aucun matériel de prompt à prolonger.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Envoi du prompt...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Échec de l&apos;envoi&#xa0;: %1</translation>
    </message>
    <message>
        <source>Collecting the variants failed - trying again in %1 s...</source>
        <translation>Échec de la collecte des variantes - nouvelle tentative dans %1 s...</translation>
    </message>
    <message>
        <source>The Space returned no MIDI files.</source>
        <translation>Le Space n&apos;a renvoyé aucun fichier MIDI.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>En file d&apos;attente&#xa0;: position %1 sur %2...</translation>
    </message>
    <message>
        <source>Generating...</source>
        <translation>Génération...</translation>
    </message>
    <message>
        <source>Generating... %1 %</source>
        <translation>Génération... %1 %</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Échec du téléchargement&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>Téléchargement de %n variante...</numerusform>
            <numerusform>Téléchargement de %n variantes...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>Échec du téléchargement de %1 sur %n variante (%2) - les %3 autres sont conservées.</numerusform>
            <numerusform>Échec du téléchargement de %1 sur %n variantes (%2) - les %3 autres sont conservées.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiCreatorWidget</name>
    <message>
        <source>Stops the run on this PC at its next step.</source>
        <translation>Arrête l&apos;exécution sur ce PC à sa prochaine étape.</translation>
    </message>
    <message>
        <source>Stops waiting. The Space finishes the run anyway and it still counts against the GPU quota.</source>
        <translation>Cesse d&apos;attendre. Le Space termine quand même l&apos;exécution, qui compte toujours dans le quota GPU.</translation>
    </message>
    <message>
        <source>%1
Model: %2</source>
        <translation>%1
Modèle&#xa0;: %2</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Annulé.</translation>
    </message>
    <message>
        <source>Cancelled. The Space may still finish the run on its side.</source>
        <translation>Annulé. Le Space peut quand même terminer l&apos;exécution de son côté.</translation>
    </message>
    <message>
        <source>Generates MIDI with a music-generation model: continue your music, compose something new, or give a selection new pitches. Every run returns several variants.</source>
        <translation>Génère du MIDI avec un modèle de génération musicale&#xa0;: prolongez votre musique, composez du nouveau ou donnez de nouvelles hauteurs à une sélection. Chaque exécution renvoie plusieurs variantes.</translation>
    </message>
    <message>
        <source>Space: not checked</source>
        <translation>Space&#xa0;: non vérifié</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Vérifier</translation>
    </message>
    <message>
        <source>Check whether the Space is running and read its models</source>
        <translation>Vérifier si le Space fonctionne et lire ses modèles</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modèles...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modèles exécutés dans l&apos;éditeur&#xa0;: téléchargement, recherche sur Hugging Face, ajout de votre propre dossier</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message>
        <source>Continue</source>
        <extracomment>a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)</extracomment>
        <translation>Prolonger</translation>
    </message>
    <message>
        <source>Compose new</source>
        <translation>Composer</translation>
    </message>
    <message>
        <source>Re-pitch</source>
        <translation>Changer les hauteurs</translation>
    </message>
    <message>
        <source>New pitches for the selected notes, chosen by Orpheus on this PC from the music around them: rhythm, lengths, velocities and instruments stay (a native Orpheus model).</source>
        <translation>Nouvelles hauteurs pour les notes sélectionnées, choisies par Orpheus sur ce PC à partir de la musique environnante&#xa0;: le rythme, les durées, les vélocités et les instruments restent (un modèle Orpheus natif).</translation>
    </message>
    <message>
        <source>Re-pitching needs an Orpheus model running on this PC, and this build has no ONNX Runtime to run one.</source>
        <translation>Changer les hauteurs nécessite un modèle Orpheus exécuté sur ce PC, et cette version n&apos;inclut pas ONNX Runtime pour en exécuter un.</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>Sélection</translation>
    </message>
    <message>
        <source>Bars before the cursor:</source>
        <translation>Mesures avant le curseur&#xa0;:</translation>
    </message>
    <message>
        <source>Bars before the selection the model hears:</source>
        <translation>Mesures avant la sélection entendues par le modèle&#xa0;:</translation>
    </message>
    <message>
        <source>Compose</source>
        <extracomment>the settings of the mode &quot;Compose new&quot;, as a verb: write new music from scratch</extracomment>
        <translation>Composition</translation>
    </message>
    <message>
        <source>Filter instruments...</source>
        <translation>Filtrer les instruments...</translation>
    </message>
    <message>
        <source>From document</source>
        <translation>À partir du document</translation>
    </message>
    <message>
        <source>Check the instruments the open document uses</source>
        <translation>Cocher les instruments utilisés par le document ouvert</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Effacer</translation>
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
        <translation>Le tempo demandé au modèle&#xa0;; tout en bas = il choisit.</translation>
    </message>
    <message>
        <source>Drums:</source>
        <translation>Batterie&#xa0;:</translation>
    </message>
    <message>
        <source>Tempo:</source>
        <translation>Tempo&#xa0;:</translation>
    </message>
    <message>
        <source>Meter:</source>
        <translation>Signature&#xa0;:</translation>
    </message>
    <message>
        <source>Key:</source>
        <translation>Tonalité&#xa0;:</translation>
    </message>
    <message>
        <source>Generation</source>
        <translation>Génération</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Durée</translation>
    </message>
    <message>
        <source>Number of MIDI events to generate (more events = longer result and more GPU time)</source>
        <translation>Nombre d&apos;événements MIDI à générer (plus d&apos;événements = résultat plus long et plus de temps GPU)</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>Température</translation>
    </message>
    <message>
        <source>How freely the model chooses: lower stays closer to the prompt and the style, higher takes more chances.</source>
        <translation>Liberté de choix du modèle&#xa0;: une valeur plus basse reste plus proche du prompt et du style, une valeur plus haute prend plus de risques.</translation>
    </message>
    <message>
        <source>Top-p</source>
        <translation>Top-p</translation>
    </message>
    <message>
        <source>Only the most likely next events that together reach this share are considered.</source>
        <translation>Seuls les événements suivants les plus probables, dont le total atteint cette part, sont pris en compte.</translation>
    </message>
    <message>
        <source>Top-k</source>
        <translation>Top-k</translation>
    </message>
    <message>
        <source>Only this many of the most likely next events are considered.</source>
        <translation>Seul ce nombre d&apos;événements suivants parmi les plus probables est pris en compte.</translation>
    </message>
    <message>
        <source>random</source>
        <extracomment>the seed field at its lowest value: each run uses a new random seed</extracomment>
        <translation>aléatoire</translation>
    </message>
    <message>
        <source>Seed:</source>
        <translation>Seed&#xa0;:</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>Générer</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Variants</source>
        <translation>Variantes</translation>
    </message>
    <message>
        <source>The runs that are kept - this tab&apos;s, MidiPilot&apos;s, MCP clients&apos;, the Song Plan&apos;s. The list below shows the selected one.</source>
        <translation>Les exécutions conservées - celles de cet onglet, de MidiPilot, des clients MCP, du Song Plan. La liste ci-dessous affiche celle qui est sélectionnée.</translation>
    </message>
    <message>
        <source>Open as tab</source>
        <translation>Ouvrir dans un onglet</translation>
    </message>
    <message>
        <source>Open the variant as a new untitled document (double-click)</source>
        <translation>Ouvrir la variante comme nouveau document sans titre (double-clic)</translation>
    </message>
    <message>
        <source>Insert into source</source>
        <translation>Insérer dans la source</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels - one undo step</source>
        <translation>Ajouter les nouvelles notes de la variante au document source, dans les pistes qui jouent ces canaux - une seule étape d&apos;annulation</translation>
    </message>
    <message>
        <source>As new tracks</source>
        <translation>Comme nouvelles pistes</translation>
    </message>
    <message>
        <source>Insert the new notes into one new track per channel instead of the tracks that play those channels.</source>
        <translation>Insérer les nouvelles notes dans une nouvelle piste par canal plutôt que dans les pistes qui jouent ces canaux.</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Plays the variant on its own, with its own instruments - a continuation together with the bars it continued from</source>
        <translation>Joue la variante seule, avec ses propres instruments - une suite accompagnée des mesures qu&apos;elle prolonge</translation>
    </message>
    <message>
        <source>Play New Part</source>
        <translation>Lire la nouvelle partie</translation>
    </message>
    <message>
        <source>Plays a continuation from where the source ended: only what is new</source>
        <translation>Lit une suite à partir de la fin de la source&#xa0;: seulement ce qui est nouveau</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may generate, and where the models on this PC run - set in Settings &gt; MIDI Models.
With a Space model the prompt material (the selection or the bars) is sent to that server; with a model on this PC nothing leaves the machine.</source>
        <translation>Où vont les exécutions, quel quota GPU elles utilisent, si MidiPilot et les clients MCP peuvent générer, et où s&apos;exécutent les modèles de ce PC - à régler dans Paramètres &gt; Modèles MIDI.
Avec un modèle Space, le matériel du prompt (la sélection ou les mesures) est envoyé à ce serveur&#xa0;; avec un modèle sur ce PC, rien ne quitte la machine.</translation>
    </message>
    <message>
        <source>Servers: %1</source>
        <translation>Serveurs&#xa0;: %1</translation>
    </message>
    <message>
        <source>Account: %1</source>
        <translation>Compte&#xa0;: %1</translation>
    </message>
    <message>
        <source>AI tools: %1</source>
        <translation>Outils IA&#xa0;: %1</translation>
    </message>
    <message>
        <source>on</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>activé</translation>
    </message>
    <message>
        <source>off</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>désactivé</translation>
    </message>
    <message>
        <source>Models on this PC: %1</source>
        <translation>Modèles sur ce PC&#xa0;: %1</translation>
    </message>
    <message>
        <source>Settings...</source>
        <translation>Paramètres...</translation>
    </message>
    <message>
        <source>A generation is running - check again when it is done.</source>
        <translation>Une génération est en cours - vérifiez de nouveau quand elle est terminée.</translation>
    </message>
    <message>
        <source>Custom server - reading its configuration...</source>
        <translation>Serveur personnalisé - lecture de sa configuration...</translation>
    </message>
    <message>
        <source>Space: checking...</source>
        <translation>Space&#xa0;: vérification...</translation>
    </message>
    <message>
        <source>Space: status unknown (%1)</source>
        <translation>Space&#xa0;: état inconnu (%1)</translation>
    </message>
    <message>
        <source>Space: %1</source>
        <translation>Space&#xa0;: %1</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>inconnu</translation>
    </message>
    <message>
        <source>(Space default)</source>
        <translation>(par défaut du Space)</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer (asigalov61): 10 variants, the strongest continuation; top-k and the seed do not apply.</source>
        <translation>Orpheus Music Transformer (asigalov61)&#xa0;: 10 variantes, la prolongation la plus performante&#xa0;; top-k et le seed ne s&apos;appliquent pas.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 10 variants, the strongest continuation; no Python, no server, no quota; top-k does not apply.</source>
        <translation>Orpheus Music Transformer dans l&apos;éditeur sur ce PC (processeur ou carte graphique, selon Paramètres &gt; Modèles MIDI)&#xa0;: 10 variantes, la prolongation la plus performante&#xa0;; sans Python, sans serveur, sans quota&#xa0;; top-k ne s&apos;applique pas.</translation>
    </message>
    <message>
        <source>Runs inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 8 variants, no Python, no server, no quota.</source>
        <translation>S&apos;exécute dans l&apos;éditeur sur ce PC (processeur ou carte graphique, selon Paramètres &gt; Modèles MIDI)&#xa0;: 8 variantes, sans Python, sans serveur, sans quota.</translation>
    </message>
    <message>
        <source>%1 - not installed</source>
        <translation>%1 - non installé</translation>
    </message>
    <message>
        <source>This model is not installed on this PC any more: &quot;Models...&quot; downloads it again, or choose another one.</source>
        <translation>Ce modèle n&apos;est plus installé sur ce PC&#xa0;: «&#xa0;Modèles...&#xa0;» le télécharge de nouveau, ou choisissez-en un autre.</translation>
    </message>
    <message>
        <source>The model chosen last. It is not in the list (yet): Check reads the server&apos;s models.</source>
        <translation>Le dernier modèle choisi. Il n&apos;est pas (encore) dans la liste&#xa0;: Vérifier lit les modèles du serveur.</translation>
    </message>
    <message>
        <source>Orpheus does not use top-k: it chooses by top-p alone.</source>
        <translation>Orpheus n&apos;utilise pas top-k&#xa0;: il choisit uniquement avec top-p.</translation>
    </message>
    <message>
        <source>The same seed with the same settings and prompt repeats a run; random = a new one every time.</source>
        <translation>Le même seed avec les mêmes réglages et le même prompt reproduit une exécution&#xa0;; aléatoire = une nouvelle à chaque fois.</translation>
    </message>
    <message>
        <source>The Orpheus Space chooses its own seed: a run cannot be repeated with it.</source>
        <translation>Le Space Orpheus choisit son propre seed&#xa0;: une exécution ne peut pas être reproduite avec lui.</translation>
    </message>
    <message>
        <source>Orpheus takes at most 1.0.</source>
        <translation>Orpheus accepte 1,0 au maximum.</translation>
    </message>
    <message>
        <source>Re-pitching needs a native Orpheus model: download one in &quot;Models...&quot;.</source>
        <translation>Changer les hauteurs nécessite un modèle Orpheus natif&#xa0;: téléchargez-en un dans «&#xa0;Modèles...&#xa0;».</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: &quot;%1&quot; is the chosen model now.</source>
        <translation>Changer les hauteurs s&apos;exécute avec un modèle Orpheus natif&#xa0;: «&#xa0;%1&#xa0;» est le modèle choisi actuellement.</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>Aucun document n&apos;est ouvert.</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches (read when you click Generate).</source>
        <translation>Sélectionnez les notes qui doivent recevoir de nouvelles hauteurs (lues quand vous cliquez sur Générer).</translation>
    </message>
    <message>
        <source>Choose a native Orpheus model above (&quot;Models...&quot; adds one).</source>
        <translation>Choisissez un modèle Orpheus natif ci-dessus («&#xa0;Modèles...&#xa0;» en ajoute un).</translation>
    </message>
    <message>
        <source>Select the notes to continue (the selection is read when you click Generate).</source>
        <translation>Sélectionnez les notes à prolonger (la sélection est lue quand vous cliquez sur Générer).</translation>
    </message>
    <message>
        <source>The cursor is at the very start: there is nothing before it to continue. Move it after the music (or right-click the ruler there).</source>
        <translation>Le curseur est tout au début&#xa0;: il n&apos;y a rien avant lui à prolonger. Déplacez-le après la musique (ou faites un clic droit sur la règle à cet endroit).</translation>
    </message>
    <message>
        <source>No instruments: the model chooses</source>
        <translation>Aucun instrument&#xa0;: le modèle choisit</translation>
    </message>
    <message>
        <source>the MidiCreator tab</source>
        <translation>l&apos;onglet MidiCreator</translation>
    </message>
    <message>
        <source>%1 started a generation (job #%2)...</source>
        <translation>%1 a lancé une génération (tâche #%2)...</translation>
    </message>
    <message>
        <source>Failed: %1</source>
        <translation>Échec&#xa0;: %1</translation>
    </message>
    <message>
        <source>
For your own account&apos;s GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models.</source>
        <translation>
Pour le quota GPU de votre propre compte, ajoutez un profil Hugging Face dans Paramètres &gt; MidiPilot AI (URL de base https://router.huggingface.co/v1) et choisissez-le dans Paramètres &gt; Modèles MIDI.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now.</source>
        <translation>
Le quota GPU de votre compte Hugging Face est épuisé pour le moment.</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>prolonger</translation>
    </message>
    <message>
        <source>re-pitch</source>
        <translation>changer les hauteurs</translation>
    </message>
    <message>
        <source>compose</source>
        <translation>composer</translation>
    </message>
    <message>
        <source>running</source>
        <translation>en cours</translation>
    </message>
    <message>
        <source>failed</source>
        <translation>échec</translation>
    </message>
    <message>
        <source>#%1 %2 - %3 (%4)</source>
        <translation>#%1 %2 - %3 (%4)</translation>
    </message>
    <message>
        <source>No runs yet</source>
        <translation>Aucune exécution pour l&apos;instant</translation>
    </message>
    <message>
        <source>Opened as &quot;%1&quot;.</source>
        <translation>Ouvert sous «&#xa0;%1&#xa0;».</translation>
    </message>
    <message>
        <source>Insert is for Continue results. Open this variant as a tab and copy what you like.</source>
        <translation>Insérer concerne les résultats de type Prolonger. Ouvrez cette variante dans un onglet et copiez ce qui vous plaît.</translation>
    </message>
    <message>
        <source>This run belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself. Open it as a tab to look at it.</source>
        <translation>Cette exécution appartient au Song Plan ou au Creator de MidiPilot, qui a placé lui-même sa variante. Ouvrez-la dans un onglet pour la consulter.</translation>
    </message>
    <message>
        <source>The source document was closed - open the variant as a tab instead.</source>
        <translation>Le document source a été fermé - ouvrez plutôt la variante dans un onglet.</translation>
    </message>
    <message>
        <source>Switch to the source document&apos;s tab first.</source>
        <translation>Passez d&apos;abord à l&apos;onglet du document source.</translation>
    </message>
    <message>
        <source>into %1</source>
        <translation>dans %1</translation>
    </message>
    <message>
        <source>v%1 plays from its new part.</source>
        <translation>v%1 se lit à partir de sa nouvelle partie.</translation>
    </message>
    <message>
        <source>v%1 plays.</source>
        <translation>v%1 se lit.</translation>
    </message>
    <message>
        <source>Apply to source</source>
        <translation>Appliquer à la source</translation>
    </message>
    <message>
        <source>The Song Plan or MidiPilot&apos;s Creator placed this run&apos;s variants itself - inserting one again would place it twice. Open it as a tab to look at it.</source>
        <translation>Le Song Plan ou le Creator de MidiPilot a placé lui-même les variantes de cette exécution - en insérer une de nouveau la placerait deux fois. Ouvrez-la dans un onglet pour la consulter.</translation>
    </message>
    <message>
        <source>Give the selected notes of the source document this variant&apos;s pitches - one undo step</source>
        <translation>Donner aux notes sélectionnées du document source les hauteurs de cette variante - une seule étape d&apos;annulation</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels (or as new tracks) - one undo step</source>
        <translation>Ajouter les nouvelles notes de la variante au document source, dans les pistes qui jouent ces canaux (ou comme nouvelles pistes) - une seule étape d&apos;annulation</translation>
    </message>
    <message numerus="yes">
        <source>Configuration read: %n model(s), %1.</source>
        <translation>
            <numerusform>Configuration lue&#xa0;: %n modèle, %1.</numerusform>
            <numerusform>Configuration lue&#xa0;: %n modèles, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n instrument(s)</source>
        <comment>Configuration read: %n model(s), %1.</comment>
        <translation>
            <numerusform>%n instrument</numerusform>
            <numerusform>%n instruments</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.</source>
        <translation>
            <numerusform>La %n note sélectionnée reçoit de nouvelles hauteurs&#xa0;; Orpheus entend %1 avant elle et tout ce qui joue avec.</numerusform>
            <numerusform>Les %n notes sélectionnées reçoivent de nouvelles hauteurs&#xa0;; Orpheus entend %1 avant elles et tout ce qui joue avec.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Orpheus hears %1 before them</comment>
        <extracomment>inserted as %1 into &quot;The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.&quot;</extracomment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) are the prompt; the model continues after them.</source>
        <translation>
            <numerusform>La %n note sélectionnée est le prompt&#xa0;; le modèle prolonge à partir d&apos;elle.</numerusform>
            <numerusform>Les %n notes sélectionnées sont le prompt&#xa0;; le modèle prolonge à partir d&apos;elles.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Cursor in bar %1: the %n bar(s) before it are the prompt (move the cursor or right-click the ruler to choose the position).</source>
        <translation>
            <numerusform>Curseur à la mesure %1&#xa0;: %n mesure avant lui sert de prompt (déplacez le curseur ou faites un clic droit sur la règle pour choisir la position).</numerusform>
            <numerusform>Curseur à la mesure %1&#xa0;: les %n mesures avant lui servent de prompt (déplacez le curseur ou faites un clic droit sur la règle pour choisir la position).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of max. %n instrument(s)</source>
        <translation>
            <numerusform>%1 sur %n instrument max.</numerusform>
            <numerusform>%1 sur %n instruments max.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>At most %n instrument(s).</source>
        <translation>
            <numerusform>%n instrument au maximum.</numerusform>
            <numerusform>%n instruments au maximum.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt was shortened by %n bar(s) to fit the model.</source>
        <translation>
            <numerusform>Le prompt a été raccourci de %n mesure pour tenir dans le modèle.</numerusform>
            <numerusform>Le prompt a été raccourci de %n mesures pour tenir dans le modèle.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only %1 of the %n selected note(s) reach the model: the selection is longer than one run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.</source>
        <translation>
            <numerusform>Seules %1 sur %n note sélectionnée atteignent le modèle&#xa0;: la sélection est plus longue que ce qu&apos;une exécution lit, donc les %2 premières gardent leurs hauteurs. Sélectionnez moins de mesures pour les changer aussi.</numerusform>
            <numerusform>Seules %1 sur %n notes sélectionnées atteignent le modèle&#xa0;: la sélection est plus longue que ce qu&apos;une exécution lit, donc les %2 premières gardent leurs hauteurs. Sélectionnez moins de mesures pour les changer aussi.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The model hears %n bar(s) less before the selection than asked for: more did not fit into one run.</source>
        <translation>
            <numerusform>Le modèle entend %n mesure de moins avant la sélection que demandé&#xa0;: plus n&apos;en tenait pas dans une exécution.</numerusform>
            <numerusform>Le modèle entend %n mesures de moins avant la sélection que demandé&#xa0;: plus n&apos;en tenait pas dans une exécution.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.</source>
        <translation>
            <numerusform>La tâche #%1 (%2) est terminée&#xa0;: %n variante - choisissez la tâche dans la liste pour voir la variante.</numerusform>
            <numerusform>La tâche #%1 (%2) est terminée&#xa0;: %n variantes - choisissez la tâche dans la liste pour voir les variantes.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s (seed %3) with %4.</source>
        <translation>
            <numerusform>Tâche #%1&#xa0;: %n variante en %2 s (seed %3) avec %4.</numerusform>
            <numerusform>Tâche #%1&#xa0;: %n variantes en %2 s (seed %3) avec %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s with %3.</source>
        <translation>
            <numerusform>Tâche #%1&#xa0;: %n variante en %2 s avec %3.</numerusform>
            <numerusform>Tâche #%1&#xa0;: %n variantes en %2 s avec %3.</numerusform>
        </translation>
    </message>
    <message>
        <source>Started by %1.</source>
        <translation>Lancé par %1.</translation>
    </message>
    <message>
        <source>Insert one into the source (Ctrl+Z removes it again) or open it as a tab.</source>
        <translation>Insérez-en une dans la source (Ctrl+Z la retire) ou ouvrez-la dans un onglet.</translation>
    </message>
    <message>
        <source>Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.</source>
        <translation>Appliquez-en une à la source (Ctrl+Z rétablit les hauteurs) ou ouvrez-la dans un onglet pour l&apos;écouter.</translation>
    </message>
    <message>
        <source>Open one as a tab.</source>
        <translation>Ouvrez-en une dans un onglet.</translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %2 of %n pitch(es) changed</source>
        <translation>
            <numerusform>v%1 - %2 sur %n hauteur modifiée</numerusform>
            <numerusform>v%1 - %2 sur %n hauteurs modifiées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n nouvelle note, mesures %2-%3</numerusform>
            <numerusform>v%1 - %n nouvelles notes, mesures %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 - %n note, mesures %2-%3</numerusform>
            <numerusform>v%1 - %n notes, mesures %2-%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s)</source>
        <translation>
            <numerusform>v%1 - %n nouvelle note</numerusform>
            <numerusform>v%1 - %n nouvelles notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s)</source>
        <translation>
            <numerusform>v%1 - %n note</numerusform>
            <numerusform>v%1 - %n notes</numerusform>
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
            <numerusform>v%1 appliquée&#xa0;: %n note a changé de hauteur. Ctrl+Z rétablit tout en une seule étape.</numerusform>
            <numerusform>v%1 appliquée&#xa0;: %n notes ont changé de hauteur. Ctrl+Z rétablit tout en une seule étape.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were changed or removed since and were left alone.</source>
        <translation>
            <numerusform>%n note a été modifiée ou retirée depuis et a été laissée telle quelle.</numerusform>
            <numerusform>%n notes ont été modifiées ou retirées depuis et ont été laissées telles quelles.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>into %1 and %n new track(s)</source>
        <translation>
            <numerusform>dans %1 et %n nouvelle piste</numerusform>
            <numerusform>dans %1 et %n nouvelles pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>in %n new track(s)</source>
        <translation>
            <numerusform>dans %n nouvelle piste</numerusform>
            <numerusform>dans %n nouvelles pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.</source>
        <translation>
            <numerusform>v%1 insérée&#xa0;: %n note %2, mesures %3-%4. Ctrl+Z les retire en une seule étape.</numerusform>
            <numerusform>v%1 insérée&#xa0;: %n notes %2, mesures %3-%4. Ctrl+Z les retire en une seule étape.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on instruments the prompt does not have were left out.</source>
        <translation>
            <numerusform>%n note sur des instruments que le prompt n&apos;a pas a été écartée.</numerusform>
            <numerusform>%n notes sur des instruments que le prompt n&apos;a pas ont été écartées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were left out: a note of the same key starts there already.</source>
        <translation>
            <numerusform>%n note a été écartée&#xa0;: une note de même hauteur commence déjà là.</numerusform>
            <numerusform>%n notes ont été écartées&#xa0;: une note de même hauteur commence déjà là.</numerusform>
        </translation>
    </message>
    <message>
        <source>Space: %1 - the first run wakes it up (can take a minute)</source>
        <translation>Space&#xa0;: %1 - la première exécution le réveille (cela peut prendre une minute)</translation>
    </message>
    <message>
        <source>Space: %1 - the owner has paused it, generation is not possible</source>
        <translation>Space&#xa0;: %1 - le propriétaire l&apos;a mis en pause, la génération est impossible</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>The new part starts before bar %1, where the prompt ended.</source>
        <translation>La nouvelle partie commence avant la mesure %1, où le prompt se terminait.</translation>
    </message>
</context>
<context>
    <name>MidiFile</name>
    <message>
        <source>undefined</source>
        <translation>non défini</translation>
    </message>
    <message>
        <source>File opened</source>
        <translation>Fichier ouvert</translation>
    </message>
    <message>
        <source>Acoustic Grand Piano</source>
        <translation>Piano à queue acoustique</translation>
    </message>
    <message>
        <source>Bright Acoustic Piano</source>
        <translation>Piano acoustique brillant</translation>
    </message>
    <message>
        <source>Electric Grand Piano</source>
        <translation>Piano à queue électrique</translation>
    </message>
    <message>
        <source>Honky-tonk Piano</source>
        <translation>Piano honky-tonk</translation>
    </message>
    <message>
        <source>Electric Piano 1</source>
        <translation>Piano électrique 1</translation>
    </message>
    <message>
        <source>Electric Piano 2</source>
        <translation>Piano électrique 2</translation>
    </message>
    <message>
        <source>Harpsichord</source>
        <translation>Clavecin</translation>
    </message>
    <message>
        <source>Clavinet (Clavi)</source>
        <translation>Clavinet (Clavi)</translation>
    </message>
    <message>
        <source>Celesta</source>
        <translation>Célesta</translation>
    </message>
    <message>
        <source>Glockenspiel</source>
        <translation>Glockenspiel</translation>
    </message>
    <message>
        <source>Music Box</source>
        <translation>Boîte à musique</translation>
    </message>
    <message>
        <source>Vibraphone</source>
        <translation>Vibraphone</translation>
    </message>
    <message>
        <source>Marimba</source>
        <translation>Marimba</translation>
    </message>
    <message>
        <source>Xylophone</source>
        <translation>Xylophone</translation>
    </message>
    <message>
        <source>Tubular Bells</source>
        <translation>Cloches tubulaires</translation>
    </message>
    <message>
        <source>Dulcimer</source>
        <translation>Tympanon</translation>
    </message>
    <message>
        <source>Drawbar Organ</source>
        <translation>Orgue à tirettes</translation>
    </message>
    <message>
        <source>Percussive Organ</source>
        <translation>Orgue percussif</translation>
    </message>
    <message>
        <source>Rock Organ</source>
        <translation>Orgue rock</translation>
    </message>
    <message>
        <source>Church Organ</source>
        <translation>Orgue d&apos;église</translation>
    </message>
    <message>
        <source>Reed Organ</source>
        <translation>Harmonium</translation>
    </message>
    <message>
        <source>Accordion</source>
        <translation>Accordéon</translation>
    </message>
    <message>
        <source>Harmonica</source>
        <translation>Harmonica</translation>
    </message>
    <message>
        <source>Tango Accordion</source>
        <translation>Accordéon tango (bandonéon)</translation>
    </message>
    <message>
        <source>Acoustic Guitar (nylon)</source>
        <translation>Guitare acoustique (nylon)</translation>
    </message>
    <message>
        <source>Acoustic Guitar (steel)</source>
        <translation>Guitare acoustique (acier)</translation>
    </message>
    <message>
        <source>Electric Guitar (jazz)</source>
        <translation>Guitare électrique (jazz)</translation>
    </message>
    <message>
        <source>Electric Guitar (clean)</source>
        <translation>Guitare électrique (clean)</translation>
    </message>
    <message>
        <source>Electric Guitar (muted)</source>
        <translation>Guitare électrique (étouffée)</translation>
    </message>
    <message>
        <source>Overdriven Guitar</source>
        <translation>Guitare saturée</translation>
    </message>
    <message>
        <source>Distortion Guitar</source>
        <translation>Guitare distordue</translation>
    </message>
    <message>
        <source>Guitar harmonics</source>
        <translation>Harmoniques de guitare</translation>
    </message>
    <message>
        <source>Acoustic Bass</source>
        <translation>Basse acoustique</translation>
    </message>
    <message>
        <source>Electric Bass (finger)</source>
        <translation>Basse électrique (doigts)</translation>
    </message>
    <message>
        <source>Electric Bass (pick)</source>
        <translation>Basse électrique (médiator)</translation>
    </message>
    <message>
        <source>Fretless Bass</source>
        <translation>Basse fretless</translation>
    </message>
    <message>
        <source>Slap Bass 1</source>
        <translation>Basse slap 1</translation>
    </message>
    <message>
        <source>Slap Bass 2</source>
        <translation>Basse slap 2</translation>
    </message>
    <message>
        <source>Synth Bass 1</source>
        <translation>Basse synthé 1</translation>
    </message>
    <message>
        <source>Synth Bass 2</source>
        <translation>Basse synthé 2</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violon</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Alto</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Violoncelle</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Contrebasse</translation>
    </message>
    <message>
        <source>Tremolo Strings</source>
        <translation>Cordes trémolo</translation>
    </message>
    <message>
        <source>Pizzicato Strings</source>
        <translation>Cordes pizzicato</translation>
    </message>
    <message>
        <source>Orchestral Harp</source>
        <translation>Harpe d&apos;orchestre</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Timbales</translation>
    </message>
    <message>
        <source>String Ensemble 1</source>
        <translation>Ensemble de cordes 1</translation>
    </message>
    <message>
        <source>String Ensemble 2</source>
        <translation>Ensemble de cordes 2</translation>
    </message>
    <message>
        <source>Synth Strings 1</source>
        <translation>Cordes synthé 1</translation>
    </message>
    <message>
        <source>Synth Strings 2</source>
        <translation>Cordes synthé 2</translation>
    </message>
    <message>
        <source>Choir Aahs</source>
        <translation>Chœur «&#xa0;Aah&#xa0;»</translation>
    </message>
    <message>
        <source>Voice Oohs</source>
        <translation>Voix «&#xa0;Ooh&#xa0;»</translation>
    </message>
    <message>
        <source>Synth Choir</source>
        <translation>Chœur synthé</translation>
    </message>
    <message>
        <source>Orchestra Hit</source>
        <translation>Coup d&apos;orchestre</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompette</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Trombone</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>Muted Trumpet</source>
        <translation>Trompette bouchée</translation>
    </message>
    <message>
        <source>French Horn</source>
        <translation>Cor d&apos;harmonie</translation>
    </message>
    <message>
        <source>Brass Section</source>
        <translation>Section de cuivres</translation>
    </message>
    <message>
        <source>Synth Brass 1</source>
        <translation>Cuivres synthé 1</translation>
    </message>
    <message>
        <source>Synth Brass 2</source>
        <translation>Cuivres synthé 2</translation>
    </message>
    <message>
        <source>Soprano Sax</source>
        <translation>Saxophone soprano</translation>
    </message>
    <message>
        <source>Alto Sax</source>
        <translation>Saxophone alto</translation>
    </message>
    <message>
        <source>Tenor Sax</source>
        <translation>Saxophone ténor</translation>
    </message>
    <message>
        <source>Baritone Sax</source>
        <translation>Saxophone baryton</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Hautbois</translation>
    </message>
    <message>
        <source>English Horn</source>
        <translation>Cor anglais</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Basson</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Clarinette</translation>
    </message>
    <message>
        <source>Piccolo</source>
        <translation>Piccolo</translation>
    </message>
    <message>
        <source>Flute</source>
        <translation>Flûte</translation>
    </message>
    <message>
        <source>Recorder</source>
        <translation>Flûte à bec</translation>
    </message>
    <message>
        <source>Pan Flute</source>
        <translation>Flûte de Pan</translation>
    </message>
    <message>
        <source>Blown Bottle</source>
        <translation>Bouteille soufflée</translation>
    </message>
    <message>
        <source>Shakuhachi</source>
        <translation>Shakuhachi</translation>
    </message>
    <message>
        <source>Whistle</source>
        <translation>Sifflet</translation>
    </message>
    <message>
        <source>Ocarina</source>
        <translation>Ocarina</translation>
    </message>
    <message>
        <source>Lead 1 (square)</source>
        <translation>Lead 1 (carré)</translation>
    </message>
    <message>
        <source>Lead 2 (sawtooth)</source>
        <translation>Lead 2 (dent de scie)</translation>
    </message>
    <message>
        <source>Lead 3 (calliope)</source>
        <translation>Lead 3 (calliope)</translation>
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
        <translation>Lead 6 (voix)</translation>
    </message>
    <message>
        <source>Lead 7 (fifths)</source>
        <translation>Lead 7 (quintes)</translation>
    </message>
    <message>
        <source>Lead 8 (bass + lead)</source>
        <translation>Lead 8 (basse + lead)</translation>
    </message>
    <message>
        <source>Pad 1 (new age)</source>
        <translation>Pad 1 (new age)</translation>
    </message>
    <message>
        <source>Pad 2 (warm)</source>
        <translation>Pad 2 (chaud)</translation>
    </message>
    <message>
        <source>Pad 3 (polysynth)</source>
        <translation>Pad 3 (polysynthé)</translation>
    </message>
    <message>
        <source>Pad 4 (choir)</source>
        <translation>Pad 4 (chœur)</translation>
    </message>
    <message>
        <source>Pad 5 (bowed)</source>
        <translation>Pad 5 (archet)</translation>
    </message>
    <message>
        <source>Pad 6 (metallic)</source>
        <translation>Pad 6 (métallique)</translation>
    </message>
    <message>
        <source>Pad 7 (halo)</source>
        <translation>Pad 7 (halo)</translation>
    </message>
    <message>
        <source>Pad 8 (sweep)</source>
        <translation>Pad 8 (balayage)</translation>
    </message>
    <message>
        <source>FX 1 (rain)</source>
        <translation>FX 1 (pluie)</translation>
    </message>
    <message>
        <source>FX 2 (soundtrack)</source>
        <translation>FX 2 (bande originale)</translation>
    </message>
    <message>
        <source>FX 3 (crystal)</source>
        <translation>FX 3 (cristal)</translation>
    </message>
    <message>
        <source>FX 4 (atmosphere)</source>
        <translation>FX 4 (atmosphère)</translation>
    </message>
    <message>
        <source>FX 5 (brightness)</source>
        <translation>FX 5 (brillance)</translation>
    </message>
    <message>
        <source>FX 6 (goblins)</source>
        <translation>FX 6 (gobelins)</translation>
    </message>
    <message>
        <source>FX 7 (echoes)</source>
        <translation>FX 7 (échos)</translation>
    </message>
    <message>
        <source>FX 8 (sci-fi)</source>
        <translation>FX 8 (science-fiction)</translation>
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
        <translation>Cornemuse</translation>
    </message>
    <message>
        <source>Fiddle</source>
        <translation>Violon folk</translation>
    </message>
    <message>
        <source>Shanai</source>
        <translation>Shehnai</translation>
    </message>
    <message>
        <source>Tinkle Bell</source>
        <translation>Clochette</translation>
    </message>
    <message>
        <source>Agogo</source>
        <translation>Agogo</translation>
    </message>
    <message>
        <source>Steel Drums</source>
        <translation>Steel drums</translation>
    </message>
    <message>
        <source>Woodblock</source>
        <translation>Wood-block</translation>
    </message>
    <message>
        <source>Taiko Drum</source>
        <translation>Tambour taiko</translation>
    </message>
    <message>
        <source>Melodic Tom</source>
        <translation>Tom mélodique</translation>
    </message>
    <message>
        <source>Synth Drum</source>
        <translation>Batterie synthé</translation>
    </message>
    <message>
        <source>Reverse Cymbal</source>
        <translation>Cymbale inversée</translation>
    </message>
    <message>
        <source>Guitar Fret Noise</source>
        <translation>Bruit de frette</translation>
    </message>
    <message>
        <source>Breath Noise</source>
        <translation>Bruit de souffle</translation>
    </message>
    <message>
        <source>Seashore</source>
        <translation>Bord de mer</translation>
    </message>
    <message>
        <source>Bird Tweet</source>
        <translation>Chant d&apos;oiseau</translation>
    </message>
    <message>
        <source>Telephone Ring</source>
        <translation>Sonnerie de téléphone</translation>
    </message>
    <message>
        <source>Helicopter</source>
        <translation>Hélicoptère</translation>
    </message>
    <message>
        <source>Applause</source>
        <translation>Applaudissements</translation>
    </message>
    <message>
        <source>Gunshot</source>
        <translation>Coup de feu</translation>
    </message>
    <message>
        <source>out of range</source>
        <translation>hors plage</translation>
    </message>
    <message>
        <source>Bank Select (MSB)</source>
        <translation>Bank Select (MSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (MSB)</source>
        <translation>Molette de modulation (MSB)</translation>
    </message>
    <message>
        <source>Breath Controller (MSB)</source>
        <translation>Contrôleur de souffle (MSB)</translation>
    </message>
    <message>
        <source>Foot Controller (MSB)</source>
        <translation>Contrôleur au pied (MSB)</translation>
    </message>
    <message>
        <source>Portamento Time (MSB)</source>
        <translation>Durée du portamento (MSB)</translation>
    </message>
    <message>
        <source>Data Entry (MSB)</source>
        <translation>Entrée de données (MSB)</translation>
    </message>
    <message>
        <source>Channel Volume (MSB)</source>
        <translation>Volume du canal (MSB)</translation>
    </message>
    <message>
        <source>Balance (MSB)</source>
        <translation>Balance (MSB)</translation>
    </message>
    <message>
        <source>Pan (MSB)</source>
        <translation>Panoramique (MSB)</translation>
    </message>
    <message>
        <source>Expression (MSB)</source>
        <translation>Expression (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (MSB)</source>
        <translation>Contrôle d&apos;effet 1 (MSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (MSB)</source>
        <translation>Contrôle d&apos;effet 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (MSB)</source>
        <translation>Contrôleur universel 1 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (MSB)</source>
        <translation>Contrôleur universel 2 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (MSB)</source>
        <translation>Contrôleur universel 3 (MSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (MSB)</source>
        <translation>Contrôleur universel 4 (MSB)</translation>
    </message>
    <message>
        <source>Bank Select (LSB)</source>
        <translation>Bank Select (LSB)</translation>
    </message>
    <message>
        <source>Modulation Wheel (LSB)</source>
        <translation>Molette de modulation (LSB)</translation>
    </message>
    <message>
        <source>Breath Controller (LSB)</source>
        <translation>Contrôleur de souffle (LSB)</translation>
    </message>
    <message>
        <source>Foot Controller (LSB)</source>
        <translation>Contrôleur au pied (LSB)</translation>
    </message>
    <message>
        <source>Portamento Time (LSB)</source>
        <translation>Durée du portamento (LSB)</translation>
    </message>
    <message>
        <source>Channel Volume (LSB)</source>
        <translation>Volume du canal (LSB)</translation>
    </message>
    <message>
        <source>Balance (LSB)</source>
        <translation>Balance (LSB)</translation>
    </message>
    <message>
        <source>Pan (LSB)</source>
        <translation>Panoramique (LSB)</translation>
    </message>
    <message>
        <source>Expression (LSB)</source>
        <translation>Expression (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 1 (LSB)</source>
        <translation>Contrôle d&apos;effet 1 (LSB)</translation>
    </message>
    <message>
        <source>Effect Control 2 (LSB)</source>
        <translation>Contrôle d&apos;effet 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (LSB)</source>
        <translation>Contrôleur universel 1 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (LSB)</source>
        <translation>Contrôleur universel 2 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (LSB)</source>
        <translation>Contrôleur universel 3 (LSB)</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (LSB)</source>
        <translation>Contrôleur universel 4 (LSB)</translation>
    </message>
    <message>
        <source>Sustain Pedal</source>
        <translation>Pédale de sustain</translation>
    </message>
    <message>
        <source>Portamento On/Off</source>
        <translation>Portamento activé/désactivé</translation>
    </message>
    <message>
        <source>Sostenuto</source>
        <translation>Sostenuto</translation>
    </message>
    <message>
        <source>Soft Pedal</source>
        <translation>Pédale douce</translation>
    </message>
    <message>
        <source>Legato Footswitch</source>
        <translation>Pédale legato</translation>
    </message>
    <message>
        <source>Hold 2</source>
        <translation>Maintien 2</translation>
    </message>
    <message>
        <source>Sound Controller 1</source>
        <translation>Contrôleur sonore 1</translation>
    </message>
    <message>
        <source>Sound Controller 2</source>
        <translation>Contrôleur sonore 2</translation>
    </message>
    <message>
        <source>Sound Controller 3</source>
        <translation>Contrôleur sonore 3</translation>
    </message>
    <message>
        <source>Sound Controller 4</source>
        <translation>Contrôleur sonore 4</translation>
    </message>
    <message>
        <source>Sound Controller 5</source>
        <translation>Contrôleur sonore 5</translation>
    </message>
    <message>
        <source>Sound Controller 6</source>
        <translation>Contrôleur sonore 6</translation>
    </message>
    <message>
        <source>Sound Controller 7</source>
        <translation>Contrôleur sonore 7</translation>
    </message>
    <message>
        <source>Sound Controller 8</source>
        <translation>Contrôleur sonore 8</translation>
    </message>
    <message>
        <source>Sound Controller 9</source>
        <translation>Contrôleur sonore 9</translation>
    </message>
    <message>
        <source>Sound Controller 10 (GM2 default: Undefined)</source>
        <translation>Contrôleur sonore 10 (GM2 par défaut&#xa0;: non défini)</translation>
    </message>
    <message>
        <source>General Purpose Controller 5</source>
        <translation>Contrôleur universel 5</translation>
    </message>
    <message>
        <source>General Purpose Controller 6</source>
        <translation>Contrôleur universel 6</translation>
    </message>
    <message>
        <source>General Purpose Controller 7</source>
        <translation>Contrôleur universel 7</translation>
    </message>
    <message>
        <source>General Purpose Controller 8</source>
        <translation>Contrôleur universel 8</translation>
    </message>
    <message>
        <source>Portamento Control</source>
        <translation>Contrôle du portamento</translation>
    </message>
    <message>
        <source>Effects 1 Depth (default: Reverb Send)</source>
        <translation>Profondeur d&apos;effet 1 (par défaut&#xa0;: envoi de réverbération)</translation>
    </message>
    <message>
        <source>Effects 2 Depth (default: Tremolo Depth)</source>
        <translation>Profondeur d&apos;effet 2 (par défaut&#xa0;: profondeur du trémolo)</translation>
    </message>
    <message>
        <source>Effects 3 Depth (default: Chorus Send)</source>
        <translation>Profondeur d&apos;effet 3 (par défaut&#xa0;: envoi de chorus)</translation>
    </message>
    <message>
        <source>Effects 4 Depth (default: Celeste [Detune] Depth)</source>
        <translation>Profondeur d&apos;effet 4 (par défaut&#xa0;: profondeur du célesta [désaccord])</translation>
    </message>
    <message>
        <source>Effects 5 Depth (default: Phaser Depth)</source>
        <translation>Profondeur d&apos;effet 5 (par défaut&#xa0;: profondeur du phaser)</translation>
    </message>
    <message>
        <source>Data Increment</source>
        <translation>Incrément de données</translation>
    </message>
    <message>
        <source>Data Decrement</source>
        <translation>Décrément de données</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (LSB)</source>
        <translation>Numéro de paramètre non enregistré (LSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (LSB)</source>
        <translation>Numéro de paramètre enregistré (LSB)</translation>
    </message>
    <message>
        <source>All Sound Off</source>
        <translation>Tous les sons coupés</translation>
    </message>
    <message>
        <source>Reset All Controllers</source>
        <translation>Réinitialiser tous les contrôleurs</translation>
    </message>
    <message>
        <source>Local Control On/Off</source>
        <translation>Contrôle local activé/désactivé</translation>
    </message>
    <message>
        <source>All Notes Off</source>
        <translation>Toutes les notes coupées</translation>
    </message>
    <message>
        <source>Omni Mode Off</source>
        <translation>Mode omni désactivé</translation>
    </message>
    <message>
        <source>Omni Mode On</source>
        <translation>Mode omni activé</translation>
    </message>
    <message>
        <source>Poly Mode Off</source>
        <translation>Mode poly désactivé</translation>
    </message>
    <message>
        <source>Poly Mode On</source>
        <translation>Mode poly activé</translation>
    </message>
    <message>
        <source>Acoustic Bass Drum</source>
        <translation>Grosse caisse acoustique</translation>
    </message>
    <message>
        <source>Bass Drum 1</source>
        <translation>Grosse caisse 1</translation>
    </message>
    <message>
        <source>Side Stick</source>
        <translation>Cross-stick</translation>
    </message>
    <message>
        <source>Acoustic Snare</source>
        <translation>Caisse claire acoustique</translation>
    </message>
    <message>
        <source>Hand Clap</source>
        <translation>Claquement de mains</translation>
    </message>
    <message>
        <source>Electric Snare</source>
        <translation>Caisse claire électrique</translation>
    </message>
    <message>
        <source>Low Floor Tom</source>
        <translation>Tom basse grave</translation>
    </message>
    <message>
        <source>Closed Hi-Hat</source>
        <translation>Charleston fermé</translation>
    </message>
    <message>
        <source>High Floor Tom</source>
        <translation>Tom basse aigu</translation>
    </message>
    <message>
        <source>Pedal Hi-Hat</source>
        <translation>Charleston pédale</translation>
    </message>
    <message>
        <source>Low Tom</source>
        <translation>Tom grave</translation>
    </message>
    <message>
        <source>Open Hi-Hat</source>
        <translation>Charleston ouvert</translation>
    </message>
    <message>
        <source>Low-Mid Tom</source>
        <translation>Tom médium grave</translation>
    </message>
    <message>
        <source>Hi-Mid Tom</source>
        <translation>Tom médium aigu</translation>
    </message>
    <message>
        <source>Crash Cymbal 1</source>
        <translation>Cymbale crash 1</translation>
    </message>
    <message>
        <source>High Tom</source>
        <translation>Tom aigu</translation>
    </message>
    <message>
        <source>Ride Cymbal 1</source>
        <translation>Cymbale ride 1</translation>
    </message>
    <message>
        <source>Chinese Cymbal</source>
        <translation>Cymbale chinoise</translation>
    </message>
    <message>
        <source>Ride Bell</source>
        <translation>Cloche de ride</translation>
    </message>
    <message>
        <source>Tambourine</source>
        <translation>Tambourin</translation>
    </message>
    <message>
        <source>Splash Cymbal</source>
        <translation>Cymbale splash</translation>
    </message>
    <message>
        <source>Cowbell</source>
        <translation>Cloche à vache</translation>
    </message>
    <message>
        <source>Crash Cymbal 2</source>
        <translation>Cymbale crash 2</translation>
    </message>
    <message>
        <source>Vibraslap</source>
        <translation>Vibraslap</translation>
    </message>
    <message>
        <source>Ride Cymbal 2</source>
        <translation>Cymbale ride 2</translation>
    </message>
    <message>
        <source>Hi Bongo</source>
        <translation>Bongo aigu</translation>
    </message>
    <message>
        <source>Low Bongo</source>
        <translation>Bongo grave</translation>
    </message>
    <message>
        <source>Mute Hi Conga</source>
        <translation>Conga aiguë étouffée</translation>
    </message>
    <message>
        <source>Open Hi Conga</source>
        <translation>Conga aiguë ouverte</translation>
    </message>
    <message>
        <source>Low Conga</source>
        <translation>Conga grave</translation>
    </message>
    <message>
        <source>High Timbale</source>
        <translation>Timbale aiguë</translation>
    </message>
    <message>
        <source>Low Timbale</source>
        <translation>Timbale grave</translation>
    </message>
    <message>
        <source>High Agogo</source>
        <translation>Agogo aigu</translation>
    </message>
    <message>
        <source>Low Agogo</source>
        <translation>Agogo grave</translation>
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
        <translation>Sifflet court</translation>
    </message>
    <message>
        <source>Long Whistle</source>
        <translation>Sifflet long</translation>
    </message>
    <message>
        <source>Short Guiro</source>
        <translation>Guiro court</translation>
    </message>
    <message>
        <source>Long Guiro</source>
        <translation>Guiro long</translation>
    </message>
    <message>
        <source>Claves</source>
        <translation>Claves</translation>
    </message>
    <message>
        <source>Hi Wood Block</source>
        <translation>Wood-block aigu</translation>
    </message>
    <message>
        <source>Low Wood Block</source>
        <translation>Wood-block grave</translation>
    </message>
    <message>
        <source>Mute Cuica</source>
        <translation>Cuíca étouffée</translation>
    </message>
    <message>
        <source>Open Cuica</source>
        <translation>Cuíca ouverte</translation>
    </message>
    <message>
        <source>Mute Triangle</source>
        <translation>Triangle étouffé</translation>
    </message>
    <message>
        <source>Open Triangle</source>
        <translation>Triangle ouvert</translation>
    </message>
    <message>
        <source>Data Entry (LSB)</source>
        <translation>Entrée de données (LSB)</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (MSB)</source>
        <translation>Numéro de paramètre non enregistré (MSB)</translation>
    </message>
    <message>
        <source>Registered Parameter Number (MSB)</source>
        <translation>Numéro de paramètre enregistré (MSB)</translation>
    </message>
    <message>
        <source>New file</source>
        <translation>Nouveau fichier</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettings</name>
    <message>
        <source>processor (the graphics card is not available)</source>
        <translation>processeur (la carte graphique n&apos;est pas disponible)</translation>
    </message>
    <message>
        <source>graphics card (%1)</source>
        <translation>carte graphique (%1)</translation>
    </message>
    <message>
        <source>Settings &gt; MIDI Models chooses between the processor and the graphics card.</source>
        <translation>Paramètres &gt; Modèles MIDI permet de choisir entre le processeur et la carte graphique.</translation>
    </message>
    <message>
        <source>public Spaces</source>
        <translation>Spaces publics</translation>
    </message>
    <message>
        <source>public Space</source>
        <translation>Space public</translation>
    </message>
    <message>
        <source>%1 (midi-composer), %2 (Orpheus)</source>
        <translation>%1 (midi-composer), %2 (Orpheus)</translation>
    </message>
    <message>
        <source>anonymous</source>
        <translation>anonyme</translation>
    </message>
    <message>
        <source>anonymous (profile &quot;%1&quot; has no usable token)</source>
        <translation>anonyme (le profil «&#xa0;%1&#xa0;» n&apos;a pas de token utilisable)</translation>
    </message>
    <message>
        <source>profile &quot;%1&quot;</source>
        <translation>profil «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <source>anonymous (%1 has no usable token)</source>
        <translation>anonyme (%1 n&apos;a pas de token utilisable)</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettingsWidget</name>
    <message>
        <source>%1: &quot;%2&quot; is not a server address.</source>
        <translation>%1&#xa0;: «&#xa0;%2&#xa0;» n&apos;est pas une adresse de serveur.</translation>
    </message>
    <message>
        <source>%1: plain http works only for a server on this PC - a server on another machine needs an https address.</source>
        <translation>%1&#xa0;: le http simple ne fonctionne que pour un serveur sur ce PC - un serveur sur une autre machine nécessite une adresse https.</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>Modèles MIDI</translation>
    </message>
    <message>
        <source>What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every change here counts at once.</source>
        <translation>Ce que les onglets MidiCreator, Song Plan et Transcribe utilisent pour chaque exécution&#xa0;: où les modèles s&apos;exécutent, à quel compte Hugging Face les exécutions sur un Space sont imputées, et si MidiPilot et les clients MCP peuvent utiliser les modèles. Le modèle, le mode et les réglages d&apos;une exécution se choisissent dans les onglets. Chaque modification ici prend effet immédiatement.</translation>
    </message>
    <message>
        <source>Hugging Face Spaces</source>
        <translation>Spaces Hugging Face</translation>
    </message>
    <message>
        <source>Models whose name does not end in &quot;(native)&quot; run on these servers: by default the public Hugging Face Spaces, or a local copy of a Space (for example http://127.0.0.1:7861). With such a model the prompt material - the selection or the bars - is sent to that server. A model running on this PC sends nothing anywhere.</source>
        <translation>Les modèles dont le nom ne se termine pas par «&#xa0;(native)&#xa0;» s&apos;exécutent sur ces serveurs&#xa0;: par défaut les Spaces Hugging Face publics, ou une copie locale d&apos;un Space (par exemple http://127.0.0.1:7861). Avec un tel modèle, le matériel du prompt - la sélection ou les mesures - est envoyé à ce serveur. Un modèle exécuté sur ce PC n&apos;envoie rien nulle part.</translation>
    </message>
    <message>
        <source>midi-composer server:</source>
        <translation>Serveur midi-composer&#xa0;:</translation>
    </message>
    <message>
        <source>Where the midi-composer models (skytnt) run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space.</source>
        <translation>Où s&apos;exécutent les modèles midi-composer (skytnt)&#xa0;: le Space Hugging Face, ou une copie locale (p. ex. http://127.0.0.1:7860). Vide&#xa0;: le Space public.</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Par défaut</translation>
    </message>
    <message>
        <source>Back to the public Hugging Face Space</source>
        <translation>Retour au Space Hugging Face public</translation>
    </message>
    <message>
        <source>Orpheus server:</source>
        <translation>Serveur Orpheus&#xa0;:</translation>
    </message>
    <message>
        <source>Where the Orpheus models run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7861). Empty: the public Space.</source>
        <translation>Où s&apos;exécutent les modèles Orpheus&#xa0;: le Space Hugging Face, ou une copie locale (p. ex. http://127.0.0.1:7861). Vide&#xa0;: le Space public.</translation>
    </message>
    <message>
        <source>Hugging Face account</source>
        <translation>Compte Hugging Face</translation>
    </message>
    <message>
        <source>Runs on a Space use the GPU quota of a Hugging Face account. Without a token they share a small anonymous quota; with one they count against your own account. The token comes from a provider profile of the MidiPilot AI page with the base URL https://router.huggingface.co/v1 and a token that starts with hf_.</source>
        <translation>Les exécutions sur un Space utilisent le quota GPU d&apos;un compte Hugging Face. Sans token, elles partagent un petit quota anonyme&#xa0;; avec un token, elles sont imputées à votre propre compte. Le token provient d&apos;un profil de fournisseur de la page MidiPilot AI avec l&apos;URL de base https://router.huggingface.co/v1 et un token qui commence par hf_.</translation>
    </message>
    <message>
        <source>Use the token of:</source>
        <translation>Utiliser le token de&#xa0;:</translation>
    </message>
    <message>
        <source>The provider profile whose Hugging Face token goes with the runs on the Spaces, so they count against your account&apos;s GPU quota. The token is sent over https only, to the Spaces set above and to huggingface.co - never to another server. A Space is another author&apos;s program: a read-only token is enough and the recommended choice.
Nobody: no token is sent and the runs are anonymous.</source>
        <translation>Le profil de fournisseur dont le token Hugging Face accompagne les exécutions sur les Spaces, afin qu&apos;elles soient imputées au quota GPU de votre compte. Le token n&apos;est envoyé qu&apos;en https, aux Spaces définis ci-dessus et à huggingface.co - jamais à un autre serveur. Un Space est le programme d&apos;un autre auteur&#xa0;: un token en lecture seule suffit et c&apos;est le choix recommandé.
Personne&#xa0;: aucun token n&apos;est envoyé et les exécutions sont anonymes.</translation>
    </message>
    <message>
        <source>No provider profile with a Hugging Face token yet: save one on the &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; page.</source>
        <translation>Aucun profil de fournisseur avec un token Hugging Face pour l&apos;instant&#xa0;: enregistrez-en un sur la page &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt;.</translation>
    </message>
    <message>
        <source>AI tools</source>
        <translation>Outils IA</translation>
    </message>
    <message>
        <source>Let MidiPilot and MCP clients use the generator and the transcriber</source>
        <translation>Laisser MidiPilot et les clients MCP utiliser le générateur et le transcripteur</translation>
    </message>
    <message>
        <source>Adds the tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (they use the Song Plan tab&apos;s language model) and build_song, and for recordings transcribe_audio, compare_with_recording and get_transcription_options, plus a steering guide for MidiPilot&apos;s agent mode and MCP clients.</source>
        <translation>Ajoute les outils generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (ils utilisent le modèle de langage de l&apos;onglet Song Plan) et build_song, et pour les enregistrements transcribe_audio, compare_with_recording et get_transcription_options, ainsi qu&apos;un guide d&apos;orientation pour le mode agent de MidiPilot et les clients MCP.</translation>
    </message>
    <message>
        <source>Every generation they start on a Space costs GPU quota; the guide tells them to ask before generating repeatedly. Transcribing and comparing run on this PC only.</source>
        <translation>Chaque génération qu&apos;ils lancent sur un Space coûte du quota GPU&#xa0;; le guide leur dit de demander avant de générer à répétition. La transcription et la comparaison s&apos;exécutent uniquement sur ce PC.</translation>
    </message>
    <message>
        <source>Device</source>
        <translation>Périphérique</translation>
    </message>
    <message>
        <source>Run local models on the graphics card when one can</source>
        <translation>Exécuter les modèles locaux sur la carte graphique lorsque c&apos;est possible</translation>
    </message>
    <message>
        <source>The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on an NVIDIA graphics card through CUDA instead of the processor. While the card cannot run them, because something is missing or there is no such card, they run on the processor.</source>
        <translation>Les modèles de ce PC - dans les onglets MidiCreator, Song Plan et Transcribe - s&apos;exécutent sur une carte graphique NVIDIA via CUDA au lieu du processeur. Tant que la carte ne peut pas les exécuter, parce qu&apos;il manque quelque chose ou qu&apos;il n&apos;y a pas de telle carte, ils s&apos;exécutent sur le processeur.</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>Revérifier</translation>
    </message>
    <message>
        <source>Looks for the graphics card and its libraries again - after installing a driver, the CUDA Toolkit or cuDNN.</source>
        <translation>Recherche de nouveau la carte graphique et ses bibliothèques - après l&apos;installation d&apos;un pilote, du CUDA Toolkit ou de cuDNN.</translation>
    </message>
    <message>
        <source>Models on this PC</source>
        <translation>Modèles sur ce PC</translation>
    </message>
    <message>
        <source>The models that run inside the editor are stored in this folder. &quot;Models...&quot; downloads them, searches Hugging Face for more, or adds a folder of your own - nothing is downloaded unasked.</source>
        <translation>Les modèles qui s&apos;exécutent dans l&apos;éditeur sont stockés dans ce dossier. «&#xa0;Modèles...&#xa0;» les télécharge, recherche d&apos;autres modèles sur Hugging Face ou ajoute un dossier personnel - rien n&apos;est téléchargé sans demande.</translation>
    </message>
    <message>
        <source>Folder:</source>
        <translation>Dossier&#xa0;:</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ouvrir le dossier</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modèles...</translation>
    </message>
    <message>
        <source>The model manager: download models and the runtime they run on, search Hugging Face, add your own folder</source>
        <translation>Le gestionnaire de modèles&#xa0;: télécharger des modèles et le runtime sur lequel ils s&apos;exécutent, rechercher sur Hugging Face, ajouter votre propre dossier</translation>
    </message>
    <message>
        <source>Song building</source>
        <translation>Création de morceaux</translation>
    </message>
    <message>
        <source>Fill sections to the end</source>
        <translation>Remplir les sections jusqu&apos;à la fin</translation>
    </message>
    <message>
        <source>When one run of the model does not reach a section&apos;s end, a second run continues the missing bars.</source>
        <translation>Lorsqu&apos;une exécution du modèle n&apos;atteint pas la fin d&apos;une section, une seconde exécution prolonge les mesures manquantes.</translation>
    </message>
    <message>
        <source>A generation is running and keeps its server - the addresses can be changed when it is done.</source>
        <translation>Une génération est en cours et garde son serveur - les adresses peuvent être modifiées quand elle est terminée.</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>serveur midi-composer</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>serveur Orpheus</translation>
    </message>
    <message>
        <source>Nobody (anonymous runs)</source>
        <translation>Personne (exécutions anonymes)</translation>
    </message>
    <message>
        <source>%1 (no usable Hugging Face token)</source>
        <translation>%1 (aucun token Hugging Face utilisable)</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC.</translation>
    </message>
    <message>
        <source>The graphics card is looked for when this page is shown.</source>
        <translation>La carte graphique est recherchée à l&apos;affichage de cette page.</translation>
    </message>
    <message>
        <source>Models on this PC run on the graphics card: %1.</source>
        <translation>Les modèles de ce PC s&apos;exécutent sur la carte graphique&#xa0;: %1.</translation>
    </message>
    <message>
        <source>Graphics card ready (%1). Models on this PC run on the processor.</source>
        <translation>Carte graphique prête (%1). Les modèles de ce PC s&apos;exécutent sur le processeur.</translation>
    </message>
    <message>
        <source>Models on this PC run on the processor. %1</source>
        <translation>Les modèles de ce PC s&apos;exécutent sur le processeur. %1</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1 is not installed yet - &quot;Models...&quot; downloads it.</source>
        <translation>Runtime&#xa0;: ONNX Runtime %1 n&apos;est pas encore installé - «&#xa0;Modèles...&#xa0;» le télécharge.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime&#xa0;: ONNX Runtime %1, sur le processeur.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime&#xa0;: ONNX Runtime %1, sur le processeur et la carte graphique.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Redémarrez l&apos;éditeur pour l&apos;utiliser.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - &quot;Models...&quot; downloads it again.</source>
        <translation>Le runtime dans %1 n&apos;a pas réussi sa vérification (%2) - «&#xa0;Modèles...&#xa0;» le télécharge de nouveau.</translation>
    </message>
    <message>
        <source>The token entered for the provider &quot;Hugging Face&quot; on that page can be used as well. It goes to a Space only after you choose it here.</source>
        <translation>Le token saisi pour le fournisseur « Hugging Face » sur cette page peut aussi être utilisé. Il n&apos;est envoyé à un Space qu&apos;après que vous l&apos;avez choisi ici.</translation>
    </message>
</context>
<context>
    <name>MidiPilotAuth</name>
    <message>
        <source>Using ChatGPT plan - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Abonnement ChatGPT utilisé - &lt;a href=&quot;%1&quot;&gt;Gérer l&apos;utilisation&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan limit reached - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Limite de l&apos;abonnement ChatGPT atteinte - &lt;a href=&quot;%1&quot;&gt;Gérer l&apos;utilisation&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT sign-in needed - &lt;a href=&quot;%1&quot;&gt;Sign in&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Connexion à ChatGPT requise - &lt;a href=&quot;%1&quot;&gt;Se connecter&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan not available - &lt;a href=&quot;%1&quot;&gt;Settings&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>Abonnement ChatGPT indisponible - &lt;a href=&quot;%1&quot;&gt;Paramètres&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Using API key</source>
        <translation>Clé d&apos;API utilisée</translation>
    </message>
    <message>
        <source>Local endpoint</source>
        <translation>Point de terminaison local</translation>
    </message>
    <message>
        <source>Your ChatGPT plan&apos;s usage for MidiEditor AI is used up for now.</source>
        <translation>L&apos;utilisation de votre abonnement ChatGPT pour MidiEditor AI est épuisée pour le moment.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin.</source>
        <translation>Ce compte ou espace de travail ChatGPT ne peut pas utiliser son abonnement dans MidiEditor AI. Vérifiez votre abonnement ou demandez à l&apos;administrateur de votre espace de travail.</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again to keep using your plan.</source>
        <translation>Votre connexion à ChatGPT a expiré. Reconnectez-vous pour continuer à utiliser votre abonnement.</translation>
    </message>
    <message>
        <source>MidiPilot now uses your OpenAI API key - requests are billed to your API account. This applies from your next request; nothing was resent.</source>
        <translation>MidiPilot utilise désormais votre clé d&apos;API OpenAI - les requêtes sont facturées sur votre compte API. Cela s&apos;applique à partir de votre prochaine requête&#xa0;; rien n&apos;a été renvoyé.</translation>
    </message>
</context>
<context>
    <name>MidiPilotWidget</name>
    <message>
        <source>The running request was stopped because you signed out of ChatGPT.</source>
        <translation>La requête en cours a été arrêtée parce que vous vous êtes déconnecté de ChatGPT.</translation>
    </message>
    <message>
        <source>Simple: single-shot edits
Agent: multi-step autonomous editing
Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you listen to the variants and keep one</source>
        <translation>Simple&#xa0;: modifications en une seule fois
Agent&#xa0;: édition autonome en plusieurs étapes
Creator&#xa0;: décrivez des mesures - le modèle MIDI de l&apos;onglet MidiCreator les écrit, vous écoutez les variantes et en gardez une</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>Abonnement ChatGPT</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>Clé d&apos;API</translation>
    </message>
    <message>
        <source>How MidiPilot pays for OpenAI requests: your ChatGPT plan (sign in with ChatGPT in Settings) or your OpenAI API key.
Applies to your next request.</source>
        <translation>Comment MidiPilot règle les requêtes OpenAI&#xa0;: votre abonnement ChatGPT (connectez-vous avec ChatGPT dans les paramètres) ou votre clé d&apos;API OpenAI.
S&apos;applique à votre prochaine requête.</translation>
    </message>
    <message>
        <source>The ChatGPT plan is not available on this system.</source>
        <translation>L&apos;abonnement ChatGPT n&apos;est pas disponible sur ce système.</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>Actualiser la liste des modèles depuis le fournisseur</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>Profils de prompt…</translation>
    </message>
    <message>
        <source>Save connection as provider profile…</source>
        <translation>Enregistrer la connexion comme profil de fournisseur…</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>Une connexion ChatGPT ne peut pas être enregistrée comme profil de fournisseur.</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>Enregistrer le profil de fournisseur</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model):</source>
        <translation>Nom de ce point de terminaison (fournisseur, URL de base, clé d&apos;API et modèle)&#xa0;:</translation>
    </message>
    <message>
        <source>A provider profile named &quot;%1&quot; already exists. Overwrite it?</source>
        <translation>Un profil de fournisseur nommé «&#xa0;%1&#xa0;» existe déjà. L&apos;écraser&#xa0;?</translation>
    </message>
    <message>
        <source>Could not store the provider profile.</source>
        <translation>Impossible d&apos;enregistrer le profil de fournisseur.</translation>
    </message>
    <message>
        <source>Provider profile saved: %1</source>
        <translation>Profil de fournisseur enregistré&#xa0;: %1</translation>
    </message>
    <message>
        <source>Retry tool support for this model</source>
        <translation>Réessayer la prise en charge des outils pour ce modèle</translation>
    </message>
    <message>
        <source>Tool support flag cleared</source>
        <translation>Indicateur de prise en charge des outils effacé</translation>
    </message>
    <message>
        <source>Tool support will be retried for %1</source>
        <translation>La prise en charge des outils sera réessayée pour %1</translation>
    </message>
    <message>
        <source>ChatGPT plan not available on this system</source>
        <translation>Abonnement ChatGPT indisponible sur ce système</translation>
    </message>
    <message>
        <source>The ChatGPT plan can&apos;t be used on this system.
Switch the OpenAI entry to &quot;API key&quot;, or pick another provider.</source>
        <translation>L&apos;abonnement ChatGPT ne peut pas être utilisé sur ce système.
Passez l&apos;entrée OpenAI sur «&#xa0;Clé d&apos;API&#xa0;», ou choisissez un autre fournisseur.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings</source>
        <translation>Connectez-vous avec ChatGPT dans les paramètres</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings to use your ChatGPT plan.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Connectez-vous avec ChatGPT dans les paramètres pour utiliser votre abonnement ChatGPT.
MidiPilot peut analyser, transformer et générer des événements MIDI.</translation>
    </message>
    <message>
        <source>Grant plan access in Settings</source>
        <translation>Accorder l&apos;accès à l&apos;abonnement dans les paramètres</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in doesn&apos;t allow plan usage yet.
Open Settings and choose Grant access on the account card.</source>
        <translation>Votre connexion à ChatGPT n&apos;autorise pas encore l&apos;utilisation de l&apos;abonnement.
Ouvrez les paramètres et choisissez Accorder l&apos;accès sur la carte du compte.</translation>
    </message>
    <message>
        <source>ChatGPT plan not available for this account</source>
        <translation>Abonnement ChatGPT indisponible pour ce compte</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.
Switch the OpenAI entry to &quot;API key&quot;, or sign in with another account.</source>
        <translation>Ce compte ou espace de travail ChatGPT ne peut pas utiliser son abonnement dans MidiEditor AI.
Passez l&apos;entrée OpenAI sur «&#xa0;Clé d&apos;API&#xa0;», ou connectez-vous avec un autre compte.</translation>
    </message>
    <message>
        <source>Load your plan&apos;s models</source>
        <translation>Charger les modèles de votre abonnement</translation>
    </message>
    <message>
        <source>Click the refresh button next to the model list to load the models of your ChatGPT plan, then pick one.</source>
        <translation>Cliquez sur le bouton d&apos;actualisation à côté de la liste des modèles pour charger les modèles de votre abonnement ChatGPT, puis choisissez-en un.</translation>
    </message>
    <message>
        <source>Enter your API key in Settings to get started.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>Saisissez votre clé d&apos;API dans les paramètres pour commencer.
MidiPilot peut analyser, transformer et générer des événements MIDI.</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.</source>
        <translation>Le streaming en direct a échoué pour ce modèle en mode simple comme en mode agent pendant cette session. Ouvrez les paramètres de MidiPilot et cliquez sur Forcer le streaming pour réessayer.</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>Le streaming en direct a échoué en mode simple pendant cette session. Le mode agent fonctionne toujours en streaming. Ouvrez les paramètres de MidiPilot et cliquez sur Forcer le streaming pour réessayer.</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>Le streaming en direct a échoué en mode agent pendant cette session. Le mode simple fonctionne toujours en streaming. Ouvrez les paramètres de MidiPilot et cliquez sur Forcer le streaming pour réessayer.</translation>
    </message>
    <message>
        <source>(click ↻ to load installed models)</source>
        <translation>(cliquez sur ↻ pour charger les modèles installés)</translation>
    </message>
    <message>
        <source>(click ↻ to load your plan&apos;s models)</source>
        <translation>(cliquez sur ↻ pour charger les modèles de votre abonnement)</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>(connectez-vous pour charger les modèles de votre abonnement)</translation>
    </message>
    <message>
        <source>(click ↻ to load this endpoint&apos;s models)</source>
        <translation>(cliquez sur ↻ pour charger les modèles de ce point de terminaison)</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings first.</source>
        <translation>Connectez-vous d&apos;abord avec ChatGPT dans les paramètres.</translation>
    </message>
    <message>
        <source>Fetching your plan&apos;s models…</source>
        <translation>Récupération des modèles de votre abonnement…</translation>
    </message>
    <message>
        <source>Set the endpoint&apos;s base URL in MidiPilot Settings first.</source>
        <translation>Définissez d&apos;abord l&apos;URL de base du point de terminaison dans les paramètres de MidiPilot.</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>Récupération des modèles depuis %1…</translation>
    </message>
    <message>
        <source>Model refresh failed: %1</source>
        <translation>Échec de l&apos;actualisation des modèles&#xa0;: %1</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>Arrêté</translation>
    </message>
    <message>
        <source>MidiPilot request was stopped.</source>
        <translation>La requête MidiPilot a été arrêtée.</translation>
    </message>
    <message>
        <source>Show Mode: MidiPilot is locked. Ask the presenter to pass you the hat to drive the AI.</source>
        <translation>Mode présentation&#xa0;: MidiPilot est verrouillé. Demandez au présentateur de vous transmettre le droit d&apos;édition pour piloter l&apos;IA.</translation>
    </message>
    <message>
        <source>Stopped the running request — click New Chat again to clear</source>
        <translation>Requête en cours arrêtée — cliquez de nouveau sur Nouveau chat pour effacer</translation>
    </message>
    <message>
        <source>Attach files</source>
        <translation>Joindre des fichiers</translation>
    </message>
    <message>
        <source>Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)</source>
        <translation>Images, PDF et texte (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Retirer</translation>
    </message>
    <message>
        <source>Rough estimate for the attachments. In Agent mode the whole conversation, attachments included, is sent again with every step.</source>
        <translation>Estimation approximative pour les pièces jointes. En mode agent, toute la conversation, pièces jointes comprises, est renvoyée à chaque étape.</translation>
    </message>
    <message>
        <source>MidiPilot request failed: %1</source>
        <translation>Échec de la requête MidiPilot&#xa0;: %1</translation>
    </message>
    <message>
        <source>Connection change applies to your next request.</source>
        <translation>Le changement de connexion s&apos;applique à votre prochaine requête.</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your ChatGPT plan</source>
        <translation>OpenAI&#xa0;: votre prochaine requête utilise votre abonnement ChatGPT</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your API key</source>
        <translation>OpenAI&#xa0;: votre prochaine requête utilise votre clé d&apos;API</translation>
    </message>
    <message>
        <source>Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT&apos;s own settings page (Manage usage).</source>
        <translation>Les requêtes utilisent votre abonnement ChatGPT. OpenAI n&apos;affiche l&apos;utilisation de l&apos;abonnement que sur la page de paramètres propre à ChatGPT (Gérer l&apos;utilisation).</translation>
    </message>
    <message>
        <source>The usage your ChatGPT plan allows MidiEditor AI is used up for now. MidiPilot does not switch to your API key on its own.</source>
        <translation>L&apos;utilisation que votre abonnement ChatGPT autorise pour MidiEditor AI est épuisée pour le moment. MidiPilot ne bascule pas de lui-même vers votre clé d&apos;API.</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings &gt; MidiPilot AI to use your plan.</source>
        <translation>Connectez-vous avec ChatGPT dans Paramètres &gt; MidiPilot AI pour utiliser votre abonnement.</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.</source>
        <translation>Ce compte ou espace de travail ChatGPT ne peut pas utiliser son abonnement dans MidiEditor AI.</translation>
    </message>
    <message>
        <source>Requests are billed to the account of the API key set in Settings.</source>
        <translation>Les requêtes sont facturées sur le compte de la clé d&apos;API définie dans les paramètres.</translation>
    </message>
    <message>
        <source>Requests go to a server that needs no API key.</source>
        <translation>Les requêtes vont vers un serveur qui n&apos;a pas besoin de clé d&apos;API.</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>Gérer l&apos;utilisation</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>Se reconnecter</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>Utiliser plutôt une clé d&apos;API</translation>
    </message>
    <message>
        <source>Switch MidiPilot to your OpenAI API key for your next request. Those requests are billed to your API account.</source>
        <translation>Basculer MidiPilot sur votre clé d&apos;API OpenAI pour votre prochaine requête. Ces requêtes sont facturées sur votre compte API.</translation>
    </message>
    <message>
        <source>Add an API key...</source>
        <translation>Ajouter une clé d&apos;API...</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>Réessayer avec l&apos;abonnement</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan again from your next request.</source>
        <translation>Utiliser de nouveau votre abonnement ChatGPT dès votre prochaine requête.</translation>
    </message>
    <message>
        <source>MidiPilot will try your ChatGPT plan again with your next request.</source>
        <translation>MidiPilot réessaiera votre abonnement ChatGPT avec votre prochaine requête.</translation>
    </message>
    <message>
        <source>Wait for the current request to finish, then switch.</source>
        <translation>Attendez la fin de la requête en cours, puis basculez.</translation>
    </message>
    <message>
        <source>Using your OpenAI API key</source>
        <translation>Utilisation de votre clé d&apos;API OpenAI</translation>
    </message>
    <message>
        <source>Saved endpoint &quot;%1&quot; (provider, base URL, API key and model).
Pick another entry to switch the connection in one step.</source>
        <translation>Point de terminaison «&#xa0;%1&#xa0;» enregistré (fournisseur, URL de base, clé d&apos;API et modèle).
Choisissez une autre entrée pour changer de connexion en une seule étape.</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider
profile appears as its own entry.</source>
        <translation>Où vont les requêtes. Sous le séparateur, chaque profil de fournisseur
enregistré apparaît comme sa propre entrée.</translation>
    </message>
    <message>
        <source>Provider profile: %1 - this endpoint needs an API key</source>
        <translation>Profil de fournisseur&#xa0;: %1 - ce point de terminaison a besoin d&apos;une clé d&apos;API</translation>
    </message>
    <message>
        <source>Provider profile: %1</source>
        <translation>Profil de fournisseur&#xa0;: %1</translation>
    </message>
    <message>
        <source>Agent finished without making any MIDI changes — nothing to review.</source>
        <translation>L&apos;agent a terminé sans apporter de modification MIDI — rien à vérifier.</translation>
    </message>
    <message>
        <source>Some attachments could not be saved with the conversation</source>
        <translation>Certaines pièces jointes n&apos;ont pas pu être enregistrées avec la conversation</translation>
    </message>
    <message>
        <source>Conversation history</source>
        <translation>Historique des conversations</translation>
    </message>
    <message>
        <source>Search…</source>
        <translation>Rechercher…</translation>
    </message>
    <message>
        <source>No saved conversations</source>
        <translation>Aucune conversation enregistrée</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <source>Delete conversation</source>
        <translation>Supprimer la conversation</translation>
    </message>
    <message>
        <source>Clear all history</source>
        <translation>Effacer tout l&apos;historique</translation>
    </message>
    <message>
        <source>Clear History</source>
        <translation>Effacer l&apos;historique</translation>
    </message>
    <message>
        <source>Delete all saved conversations?</source>
        <translation>Supprimer toutes les conversations enregistrées&#xa0;?</translation>
    </message>
    <message>
        <source>This cannot be undone.</source>
        <translation>Cette action est irréversible.</translation>
    </message>
    <message>
        <source>Stopped the running request — open the conversation again to load it</source>
        <translation>Requête en cours arrêtée — rouvrez la conversation pour la charger</translation>
    </message>
    <message>
        <source>This file&apos;s preset names another provider - keeping your ChatGPT plan.</source>
        <translation>Le préréglage de ce fichier désigne un autre fournisseur - votre abonnement ChatGPT est conservé.</translation>
    </message>
    <message>
        <source>📋 Provider profile &quot;%1&quot; applied from this file&apos;s preset.</source>
        <translation>📋 Profil de fournisseur «&#xa0;%1&#xa0;» appliqué depuis le préréglage de ce fichier.</translation>
    </message>
    <message>
        <source>📋 This file&apos;s preset asks for provider profile &quot;%1&quot;, which does not exist here - using the preset&apos;s provider and model instead.</source>
        <translation>📋 Le préréglage de ce fichier demande le profil de fournisseur «&#xa0;%1&#xa0;», qui n&apos;existe pas ici - le fournisseur et le modèle du préréglage sont utilisés à la place.</translation>
    </message>
    <message>
        <source>Pass either bpm or microsecondsPerQuarter, not both.</source>
        <translation>Indiquez soit bpm, soit microsecondsPerQuarter, pas les deux.</translation>
    </message>
    <message>
        <source>Invalid microsecondsPerQuarter (must be an integer 60060-16777215; 500000 = 120 BPM).</source>
        <translation>microsecondsPerQuarter non valide (doit être un entier 60060-16777215&#xa0;; 500000 = 120 BPM).</translation>
    </message>
    <message>
        <source>Invalid BPM value (must be 3.58-999).</source>
        <translation>Valeur de BPM non valide (doit être 3.58-999).</translation>
    </message>
    <message>
        <source>A tempo below 3.58 BPM cannot be stored in a MIDI file.</source>
        <translation>Un tempo inférieur à 3.58 BPM ne peut pas être enregistré dans un fichier MIDI.</translation>
    </message>
    <message>
        <source>Give the tempo as bpm or as microsecondsPerQuarter.</source>
        <translation>Indiquez le tempo en bpm ou en microsecondsPerQuarter.</translation>
    </message>
    <message>
        <source>No events found in the specified range.</source>
        <translation>Aucun événement trouvé dans la plage indiquée.</translation>
    </message>
    <message>
        <source>No events of the requested types found in the specified range.</source>
        <translation>Aucun événement des types demandés trouvé dans la plage indiquée.</translation>
    </message>
    <message numerus="yes">
        <source>Models updated (%n entry(ies))</source>
        <translation>
            <numerusform>Modèles mis à jour (%n entrée)</numerusform>
            <numerusform>Modèles mis à jour (%n entrées)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The selected model does not support tool calling and cannot be used in Agent mode.

Pick a different model in Settings → AI (look for tool/function-calling support), or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below - the check is also repeated automatically after %n day(s).</source>
        <translation>
            <numerusform>⚠ Le modèle sélectionné ne prend pas en charge l&apos;appel d&apos;outils et ne peut pas être utilisé en mode agent.

Choisissez un autre modèle dans Paramètres → IA (cherchez la prise en charge des outils/appels de fonctions), ou passez ce chat en mode simple.

Si vous pensez que ce modèle peut appeler des outils, choisissez «&#xa0;Réessayer la prise en charge des outils pour ce modèle&#xa0;» dans le menu ⚙ ci-dessous - la vérification est aussi répétée automatiquement après %n jour.</numerusform>
            <numerusform>⚠ Le modèle sélectionné ne prend pas en charge l&apos;appel d&apos;outils et ne peut pas être utilisé en mode agent.

Choisissez un autre modèle dans Paramètres → IA (cherchez la prise en charge des outils/appels de fonctions), ou passez ce chat en mode simple.

Si vous pensez que ce modèle peut appeler des outils, choisissez «&#xa0;Réessayer la prise en charge des outils pour ce modèle&#xa0;» dans le menu ⚙ ci-dessous - la vérification est aussi répétée automatiquement après %n jours.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n msg(s)</source>
        <translation>
            <numerusform>%n msg</numerusform>
            <numerusform>%n msg</numerusform>
        </translation>
    </message>
    <message>
        <source>Today</source>
        <translation>Aujourd&apos;hui</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>Hier</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1 (Simple+Agent)</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1 (Simple)</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1 (Agent)</translation>
    </message>
    <message>
        <source>No file loaded</source>
        <translation>Aucun fichier chargé</translation>
    </message>
    <message>
        <source>Welcome to MidiPilot</source>
        <translation>Bienvenue dans MidiPilot</translation>
    </message>
    <message>
        <source>Open Settings</source>
        <translation>Ouvrir les paramètres</translation>
    </message>
    <message>
        <source>New Chat — clear current conversation</source>
        <translation>Nouveau chat — effacer la conversation en cours</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Simple</translation>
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
        <translation>Envoyer</translation>
    </message>
    <message>
        <source>Stop Agent</source>
        <translation>Arrêter l&apos;agent</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>Prêt</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Paramètres</translation>
    </message>
    <message>
        <source>Save AI Preset</source>
        <translation>Enregistrer le préréglage IA</translation>
    </message>
    <message>
        <source>No file is currently open.</source>
        <translation>Aucun fichier n&apos;est ouvert actuellement.</translation>
    </message>
    <message>
        <source>%1 - waiting for your answer</source>
        <comment>agent step</comment>
        <translation>%1 - en attente de votre réponse</translation>
    </message>
    <message>
        <source>%1 - retrying</source>
        <comment>agent step</comment>
        <translation>%1 - nouvelle tentative</translation>
    </message>
    <message>
        <source>%1 - failed</source>
        <comment>agent step</comment>
        <translation>%1 - échec</translation>
    </message>
    <message>
        <source>Agent Steps</source>
        <translation>Étapes de l&apos;agent</translation>
    </message>
    <message>
        <source>Steps (%1/%2)</source>
        <extracomment>header of the Agent Steps pane: %1 steps done of %2</extracomment>
        <translation>Étapes (%1/%2)</translation>
    </message>
    <message>
        <source>Agent self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Nouvel essai avec autocorrection de l&apos;agent %1/%2&#xa0;: %3</translation>
    </message>
    <message>
        <source>Retrying (%1/%2)...</source>
        <translation>Nouvelle tentative (%1/%2)...</translation>
    </message>
    <message>
        <source>Ask MidiPilot... (Enter to send, Shift+Enter for newline)</source>
        <translation>Demander à MidiPilot... (Entrée pour envoyer, Maj+Entrée pour un saut de ligne)</translation>
    </message>
    <message>
        <source>Attach files - pictures, PDFs, text files and more
(you can also drop them on the panel or paste a screenshot)</source>
        <translation>Joindre des fichiers - images, PDF, fichiers texte et plus
(vous pouvez aussi les déposer sur le panneau ou coller une capture d&apos;écran)</translation>
    </message>
    <message>
        <source>Token usage: last request | session total
Scissors icon (✂) = output token limit active</source>
        <translation>Utilisation de tokens&#xa0;: dernière requête | total de la session
Icône ciseaux (✂) = limite de tokens de sortie active</translation>
    </message>
    <message>
        <source>Counting notes...</source>
        <translation>Comptage des notes...</translation>
    </message>
    <message>
        <source>Analyzing chord progressions...</source>
        <translation>Analyse des progressions d&apos;accords...</translation>
    </message>
    <message>
        <source>Tuning virtual instruments...</source>
        <translation>Accordage des instruments virtuels...</translation>
    </message>
    <message>
        <source>Checking harmony...</source>
        <translation>Vérification de l&apos;harmonie...</translation>
    </message>
    <message>
        <source>Crunching MIDI data...</source>
        <translation>Concassage des données MIDI...</translation>
    </message>
    <message>
        <source>Polishing melodies...</source>
        <translation>Polissage des mélodies...</translation>
    </message>
    <message>
        <source>Transposing stuff...</source>
        <translation>Transposition de trucs...</translation>
    </message>
    <message>
        <source>Quantizing to the grid...</source>
        <translation>Quantification sur la grille...</translation>
    </message>
    <message>
        <source>Calculating optimal velocity...</source>
        <translation>Calcul de la vélocité optimale...</translation>
    </message>
    <message>
        <source>Arranging voices...</source>
        <translation>Répartition des voix...</translation>
    </message>
    <message>
        <source>Warming up the synths...</source>
        <translation>Mise en chauffe des synthés...</translation>
    </message>
    <message>
        <source>Double-checking the time signature...</source>
        <translation>Double vérification de la signature rythmique...</translation>
    </message>
    <message>
        <source>Choosing the perfect octave...</source>
        <translation>Choix de l&apos;octave parfaite...</translation>
    </message>
    <message>
        <source>Resolving dissonances...</source>
        <translation>Résolution des dissonances...</translation>
    </message>
    <message>
        <source>Fine-tuning dynamics...</source>
        <translation>Réglage fin des nuances...</translation>
    </message>
    <message>
        <source>Mixing channels...</source>
        <translation>Mixage des canaux...</translation>
    </message>
    <message>
        <source>Balancing frequencies...</source>
        <translation>Équilibrage des fréquences...</translation>
    </message>
    <message>
        <source>Aligning staccatos...</source>
        <translation>Alignement des staccatos...</translation>
    </message>
    <message>
        <source>Calibrating the sustain pedal...</source>
        <translation>Étalonnage de la pédale de sustain...</translation>
    </message>
    <message>
        <source>Stacking harmonics...</source>
        <translation>Empilement d&apos;harmoniques...</translation>
    </message>
    <message>
        <source>Adding musical rizz...</source>
        <translation>Ajout d&apos;un soupçon de swag musical...</translation>
    </message>
    <message>
        <source>Making it slap...</source>
        <translation>On fait claquer ça...</translation>
    </message>
    <message>
        <source>Adding groove...</source>
        <translation>Ajout de groove...</translation>
    </message>
    <message>
        <source>Vibing with the tempo...</source>
        <translation>On se met au diapason du tempo...</translation>
    </message>
    <message>
        <source>Generating fresh bars...</source>
        <translation>Génération de mesures toutes fraîches...</translation>
    </message>
    <message>
        <source>Dropping the beat...</source>
        <translation>On lâche le beat...</translation>
    </message>
    <message>
        <source>Cooking up a masterpiece...</source>
        <translation>Mijotage d&apos;un chef-d&apos;œuvre...</translation>
    </message>
    <message>
        <source>Sprinkling reverb...</source>
        <translation>Saupoudrage de réverbération...</translation>
    </message>
    <message>
        <source>Rolling out the red carpet for notes...</source>
        <translation>Déroulement du tapis rouge pour les notes...</translation>
    </message>
    <message>
        <source>Turning it up to eleven...</source>
        <translation>Volume poussé à onze...</translation>
    </message>
    <message>
        <source>Making the bass go brrrr...</source>
        <translation>On fait ronronner la basse...</translation>
    </message>
    <message>
        <source>Yeeting bad notes...</source>
        <translation>Éjection des fausses notes...</translation>
    </message>
    <message>
        <source>Adding extra sauce...</source>
        <translation>Ajout d&apos;une louche de sauce en plus...</translation>
    </message>
    <message>
        <source>Putting the lit in polyphonic literature...</source>
        <translation>Un peu de polyphonie, beaucoup de style...</translation>
    </message>
    <message>
        <source>Achieving maximum bop...</source>
        <translation>Atteinte du groove maximal...</translation>
    </message>
    <message>
        <source>Composing like it&apos;s 1791...</source>
        <translation>Composition comme en 1791...</translation>
    </message>
    <message>
        <source>Channeling inner Mozart...</source>
        <translation>Appel au Mozart intérieur...</translation>
    </message>
    <message>
        <source>Consulting the music theory gods...</source>
        <translation>Consultation des dieux de la théorie musicale...</translation>
    </message>
    <message>
        <source>Summoning the ghost of Beethoven...</source>
        <translation>Invocation du fantôme de Beethoven...</translation>
    </message>
    <message>
        <source>Asking Bach for permission...</source>
        <translation>Demande de permission à Bach...</translation>
    </message>
    <message>
        <source>Borrowing Chopin&apos;s left hand...</source>
        <translation>Emprunt de la main gauche de Chopin...</translation>
    </message>
    <message>
        <source>Debussy would be proud...</source>
        <translation>Debussy serait fier...</translation>
    </message>
    <message>
        <source>Vivaldi called, he wants his tempo back...</source>
        <translation>Vivaldi a appelé, il veut récupérer son tempo...</translation>
    </message>
    <message>
        <source>Defragmenting the MIDI bus...</source>
        <translation>Défragmentation du bus MIDI...</translation>
    </message>
    <message>
        <source>Reticulating musical splines...</source>
        <translation>Réticulation des splines musicales...</translation>
    </message>
    <message>
        <source>Converting feelings to hex...</source>
        <translation>Conversion des sentiments en hexadécimal...</translation>
    </message>
    <message>
        <source>Compiling emotions into bytecode...</source>
        <translation>Compilation des émotions en bytecode...</translation>
    </message>
    <message>
        <source>Running notes through the algorithm...</source>
        <translation>Passage des notes dans l&apos;algorithme...</translation>
    </message>
    <message>
        <source>Optimizing semibreve throughput...</source>
        <translation>Optimisation du débit de rondes...</translation>
    </message>
    <message>
        <source>Garbage-collecting unused rests...</source>
        <translation>Ramasse-miettes pour les silences inutilisés...</translation>
    </message>
    <message>
        <source>Allocating memory for vibes...</source>
        <translation>Allocation de mémoire pour l&apos;ambiance...</translation>
    </message>
    <message>
        <source>Teaching the AI to feel rhythm...</source>
        <translation>On apprend le rythme à l&apos;IA...</translation>
    </message>
    <message>
        <source>Bribing the metronome...</source>
        <translation>Corruption du métronome...</translation>
    </message>
    <message>
        <source>Negotiating with middle C...</source>
        <translation>Négociation avec le do central...</translation>
    </message>
    <message>
        <source>Convincing the sharps to be natural...</source>
        <translation>On persuade les dièses de redevenir naturels...</translation>
    </message>
    <message>
        <source>Apologizing to the neighbors...</source>
        <translation>Excuses aux voisins...</translation>
    </message>
    <message>
        <source>Hiding the wrong notes...</source>
        <translation>On cache les fausses notes...</translation>
    </message>
    <message>
        <source>Pretending to know music theory...</source>
        <translation>On fait semblant de connaître la théorie musicale...</translation>
    </message>
    <message>
        <source>Googling what a fermata is...</source>
        <translation>On cherche sur Google ce qu&apos;est un point d&apos;orgue...</translation>
    </message>
    <message>
        <source>Telling the rests to be patient...</source>
        <translation>On demande aux silences d&apos;être patients...</translation>
    </message>
    <message>
        <source>Feeding the MIDI hamster...</source>
        <translation>Nourrissage du hamster MIDI...</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode — constrains output to game rules
(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)</source>
        <translation>Activer le mode Performance de barde FFXIV — limite la sortie aux règles du jeu
(plage C3-C6, monophonique, 8 pistes max., noms d&apos;instruments FFXIV)</translation>
    </message>
    <message>
        <source>off</source>
        <comment>reasoning effort, short</comment>
        <translation>désact.</translation>
    </message>
    <message>
        <source>low</source>
        <comment>reasoning effort, short</comment>
        <translation>faible</translation>
    </message>
    <message>
        <source>med</source>
        <comment>reasoning effort, short for medium</comment>
        <translation>moyen</translation>
    </message>
    <message>
        <source>high</source>
        <comment>reasoning effort, short</comment>
        <translation>élevé</translation>
    </message>
    <message>
        <source>xhigh</source>
        <comment>reasoning effort, short for extra high</comment>
        <translation>très élevé</translation>
    </message>
    <message>
        <source>max</source>
        <comment>reasoning effort, short for maximum</comment>
        <translation>max</translation>
    </message>
    <message>
        <source>MidiPilot Settings...</source>
        <translation>Paramètres de MidiPilot...</translation>
    </message>
    <message>
        <source>Save AI preset for this file...</source>
        <translation>Enregistrer un préréglage IA pour ce fichier...</translation>
    </message>
    <message>
        <source>Not configured</source>
        <translation>Non configuré</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Piste %1</translation>
    </message>
    <message>
        <source>Ch %1</source>
        <comment>channel, short</comment>
        <translation>Can %1</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>Mesure %1</translation>
    </message>
    <message numerus="yes">
        <source>%n selected</source>
        <extracomment>number of selected events</extracomment>
        <translation>
            <numerusform>%n sélectionné</numerusform>
            <numerusform>%n sélectionnés</numerusform>
        </translation>
    </message>
    <message>
        <source>New Chat</source>
        <translation>Nouveau chat</translation>
    </message>
    <message>
        <source>Start a new conversation?</source>
        <translation>Démarrer une nouvelle conversation&#xa0;?</translation>
    </message>
    <message>
        <source>This will clear the current chat history and token counters.</source>
        <translation>Cela effacera l&apos;historique du chat actuel et les compteurs de tokens.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is too large to attach.</source>
        <translation>«&#xa0;%1&#xa0;» est trop volumineux pour être joint.</translation>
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
        <translation>Traitement en cours...</translation>
    </message>
    <message>
        <source>Agent running...</source>
        <translation>Agent en cours...</translation>
    </message>
    <message>
        <source>Model does not support tools</source>
        <translation>Le modèle ne prend pas en charge les outils</translation>
    </message>
    <message>
        <source>Not during a live session</source>
        <translation>Pas pendant une session en direct</translation>
    </message>
    <message>
        <source>Note: Sending %1 surrounding events (~%2 tokens). Consider reducing the context range in Settings if responses are slow.</source>
        <translation>Note&#xa0;: envoi de %1 événements environnants (~%2 tokens). Envisagez de réduire la plage de contexte dans les paramètres si les réponses sont lentes.</translation>
    </message>
    <message>
        <source>Actions applied.</source>
        <translation>Actions appliquées.</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Erreur&#xa0;: %1</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Terminé.</translation>
    </message>
    <message>
        <source>Response was truncated (output too large for Simple mode). Switch to **Agent** mode for complex compositions — it handles multi-step work like creating 8-track FFXIV songs.</source>
        <translation>La réponse a été tronquée (sortie trop volumineuse pour le mode simple). Passez en mode **Agent** pour les compositions complexes — il gère les tâches en plusieurs étapes comme la création de morceaux FFXIV à 8 pistes.</translation>
    </message>
    <message>
        <source>Composing actions…</source>
        <translation>Composition des actions…</translation>
    </message>
    <message>
        <source>Self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>Nouvel essai avec autocorrection %1/%2&#xa0;: %3</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1 (après %n nouvelle tentative)</numerusform>
            <numerusform>%1 (après %n nouvelles tentatives)</numerusform>
        </translation>
    </message>
    <message>
        <source>Switched to &apos;%1&apos; — the agent now reads and edits that tab. The view stays here; from now on its edits (and their undo steps) are in &apos;%1&apos;.</source>
        <extracomment>%1 = the title of the tab (twice)</extracomment>
        <translation>Passage à «&#xa0;%1&#xa0;» — l&apos;agent lit et modifie désormais cet onglet. La vue reste ici&#xa0;; à partir de maintenant, ses modifications (et leurs étapes d&apos;annulation) se trouvent dans «&#xa0;%1&#xa0;».</translation>
    </message>
    <message>
        <source>(closed document)</source>
        <translation>(document fermé)</translation>
    </message>
    <message>
        <source>Agent step %1: %2...</source>
        <translation>Étape de l&apos;agent %1&#xa0;: %2...</translation>
    </message>
    <message>
        <source>Step %1: %2</source>
        <translation>Étape %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>waiting for your answer</source>
        <comment>agent step</comment>
        <translation>en attente de votre réponse</translation>
    </message>
    <message>
        <source>OK</source>
        <comment>agent step</comment>
        <translation>OK</translation>
    </message>
    <message>
        <source>retrying</source>
        <comment>agent step</comment>
        <translation>nouvelle tentative</translation>
    </message>
    <message>
        <source>failed</source>
        <comment>agent step</comment>
        <translation>échec</translation>
    </message>
    <message>
        <source>tool</source>
        <comment>a tool call without a name</comment>
        <translation>outil</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3 - retrying with corrected instructions.</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Étape %1 (%2)&#xa0;: %3 - nouvelle tentative avec des instructions corrigées.</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>Étape %1 (%2)&#xa0;: %3</translation>
    </message>
    <message>
        <source>Saved %1 — the file was overwritten, as you chose for this tab.</source>
        <translation>Enregistré&#xa0;: %1 — le fichier a été écrasé, comme vous l&apos;avez choisi pour cet onglet.</translation>
    </message>
    <message>
        <source>Saved %1 — the tab continues on this file, the previous file is unchanged.</source>
        <translation>Enregistré&#xa0;: %1 — l&apos;onglet continue sur ce fichier, le fichier précédent est inchangé.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>%1 = the path of the saved file</extracomment>
        <translation>Enregistré&#xa0;: %1</translation>
    </message>
    <message>
        <source>Thinking…</source>
        <translation>Réflexion…</translation>
    </message>
    <message numerus="yes">
        <source>This run worked on %n document(s): %1. Undo steps live in the document each edit was applied to - switch to that tab to undo its steps.</source>
        <extracomment>%1 = the list of tab titles</extracomment>
        <translation>
            <numerusform>Cette exécution a porté sur %n document&#xa0;: %1. Les étapes d&apos;annulation se trouvent dans le document auquel chaque modification a été appliquée - passez à cet onglet pour annuler ses étapes.</numerusform>
            <numerusform>Cette exécution a porté sur %n documents&#xa0;: %1. Les étapes d&apos;annulation se trouvent dans le document auquel chaque modification a été appliquée - passez à cet onglet pour annuler ses étapes.</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent error: %1</source>
        <translation>Erreur de l&apos;agent&#xa0;: %1</translation>
    </message>
    <message>
        <source>MidiPilot Agent</source>
        <translation>MidiPilot Agent</translation>
    </message>
    <message numerus="yes">
        <source>The agent has reached the step limit (%n step(s)).

The task may not be complete yet. Would you like to continue?</source>
        <translation>
            <numerusform>L&apos;agent a atteint la limite d&apos;étapes (%n étape).

La tâche n&apos;est peut-être pas encore terminée. Voulez-vous continuer&#xa0;?</numerusform>
            <numerusform>L&apos;agent a atteint la limite d&apos;étapes (%n étapes).

La tâche n&apos;est peut-être pas encore terminée. Voulez-vous continuer&#xa0;?</numerusform>
        </translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Continuer</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message numerus="yes">
        <source>Step limit reached (%n step(s)). Continuing...</source>
        <translation>
            <numerusform>Limite d&apos;étapes atteinte (%n étape). Poursuite...</numerusform>
            <numerusform>Limite d&apos;étapes atteinte (%n étapes). Poursuite...</numerusform>
        </translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <source>Select All</source>
        <translation>Tout sélectionner</translation>
    </message>
    <message>
        <source>Warning: Some events could not be applied.</source>
        <translation>Avertissement&#xa0;: certains événements n&apos;ont pas pu être appliqués.</translation>
    </message>
    <message>
        <source>Invalid track index or name for rename.</source>
        <translation>Index de piste ou nom non valide pour le renommage.</translation>
    </message>
    <message>
        <source>Invalid track index for channel assignment.</source>
        <translation>Index de piste non valide pour l&apos;affectation de canal.</translation>
    </message>
    <message>
        <source>Channel must be 0-15.</source>
        <translation>Le canal doit être compris entre 0 et 15.</translation>
    </message>
    <message>
        <source>Invalid track index for remove.</source>
        <translation>Index de piste non valide pour la suppression.</translation>
    </message>
    <message>
        <source>Invalid target track index.</source>
        <translation>Index de piste cible non valide.</translation>
    </message>
    <message>
        <source>No events found to move.</source>
        <translation>Aucun événement à déplacer.</translation>
    </message>
    <message>
        <source>Invalid numerator (must be 1-32).</source>
        <translation>Numérateur non valide (doit être entre 1 et 32).</translation>
    </message>
    <message>
        <source>Invalid denominator (must be 1, 2, 4, 8, 16, or 32).</source>
        <translation>Dénominateur non valide (doit valoir 1, 2, 4, 8, 16 ou 32).</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_edit.</source>
        <translation>Index de piste non valide pour select_and_edit.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_edit.</source>
        <translation>Plage de ticks non valide pour select_and_edit.</translation>
    </message>
    <message>
        <source>No events provided for select_and_edit.</source>
        <translation>Aucun événement fourni pour select_and_edit.</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_delete.</source>
        <translation>Index de piste non valide pour select_and_delete.</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_delete.</source>
        <translation>Plage de ticks non valide pour select_and_delete.</translation>
    </message>
    <message numerus="yes">
        <source>%n attachment(s) left the conversation, so the next message can be sent: %1. Attach them again for a model that reads them.</source>
        <extracomment>%1 = the file names</extracomment>
        <translation>
            <numerusform>%n pièce jointe a quitté la conversation pour que le message suivant puisse être envoyé&#xa0;: %1. Joignez-la de nouveau pour un modèle qui la lit.</numerusform>
            <numerusform>%n pièces jointes ont quitté la conversation pour que le message suivant puisse être envoyé&#xa0;: %1. Joignez-les de nouveau pour un modèle qui les lit.</numerusform>
        </translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(sans titre)</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step under a reloaded answer, %2 = the title of the tab it worked in</extracomment>
        <translation>%1 [dans %2]</translation>
    </message>
    <message>
        <source>Steps: %1</source>
        <translation>Étapes&#xa0;: %1</translation>
    </message>
    <message>
        <source>Loaded AI preset for this file.</source>
        <translation>Préréglage IA chargé pour ce fichier.</translation>
    </message>
    <message>
        <source>Save AI Preset — choose MIDI file</source>
        <translation>Enregistrer un préréglage IA — choisir un fichier MIDI</translation>
    </message>
    <message>
        <source>MIDI Files (*.mid *.midi *.kar);;All Files (*)</source>
        <translation>Fichiers MIDI (*.mid *.midi *.kar);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>Custom instructions for this file (optional):</source>
        <translation>Instructions personnalisées pour ce fichier (facultatif)&#xa0;:</translation>
    </message>
    <message>
        <source>Could not write preset file:
%1</source>
        <translation>Impossible d&apos;écrire le fichier de préréglage&#xa0;:
%1</translation>
    </message>
    <message>
        <source>AI preset saved for this file.</source>
        <translation>Préréglage IA enregistré pour ce fichier.</translation>
    </message>
    <message>
        <source>%1: Agent insert events - %2 (%3)</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events</extracomment>
        <translation>%1&#xa0;: insertion d&apos;événements par l&apos;agent - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events (%2)</source>
        <translation>%1&#xa0;: suppression d&apos;événements par l&apos;agent (%2)</translation>
    </message>
    <message>
        <source>%1: Agent create track - %2</source>
        <translation>%1&#xa0;: création de piste par l&apos;agent - %2</translation>
    </message>
    <message>
        <source>%1: Agent rename track %2 - %3</source>
        <translation>%1&#xa0;: renommage de la piste %2 par l&apos;agent - %3</translation>
    </message>
    <message>
        <source>%1: Agent set channel - Track %2 - Ch %3</source>
        <translation>%1&#xa0;: canal défini par l&apos;agent - Piste %2 - Can %3</translation>
    </message>
    <message>
        <source>%1: Agent remove track %2</source>
        <translation>%1&#xa0;: suppression de la piste %2 par l&apos;agent</translation>
    </message>
    <message>
        <source>%1: Agent move events - %2 (%3)</source>
        <translation>%1&#xa0;: déplacement d&apos;événements par l&apos;agent - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent set tempo - %2 BPM</source>
        <translation>%1&#xa0;: tempo défini par l&apos;agent - %2 BPM</translation>
    </message>
    <message>
        <source>%1: Agent set time sig - %2/%3</source>
        <translation>%1&#xa0;: signature rythmique définie par l&apos;agent - %2/%3</translation>
    </message>
    <message>
        <source>%1: Agent edit events - %2 (%3)</source>
        <translation>%1&#xa0;: modification d&apos;événements par l&apos;agent - %2 (%3)</translation>
    </message>
    <message>
        <source>%1: Agent delete events - %2</source>
        <translation>%1&#xa0;: suppression d&apos;événements par l&apos;agent - %2</translation>
    </message>
    <message>
        <source>image</source>
        <comment>an attached picture without a name</comment>
        <translation>image</translation>
    </message>
    <message>
        <source>Task: None</source>
        <translation>Tâche : aucune</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>Task: instructions you write once for a recurring job. Choose one, and from then on
a short request is enough - MidiPilot and connected MCP clients know the rest.
Applies from the next message.</source>
        <translation>Tâche : des instructions que vous écrivez une seule fois pour un travail récurrent. Choisissez-en
une, et une courte demande suffira ensuite - MidiPilot et les clients MCP connectés savent le reste.
S&apos;applique dès le message suivant.</translation>
    </message>
</context>
<context>
    <name>MidiSettingsWidget</name>
    <message>
        <source>Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data.</source>
        <translation>Choisissez les ports MIDI de votre machine auxquels MidiEditor se connecte pour lire et enregistrer des données MIDI.</translation>
    </message>
    <message>
        <source>Midi output: </source>
        <translation>Sortie MIDI&#xa0;: </translation>
    </message>
    <message>
        <source>Refresh port list</source>
        <translation>Actualiser la liste des ports</translation>
    </message>
    <message>
        <source>Midi input: </source>
        <translation>Entrée MIDI&#xa0;: </translation>
    </message>
    <message>
        <source>FluidSynth Settings</source>
        <translation>Paramètres FluidSynth</translation>
    </message>
    <message>
        <source>SoundFonts (top = highest priority):</source>
        <translation>SoundFonts (le haut = priorité maximale)&#xa0;:</translation>
    </message>
    <message>
        <source>Add...</source>
        <translation>Ajouter...</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>Retirer</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Monter</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Descendre</translation>
    </message>
    <message>
        <source>Download Default...</source>
        <translation>Télécharger la SoundFont par défaut...</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>Exporter l&apos;audio...</translation>
    </message>
    <message>
        <source>Driver:</source>
        <translation>Pilote&#xa0;:</translation>
    </message>
    <message>
        <source>Rate:</source>
        <translation>Fréquence&#xa0;:</translation>
    </message>
    <message>
        <source>Reverb Engine:</source>
        <translation>Moteur de réverbération&#xa0;:</translation>
    </message>
    <message>
        <source>FDN Reverb (Default)</source>
        <translation>Réverbération FDN (par défaut)</translation>
    </message>
    <message>
        <source>Freeverb (Pre-2.1.0)</source>
        <translation>Freeverb (avant 2.1.0)</translation>
    </message>
    <message>
        <source>LEXverb</source>
        <translation>LEXverb</translation>
    </message>
    <message>
        <source>Dattorro Reverb</source>
        <translation>Réverbération Dattorro</translation>
    </message>
    <message>
        <source>Gain:</source>
        <translation>Gain&#xa0;:</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <source>Reset gain to default (0.50)</source>
        <translation>Rétablir le gain par défaut (0.50)</translation>
    </message>
    <message>
        <source>Reverb</source>
        <translation>Réverbération</translation>
    </message>
    <message>
        <source>Chorus</source>
        <translation>Chorus</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>Mode SoundFont FFXIV</translation>
    </message>
    <message>
        <source>Treats all 16 channels as melodic (bank 0) and injects
per-note program changes for percussion based on track names.
Enable when using FFXIV SoundFonts.</source>
        <translation>Traite les 16 canaux comme mélodiques (banque 0) et injecte
des changements de programme par note pour les percussions d&apos;après les noms de piste.
À activer avec les SoundFonts FFXIV.</translation>
    </message>
    <message>
        <source>Open FFXIV SoundFont Equalizer...</source>
        <translation>Ouvrir l&apos;égaliseur SoundFont FFXIV...</translation>
    </message>
    <message>
        <source>Per-instrument volume mixer for the FFXIV SoundFont.
Let you trim each instrument&apos;s loudness and save presets.</source>
        <translation>Mixeur de volume par instrument pour la SoundFont FFXIV.
Permet d&apos;ajuster le volume de chaque instrument et d&apos;enregistrer des préréglages.</translation>
    </message>
    <message>
        <source>FFXIV Voice Limiter:</source>
        <translation>Limiteur de voix FFXIV&#xa0;:</translation>
    </message>
    <message>
        <source>Auto (follow FFXIV Mode)</source>
        <translation>Auto (suit le mode FFXIV)</translation>
    </message>
    <message>
        <source>Always On</source>
        <translation>Toujours activé</translation>
    </message>
    <message>
        <source>Always Off</source>
        <translation>Toujours désactivé</translation>
    </message>
    <message>
        <source>Controls the FFXIV voice-load gauge in the toolbar.
Auto: enabled while FFXIV SoundFont Mode is on.
Always On: always analyse, even with normal SoundFonts.
Always Off: hide the gauge entirely.</source>
        <translation>Contrôle l&apos;indicateur de charge de voix FFXIV dans la barre d&apos;outils.
Auto&#xa0;: activé tant que le mode SoundFont FFXIV est actif.
Toujours activé&#xa0;: toujours analyser, même avec des SoundFonts normales.
Toujours désactivé&#xa0;: masquer complètement l&apos;indicateur.</translation>
    </message>
    <message>
        <source>Commodore 64 / SID</source>
        <translation>Commodore 64 / SID</translation>
    </message>
    <message>
        <source>C64 sound (what the C64 toolbar button activates):</source>
        <translation>Son C64 (ce qu&apos;active le bouton C64 de la barre d&apos;outils)&#xa0;:</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with C64 timbres</source>
        <translation>SoundFont — lire le MIDI converti avec des timbres C64</translation>
    </message>
    <message>
        <source>Emulation — play the original SID via libsidplayfp (authentic)</source>
        <translation>Émulation — lire le SID d&apos;origine via libsidplayfp (authentique)</translation>
    </message>
    <message>
        <source>Authentic playback: the C64 toolbar button plays the original .sid
through the libsidplayfp engine (instead of the converted MIDI).</source>
        <translation>Lecture authentique&#xa0;: le bouton C64 de la barre d&apos;outils lit le .sid d&apos;origine
via le moteur libsidplayfp (au lieu du MIDI converti).</translation>
    </message>
    <message>
        <source>Emulation needs an imported .sid file. Open a .sid first to play
the original tune; a plain MIDI can only use the SoundFont.</source>
        <translation>L&apos;émulation nécessite un fichier .sid importé. Ouvrez d&apos;abord un .sid pour lire
le morceau d&apos;origine&#xa0;; un MIDI ordinaire ne peut utiliser que la SoundFont.</translation>
    </message>
    <message>
        <source>Default SID import length when no loop is detected:</source>
        <translation>Durée d&apos;import SID par défaut quand aucune boucle n&apos;est détectée&#xa0;:</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>SID tunes loop forever; when automatic loop detection fails the
importer captures this many seconds (still overridable per import).</source>
        <translation>Les morceaux SID bouclent indéfiniment&#xa0;; quand la détection automatique de boucle échoue,
l&apos;import capture ce nombre de secondes (modifiable à chaque import).</translation>
    </message>
    <message>
        <source>FluidSynth Error</source>
        <translation>Erreur FluidSynth</translation>
    </message>
    <message>
        <source>Failed to initialize FluidSynth.

None of the available audio drivers could be loaded.
Please check your audio setup.</source>
        <translation>Impossible d&apos;initialiser FluidSynth.

Aucun des pilotes audio disponibles n&apos;a pu être chargé.
Vérifiez votre configuration audio.</translation>
    </message>
    <message>
        <source>Select SoundFont Files</source>
        <translation>Sélectionner des fichiers SoundFont</translation>
    </message>
    <message>
        <source>SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)</source>
        <translation>Fichiers SoundFont (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>SoundFont Error</source>
        <translation>Erreur SoundFont</translation>
    </message>
    <message>
        <source>The following SoundFonts could not be loaded:

%1</source>
        <translation>Les SoundFonts suivantes n&apos;ont pas pu être chargées&#xa0;:

%1</translation>
    </message>
    <message>
        <source>FluidSynth (Built-in Synthesizer)</source>
        <translation>FluidSynth (synthétiseur intégré)</translation>
    </message>
    <message>
        <source>Midi I/O</source>
        <translation>Entrées/sorties MIDI</translation>
    </message>
</context>
<context>
    <name>MidiSnippet</name>
    <message>
        <source>No document is open.</source>
        <translation>Aucun document n&apos;est ouvert.</translation>
    </message>
    <message>
        <source>The prompt range is empty.</source>
        <translation>La plage du prompt est vide.</translation>
    </message>
    <message>
        <source>The selection contains no notes.</source>
        <translation>La sélection ne contient aucune note.</translation>
    </message>
    <message>
        <source>There are no audible notes in the prompt range.</source>
        <translation>Il n&apos;y a aucune note audible dans la plage du prompt.</translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: the last bar alone has more than %n event(s).</source>
        <translation>
            <numerusform>Le prompt est trop dense&#xa0;: la dernière mesure seule contient plus de %n événement.</numerusform>
            <numerusform>Le prompt est trop dense&#xa0;: la dernière mesure seule contient plus de %n événements.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: its bars with notes have more than %n event(s), and the bars after them are empty.</source>
        <translation>
            <numerusform>Le prompt est trop dense&#xa0;: ses mesures avec des notes contiennent plus de %n événement, et les mesures suivantes sont vides.</numerusform>
            <numerusform>Le prompt est trop dense&#xa0;: ses mesures avec des notes contiennent plus de %n événements, et les mesures suivantes sont vides.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiTrack</name>
    <message>
        <source>Untitled track</source>
        <translation>Piste sans titre</translation>
    </message>
</context>
<context>
    <name>MiscWidget</name>
    <message>
        <source>Velocity</source>
        <translation>Vélocité</translation>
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
        <translation>Aftertouch polyphonique</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>Aftertouch de canal</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>Tempo</translation>
    </message>
    <message>
        <source>Changed selection</source>
        <translation>Sélection modifiée</translation>
    </message>
    <message>
        <source>Cleared selection</source>
        <translation>Sélection effacée</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>Vélocité modifiée</translation>
    </message>
    <message>
        <source>Edited Control Change Events</source>
        <translation>Événements Control Change modifiés</translation>
    </message>
    <message>
        <source>Edited Pitch Bend Events</source>
        <translation>Événements Pitch Bend modifiés</translation>
    </message>
    <message>
        <source>Edited Key Pressure Events</source>
        <translation>Événements d&apos;aftertouch polyphonique modifiés</translation>
    </message>
    <message>
        <source>Edited Channel Pressure Events</source>
        <translation>Événements d&apos;aftertouch de canal modifiés</translation>
    </message>
    <message>
        <source>Edited Tempo Change Events</source>
        <translation>Événements de changement de tempo modifiés</translation>
    </message>
    <message>
        <source>Inserted Control Change Event</source>
        <translation>Événement Control Change inséré</translation>
    </message>
    <message>
        <source>Inserted Pitch Bend Event</source>
        <translation>Événement Pitch Bend inséré</translation>
    </message>
    <message>
        <source>Inserted Key Pressure Event</source>
        <translation>Événement d&apos;aftertouch polyphonique inséré</translation>
    </message>
    <message>
        <source>Inserted Channel Pressure Event</source>
        <translation>Événement d&apos;aftertouch de canal inséré</translation>
    </message>
    <message>
        <source>Inserted Tempo Change Event</source>
        <translation>Événement de changement de tempo inséré</translation>
    </message>
    <message>
        <source>Changed velocity</source>
        <translation>Vélocité changée</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>Sélectionner les notes incertaines</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>Comparer à l&apos;enregistrement...</translation>
    </message>
</context>
<context>
    <name>ModelChoice</name>
    <message>
        <source>&quot;%1&quot; runs on this PC, but new material and bars with drums only are written by a midi-composer model, and none is installed here. Install a midi-composer model for this PC in Models..., or choose a Space model.</source>
        <translation>«&#xa0;%1&#xa0;» s&apos;exécute sur ce PC, mais le nouveau matériel et les mesures avec batterie seule sont écrits par un modèle midi-composer, et aucun n&apos;est installé ici. Installez un modèle midi-composer pour ce PC dans Modèles..., ou choisissez un modèle Space.</translation>
    </message>
</context>
<context>
    <name>ModelFavoritesDialog</name>
    <message>
        <source>Model Favorites</source>
        <translation>Modèles favoris</translation>
    </message>
    <message>
        <source>Pick the models you actually use per provider. If none are
selected for a provider, every chat-capable model in the cache
is shown. Image, audio, video and embedding models are always
filtered out.</source>
        <translation>Choisissez les modèles que vous utilisez réellement pour chaque fournisseur. Si aucun n&apos;est
sélectionné pour un fournisseur, tous les modèles de chat du cache
sont affichés. Les modèles d&apos;image, d&apos;audio, de vidéo et d&apos;embedding sont toujours
filtrés.</translation>
    </message>
    <message>
        <source>OpenAI</source>
        <translation>OpenAI</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (abonnement ChatGPT)</translation>
    </message>
    <message>
        <source>The models your ChatGPT plan offers MidiEditor AI.</source>
        <translation>Les modèles que votre abonnement ChatGPT propose à MidiEditor AI.</translation>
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
        <translation>Personnalisé</translation>
    </message>
    <message>
        <source>The Custom provider configured by hand, without a provider profile.</source>
        <translation>Le fournisseur personnalisé configuré à la main, sans profil de fournisseur.</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot;
%2</source>
        <translation>Profil de fournisseur «&#xa0;%1&#xa0;»
%2</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Tout sélectionner</translation>
    </message>
    <message>
        <source>Clear current tab</source>
        <translation>Effacer l&apos;onglet actuel</translation>
    </message>
    <message>
        <source>Refresh from endpoint</source>
        <translation>Actualiser depuis le point de terminaison</translation>
    </message>
    <message>
        <source>Fetches the model list from this profile&apos;s own endpoint.
The connection MidiPilot currently uses is not changed.</source>
        <translation>Récupère la liste des modèles depuis le point de terminaison propre à ce profil.
La connexion actuellement utilisée par MidiPilot n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <source>No models loaded from your ChatGPT plan yet.
Sign in under Settings → MidiPilot AI (OpenAI, &quot;ChatGPT plan&quot;),
then click &quot;Refresh from endpoint&quot; here.</source>
        <translation>Aucun modèle chargé depuis votre abonnement ChatGPT pour l&apos;instant.
Connectez-vous sous Paramètres → MidiPilot AI (OpenAI, «&#xa0;Abonnement ChatGPT&#xa0;»),
puis cliquez ici sur «&#xa0;Actualiser depuis le point de terminaison&#xa0;».</translation>
    </message>
    <message>
        <source>No cached models for %1.
Open Settings → AI and click the refresh icon next to the
model dropdown to fetch the live list, then come back here.</source>
        <translation>Aucun modèle en cache pour %1.
Ouvrez Paramètres → IA et cliquez sur l&apos;icône d&apos;actualisation à côté de la
liste déroulante des modèles pour récupérer la liste en direct, puis revenez ici.</translation>
    </message>
    <message>
        <source>No cached models for the provider profile &quot;%1&quot;.
Click &quot;Refresh from endpoint&quot; to fetch its model list.</source>
        <translation>Aucun modèle en cache pour le profil de fournisseur «&#xa0;%1&#xa0;».
Cliquez sur «&#xa0;Actualiser depuis le point de terminaison&#xa0;» pour récupérer sa liste de modèles.</translation>
    </message>
    <message>
        <source>Loads the model list of your ChatGPT plan with the signed-in account.
Uses no plan usage. The connection MidiPilot uses is not changed.</source>
        <translation>Charge la liste de modèles de votre abonnement ChatGPT avec le compte connecté.
Ne consomme rien de l&apos;abonnement. La connexion utilisée par MidiPilot n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <source>The provider profile &quot;%1&quot; no longer exists.</source>
        <translation>Le profil de fournisseur «&#xa0;%1&#xa0;» n&apos;existe plus.</translation>
    </message>
    <message>
        <source>Fetching models for &quot;%1&quot;…</source>
        <translation>Récupération des modèles de «&#xa0;%1&#xa0;»…</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>Échec de l&apos;actualisation&#xa0;: %1</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Sign in under Settings → MidiPilot AI first.</source>
        <translation>Pas connecté avec ChatGPT. Connectez-vous d&apos;abord sous Paramètres → MidiPilot AI.</translation>
    </message>
    <message>
        <source>Loading the models of your ChatGPT plan…</source>
        <translation>Chargement des modèles de votre abonnement ChatGPT…</translation>
    </message>
    <message>
        <source>your ChatGPT sign-in has expired - sign in again in Settings.</source>
        <translation>votre connexion à ChatGPT a expiré - reconnectez-vous dans les paramètres.</translation>
    </message>
    <message>
        <source>couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>impossible de joindre le service de connexion ChatGPT.</translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot;: %n chat model(s) cached.</source>
        <translation>
            <numerusform>«&#xa0;%1&#xa0;»&#xa0;: %n modèle de chat en cache.</numerusform>
            <numerusform>«&#xa0;%1&#xa0;»&#xa0;: %n modèles de chat en cache.</numerusform>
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
        <translation>Connectez-vous avec ChatGPT pour charger les modèles de votre abonnement</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>Votre connexion à ChatGPT a expiré. Reconnectez-vous.</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service</source>
        <translation>Impossible de joindre le service de connexion ChatGPT</translation>
    </message>
    <message>
        <source>No base URL configured for Custom provider</source>
        <translation>Aucune URL de base configurée pour le fournisseur personnalisé</translation>
    </message>
    <message>
        <source>Network error: %1</source>
        <translation>Erreur réseau&#xa0;: %1</translation>
    </message>
    <message>
        <source>HTTP %1: %2</source>
        <translation>HTTP %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>HTTP %1: unexpected redirect, not followed</source>
        <translation>HTTP %1&#xa0;: redirection inattendue, non suivie</translation>
    </message>
    <message>
        <source>Invalid JSON response</source>
        <translation>Réponse JSON non valide</translation>
    </message>
    <message>
        <source>No usable chat models in response</source>
        <translation>Aucun modèle de chat utilisable dans la réponse</translation>
    </message>
</context>
<context>
    <name>MuScriptorGenerator</name>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - la transcription n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 doit être un nombre positif</translation>
    </message>
    <message>
        <source>%1 leaves no room for the frames and the tokens</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 ne laisse pas de place aux trames et aux tokens</translation>
    </message>
    <message>
        <source>No transcription model in &quot;%1&quot; (it needs frontend.onnx, decoder.onnx and muscriptor.json).</source>
        <translation>Aucun modèle de transcription dans «&#xa0;%1&#xa0;» (il faut frontend.onnx, decoder.onnx et muscriptor.json).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor.</source>
        <translation>«&#xa0;%1&#xa0;» ne décrit pas un export MuScriptor pour l&apos;éditeur.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor: %2.</source>
        <extracomment>%1 the file muscriptor.json, %2 what is wrong in it (&quot;frames must be a positive number&quot;)</extracomment>
        <translation>«&#xa0;%1&#xa0;» ne décrit pas un export MuScriptor pour l&apos;éditeur&#xa0;: %2.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a MuScriptor export for the editor.</source>
        <translation>Le modèle dans «&#xa0;%1&#xa0;» n&apos;est pas un export MuScriptor pour l&apos;éditeur.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Aucun modèle chargé.</translation>
    </message>
    <message>
        <source>The recording is empty.</source>
        <translation>L&apos;enregistrement est vide.</translation>
    </message>
    <message>
        <source>None of the listed instruments is one the model knows.</source>
        <translation>Aucun des instruments listés n&apos;est connu du modèle.</translation>
    </message>
    <message>
        <source>Too many instruments for the model&apos;s context.</source>
        <translation>Trop d&apos;instruments pour le contexte du modèle.</translation>
    </message>
    <message>
        <source>Too many notes sound at once for the model (%1 at %2 s).</source>
        <extracomment>%1 how many notes, %2 where in the recording (seconds)</extracomment>
        <translation>Trop de notes sonnent en même temps pour le modèle (%1 à %2 s).</translation>
    </message>
    <message>
        <source>The model&apos;s front end gave %1 rows where %2 were expected: the export does not match its muscriptor.json.</source>
        <translation>Le front-end du modèle a donné %1 lignes au lieu de %2 attendues&#xa0;: l&apos;export ne correspond pas à son muscriptor.json.</translation>
    </message>
</context>
<context>
    <name>MuScriptorTokens</name>
    <message>
        <source>Acoustic piano</source>
        <translation>Piano acoustique</translation>
    </message>
    <message>
        <source>Electric piano</source>
        <translation>Piano électrique</translation>
    </message>
    <message>
        <source>Chromatic percussion</source>
        <translation>Percussions chromatiques</translation>
    </message>
    <message>
        <source>Organ</source>
        <translation>Orgue</translation>
    </message>
    <message>
        <source>Acoustic guitar</source>
        <translation>Guitare acoustique</translation>
    </message>
    <message>
        <source>Clean electric guitar</source>
        <translation>Guitare électrique clean</translation>
    </message>
    <message>
        <source>Distorted electric guitar</source>
        <translation>Guitare électrique distordue</translation>
    </message>
    <message>
        <source>Acoustic bass</source>
        <translation>Basse acoustique</translation>
    </message>
    <message>
        <source>Electric bass</source>
        <translation>Basse électrique</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>Violon</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>Alto</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>Violoncelle</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>Contrebasse</translation>
    </message>
    <message>
        <source>Orchestral harp</source>
        <translation>Harpe d&apos;orchestre</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>Timbales</translation>
    </message>
    <message>
        <source>String ensemble</source>
        <translation>Ensemble de cordes</translation>
    </message>
    <message>
        <source>Synth strings</source>
        <translation>Cordes synthé</translation>
    </message>
    <message>
        <source>Voice</source>
        <translation>Voix</translation>
    </message>
    <message>
        <source>Orchestra hit</source>
        <translation>Coup d&apos;orchestre</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>Trompette</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>Trombone</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>Tuba</translation>
    </message>
    <message>
        <source>French horn</source>
        <translation>Cor d&apos;harmonie</translation>
    </message>
    <message>
        <source>Brass section</source>
        <translation>Section de cuivres</translation>
    </message>
    <message>
        <source>Soprano and alto sax</source>
        <translation>Saxophones soprano et alto</translation>
    </message>
    <message>
        <source>Tenor sax</source>
        <translation>Saxophone ténor</translation>
    </message>
    <message>
        <source>Baritone sax</source>
        <translation>Saxophone baryton</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>Hautbois</translation>
    </message>
    <message>
        <source>English horn</source>
        <translation>Cor anglais</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>Basson</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>Clarinette</translation>
    </message>
    <message>
        <source>Flutes</source>
        <translation>Flûtes</translation>
    </message>
    <message>
        <source>Synth lead</source>
        <translation>Lead synthé</translation>
    </message>
    <message>
        <source>Synth pad</source>
        <translation>Pad synthé</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Batterie</translation>
    </message>
</context>
<context>
    <name>NToleQuantizationDialog</name>
    <message>
        <source>Tuplet Quantization</source>
        <translation>Quantification en nolets</translation>
    </message>
    <message>
        <source>tuplet: </source>
        <translation>nolet&#xa0;: </translation>
    </message>
    <message>
        <source>instead of: </source>
        <translation>au lieu de&#xa0;: </translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>Ronde</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>Blanche</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>Noire</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>Note 1/%1</translation>
    </message>
</context>
<context>
    <name>NativeBackend</name>
    <message>
        <source>A generation is already running.</source>
        <translation>Une génération est déjà en cours.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - le générateur natif n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it or add a folder with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>Le modèle «&#xa0;%1&#xa0;» n&apos;est pas installé - téléchargez-le ou ajoutez un dossier avec «&#xa0;Modèles...&#xa0;» dans MidiCreator.</translation>
    </message>
    <message>
        <source>The prompt is not a MIDI file.</source>
        <translation>Le prompt n&apos;est pas un fichier MIDI.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Chargement du modèle...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>En attente de l&apos;arrêt de l&apos;exécution précédente...</translation>
    </message>
    <message>
        <source>The native generator returned no variants.</source>
        <translation>Le générateur natif n&apos;a renvoyé aucune variante.</translation>
    </message>
    <message numerus="yes">
        <source>Generating on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Génération sur la carte graphique (%n variante)...</numerusform>
            <numerusform>Génération sur la carte graphique (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Generating on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Génération sur ce PC (%n variante)...</numerusform>
            <numerusform>Génération sur ce PC (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>Arrêt à la fin des mesures demandées pour %1 sur %n variante, après %2 sur %3 au maximum.</numerusform>
            <numerusform>Arrêt à la fin des mesures demandées pour %1 sur %n variantes, après %2 sur %3 au maximum.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n événement</numerusform>
            <numerusform>%n événements</numerusform>
        </translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; or the key &quot;%2&quot; - it chooses that itself.</source>
        <translation>Le modèle ne peut pas recevoir la signature rythmique «&#xa0;%1&#xa0;» ni la tonalité «&#xa0;%2&#xa0;» - il les choisit lui-même.</translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; - it chooses that itself.</source>
        <translation>Le modèle ne peut pas recevoir la signature rythmique «&#xa0;%1&#xa0;» - il la choisit lui-même.</translation>
    </message>
    <message>
        <source>The model cannot be given the key &quot;%1&quot; - it chooses that itself.</source>
        <translation>Le modèle ne peut pas recevoir la tonalité «&#xa0;%1&#xa0;» - il la choisit lui-même.</translation>
    </message>
</context>
<context>
    <name>NativeDevice</name>
    <message>
        <source>this build of the editor cannot run models on this PC</source>
        <translation>cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC</translation>
    </message>
    <message>
        <source>a restart of the editor (the runtime&apos;s graphics card support is installed; the processor runtime stays in use until then)</source>
        <translation>un redémarrage de l&apos;éditeur (la prise en charge de la carte graphique par le runtime est installée&#xa0;; le runtime pour processeur reste utilisé jusque-là)</translation>
    </message>
    <message>
        <source>the runtime&apos;s graphics card support (&quot;Models...&quot; downloads it)</source>
        <translation>la prise en charge de la carte graphique par le runtime («&#xa0;Modèles...&#xa0;» la télécharge)</translation>
    </message>
    <message>
        <source>no NVIDIA graphics card</source>
        <translation>aucune carte graphique NVIDIA</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1)</source>
        <translation>cuDNN 9 pour CUDA 12 (%1)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1)</source>
        <translation>runtime CUDA 12 (%1)</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)</source>
        <translation>cuDNN 9 pour CUDA 12 (%1 ne se charge pas - erreur Windows %2)</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1 does not load - Windows error %2)</source>
        <translation>runtime CUDA 12 (%1 ne se charge pas - erreur Windows %2)</translation>
    </message>
    <message>
        <source>a CUDA device (the driver does not answer - update the NVIDIA driver)</source>
        <translation>un périphérique CUDA (le pilote ne répond pas - mettez à jour le pilote NVIDIA)</translation>
    </message>
    <message>
        <source>a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)</source>
        <translation>un pilote NVIDIA plus récent (il prend en charge CUDA %1, CUDA 12 est requis)</translation>
    </message>
    <message>
        <source>the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer driver helps</source>
        <translation>le pilote prend en charge CUDA %1, le runtime est en version %2 - si la carte échoue, un pilote plus récent peut aider</translation>
    </message>
    <message>
        <source>CUDA is only checked on Windows</source>
        <translation>CUDA n&apos;est vérifié que sous Windows</translation>
    </message>
    <message>
        <source>graphics card (CUDA)</source>
        <translation>carte graphique (CUDA)</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>processeur</translation>
    </message>
    <message>
        <source>For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 (developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.</source>
        <translation>Pour la carte graphique&#xa0;: une carte NVIDIA avec un pilote à jour, le CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, pas 13) et cuDNN 9 pour CUDA 12 (developer.nvidia.com/cudnn-downloads)&#xa0;; l&apos;éditeur les trouve dans leurs dossiers d&apos;installation.</translation>
    </message>
    <message>
        <source>%1, CUDA %2</source>
        <translation>%1, CUDA %2</translation>
    </message>
    <message>
        <source>GPU not available - missing: %1</source>
        <translation>GPU indisponible - manquant&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>NativeGenerator</name>
    <message>
        <source>No model in &quot;%1&quot; (it needs model_base.onnx and model_token.onnx).</source>
        <translation>Aucun modèle dans «&#xa0;%1&#xa0;» (il faut model_base.onnx et model_token.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a midi-composer (v2) export.</source>
        <translation>Le modèle dans «&#xa0;%1&#xa0;» n&apos;est pas un export midi-composer (v2).</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - le générateur natif n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Aucun modèle chargé.</translation>
    </message>
    <message>
        <source>The prompt is empty.</source>
        <translation>Le prompt est vide.</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives hidden states of another size than a midi-composer (v2) export.</source>
        <translation>Le modèle dans «&#xa0;%1&#xa0;» fournit des états cachés d&apos;une autre taille que ceux d&apos;un export midi-composer (v2).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives logits of another size than a midi-composer (v2) export.</source>
        <translation>Le modèle dans «&#xa0;%1&#xa0;» fournit des logits d&apos;une autre taille que ceux d&apos;un export midi-composer (v2).</translation>
    </message>
</context>
<context>
    <name>NativeModels</name>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of the size and clearly faster, a little less accurate. For a PC whose processor or graphics card is too slow for medium. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Transforme un enregistrement en MIDI (l&apos;onglet Transcribe) - le modèle léger&#xa0;: un tiers de la taille et nettement plus rapide, un peu moins précis. Pour un PC dont le processeur ou la carte graphique est trop lent pour medium. Les poids des auteurs, convertis pour l&apos;éditeur - usage non commercial uniquement.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the one to start with: more accurate than small, three times the size and slower; fastest on a graphics card. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>Transforme un enregistrement en MIDI (l&apos;onglet Transcribe) - celui par lequel commencer&#xa0;: plus précis que small, trois fois plus gros et plus lent&#xa0;; le plus rapide sur une carte graphique. Les poids des auteurs, convertis pour l&apos;éditeur - usage non commercial uniquement.</translation>
    </message>
    <message>
        <source>Finds tempo, bars and time signature for a transcription. The authors&apos; model converted for the editor.</source>
        <translation>Détermine le tempo, les mesures et la signature rythmique d&apos;une transcription. Le modèle des auteurs, converti pour l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, compose, re-pitch.</source>
        <translation>Orpheus Music Transformer, le modèle de base, converti pour l&apos;éditeur (4 bits)&#xa0;: prolonger, composer, changer les hauteurs.</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the large quality fine-tune, converted for the editor (4 bit): more detail, slower.</source>
        <translation>Orpheus Music Transformer, la version affinée de grande qualité, convertie pour l&apos;éditeur (4 bits)&#xa0;: plus de détails, plus lent.</translation>
    </message>
    <message>
        <source>The generic model - the Space&apos;s default. A good all-rounder.</source>
        <translation>Le modèle générique - celui par défaut du Space. Un bon modèle polyvalent.</translation>
    </message>
    <message>
        <source>A generic model of the same size with its own training.</source>
        <translation>Un modèle générique de même taille, avec son propre entraînement.</translation>
    </message>
    <message>
        <source>The large one (24 layers): more detail, about twice as slow and twice the memory.</source>
        <translation>Le grand modèle (24 couches)&#xa0;: plus de détails, environ deux fois plus lent et deux fois plus de mémoire.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on J-pop.</source>
        <translation>tv2o-medium affiné sur la J-pop.</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on Touhou game music.</source>
        <translation>tv2o-medium affiné sur la musique de jeu Touhou.</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>non indiqué</translation>
    </message>
    <message>
        <source>A community model built like tv2o-medium.</source>
        <translation>Un modèle de la communauté construit comme tv2o-medium.</translation>
    </message>
    <message>
        <source>Found on Hugging Face.</source>
        <translation>Trouvé sur Hugging Face.</translation>
    </message>
    <message>
        <source>No folder.</source>
        <translation>Aucun dossier.</translation>
    </message>
    <message>
        <source>The folder does not exist.</source>
        <translation>Le dossier n&apos;existe pas.</translation>
    </message>
    <message>
        <source>It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, beat_model.onnx and beat_this.json (the beat tracker).</source>
        <translation>Il faut model_base.onnx et model_token.onnx (un export ONNX de midi-composer), orpheus.onnx (un export Orpheus pour l&apos;éditeur), frontend.onnx, decoder.onnx et muscriptor.json (un export MuScriptor pour l&apos;éditeur), ou beat_frontend.onnx, beat_model.onnx et beat_this.json (le détecteur de temps).</translation>
    </message>
    <message>
        <source>Its tokenizer is %1 - only v2 models work (not the older midi-model).</source>
        <translation>Son tokenizer est %1 - seuls les modèles v2 fonctionnent (pas l&apos;ancien midi-model).</translation>
    </message>
    <message>
        <source>midi-composer (native, on this PC)</source>
        <translation>midi-composer (natif, sur ce PC)</translation>
    </message>
    <message>
        <source>%1 (native, own)</source>
        <extracomment>a model folder of the user&apos;s own that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (natif, personnel)</translation>
    </message>
    <message>
        <source>%1 (native)</source>
        <extracomment>a model that runs in the editor; %1 = its name</extracomment>
        <translation>%1 (natif)</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>il manque %1</translation>
    </message>
    <message>
        <source>%1 has %2 bytes instead of %3</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 fait %2 octets au lieu de %3</translation>
    </message>
    <message>
        <source>%1 cannot be read</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 est illisible</translation>
    </message>
    <message>
        <source>the check of %1 was stopped</source>
        <extracomment>a downloaded file&apos;s check, given up by Cancel; %1 is the file name</extracomment>
        <translation>la vérification de %1 a été interrompue</translation>
    </message>
    <message>
        <source>%1 is not the published file</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 n&apos;est pas le fichier publié</translation>
    </message>
</context>
<context>
    <name>NativeModelsDialog</name>
    <message>
        <source>Native models</source>
        <translation>Modèles natifs</translation>
    </message>
    <message>
        <source>Downloaded once from Hugging Face into %1. After that everything runs on this PC.</source>
        <translation>Téléchargés une seule fois depuis Hugging Face dans %1. Ensuite, tout s&apos;exécute sur ce PC.</translation>
    </message>
    <message>
        <source>Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, no quota, nothing leaves the PC. You choose which: they come from their authors&apos; Hugging Face pages into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add a folder of your own.</source>
        <translation>Modèles qui s&apos;exécutent dans l&apos;éditeur, sur ce PC (processeur ou carte graphique) - sans Python, sans serveur, sans quota, rien ne quitte le PC. Vous choisissez lesquels&#xa0;: ils viennent des pages Hugging Face de leurs auteurs dans %1, rien n&apos;est téléchargé sans demande. Les tailles, licences et disponibilités sont lues en direct sur Hugging Face. Tout export ONNX de midi-composer fonctionne&#xa0;: cherchez-en d&apos;autres, saisissez un ID de dépôt ou ajoutez un dossier personnel.</translation>
    </message>
    <message>
        <source>Where to start</source>
        <translation>Par où commencer</translation>
    </message>
    <message>
        <source>For the Transcribe tab: &quot;MuScriptor medium&quot; turns a recording into MIDI (small is the lighter one, for a slower PC), and &quot;Beat This!&quot; adds tempo, bars and time signature. The other models compose - they are for MidiCreator and Song Plan.</source>
        <translation>Pour l&apos;onglet Transcribe&#xa0;: «&#xa0;MuScriptor medium&#xa0;» transforme un enregistrement en MIDI (small est le plus léger, pour un PC plus lent), et «&#xa0;Beat This!&#xa0;» ajoute le tempo, les mesures et la signature rythmique. Les autres modèles composent - ils sont destinés à MidiCreator et Song Plan.</translation>
    </message>
    <message>
        <source>For MidiCreator and Song Plan, to start with: &quot;midi-composer tv2o-medium&quot; composes and continues in both, and &quot;Orpheus medium&quot; adds its own continuations and re-pitching (in Song Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the Transcribe tab.</source>
        <translation>Pour MidiCreator et Song Plan, pour commencer&#xa0;: «&#xa0;midi-composer tv2o-medium&#xa0;» compose et prolonge dans les deux, et «&#xa0;Orpheus medium&#xa0;» ajoute ses propres continuations et le changement de hauteurs (dans Song Plan, il fonctionne avec un modèle midi-composer). MuScriptor et Beat This! sont destinés à l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>The column &quot;For&quot; says what a model is used for, and &quot;recommended&quot; marks the ones to start with: &quot;Orpheus medium&quot; and &quot;midi-composer tv2o-medium&quot; for MidiCreator and Song Plan, &quot;MuScriptor medium&quot; and &quot;Beat This!&quot; for the Transcribe tab.</source>
        <translation>La colonne «&#xa0;Usage&#xa0;» indique à quoi sert un modèle, et «&#xa0;recommandé&#xa0;» signale ceux par lesquels commencer&#xa0;: «&#xa0;Orpheus medium&#xa0;» et «&#xa0;midi-composer tv2o-medium&#xa0;» pour MidiCreator et Song Plan, «&#xa0;MuScriptor medium&#xa0;» et «&#xa0;Beat This!&#xa0;» pour l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>On the project&apos;s Hugging Face account &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, converted for the editor: %2. The midi-composer models come from their authors&apos; own pages.</source>
        <translation>Sur le compte Hugging Face du projet &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, convertis pour l&apos;éditeur&#xa0;: %2. Les modèles midi-composer viennent des pages de leurs auteurs.</translation>
    </message>
    <message>
        <source>For an NVIDIA graphics card: the runtime&apos;s GPU build with its CUDA provider. The card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings &gt; MIDI Models &gt; Device says what is missing.</source>
        <translation>Pour une carte graphique NVIDIA&#xa0;: la version GPU du runtime avec son fournisseur CUDA. La carte exige aussi un pilote à jour, le CUDA Toolkit 12.x et cuDNN 9 - Paramètres &gt; Modèles MIDI &gt; Périphérique indique ce qui manque.</translation>
    </message>
    <message>
        <source>Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)</source>
        <translation>Rechercher sur Hugging Face (p. ex. midi-model) ou saisir un ID de dépôt (utilisateur/nom)</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>Rechercher</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>Actualiser</translation>
    </message>
    <message>
        <source>Asks Hugging Face again about the models it could not reach</source>
        <translation>Interroge à nouveau Hugging Face sur les modèles qu&apos;il n&apos;a pas pu joindre</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modèle</translation>
    </message>
    <message>
        <source>For</source>
        <translation>Usage</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>Auteur</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>Taille</translation>
    </message>
    <message>
        <source>License</source>
        <translation>Licence</translation>
    </message>
    <message>
        <source>Also as Space</source>
        <translation>Aussi en Space</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>État</translation>
    </message>
    <message>
        <source>What the model is used for - the tab that lists it once it is downloaded. &quot;recommended&quot; marks the one to start with.</source>
        <translation>À quoi sert le modèle - l&apos;onglet qui le liste une fois téléchargé. «&#xa0;recommandé&#xa0;» signale celui par lequel commencer.</translation>
    </message>
    <message>
        <source>Every model in this list runs on this PC once it is downloaded. Some also run online on a Hugging Face Space - without a download, but the bars of the prompt are sent there and the Space&apos;s GPU quota applies.</source>
        <translation>Chaque modèle de cette liste s&apos;exécute sur ce PC une fois téléchargé. Certains fonctionnent aussi en ligne sur un Space Hugging Face - sans téléchargement, mais les mesures du prompt y sont envoyées et le quota GPU du Space s&apos;applique.</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>Plus d&apos;informations</translation>
    </message>
    <message>
        <source>All models...</source>
        <translation>Tous les modèles...</translation>
    </message>
    <message>
        <source>Shows the whole model manager - the downloads go on</source>
        <translation>Affiche le gestionnaire de modèles complet - les téléchargements continuent</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Télécharger</translation>
    </message>
    <message>
        <source>Cancel download</source>
        <translation>Annuler le téléchargement</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Hugging Face page</source>
        <translation>Page Hugging Face</translation>
    </message>
    <message>
        <source>Add folder...</source>
        <translation>Ajouter un dossier...</translation>
    </message>
    <message>
        <source>A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</source>
        <translation>Un dossier d&apos;export de modèle ONNX&#xa0;: midi-composer (model_base.onnx, model_token.onnx, config.json - p. ex. une copie quantifiée plus petite), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) ou le détecteur de temps Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</translation>
    </message>
    <message>
        <source>Remove from list</source>
        <translation>Retirer de la liste</translation>
    </message>
    <message>
        <source>Your own folder or a model you added - files on disk stay (a partial download is offered for deletion)</source>
        <translation>Votre propre dossier ou un modèle ajouté - les fichiers sur le disque restent (un téléchargement partiel peut être supprimé)</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>Ouvrir le dossier</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>annulé</translation>
    </message>
    <message>
        <source>Download running</source>
        <translation>Téléchargement en cours</translation>
    </message>
    <message>
        <source>Stop the download? What has arrived stays - the next Download continues there.</source>
        <translation>Arrêter le téléchargement&#xa0;? Ce qui est arrivé est conservé - la prochaine fois, Télécharger reprend à cet endroit.</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>installé</translation>
    </message>
    <message>
        <source>not usable: %1</source>
        <translation>non utilisable&#xa0;: %1</translation>
    </message>
    <message>
        <source>downloading...</source>
        <translation>téléchargement...</translation>
    </message>
    <message>
        <source>being downloaded in another window</source>
        <translation>en cours de téléchargement dans une autre fenêtre</translation>
    </message>
    <message>
        <source>installed (no longer on Hugging Face)</source>
        <translation>installé (n&apos;est plus sur Hugging Face)</translation>
    </message>
    <message>
        <source>installed (Hugging Face not reachable)</source>
        <translation>installé (Hugging Face injoignable)</translation>
    </message>
    <message>
        <source>Hugging Face not reachable (%1) - Refresh asks again</source>
        <translation>Hugging Face injoignable (%1) - Actualiser interroge à nouveau</translation>
    </message>
    <message>
        <source>checking...</source>
        <translation>vérification...</translation>
    </message>
    <message>
        <source>gated - needs a Hugging Face account, which downloads here do not use</source>
        <translation>accès restreint - nécessite un compte Hugging Face, que les téléchargements ici n&apos;utilisent pas</translation>
    </message>
    <message>
        <source>no ONNX export</source>
        <translation>pas d&apos;export ONNX</translation>
    </message>
    <message>
        <source>not complete on Hugging Face</source>
        <translation>incomplet sur Hugging Face</translation>
    </message>
    <message>
        <source>Hugging Face names no size for its files</source>
        <translation>Hugging Face n&apos;indique aucune taille pour ses fichiers</translation>
    </message>
    <message>
        <source>partly downloaded - Download continues</source>
        <translation>partiellement téléchargé - Télécharger reprend</translation>
    </message>
    <message>
        <source>found - Download adds it</source>
        <translation>trouvé - Télécharger l&apos;ajoute</translation>
    </message>
    <message>
        <source>available</source>
        <translation>disponible</translation>
    </message>
    <message>
        <source>your folder</source>
        <translation>votre dossier</translation>
    </message>
    <message>
        <source>%1 - recommended</source>
        <translation>%1 - recommandé</translation>
    </message>
    <message>
        <source>The one to start with for this use.</source>
        <translation>Celui par lequel commencer pour cet usage.</translation>
    </message>
    <message>
        <source>Downloaded from huggingface.co/%1</source>
        <translation>Téléchargé depuis huggingface.co/%1</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>non indiqué</translation>
    </message>
    <message>
        <source>Only on this PC - no Space runs this model.</source>
        <translation>Uniquement sur ce PC - aucun Space n&apos;exécute ce modèle.</translation>
    </message>
    <message>
        <source>%1 Space</source>
        <translation>Space %1</translation>
    </message>
    <message>
        <source>Also runs online on the %1 Space as &quot;%2&quot; - choose it in the model list without downloading.</source>
        <translation>Fonctionne aussi en ligne sur le Space %1 sous le nom «&#xa0;%2&#xa0;» - choisissez-le dans la liste des modèles sans téléchargement.</translation>
    </message>
    <message>
        <source>the transcription model (%1, non-commercial use only)</source>
        <translation>le modèle de transcription (%1, usage non commercial uniquement)</translation>
    </message>
    <message>
        <source>finds tempo, bars and time signature</source>
        <translation>détermine le tempo, les mesures et la signature rythmique</translation>
    </message>
    <message>
        <source>composes and continues</source>
        <translation>compose et prolonge</translation>
    </message>
    <message>
        <source>%1 - %2 (%3)</source>
        <translation>%1 - %2 (%3)</translation>
    </message>
    <message>
        <source>ONNX Runtime %1 - what the models run on (%2)</source>
        <translation>ONNX Runtime %1 - ce sur quoi les modèles s&apos;exécutent (%2)</translation>
    </message>
    <message>
        <source>ONNX Runtime - what the models run on</source>
        <translation>ONNX Runtime - ce sur quoi les modèles s&apos;exécutent</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>%1 could not be downloaded: %2 &quot;Refresh&quot; asks Hugging Face again.</source>
        <translation>%1 n&apos;a pas pu être téléchargé&#xa0;: %2 «&#xa0;Actualiser&#xa0;» interroge à nouveau Hugging Face.</translation>
    </message>
    <message>
        <source>Asking Hugging Face about %1...</source>
        <translation>Interrogation de Hugging Face sur %1...</translation>
    </message>
    <message>
        <source>Everything is installed.</source>
        <translation>Tout est installé.</translation>
    </message>
    <message>
        <source>not on Hugging Face anymore</source>
        <translation>n&apos;est plus sur Hugging Face</translation>
    </message>
    <message>
        <source>no readable answer from Hugging Face</source>
        <translation>aucune réponse lisible de Hugging Face</translation>
    </message>
    <message>
        <source>Checking %1...</source>
        <translation>Vérification de %1...</translation>
    </message>
    <message>
        <source>Searching Hugging Face for &quot;%1&quot;...</source>
        <translation>Recherche de «&#xa0;%1&#xa0;» sur Hugging Face...</translation>
    </message>
    <message>
        <source>Search failed: %1</source>
        <translation>Échec de la recherche&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <source>No other models for &quot;%1&quot; that can be downloaded (%n gated one(s) left out - they need a Hugging Face account).</source>
        <translation>
            <numerusform>Aucun autre modèle téléchargeable pour «&#xa0;%1&#xa0;» (%n modèle à accès restreint exclu - il nécessite un compte Hugging Face).</numerusform>
            <numerusform>Aucun autre modèle téléchargeable pour «&#xa0;%1&#xa0;» (%n modèles à accès restreint exclus - ils nécessitent un compte Hugging Face).</numerusform>
        </translation>
    </message>
    <message>
        <source>No other models for &quot;%1&quot;.</source>
        <translation>Aucun autre modèle pour «&#xa0;%1&#xa0;».</translation>
    </message>
    <message numerus="yes">
        <source>Checking %n model(s) for an ONNX export...</source>
        <translation>
            <numerusform>Vérification de %n modèle pour un export ONNX...</numerusform>
            <numerusform>Vérification de %n modèles pour un export ONNX...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n compatible model(s) found - select one to download.</source>
        <translation>
            <numerusform>%n modèle compatible trouvé - sélectionnez-le pour le télécharger.</numerusform>
            <numerusform>%n modèles compatibles trouvés - sélectionnez-en un pour le télécharger.</numerusform>
        </translation>
    </message>
    <message>
        <source>No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 tokenizer).</source>
        <translation>Aucun modèle compatible trouvé (il faut onnx/model_base.onnx, onnx/model_token.onnx et le tokenizer v2).</translation>
    </message>
    <message numerus="yes">
        <source>%n gated one(s) left out - they need a Hugging Face account.</source>
        <translation>
            <numerusform>%n modèle à accès restreint exclu - il nécessite un compte Hugging Face.</numerusform>
            <numerusform>%n modèles à accès restreint exclus - ils nécessitent un compte Hugging Face.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n could not be checked (%1).</source>
        <translation>
            <numerusform>%n vérification a échoué (%1).</numerusform>
            <numerusform>%n vérifications ont échoué (%1).</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 could not be checked: %2</source>
        <translation>%1 n&apos;a pas pu être vérifié&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 has no ONNX export (onnx/model_base.onnx and onnx/model_token.onnx).</source>
        <translation>%1 n&apos;a pas d&apos;export ONNX (onnx/model_base.onnx et onnx/model_token.onnx).</translation>
    </message>
    <message>
        <source>%1 was not found on Hugging Face.</source>
        <translation>%1 est introuvable sur Hugging Face.</translation>
    </message>
    <message>
        <source>Not usable</source>
        <translation>Non utilisable</translation>
    </message>
    <message>
        <source>%1 is gated: it needs a Hugging Face account with access, which downloads here do not use.</source>
        <translation>%1 est à accès restreint&#xa0;: il nécessite un compte Hugging Face avec accès, que les téléchargements ici n&apos;utilisent pas.</translation>
    </message>
    <message>
        <source>%1 is in the list - select it to download.</source>
        <translation>%1 figure dans la liste - sélectionnez-le pour le télécharger.</translation>
    </message>
    <message>
        <source>%1 added - Download fetches it.</source>
        <translation>%1 ajouté - Télécharger le récupère.</translation>
    </message>
    <message>
        <source>%1 uses tokenizer %2 - only v2 models run natively.</source>
        <translation>%1 utilise le tokenizer %2 - seuls les modèles v2 fonctionnent en natif.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC.</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.</source>
        <translation>Les modèles sur ce PC s&apos;exécutent sur ONNX Runtime %1. Il n&apos;est pas encore installé - un téléchargement de %2, une seule fois.</translation>
    </message>
    <message>
        <source>Models on this PC need ONNX Runtime %1 next to the editor.</source>
        <translation>Les modèles sur ce PC ont besoin d&apos;ONNX Runtime %1 à côté de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>Runtime&#xa0;: ONNX Runtime %1, sur le processeur.</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>Runtime&#xa0;: ONNX Runtime %1, sur le processeur et la carte graphique.</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>Redémarrez l&apos;éditeur pour l&apos;utiliser.</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - download it again.</source>
        <translation>Le runtime dans %1 n&apos;a pas réussi sa vérification (%2) - téléchargez-le à nouveau.</translation>
    </message>
    <message>
        <source>Another editor window is downloading the runtime.</source>
        <translation>Une autre fenêtre de l&apos;éditeur télécharge le runtime.</translation>
    </message>
    <message>
        <source>Download runtime again (%1)</source>
        <translation>Télécharger à nouveau le runtime (%1)</translation>
    </message>
    <message>
        <source>Download runtime (%1)</source>
        <translation>Télécharger le runtime (%1)</translation>
    </message>
    <message>
        <source>Download graphics card support again (%1)</source>
        <translation>Télécharger à nouveau la prise en charge de la carte graphique (%1)</translation>
    </message>
    <message>
        <source>With graphics card support (%1)</source>
        <translation>Avec prise en charge de la carte graphique (%1)</translation>
    </message>
    <message>
        <source>Add graphics card support (%1)</source>
        <translation>Ajouter la prise en charge de la carte graphique (%1)</translation>
    </message>
    <message>
        <source>The runtime is installed already.</source>
        <translation>Le runtime est déjà installé.</translation>
    </message>
    <message>
        <source>Could not create %1.</source>
        <translation>Impossible de créer %1.</translation>
    </message>
    <message>
        <source>ONNX Runtime with graphics card support</source>
        <translation>ONNX Runtime avec prise en charge de la carte graphique</translation>
    </message>
    <message>
        <source>ONNX Runtime</source>
        <translation>ONNX Runtime</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>Téléchargement de %1...</translation>
    </message>
    <message>
        <source>Another MidiEditor AI window (process %1) is downloading into %2. Wait until it is done - the list shows the result when this window opens again.</source>
        <translation>Une autre fenêtre MidiEditor AI (processus %1) télécharge dans %2. Attendez la fin - la liste affiche le résultat à la prochaine ouverture de cette fenêtre.</translation>
    </message>
    <message>
        <source>%1 cannot be locked for the download.</source>
        <translation>%1 ne peut pas être verrouillé pour le téléchargement.</translation>
    </message>
    <message>
        <source>Not enough disk space: %1 needed, %2 free.</source>
        <translation>Espace disque insuffisant&#xa0;: %1 nécessaires, %2 libres.</translation>
    </message>
    <message>
        <source>Deletes the partly downloaded files of this model</source>
        <translation>Supprime les fichiers partiellement téléchargés de ce modèle</translation>
    </message>
    <message>
        <source>Your folder: %1</source>
        <translation>Votre dossier&#xa0;: %1</translation>
    </message>
    <message>
        <source>Source: huggingface.co/%1.</source>
        <translation>Source&#xa0;: huggingface.co/%1.</translation>
    </message>
    <message>
        <source>Also on the %1 Space as &quot;%2&quot; (online, no download).</source>
        <translation>Aussi sur le Space %1 sous le nom «&#xa0;%2&#xa0;» (en ligne, sans téléchargement).</translation>
    </message>
    <message>
        <source>Its authors&apos; conditions of use are shown before the download.</source>
        <translation>Les conditions d&apos;utilisation de ses auteurs sont affichées avant le téléchargement.</translation>
    </message>
    <message>
        <source>Updated %1.</source>
        <translation>Mis à jour %1.</translation>
    </message>
    <message>
        <source>Folder: %1</source>
        <translation>Dossier&#xa0;: %1</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it downloads none.</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC, elle n&apos;en télécharge donc aucun.</translation>
    </message>
    <message>
        <source>%1 was not downloaded.</source>
        <translation>%1 n&apos;a pas été téléchargé.</translation>
    </message>
    <message>
        <source>Runtime</source>
        <translation>Runtime</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the editor&apos;s data folder). Download it now, before %3?</source>
        <translation>Les modèles sur ce PC s&apos;exécutent sur ONNX Runtime %1, qui n&apos;est pas encore installé (%2, téléchargé une seule fois dans le dossier de données de l&apos;éditeur). Le télécharger maintenant, avant %3&#xa0;?</translation>
    </message>
    <message>
        <source>%1 was not downloaded: Hugging Face does not offer its files right now.</source>
        <translation>%1 n&apos;a pas été téléchargé&#xa0;: Hugging Face ne propose pas ses fichiers pour le moment.</translation>
    </message>
    <message>
        <source>%1 was not downloaded: its folder would lie outside the models folder.</source>
        <translation>%1 n&apos;a pas été téléchargé&#xa0;: son dossier se trouverait en dehors du dossier des modèles.</translation>
    </message>
    <message>
        <source>Downloading %1 from huggingface.co/%2...</source>
        <translation>Téléchargement de %1 depuis huggingface.co/%2...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Transcribe: tempo, bars</source>
        <translation>Transcribe&#xa0;: tempo, mesures</translation>
    </message>
    <message>
        <source>MidiCreator, Song Plan</source>
        <translation>MidiCreator, Song Plan</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Il s&apos;appelle «&#xa0;%1&#xa0;» dans l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>The Transcribe tab uses it to find tempo and bars.</source>
        <translation>L&apos;onglet Transcribe l&apos;utilise pour déterminer le tempo et les mesures.</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the model lists.</source>
        <translation>Il s&apos;appelle «&#xa0;%1&#xa0;» dans les listes de modèles.</translation>
    </message>
    <message>
        <source>Conditions of use - %1</source>
        <translation>Conditions d&apos;utilisation - %1</translation>
    </message>
    <message>
        <source>%1 is the work of %2. Its weights are licensed %3 - &lt;b&gt;non-commercial use only&lt;/b&gt; - and its authors add the conditions below. What you download is a copy converted for the editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); the same license and conditions apply to it. The authors&apos; own page: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</source>
        <translation>%1 est l&apos;œuvre de %2. Ses poids sont sous licence %3 - &lt;b&gt;usage non commercial uniquement&lt;/b&gt; - et ses auteurs ajoutent les conditions ci-dessous. Ce que vous téléchargez est une copie convertie pour l&apos;éditeur (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;)&#xa0;; la même licence et les mêmes conditions s&apos;appliquent. La page des auteurs&#xa0;: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</translation>
    </message>
    <message>
        <source>The license: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</source>
        <translation>La licence&#xa0;: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</translation>
    </message>
    <message>
        <source>I have read the license and these conditions and accept them.</source>
        <translation>J&apos;ai lu la licence et ces conditions et je les accepte.</translation>
    </message>
    <message>
        <source>Could not write %1: %2</source>
        <translation>Impossible d&apos;écrire %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Downloading %1: %2 of %3</source>
        <translation>Téléchargement de %1&#xa0;: %2 sur %3</translation>
    </message>
    <message>
        <source>the window was closed</source>
        <translation>la fenêtre a été fermée</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>écriture sur le disque impossible</translation>
    </message>
    <message>
        <source>the server did not send the file</source>
        <translation>le serveur n&apos;a pas envoyé le fichier</translation>
    </message>
    <message>
        <source>The connection broke off (%1) - trying again in %2 s (%3 of %4)...</source>
        <translation>La connexion s&apos;est interrompue (%1) - nouvel essai dans %2 s (%3 sur %4)...</translation>
    </message>
    <message>
        <source>%1 was left out: %2</source>
        <translation>%1 a été ignoré&#xa0;: %2</translation>
    </message>
    <message>
        <source>not the expected file (%1) - it was removed, the checked files stay</source>
        <translation>ce n&apos;est pas le fichier attendu (%1) - il a été retiré, les fichiers vérifiés sont conservés</translation>
    </message>
    <message>
        <source>could not rename %1</source>
        <translation>impossible de renommer %1</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2. Download continues where it stopped.</source>
        <translation>Téléchargement de %1 arrêté&#xa0;: %2. Télécharger reprend là où il s&apos;est arrêté.</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2</source>
        <translation>Téléchargement de %1 arrêté&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 est installé.</translation>
    </message>
    <message>
        <source>Not downloaded (not needed to run): %1.</source>
        <translation>Non téléchargé (inutile pour l&apos;exécution)&#xa0;: %1.</translation>
    </message>
    <message>
        <source>Stopping...</source>
        <translation>Arrêt en cours...</translation>
    </message>
    <message>
        <source>A generation or a transcription is running and may be reading the model&apos;s files - try again when it is done.</source>
        <translation>Une génération ou une transcription est en cours et lit peut-être les fichiers du modèle - réessayez quand elle sera terminée.</translation>
    </message>
    <message>
        <source>Delete model</source>
        <translation>Supprimer le modèle</translation>
    </message>
    <message>
        <source>Delete %1 (%2) from this PC? You can download it again later.</source>
        <translation>Supprimer %1 (%2) de ce PC&#xa0;? Vous pourrez le télécharger à nouveau plus tard.</translation>
    </message>
    <message>
        <source>%1 deleted.</source>
        <translation>%1 supprimé.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1 - is the model still in use (another editor window)?</source>
        <translation>Impossible de tout supprimer dans %1 - le modèle est-il encore utilisé (autre fenêtre de l&apos;éditeur)&#xa0;?</translation>
    </message>
    <message>
        <source>Delete partial download</source>
        <translation>Supprimer le téléchargement partiel</translation>
    </message>
    <message>
        <source>Delete the partly downloaded files of %1 (%2)? A later Download starts from the beginning.</source>
        <translation>Supprimer les fichiers partiellement téléchargés de %1 (%2)&#xa0;? Un prochain téléchargement repartira du début.</translation>
    </message>
    <message>
        <source>%1 is being downloaded by another window - nothing was deleted.</source>
        <translation>%1 est en cours de téléchargement dans une autre fenêtre - rien n&apos;a été supprimé.</translation>
    </message>
    <message>
        <source>The partial download of %1 was deleted.</source>
        <translation>Le téléchargement partiel de %1 a été supprimé.</translation>
    </message>
    <message>
        <source>Could not delete everything in %1.</source>
        <translation>Impossible de tout supprimer dans %1.</translation>
    </message>
    <message>
        <source>Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)</source>
        <translation>Dossier d&apos;un modèle ONNX (midi-composer, Orpheus, MuScriptor, Beat This!)</translation>
    </message>
    <message>
        <source>Not a usable model</source>
        <translation>Modèle inutilisable</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>Ajouté - il s&apos;appelle «&#xa0;%1&#xa0;» dans l&apos;onglet Transcribe.</translation>
    </message>
    <message>
        <source>Added - the Transcribe tab uses it to find tempo and bars.</source>
        <translation>Ajouté - l&apos;onglet Transcribe l&apos;utilise pour déterminer le tempo et les mesures.</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the model lists.</source>
        <translation>Ajouté - il s&apos;appelle «&#xa0;%1&#xa0;» dans les listes de modèles.</translation>
    </message>
    <message>
        <source>%1 has a partial download (%2). Delete those files as well?</source>
        <translation>%1 a un téléchargement partiel (%2). Supprimer aussi ces fichiers&#xa0;?</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Native models on the graphics card (CUDA) instead of the processor.</source>
        <translation>Modèles natifs sur la carte graphique (CUDA) plutôt que sur le processeur.</translation>
    </message>
    <message>
        <source>Graphics card</source>
        <translation>Carte graphique</translation>
    </message>
    <message>
        <source>Native models on the graphics card: %1.
Off: on the processor.</source>
        <translation>Modèles natifs sur la carte graphique&#xa0;: %1.
Désactivé&#xa0;: sur le processeur.</translation>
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
        <translation>ce n&apos;est pas ONNX Runtime</translation>
    </message>
    <message>
        <source>it does not answer</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation>elle ne répond pas</translation>
    </message>
    <message>
        <source>it is version %1, the editor needs %2</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed</extracomment>
        <translation>elle est en version %1, l&apos;éditeur exige %2</translation>
    </message>
    <message>
        <source>no package</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against</extracomment>
        <translation>aucun package</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>il manque %1</translation>
    </message>
    <message>
        <source>%1 has the wrong size</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 n&apos;a pas la bonne taille</translation>
    </message>
    <message>
        <source>%1 is not the expected file</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 n&apos;est pas le fichier attendu</translation>
    </message>
    <message>
        <source>Close other programs, or choose a smaller model.</source>
        <translation>Fermez d&apos;autres programmes ou choisissez un modèle plus petit.</translation>
    </message>
    <message>
        <source>Close what else uses the graphics card - a game, a video or stream, another model or another MidiEditor AI window (the %1 tab shows who holds video memory; %2 there releases what a window holds) - or run on the processor (%3 &gt; %4 &gt; %5).</source>
        <extracomment>%1 the resource monitor&apos;s tab, %2 its button that releases the models, %3 &gt; %4 &gt; %5 the settings page and section of the device</extracomment>
        <translation>Fermez ce qui utilise aussi la carte graphique - un jeu, une vidéo ou un flux, un autre modèle ou une autre fenêtre MidiEditor AI (l&apos;onglet %1 montre qui occupe la mémoire vidéo&#xa0;; %2 y libère ce qu&apos;une fenêtre retient) - ou exécutez sur le processeur (%3 &gt; %4 &gt; %5).</translation>
    </message>
    <message>
        <source>Generation failed: %1</source>
        <translation>Échec de la génération&#xa0;: %1</translation>
    </message>
    <message>
        <source>Re-pitching failed: %1</source>
        <translation>Échec du changement de hauteurs&#xa0;: %1</translation>
    </message>
    <message>
        <source>Transcription failed: %1</source>
        <translation>Échec de la transcription&#xa0;: %1</translation>
    </message>
    <message>
        <source>Tempo detection failed: %1</source>
        <translation>Échec de la détection du tempo&#xa0;: %1</translation>
    </message>
    <message>
        <source>Loading the model failed: %1</source>
        <translation>Échec du chargement du modèle&#xa0;: %1</translation>
    </message>
    <message>
        <source>Generation stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Génération arrêtée&#xa0;: la carte graphique n&apos;a plus de mémoire. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Generation stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Génération arrêtée&#xa0;: la mémoire libre est insuffisante. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Changement de hauteurs arrêté&#xa0;: la carte graphique n&apos;a plus de mémoire. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Re-pitching stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Changement de hauteurs arrêté&#xa0;: la mémoire libre est insuffisante. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transcription arrêtée&#xa0;: la carte graphique n&apos;a plus de mémoire. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Transcription stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Transcription arrêtée&#xa0;: la mémoire libre est insuffisante. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Détection du tempo arrêtée&#xa0;: la carte graphique n&apos;a plus de mémoire. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Tempo detection stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Détection du tempo arrêtée&#xa0;: la mémoire libre est insuffisante. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>Chargement du modèle arrêté&#xa0;: la carte graphique n&apos;a plus de mémoire. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>Loading the model stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>Chargement du modèle arrêté&#xa0;: la mémoire libre est insuffisante. %1 (ONNX Runtime&#xa0;: %2)</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - models on this PC are not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - les modèles sur ce PC ne sont pas disponibles.</translation>
    </message>
    <message>
        <source>Another ONNX Runtime is already loaded in the editor (%1): %2. Restart the editor - if this comes back, remove that onnxruntime.dll or the program that puts it into other programs.</source>
        <extracomment>%1 a folder, %2 why that DLL cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>Un autre ONNX Runtime est déjà chargé dans l&apos;éditeur (%1)&#xa0;: %2. Redémarrez l&apos;éditeur - si le problème revient, supprimez cet onnxruntime.dll ou le programme qui l&apos;injecte dans d&apos;autres programmes.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: the runtime in %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 a folder, %2 why its files failed the check (&quot;onnxruntime.dll is missing&quot;)</extracomment>
        <translation>Le runtime pour les modèles sur ce PC n&apos;a pas pu être chargé&#xa0;: le runtime dans %1 est inutilisable (%2). «&#xa0;Modèles...&#xa0;» le télécharge à nouveau.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 does not load (Windows error %2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 the number of the Windows error</extracomment>
        <translation>Le runtime pour les modèles sur ce PC n&apos;a pas pu être chargé&#xa0;: %1 ne se charge pas (erreur Windows %2). «&#xa0;Modèles...&#xa0;» le télécharge à nouveau.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 why it cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>Le runtime pour les modèles sur ce PC n&apos;a pas pu être chargé&#xa0;: %1 est inutilisable (%2). «&#xa0;Modèles...&#xa0;» le télécharge à nouveau.</translation>
    </message>
    <message>
        <source>The runtime for models on this PC is not installed - &quot;Models...&quot; downloads it.</source>
        <translation>Le runtime pour les modèles sur ce PC n&apos;est pas installé - «&#xa0;Modèles...&#xa0;» le télécharge.</translation>
    </message>
</context>
<context>
    <name>NewNoteTool</name>
    <message>
        <source>Create note</source>
        <translation>Créer une note</translation>
    </message>
    <message>
        <source>Create Program Change Event</source>
        <translation>Créer un événement de changement de programme</translation>
    </message>
    <message>
        <source>Create Time Signature Event</source>
        <translation>Créer un événement de signature rythmique</translation>
    </message>
    <message>
        <source>Create Tempo Change Event</source>
        <translation>Créer un événement de changement de tempo</translation>
    </message>
    <message>
        <source>Create Key Signature Event</source>
        <translation>Créer un événement d&apos;armure</translation>
    </message>
    <message>
        <source>Create Control Change Event</source>
        <translation>Créer un événement Control Change</translation>
    </message>
    <message>
        <source>Create Key Pressure Event</source>
        <translation>Créer un événement d&apos;aftertouch polyphonique</translation>
    </message>
    <message>
        <source>Create Channel Pressure Event</source>
        <translation>Créer un événement d&apos;aftertouch de canal</translation>
    </message>
    <message>
        <source>Create Text Event</source>
        <translation>Créer un événement texte</translation>
    </message>
    <message>
        <source>Create Unknown Event</source>
        <translation>Créer un événement inconnu</translation>
    </message>
    <message>
        <source>Create SysEx Event</source>
        <translation>Créer un événement SysEx</translation>
    </message>
    <message>
        <source>Create Pitch Bend Event</source>
        <translation>Créer un événement Pitch Bend</translation>
    </message>
</context>
<context>
    <name>OrpheusBackend</name>
    <message>
        <source>The Space does not offer the expected handlers (update_state_from_dropdown, generate_music_and_state) - it may have changed.</source>
        <translation>Le Space n&apos;offre pas les gestionnaires attendus (update_state_from_dropdown, generate_music_and_state) - il a peut-être changé.</translation>
    </message>
    <message>
        <source>generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.</source>
        <translation>generate_music_and_state prend %1 entrées, %2 attendues - le Space a changé.</translation>
    </message>
    <message>
        <source>Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.</source>
        <translation>L&apos;entrée %1 de generate_music_and_state est de type %2, %3 attendu - le Space a changé.</translation>
    </message>
    <message>
        <source>generate_music_and_state returns no MIDI files - the Space has changed.</source>
        <translation>generate_music_and_state ne renvoie aucun fichier MIDI - le Space a changé.</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>Le Space ne liste aucun modèle.</translation>
    </message>
    <message>
        <source>Could not read the Orpheus Space&apos;s configuration: %1</source>
        <translation>Impossible de lire la configuration du Space Orpheus&#xa0;: %1</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model only (MidiCreator &gt; Models...: download one).</source>
        <translation>Le changement de hauteurs ne fonctionne qu&apos;avec un modèle Orpheus natif (MidiCreator &gt; Modèles...&#xa0;: téléchargez-en un).</translation>
    </message>
    <message>
        <source>Reading the Orpheus Space&apos;s configuration...</source>
        <translation>Lecture de la configuration du Space Orpheus...</translation>
    </message>
    <message>
        <source>Orpheus composes from instruments: choose at least one pitched instrument (drums alone are not enough).</source>
        <translation>Orpheus compose à partir d&apos;instruments&#xa0;: choisissez au moins un instrument mélodique (la batterie seule ne suffit pas).</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>Il n&apos;y a aucun matériel de prompt à prolonger.</translation>
    </message>
    <message>
        <source>Orpheus continues from pitched instruments - the prompt has drums only. Use midi-composer for it, or include an instrument.</source>
        <translation>Orpheus prolonge à partir d&apos;instruments mélodiques - le prompt ne contient que de la batterie. Utilisez midi-composer pour cela, ou ajoutez un instrument.</translation>
    </message>
    <message>
        <source>Unknown Orpheus model &quot;%1&quot;. Models: %2.</source>
        <translation>Modèle Orpheus inconnu «&#xa0;%1&#xa0;». Modèles&#xa0;: %2.</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>Envoi du prompt...</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>Échec de l&apos;envoi&#xa0;: %1</translation>
    </message>
    <message>
        <source>Choosing the model %1...</source>
        <translation>Choix du modèle %1...</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>En attente du GPU...</translation>
    </message>
    <message>
        <source>Waiting for the GPU... %1</source>
        <translation>En attente du GPU... %1</translation>
    </message>
    <message>
        <source>The Orpheus Space returned no MIDI files.</source>
        <translation>Le Space Orpheus n&apos;a renvoyé aucun fichier MIDI.</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>En file d&apos;attente&#xa0;: position %1 sur %2...</translation>
    </message>
    <message>
        <source>Orpheus is composing (10 variants)...</source>
        <translation>Orpheus compose (10 variantes)...</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>Échec du téléchargement&#xa0;: %1</translation>
    </message>
    <message>
        <source>A variant has no new notes.</source>
        <translation>Une variante n&apos;a aucune nouvelle note.</translation>
    </message>
    <message>
        <source>No variant could be placed on the song&apos;s grid: %1</source>
        <translation>Aucune variante n&apos;a pu être placée sur la grille du morceau&#xa0;: %1</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - native models are not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - les modèles natifs ne sont pas disponibles.</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it (or add its folder) with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>Le modèle «&#xa0;%1&#xa0;» n&apos;est pas installé - téléchargez-le (ou ajoutez son dossier) avec «&#xa0;Modèles...&#xa0;» dans MidiCreator.</translation>
    </message>
    <message>
        <source>Loading the Orpheus model...</source>
        <translation>Chargement du modèle Orpheus...</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>En attente de l&apos;arrêt de l&apos;exécution précédente...</translation>
    </message>
    <message>
        <source>The native Orpheus model returned no variants.</source>
        <translation>Le modèle Orpheus natif n&apos;a renvoyé aucune variante.</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on the graphics card...</source>
        <translation>Orpheus choisit de nouvelles hauteurs sur la carte graphique...</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on this PC...</source>
        <translation>Orpheus choisit de nouvelles hauteurs sur ce PC...</translation>
    </message>
    <message>
        <source>None of the chosen notes reached the model (muted, or outside the prompt).</source>
        <translation>Aucune des notes choisies n&apos;a atteint le modèle (en sourdine, ou hors du prompt).</translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %n note(s) at most - %1 were asked for, the rest is left out.</source>
        <translation>
            <numerusform>Une exécution écrit environ %n note au maximum - %1 demandées, le reste est omis.</numerusform>
            <numerusform>Une exécution écrit environ %n notes au maximum - %1 demandées, le reste est omis.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>Téléchargement de %n variante...</numerusform>
            <numerusform>Téléchargement de %n variantes...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>Échec du téléchargement de %1 sur %n variante (%2) - les %3 autres sont conservées.</numerusform>
            <numerusform>Échec du téléchargement de %1 sur %n variantes (%2) - les %3 autres sont conservées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus compose sur la carte graphique (%n variante)...</numerusform>
            <numerusform>Orpheus compose sur la carte graphique (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus compose sur ce PC (%n variante)...</numerusform>
            <numerusform>Orpheus compose sur ce PC (%n variantes)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>Arrêt à la fin des mesures demandées pour %1 sur %n variante, après %2 sur %3 au maximum.</numerusform>
            <numerusform>Arrêt à la fin des mesures demandées pour %1 sur %n variantes, après %2 sur %3 au maximum.</numerusform>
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
        <translation>Ce n&apos;est pas un fichier MIDI.</translation>
    </message>
    <message>
        <source>SMPTE timing is not supported.</source>
        <translation>Le timing SMPTE n&apos;est pas pris en charge.</translation>
    </message>
    <message>
        <source>The variant does not repeat the end of the prompt - it cannot be placed.</source>
        <translation>La variante ne répète pas la fin du prompt - elle ne peut pas être placée.</translation>
    </message>
    <message>
        <source>The variant does not repeat the seed - it cannot be placed.</source>
        <translation>La variante ne répète pas le seed - elle ne peut pas être placée.</translation>
    </message>
</context>
<context>
    <name>OrpheusGenerator</name>
    <message>
        <source>Not enough graphics card memory: the cache of %1 variants takes %2 MB, and the run needs about %3 MB beside it, but only %4 MB are left. A shorter prompt would fit. %5</source>
        <extracomment>%1 the variants, %2-%4 sizes in MB, %5 what to do (a whole sentence)</extracomment>
        <translation>Mémoire de la carte graphique insuffisante&#xa0;: le cache de %1 variantes occupe %2 MB, et l&apos;exécution a besoin d&apos;environ %3 MB en plus, mais il ne reste que %4 MB. Un prompt plus court conviendrait. %5</translation>
    </message>
    <message>
        <source>No Orpheus model in &quot;%1&quot; (it needs orpheus.onnx).</source>
        <translation>Aucun modèle Orpheus dans «&#xa0;%1&#xa0;» (il faut orpheus.onnx).</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not an Orpheus export for the editor (GroupQueryAttention with a cache buffer).</source>
        <translation>Le modèle dans «&#xa0;%1&#xa0;» n&apos;est pas un export Orpheus pour l&apos;éditeur (GroupQueryAttention avec un tampon de cache).</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - le générateur natif n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>Aucun modèle chargé.</translation>
    </message>
    <message>
        <source>The passage is too long for the model (%1 tokens, at most %2).</source>
        <translation>Le passage est trop long pour le modèle (%1 tokens, %2 au maximum).</translation>
    </message>
</context>
<context>
    <name>OrtShared</name>
    <message>
        <source>The graphics card could not be used (%1) - running on the processor.</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>La carte graphique n&apos;a pas pu être utilisée (%1) - exécution sur le processeur.</translation>
    </message>
    <message>
        <source>The graphics card has not enough memory for the model&apos;s cache (%1 MB) - running on the processor.</source>
        <translation>La carte graphique n&apos;a pas assez de mémoire pour le cache du modèle (%1 MB) - exécution sur le processeur.</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>Annulé.</translation>
    </message>
    <message>
        <source>ONNX Runtime does not start: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>ONNX Runtime ne démarre pas&#xa0;: %1</translation>
    </message>
    <message>
        <source>The beat tracker could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>Le détecteur de temps n&apos;a pas pu être chargé&#xa0;: %1</translation>
    </message>
    <message>
        <source>The model could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>Le modèle n&apos;a pas pu être chargé&#xa0;: %1</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Mémoire de la carte graphique insuffisante pour le cache du modèle (%1 MB) - un prompt plus court conviendrait. %2</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Mémoire de la carte graphique insuffisante pour le cache du modèle (%1 MB). %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Mémoire principale insuffisante pour le cache du modèle (%1 MB) - un prompt plus court conviendrait. %2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>Mémoire principale insuffisante pour le cache du modèle (%1 MB). %2</translation>
    </message>
</context>
<context>
    <name>PasteSpecialDialog</name>
    <message>
        <source>Paste Special</source>
        <translation>Collage spécial</translation>
    </message>
    <message>
        <source>Where should the pasted events go?</source>
        <translation>Où placer les événements collés&#xa0;?</translation>
    </message>
    <message>
        <source>Create new tracks for pasted events  (recommended)</source>
        <translation>Créer de nouvelles pistes pour les événements collés  (recommandé)</translation>
    </message>
    <message>
        <source>Adds one new track per source track. Channels are preserved. Best for cross-instance pastes — you can audition the pasted material in isolation before merging.</source>
        <translation>Ajoute une nouvelle piste par piste source. Les canaux sont conservés. Idéal pour les collages entre instances — vous pouvez écouter le contenu collé isolément avant de le fusionner.</translation>
    </message>
    <message>
        <source>Preserve source track + channel mapping (1:1)</source>
        <translation>Conserver la correspondance piste source + canal (1:1)</translation>
    </message>
    <message>
        <source>Reuses an existing target track when its name matches a source track. Otherwise creates a new track with the source&apos;s name. Channels are preserved.</source>
        <translation>Réutilise une piste cible existante lorsque son nom correspond à celui d&apos;une piste source. Sinon, crée une nouvelle piste portant le nom de la source. Les canaux sont conservés.</translation>
    </message>
    <message>
        <source>Paste to current edit track + channel  (legacy)</source>
        <translation>Coller dans la piste et le canal d&apos;édition actuels  (ancien mode)</translation>
    </message>
    <message>
        <source>Collapses every regular event onto the current edit target. Meta events keep their dedicated channels (16/17/18).</source>
        <translation>Regroupe tous les événements ordinaires sur la cible d&apos;édition actuelle. Les événements méta gardent leurs canaux dédiés (16/17/18).</translation>
    </message>
    <message>
        <source>Skip notes already present at the target (avoid duplicates)</source>
        <translation>Ignorer les notes déjà présentes sur la cible (éviter les doublons)</translation>
    </message>
    <message>
        <source>When checked, note events that would land exactly on an identical existing note (same channel, position and pitch) are not pasted, so a repeated paste doesn&apos;t create invisible stacked duplicates.</source>
        <translation>Si cette case est cochée, les notes qui tomberaient exactement sur une note existante identique (même canal, même position et même hauteur) ne sont pas collées&#xa0;; ainsi, un collage répété ne crée pas de doublons superposés invisibles.</translation>
    </message>
    <message>
        <source>Don&apos;t ask again — use this for the rest of the session</source>
        <translation>Ne plus demander — utiliser ceci pour le reste de la session</translation>
    </message>
    <message>
        <source>Make this the new default (persists across launches)</source>
        <translation>En faire le nouveau réglage par défaut (conservé d&apos;un lancement à l&apos;autre)</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Piste %1</translation>
    </message>
    <message numerus="yes">
        <source>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</source>
        <translation>
            <numerusform>Presse-papiers&#xa0;: %n événement, %1 (%2), %3 (%4), %5 de musique.</numerusform>
            <numerusform>Presse-papiers&#xa0;: %n événements, %1 (%2), %3 (%4), %5 de musique.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n source track(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n piste source</numerusform>
            <numerusform>%n pistes sources</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n canal</numerusform>
            <numerusform>%n canaux</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠  %n of these notes are already present here (they were pasted to this spot before). Paste again anyway?</source>
        <translation>
            <numerusform>⚠  %n de ces notes est déjà présente ici (elle a déjà été collée à cet endroit). Coller quand même&#xa0;?</numerusform>
            <numerusform>⚠  %n de ces notes sont déjà présentes ici (elles ont déjà été collées à cet endroit). Coller quand même&#xa0;?</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PerformanceSettingsWidget</name>
    <message>
        <source>System &amp; Performance</source>
        <translation>Système et performances</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>Mises à jour</translation>
    </message>
    <message>
        <source>Check for updates at startup</source>
        <translation>Rechercher les mises à jour au démarrage</translation>
    </message>
    <message>
        <source>Automatically check for new versions when the application starts.</source>
        <translation>Recherche automatiquement les nouvelles versions au démarrage de l&apos;application.</translation>
    </message>
    <message>
        <source>If unchecked, MidiEditor AI will not contact the GitHub release API on startup.</source>
        <translation>Si cette case est décochée, MidiEditor AI ne contactera pas l&apos;API de versions de GitHub au démarrage.</translation>
    </message>
    <message>
        <source>High DPI Scaling</source>
        <translation>Mise à l&apos;échelle High DPI</translation>
    </message>
    <message>
        <source>Ignore system UI scaling</source>
        <translation>Ignorer la mise à l&apos;échelle de l&apos;interface du système</translation>
    </message>
    <message>
        <source>Disable high DPI scaling for UI elements</source>
        <translation>Désactive la mise à l&apos;échelle High DPI pour les éléments de l&apos;interface</translation>
    </message>
    <message>
        <source>Provides smallest UI but may be hard to read on high DPI displays.
Changes apply on restart.</source>
        <translation>Donne l&apos;interface la plus petite, mais elle peut être difficile à lire sur les écrans High DPI.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Ignore system font scaling</source>
        <translation>Ignorer la mise à l&apos;échelle des polices du système</translation>
    </message>
    <message>
        <source>Keep fonts at their original sizes regardless of system DPI.</source>
        <translation>Conserve les polices à leur taille d&apos;origine, quel que soit le DPI du système.</translation>
    </message>
    <message>
        <source>Prevents fonts from scaling with system DPI.
Changes apply on restart.</source>
        <translation>Empêche les polices de suivre le DPI du système.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Use rounded scaling behavior</source>
        <translation>Utiliser une mise à l&apos;échelle arrondie</translation>
    </message>
    <message>
        <source>Use integer scaling instead of fractional.</source>
        <translation>Utilise une mise à l&apos;échelle entière plutôt que fractionnaire.</translation>
    </message>
    <message>
        <source>Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.
Changes apply on restart.</source>
        <translation>Une mise à l&apos;échelle entière (100%, 200%) peut donner un texte plus net qu&apos;une mise à l&apos;échelle fractionnaire (125%, 150%), mais l&apos;interface est plus grande.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Unlock widget minimum sizes</source>
        <translation>Déverrouiller les tailles minimales des widgets</translation>
    </message>
    <message>
        <source>When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts.</source>
        <translation>Si cette option est activée, les onglets des widgets peuvent être réduits à de très petites tailles sans se fermer d&apos;un coup. Utile pour les dispositions compactes.</translation>
    </message>
    <message>
        <source>Allows resizing widgets smaller than their normal minimum size.
Changes apply on restart.</source>
        <translation>Permet de redimensionner les widgets en dessous de leur taille minimale normale.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Rendering Quality</source>
        <translation>Qualité de rendu</translation>
    </message>
    <message>
        <source>Enable software anti-aliasing</source>
        <translation>Activer l&apos;anticrénelage logiciel</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing. Smoother edges but reduces performance.</source>
        <translation>Anticrénelage par le processeur. Bords plus lisses, mais performances réduites.</translation>
    </message>
    <message>
        <source>Enable software smooth pixmap transforms</source>
        <translation>Activer les transformations de pixmap lissées logicielles</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms. Smoother scaling but reduces performance.</source>
        <translation>Transformations de pixmap lissées par le processeur. Mise à l&apos;échelle plus douce, mais performances réduites.</translation>
    </message>
    <message>
        <source>Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application.</source>
        <translation>Remarque&#xa0;: le tearing du rendu logiciel dépend des pilotes graphiques et des réglages du compositeur, pas de cette application.</translation>
    </message>
    <message>
        <source>Hardware Acceleration</source>
        <translation>Accélération matérielle</translation>
    </message>
    <message>
        <source>Enable GPU acceleration for MIDI events</source>
        <translation>Activer l&apos;accélération GPU pour les événements MIDI</translation>
    </message>
    <message>
        <source>Use OpenGL for GPU-accelerated MIDI rendering.</source>
        <translation>Utilise OpenGL pour le rendu MIDI accéléré par le GPU.</translation>
    </message>
    <message>
        <source>GPU acceleration uses direct OpenGL widgets for maximum performance.
Changes apply on restart.</source>
        <translation>L&apos;accélération GPU utilise des widgets OpenGL directs pour des performances maximales.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Hardware anti-aliasing (MSAA):</source>
        <translation>Anticrénelage matériel (MSAA)&#xa0;:</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>Désactivé</translation>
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
        <translation>Anticrénelage par le GPU. Des valeurs plus élevées donnent des bords plus lisses, mais réduisent les performances.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Changes apply on restart.</source>
        <translation>Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Enable hardware smooth transforms</source>
        <translation>Activer les transformations lissées matérielles</translation>
    </message>
    <message>
        <source>GPU-based texture filtering for smoother scaling but reduces performance.</source>
        <translation>Filtrage de texture par le GPU pour une mise à l&apos;échelle plus douce, mais performances réduites.</translation>
    </message>
    <message>
        <source>Enable VSync</source>
        <translation>Activer la VSync</translation>
    </message>
    <message>
        <source>Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.
Changes apply on restart.</source>
        <translation>Synchronise le rendu OpenGL avec la fréquence de rafraîchissement de l&apos;écran. Évite le tearing, mais peut réduire la réactivité.
Les changements s&apos;appliquent au redémarrage.</translation>
    </message>
    <message>
        <source>Auto-Save</source>
        <translation>Enregistrement automatique</translation>
    </message>
    <message>
        <source>Enable auto-save</source>
        <translation>Activer l&apos;enregistrement automatique</translation>
    </message>
    <message>
        <source>Automatically save a backup copy after a period of inactivity.</source>
        <translation>Enregistre automatiquement une copie de sauvegarde après une période d&apos;inactivité.</translation>
    </message>
    <message>
        <source>Saves a backup copy (.autosave) alongside your file; documents without a file name are backed up in the editor&apos;s data folder.
Your original file is never overwritten. The backup is deleted on normal save/exit.</source>
        <translation>Enregistre une copie de sauvegarde (.autosave) à côté de votre fichier&#xa0;; les documents sans nom de fichier sont sauvegardés dans le dossier de données de l&apos;éditeur.
Votre fichier d&apos;origine n&apos;est jamais écrasé. La sauvegarde est supprimée lors d&apos;un enregistrement ou d&apos;une fermeture normale.</translation>
    </message>
    <message>
        <source>Save after idle (seconds):</source>
        <translation>Enregistrer après inactivité (secondes)&#xa0;:</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Auto-save triggers after this many seconds of no editing activity - and after twice that time at the latest while the editing never pauses.</source>
        <translation>L&apos;enregistrement automatique se déclenche après ce nombre de secondes sans activité d&apos;édition - et au plus tard après le double de ce temps si l&apos;édition ne s&apos;interrompt jamais.</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>Lecture</translation>
    </message>
    <message>
        <source>Lock side panels during playback</source>
        <translation>Verrouiller les panneaux latéraux pendant la lecture</translation>
    </message>
    <message>
        <source>When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live.</source>
        <translation>Si cette option est activée, les panneaux Pistes, Canaux, Événement et Historique sont désactivés pendant la lecture d&apos;un fichier MIDI (ancien comportement). Désactivez-la pour les garder interactifs et pouvoir afficher ou masquer pistes et canaux en direct.</translation>
    </message>
    <message>
        <source>Off (default): you can show/hide tracks and channels while the song is playing.
On: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier).</source>
        <translation>Désactivé (par défaut)&#xa0;: vous pouvez afficher/masquer les pistes et les canaux pendant la lecture du morceau.
Activé&#xa0;: les panneaux sont en lecture seule pendant la lecture (comme dans MidiEditor 1.4.1 et les versions antérieures).</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>Rétablir les valeurs par défaut</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>Anticrénelage par le processeur pour la grille de notes. Bords plus lisses, mais performances réduites. S&apos;applique avec ou sans accélération GPU.</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>Transformations de pixmap lissées par le processeur pour la grille de notes. Mise à l&apos;échelle plus douce, mais performances réduites. S&apos;applique avec ou sans accélération GPU.</translation>
    </message>
    <message>
        <source>Active now: OpenGL (GPU acceleration).</source>
        <translation>Actif actuellement&#xa0;: OpenGL (accélération GPU).</translation>
    </message>
    <message>
        <source>Software rendering takes effect after a restart.</source>
        <translation>Le rendu logiciel prend effet après un redémarrage.</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration is ignored at %1% display scaling. Enable &apos;Ignore system UI scaling&apos; above to use it (restart required).</source>
        <translation>Actif actuellement&#xa0;: rendu logiciel - l&apos;accélération GPU est ignorée avec une mise à l&apos;échelle d&apos;affichage de %1%. Activez «&#xa0;Ignorer la mise à l&apos;échelle de l&apos;interface du système&#xa0;» ci-dessus pour l&apos;utiliser (redémarrage nécessaire).</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration takes effect after a restart.</source>
        <translation>Actif actuellement&#xa0;: rendu logiciel - l&apos;accélération GPU prend effet après un redémarrage.</translation>
    </message>
    <message>
        <source>Active now: software rendering.</source>
        <translation>Actif actuellement&#xa0;: rendu logiciel.</translation>
    </message>
</context>
<context>
    <name>PostUpdateDialog</name>
    <message>
        <source>Update Successful</source>
        <translation>Mise à jour réussie</translation>
    </message>
    <message>
        <source>&lt;h2&gt;%1 Update Successful&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;%1 Mise à jour réussie&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>MidiEditor AI has been updated to &lt;b&gt;version %1&lt;/b&gt;.</source>
        <translation>MidiEditor AI a été mis à jour vers la &lt;b&gt;version %1&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading patch notes...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Chargement des nouveautés...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>&lt;i&gt;No patch notes available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Aucune nouveauté disponible pour cette version.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Liste complète des modifications&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Site web&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load patch notes. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Impossible de charger les nouveautés. Consultez le &lt;a href=&apos;%1&apos;&gt;site web&lt;/a&gt; pour plus de détails.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>PrApply</name>
    <message>
        <source>Merge PR: %1</source>
        <translation>Fusionner la PR&#xa0;: %1</translation>
    </message>
    <message>
        <source>Merge PR from %1: %2</source>
        <translation>Fusionner la PR de %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Revert: %1</source>
        <translation>Annuler les changements&#xa0;: %1</translation>
    </message>
    <message>
        <source>Revert from %1: %2</source>
        <translation>Annuler les changements de %1&#xa0;: %2</translation>
    </message>
</context>
<context>
    <name>PrCreateDialog</name>
    <message>
        <source>Create PR</source>
        <translation>Créer une PR</translation>
    </message>
    <message>
        <source>Describe what changed (visible to peers)</source>
        <translation>Décrivez ce qui a changé (visible par les participants)</translation>
    </message>
    <message>
        <source>Message:</source>
        <translation>Message&#xa0;:</translation>
    </message>
    <message>
        <source>Copy token</source>
        <translation>Copier le token</translation>
    </message>
    <message>
        <source>Save bundle...</source>
        <translation>Enregistrer le bundle...</translation>
    </message>
    <message>
        <source>Post to Discord</source>
        <translation>Publier sur Discord</translation>
    </message>
    <message>
        <source>POST a Discord embed with the smart-paste token + bundle attachment.</source>
        <translation>Envoie par POST un embed Discord avec le token de collage intelligent + le bundle en pièce jointe.</translation>
    </message>
    <message>
        <source>Configure a webhook URL in Settings → Collaboration first.</source>
        <translation>Configurez d&apos;abord une URL de webhook dans Paramètres → Collaboration.</translation>
    </message>
    <message>
        <source>&lt;i&gt;Nothing to share — no new commits since your last PR. Save some changes first, then come back here.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Rien à partager — aucun nouveau commit depuis votre dernière PR. Enregistrez d&apos;abord des modifications, puis revenez ici.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Last-shared anchor not found in history — showing all commits (sidecar may have been restored or edited).&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Ancre du dernier partage introuvable dans l&apos;historique — tous les commits sont affichés (le fichier annexe a peut-être été restauré ou modifié).&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Token size: %1 — fits in a Discord embed code block. Recipient pastes with Ctrl+V.</source>
        <translation>Taille du token&#xa0;: %1 — tient dans un bloc de code d&apos;embed Discord. Le destinataire le colle avec Ctrl+V.</translation>
    </message>
    <message>
        <source>Token size: %1 — too large for inline chat. Use Save bundle… and share the file, or Post to Discord (the bundle is uploaded as an attachment).</source>
        <translation>Taille du token&#xa0;: %1 — trop grand pour un chat en ligne. Utilisez Enregistrer le bundle… et partagez le fichier, ou Publier sur Discord (le bundle est envoyé en pièce jointe).</translation>
    </message>
    <message>
        <source>Token size: %1 — very large. Discord attachment limit is 25 MB; sharing should still work, but consider splitting the work into multiple smaller PRs.</source>
        <translation>Taille du token&#xa0;: %1 — très grand. La limite des pièces jointes Discord est de 25 MB&#xa0;; le partage devrait fonctionner, mais envisagez de répartir le travail en plusieurs PR plus petites.</translation>
    </message>
    <message>
        <source>✓ Token copied to clipboard (%1). Paste it anywhere — Discord, DM, email, …</source>
        <translation>✓ Token copié dans le presse-papiers (%1). Collez-le n&apos;importe où — Discord, message privé, e-mail, …</translation>
    </message>
    <message>
        <source>Save PR bundle</source>
        <translation>Enregistrer le bundle de PR</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json)</source>
        <translation>Bundle de PR MidiEditor (*.midiedit-pr.json)</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <source>Could not write the bundle file. Check directory permissions.</source>
        <translation>Impossible d&apos;écrire le fichier de bundle. Vérifiez les autorisations du dossier.</translation>
    </message>
    <message>
        <source>✓ Bundle saved to %1</source>
        <translation>✓ Bundle enregistré dans %1</translation>
    </message>
    <message>
        <source>Posting to Discord webhook… (size: %1)</source>
        <translation>Envoi au webhook Discord… (taille&#xa0;: %1)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;From session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Author:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit(s) since last share &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 added &amp;nbsp; ⋅%5 removed &amp;nbsp; ~%6 modified</source>
        <translation>
            <numerusform>&lt;b&gt;De la session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Auteur&#xa0;:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit depuis le dernier partage &amp;nbsp;·&amp;nbsp; %3&#xa0;:&lt;/b&gt; +%4 ajoutés &amp;nbsp; ⋅%5 supprimés &amp;nbsp; ~%6 modifiés</numerusform>
            <numerusform>&lt;b&gt;De la session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Auteur&#xa0;:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commits depuis le dernier partage &amp;nbsp;·&amp;nbsp; %3&#xa0;:&lt;/b&gt; +%4 ajoutés &amp;nbsp; ⋅%5 supprimés &amp;nbsp; ~%6 modifiés</numerusform>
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
        <translation>Vérifier les changements de l&apos;IA — %1</translation>
    </message>
    <message>
        <source>Review PR — %1</source>
        <translation>Vérifier la PR — %1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>m. %1</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>m. %1–%2</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>(inconnu)</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your file ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;correspond à votre fichier ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different session ⚠&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;session différente ⚠&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: gray;&apos;&gt;(initial commit)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: gray;&apos;&gt;(commit initial)&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your current head ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;correspond à votre commit actuel ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different from your current head ⚠ — bundle is from an older or diverged version&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;différent de votre commit actuel ⚠ — le bundle provient d&apos;une version plus ancienne ou divergente&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;From:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Created:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message:&lt;/b&gt; %8</source>
        <translation>&lt;b&gt;De&#xa0;:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Créé&#xa0;:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session&#xa0;:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent&#xa0;:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message&#xa0;:&lt;/b&gt; %8</translation>
    </message>
    <message>
        <source>&lt;i&gt;Some hunks may not apply cleanly because the file has changed since this PR was created. Hunks marked &lt;b&gt;⚠ N/M found&lt;/b&gt; reference events that no longer exist; the rest will still apply.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Certains hunks risquent de ne pas s&apos;appliquer proprement, car le fichier a changé depuis la création de cette PR. Les hunks marqués &lt;b&gt;⚠ N/M trouvés&lt;/b&gt; font référence à des événements qui n&apos;existent plus&#xa0;; les autres seront quand même appliqués.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR was created in a different collaboration session than your current file. Applying it will mix events from another session into this file. Proceed only if you know what you&apos;re doing.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Cette PR a été créée dans une autre session de collaboration que votre fichier actuel. L&apos;appliquer mélangera des événements d&apos;une autre session dans ce fichier. Ne continuez que si vous savez ce que vous faites.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR contains no hunks (initial commit or no event-level changes).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Cette PR ne contient aucun hunk (commit initial ou aucun changement au niveau des événements).&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>Tout sélectionner</translation>
    </message>
    <message>
        <source>Select none</source>
        <translation>Ne rien sélectionner</translation>
    </message>
    <message>
        <source>Invert</source>
        <translation>Inverser</translation>
    </message>
    <message>
        <source>Keep selected (revert rest)</source>
        <translation>Conserver la sélection (annuler le reste)</translation>
    </message>
    <message>
        <source>Apply selected hunks</source>
        <translation>Appliquer les hunks sélectionnés</translation>
    </message>
    <message>
        <source>Revert all</source>
        <translation>Annuler tous les changements</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Nothing selected</source>
        <translation>Rien n&apos;est sélectionné</translation>
    </message>
    <message>
        <source>Select at least one hunk to apply, or click Cancel.</source>
        <translation>Sélectionnez au moins un hunk à appliquer, ou cliquez sur Annuler.</translation>
    </message>
    <message>
        <source>Apply failed</source>
        <translation>Échec de l&apos;application</translation>
    </message>
    <message>
        <source>The PR could not be applied. %1</source>
        <translation>La PR n&apos;a pas pu être appliquée. %1</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified</source>
        <translation>Fusionné&#xa0;: +%1 ajoutés, ⋅%2 supprimés, ~%3 modifiés</translation>
    </message>
    <message>
        <source>PR merged</source>
        <translation>PR fusionnée</translation>
    </message>
    <message>
        <source>All changes kept</source>
        <translation>Tous les changements conservés</translation>
    </message>
    <message>
        <source>Revert failed</source>
        <translation>Échec de l&apos;annulation</translation>
    </message>
    <message>
        <source>Some hunks could not be reverted. %1</source>
        <translation>Certains hunks n&apos;ont pas pu être annulés. %1</translation>
    </message>
    <message>
        <source>AI changes reviewed</source>
        <translation>Changements de l&apos;IA vérifiés</translation>
    </message>
    <message>
        <source>revert all AI changes</source>
        <translation>annuler tous les changements de l&apos;IA</translation>
    </message>
    <message numerus="yes">
        <source>Kept all %n hunk(s). The AI&apos;s changes remain in the file.</source>
        <translation>
            <numerusform>%n hunk conservé. Les changements de l&apos;IA restent dans le fichier.</numerusform>
            <numerusform>Les %n hunks sont conservés. Les changements de l&apos;IA restent dans le fichier.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>rejected %1 of %n hunk(s)</source>
        <translation>
            <numerusform>%1 sur %n hunk rejetés</numerusform>
            <numerusform>%1 sur %n hunks rejetés</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Kept %1 of %n hunk(s).</source>
        <translation>
            <numerusform>%1 sur %n hunk conservés.</numerusform>
            <numerusform>%1 sur %n hunks conservés.</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified (%5 skipped)</source>
        <translation>%1 Changements annulés&#xa0;: -%2 ajoutés, +%3 supprimés, ~%4 modifiés (%5 ignorés)</translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified</source>
        <translation>%1 Changements annulés&#xa0;: -%2 ajoutés, +%3 supprimés, ~%4 modifiés</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified (%4 skipped — see details below)</source>
        <translation>Fusionné&#xa0;: +%1 ajoutés, ⋅%2 supprimés, ~%3 modifiés (%4 ignorés — voir les détails ci-dessous)</translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>can %1  pst %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
    <message>
        <source>⚠ %1/%2 found</source>
        <comment>PR review: of the events the change expects, this many are in the file</comment>
        <translation>⚠ %1/%2 trouvés</translation>
    </message>
</context>
<context>
    <name>PromptProfilesDialog</name>
    <message>
        <source>Prompt Profiles</source>
        <translation>Profils de prompt</translation>
    </message>
    <message>
        <source>Bind a system prompt override to one or more models. The
&apos;GPT-5.5 Decisive&apos; built-in adds a short &apos;commit-after-one-
paragraph&apos; rule for the GPT-5.5 family without affecting any
other model. Built-in profiles are read-only — duplicate to
edit. Use &quot;name*&quot; patterns to bind to a model family.</source>
        <translation>Associe un remplacement du prompt système à un ou plusieurs
modèles. Le profil intégré «&#xa0;GPT-5.5 Decisive&#xa0;» ajoute une courte règle
«&#xa0;valider après un paragraphe&#xa0;» pour la famille GPT-5.5 sans toucher aux
autres modèles. Les profils intégrés sont en lecture seule — dupliquez-les
pour les modifier. Utilisez des motifs «&#xa0;nom*&#xa0;» pour viser une famille de modèles.</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>Ajouter</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <translation>Dupliquer</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>Nom&#xa0;:</translation>
    </message>
    <message>
        <source>Append to default prompt (instead of replacing)</source>
        <translation>Ajouter au prompt par défaut (au lieu de le remplacer)</translation>
    </message>
    <message>
        <source>Checked: the editor&apos;s default system prompt is sent first, then
this profile&apos;s text is appended. Unchecked: this profile fully
replaces the default — use with care.</source>
        <translation>Coché&#xa0;: le prompt système par défaut de l&apos;éditeur est envoyé en premier, puis
le texte de ce profil lui est ajouté. Décoché&#xa0;: ce profil remplace entièrement
le prompt par défaut — à utiliser avec précaution.</translation>
    </message>
    <message>
        <source>Hide pitch-bend events from this model (schema-level)</source>
        <translation>Masquer les événements de pitch bend pour ce modèle (au niveau du schéma)</translation>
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
        <translation>Retire le type d&apos;événement pitch_bend du schéma d&apos;outils en mode agent
pour les modèles auxquels ce profil est associé, afin qu&apos;un modèle qui
écrit un bend factice au lieu des notes prévues ne puisse
plus le faire.
Sans effet en mode simple (il n&apos;y a pas de schéma d&apos;outils) et
sans effet sur les clients MCP, qui reçoivent toujours le schéma complet.
Désactivez-le si vous voulez que ce modèle écrive de vrais pitch bends ou
du vibrato.</translation>
    </message>
    <message>
        <source>System prompt body...
Tip: keep it short and rule-based. The AI sees this on every turn.</source>
        <translation>Corps du prompt système...
Astuce&#xa0;: restez bref et fondé sur des règles. L&apos;IA le voit à chaque tour.</translation>
    </message>
    <message>
        <source>Bind to models:</source>
        <translation>Associer aux modèles&#xa0;:</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>Modèle</translation>
    </message>
    <message>
        <source>Provider:Model pattern</source>
        <translation>Motif fournisseur:modèle</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>(All models)</source>
        <translation>(Tous les modèles)</translation>
    </message>
    <message>
        <source>New Profile</source>
        <translation>Nouveau profil</translation>
    </message>
    <message numerus="yes">
        <source>%n char(s) / ~%1</source>
        <translation>
            <numerusform>%n caractère / ~%1</numerusform>
            <numerusform>%n caractères / ~%1</numerusform>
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
        <translation>Les associations des profils intégrés sont en lecture seule. Dupliquez le profil pour les modifier.</translation>
    </message>
    <message>
        <source>%1  (custom)</source>
        <translation>%1  (personnalisé)</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1 (copie)</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI (abonnement ChatGPT)</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>Personnalisé</translation>
    </message>
    <message>
        <source>A profile can also be a task: instructions for a job that comes up again and again. Choose the task in the MidiPilot panel, and from then on a short request is enough. The text may tell the AI to ask you something first.</source>
        <translation>Un profil peut aussi être une tâche : des instructions pour un travail qui revient sans cesse. Choisissez la tâche dans le panneau MidiPilot, et une courte demande suffira ensuite. Le texte peut demander à l&apos;IA de vous poser d&apos;abord une question.</translation>
    </message>
    <message>
        <source>Applies:</source>
        <translation>S&apos;applique :</translation>
    </message>
    <message>
        <source>For the chosen models</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>Pour les modèles choisis</translation>
    </message>
    <message>
        <source>When I choose it as the task</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>Quand je le choisis comme tâche</translation>
    </message>
    <message>
        <source>For the chosen models: added on its own whenever one of them is used.
When I choose it as the task: added while it is the chosen task, whatever
the model - for MidiPilot and for connected MCP clients.</source>
        <translation>Pour les modèles choisis : ajouté automatiquement dès que l&apos;un d&apos;eux est utilisé.
Quand je le choisis comme tâche : ajouté tant que c&apos;est la tâche choisie, quel que soit
le modèle - pour MidiPilot et pour les clients MCP connectés.</translation>
    </message>
    <message>
        <source>Turn on FFXIV mode when this task is chosen</source>
        <translation>Activer le mode FFXIV quand cette tâche est choisie</translation>
    </message>
    <message>
        <source>Leaving the task does not turn FFXIV mode off again.</source>
        <translation>Quitter la tâche ne désactive pas le mode FFXIV.</translation>
    </message>
    <message>
        <source>(task)</source>
        <comment>mark behind a prompt profile&apos;s name</comment>
        <translation>(tâche)</translation>
    </message>
</context>
<context>
    <name>RecordDialog</name>
    <message>
        <source>Add to track: </source>
        <translation>Ajouter à la piste&#xa0;: </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>Comme sélectionné pour les nouveaux événements</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>Conserver le canal</translation>
    </message>
    <message>
        <source>Select events to add:</source>
        <translation>Sélectionnez les événements à ajouter&#xa0;:</translation>
    </message>
    <message>
        <source>Note on/off Events</source>
        <translation>Événements Note On/Off</translation>
    </message>
    <message>
        <source>Control Change Events</source>
        <translation>Événements Control Change</translation>
    </message>
    <message>
        <source>Pitch Bend Events</source>
        <translation>Événements Pitch Bend</translation>
    </message>
    <message>
        <source>Channel Pressure Events</source>
        <translation>Événements d&apos;aftertouch de canal</translation>
    </message>
    <message>
        <source>Key Pressure Events</source>
        <translation>Événements d&apos;aftertouch polyphonique</translation>
    </message>
    <message>
        <source>Program Change Events</source>
        <translation>Événements de changement de programme</translation>
    </message>
    <message>
        <source>System Exclusive Events</source>
        <translation>Événements System Exclusive</translation>
    </message>
    <message>
        <source>Tempo Change Events</source>
        <translation>Événements de changement de tempo</translation>
    </message>
    <message>
        <source>Time Signature Events</source>
        <translation>Événements de signature rythmique</translation>
    </message>
    <message>
        <source>Key Signature Events</source>
        <translation>Événements d&apos;armure</translation>
    </message>
    <message>
        <source>Text Events</source>
        <translation>Événements texte</translation>
    </message>
    <message>
        <source>Unknown Events</source>
        <translation>Événements inconnus</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <source>Added recorded events</source>
        <translation>Événements enregistrés ajoutés</translation>
    </message>
    <message>
        <source>Cancel?</source>
        <translation>Annuler&#xa0;?</translation>
    </message>
    <message>
        <source>Do you really want to cancel? The recorded events will be lost.</source>
        <translation>Voulez-vous vraiment annuler&#xa0;? Les événements enregistrés seront perdus.</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>Oui</translation>
    </message>
    <message>
        <source>No</source>
        <translation>Non</translation>
    </message>
    <message numerus="yes">
        <source>Add %n recorded event(s)</source>
        <translation>
            <numerusform>Ajouter %n événement enregistré</numerusform>
            <numerusform>Ajouter %n événements enregistrés</numerusform>
        </translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Add to channel: </source>
        <translation>Ajouter au canal&#xa0;: </translation>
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
        <translation>Un gestionnaire de tâches pour les modèles locaux. Zone claire&#xa0;: toute la machine - zone marquée&#xa0;: les modèles locaux (les serveurs ci-dessous, et l&apos;éditeur lui-même tant qu&apos;un de ses modèles est chargé ou en cours d&apos;exécution).</translation>
    </message>
    <message>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
    <message>
        <source>Memory</source>
        <translation>Mémoire</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Dedicated GPU memory</source>
        <translation>Mémoire GPU dédiée</translation>
    </message>
    <message>
        <source>Shared GPU memory</source>
        <translation>Mémoire GPU partagée</translation>
    </message>
    <message>
        <source>The busiest GPU engine, like the Task Manager counts it. Depending on the driver, CUDA work (the models) shows up as &quot;3D&quot;, &quot;Compute&quot; or &quot;CUDA&quot;.</source>
        <translation>Le moteur GPU le plus sollicité, tel que le compte le Gestionnaire des tâches. Selon le pilote, le travail CUDA (les modèles) apparaît comme «&#xa0;3D&#xa0;», «&#xa0;Compute&#xa0;» ou «&#xa0;CUDA&#xa0;».</translation>
    </message>
    <message>
        <source>Video memory on the graphics card (VRAM). Models that do not fit spill into shared GPU memory, which is much slower.</source>
        <translation>Mémoire vidéo de la carte graphique (VRAM). Les modèles qui n&apos;y tiennent pas débordent dans la mémoire GPU partagée, bien plus lente.</translation>
    </message>
    <message>
        <source>System memory the GPU borrows when its own memory is full.</source>
        <translation>Mémoire système que le GPU emprunte quand sa propre mémoire est pleine.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Model servers&lt;/b&gt;</source>
        <translation>&lt;b&gt;Serveurs de modèles&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Free Model Memory</source>
        <translation>Libérer la mémoire des modèles</translation>
    </message>
    <message>
        <source>The models that run inside the editor (MidiCreator, Song Plan) keep their memory for the next run. This lets go of it - the graphics card&apos;s too, apart from a small part the driver keeps until the editor is closed. The next run loads the model again. The transcriber gives its memory back after every job by itself.</source>
        <translation>Les modèles qui s&apos;exécutent dans l&apos;éditeur (MidiCreator, Song Plan) gardent leur mémoire pour la prochaine exécution. Ce bouton la libère - y compris celle de la carte graphique, hormis une petite part que le pilote conserve jusqu&apos;à la fermeture de l&apos;éditeur. La prochaine exécution recharge le modèle. Le transcripteur rend sa mémoire de lui-même après chaque tâche.</translation>
    </message>
    <message>
        <source>A generation is running - its model lets go of the memory when it ends.</source>
        <translation>Une génération est en cours - son modèle libère la mémoire à la fin.</translation>
    </message>
    <message>
        <source>The models let go of their memory. The next run loads them again.</source>
        <translation>Les modèles libèrent leur mémoire. La prochaine exécution les recharge.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Video memory by process&lt;/b&gt;</source>
        <translation>&lt;b&gt;Mémoire vidéo par processus&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Resource monitoring is only available on Windows for now.</source>
        <translation>La surveillance des ressources n&apos;est disponible que sous Windows pour l&apos;instant.</translation>
    </message>
    <message>
        <source>Starts when this tab is shown.</source>
        <translation>Démarre quand cet onglet est affiché.</translation>
    </message>
    <message>
        <source>Paused while this tab is not shown.</source>
        <translation>En pause tant que cet onglet n&apos;est pas affiché.</translation>
    </message>
    <message>
        <source>Updated every second while this tab is shown - the graphs show the last two minutes.</source>
        <translation>Actualisé chaque seconde tant que cet onglet est affiché - les graphiques montrent les deux dernières minutes.</translation>
    </message>
    <message>
        <source>midi-composer</source>
        <translation>midi-composer</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>serveur midi-composer</translation>
    </message>
    <message>
        <source>Orpheus</source>
        <translation>Orpheus</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>serveur Orpheus</translation>
    </message>
    <message>
        <source>its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC</source>
        <translation>ses modèles Space utilisent le Space Hugging Face (%1 = %2) - ils s&apos;exécutent là-bas, pas sur ce PC</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Par défaut</translation>
    </message>
    <message>
        <source>its Space models use %1 - a server on another machine</source>
        <translation>ses modèles Space utilisent %1 - un serveur sur une autre machine</translation>
    </message>
    <message>
        <source>%1 (local, not in use)</source>
        <translation>%1 (local, inutilisé)</translation>
    </message>
    <message>
        <source>To use it: Settings &gt; MIDI Models &gt; %1 = http://127.0.0.1:%2</source>
        <translation>Pour l&apos;utiliser&#xa0;: Paramètres &gt; Modèles MIDI &gt; %1 = http://127.0.0.1:%2</translation>
    </message>
    <message>
        <source>MidiPilot (%1)</source>
        <translation>MidiPilot (%1)</translation>
    </message>
    <message>
        <source>a remote service</source>
        <extracomment>shown after MidiPilot&apos;s name when its AI provider is not on this machine: &quot;MidiPilot (OpenAI) - a remote service&quot;</extracomment>
        <translation>un service distant</translation>
    </message>
    <message>
        <source>Ollama (profile &quot;%1&quot;)</source>
        <translation>Ollama (profil «&#xa0;%1&#xa0;»)</translation>
    </message>
    <message>
        <source>transcribing</source>
        <translation>transcription en cours</translation>
    </message>
    <message>
        <source>generating with %1</source>
        <translation>génération avec %1</translation>
    </message>
    <message>
        <source>a model stays loaded for the next run (Free Model Memory lets go of it)</source>
        <translation>un modèle reste chargé pour la prochaine exécution (Libérer la mémoire des modèles le libère)</translation>
    </message>
    <message>
        <source>no model loaded - the models marked (native) and the transcriber run here while they are used</source>
        <translation>aucun modèle chargé - les modèles marqués (natif) et le transcripteur s&apos;exécutent ici quand ils sont utilisés</translation>
    </message>
    <message>
        <source>%1 (models %2)</source>
        <translation>%1 (modèles %2)</translation>
    </message>
    <message>
        <source>%1%2 (models %3)</source>
        <translation>%1%2 (modèles %3)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory</source>
        <translation>Carte graphique&#xa0;: %1, %2 de mémoire vidéo</translation>
    </message>
    <message>
        <source>No GPU counters on this system (Windows 10 1709 or later reports them).</source>
        <translation>Aucun compteur GPU sur ce système (Windows 10 1709 ou ultérieur les fournit).</translation>
    </message>
    <message>
        <source>%1, PID %2</source>
        <translation>%1, PID %2</translation>
    </message>
    <message>
        <source>process</source>
        <translation>processus</translation>
    </message>
    <message>
        <source>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</source>
        <translation>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</translation>
    </message>
    <message>
        <source>Inside the editor</source>
        <translation>Dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>this window</source>
        <translation>cette fenêtre</translation>
    </message>
    <message>
        <source>A local copy runs on %1:%2 but is not in use</source>
        <translation>Une copie locale s&apos;exécute sur %1:%2 mais n&apos;est pas utilisée</translation>
    </message>
    <message>
        <source>on this PC</source>
        <extracomment>after a local server&apos;s address: &quot;127.0.0.1:7860 - on this PC&quot;</extracomment>
        <translation>sur ce PC</translation>
    </message>
    <message>
        <source>not running - start the local server</source>
        <translation>inactif - démarrez le serveur local</translation>
    </message>
    <message>
        <source>no model loaded</source>
        <translation>aucun modèle chargé</translation>
    </message>
    <message>
        <source>%1% on the GPU</source>
        <translation>%1% sur le GPU</translation>
    </message>
    <message>
        <source>No process reports video memory.</source>
        <translation>Aucun processus ne signale de mémoire vidéo.</translation>
    </message>
    <message>
        <source>another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)</source>
        <translation>une autre fenêtre MidiEditor AI (Libérer la mémoire des modèles dans son onglet Monitor libère ses modèles)</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every card; the graphs show the card that holds most of the models&apos; memory)</source>
        <translation>Carte graphique&#xa0;: %1, %2 de mémoire vidéo (aussi&#xa0;: %3 - la mémoire vidéo par processus compte toutes les cartes&#xa0;; les graphiques montrent la carte qui détient la plus grande part de la mémoire des modèles)</translation>
    </message>
    <message numerus="yes">
        <source>%1, PID %2 + %n child process(es)</source>
        <translation>
            <numerusform>%1, PID %2 + %n processus enfant</numerusform>
            <numerusform>%1, PID %2 + %n processus enfants</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ReturningPeerDialog</name>
    <message>
        <source>Returning peer</source>
        <translation>Participant de retour</translation>
    </message>
    <message>
        <source>&lt;i&gt;Latest commit:&lt;/i&gt; %1</source>
        <translation>&lt;i&gt;Dernier commit&#xa0;:&lt;/i&gt; %1</translation>
    </message>
    <message>
        <source>• &lt;b&gt;Accept all&lt;/b&gt; merges every hunk and broadcasts the result to the peer.&lt;br&gt;• &lt;b&gt;Review…&lt;/b&gt; lets you cherry-pick which hunks to keep (rejected ones are reverted on the peer side).&lt;br&gt;• &lt;b&gt;Reject&lt;/b&gt; disconnects %1 — their changes stay on their machine only.</source>
        <translation>• &lt;b&gt;Tout accepter&lt;/b&gt; fusionne chaque hunk et diffuse le résultat au participant.&lt;br&gt;• &lt;b&gt;Vérifier…&lt;/b&gt; vous permet de choisir les hunks à conserver (les hunks rejetés sont annulés côté participant).&lt;br&gt;• &lt;b&gt;Refuser&lt;/b&gt; déconnecte %1 — ses changements restent uniquement sur sa machine.</translation>
    </message>
    <message>
        <source>Reject</source>
        <translation>Refuser</translation>
    </message>
    <message>
        <source>Review…</source>
        <translation>Vérifier…</translation>
    </message>
    <message>
        <source>Accept all</source>
        <translation>Tout accepter</translation>
    </message>
    <message>
        <source>Reject merge</source>
        <translation>Refuser la fusion</translation>
    </message>
    <message>
        <source>Reason (optional, shown to %1):</source>
        <translation>Motif (facultatif, affiché à %1)&#xa0;:</translation>
    </message>
    <message>
        <source>Host dismissed the merge prompt.</source>
        <translation>L&apos;hôte a fermé l&apos;invite de fusion.</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1 wants to merge their changes into your session.&lt;/b&gt;&lt;br&gt;While they were away they made changes that you don&apos;t have:&lt;br&gt;&lt;b&gt;%n hunk(s)&lt;/b&gt; across the file.</source>
        <translation>
            <numerusform>&lt;b&gt;%1 souhaite fusionner ses changements dans votre session.&lt;/b&gt;&lt;br&gt;Pendant son absence, il a effectué des changements que vous n&apos;avez pas&#xa0;:&lt;br&gt;&lt;b&gt;%n hunk&lt;/b&gt; dans le fichier.</numerusform>
            <numerusform>&lt;b&gt;%1 souhaite fusionner ses changements dans votre session.&lt;/b&gt;&lt;br&gt;Pendant son absence, il a effectué des changements que vous n&apos;avez pas&#xa0;:&lt;br&gt;&lt;b&gt;%n hunks&lt;/b&gt; dans le fichier.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RtcRendezvousClient</name>
    <message>
        <source>Unsupported HTTP method: %1</source>
        <translation>Méthode HTTP non prise en charge&#xa0;: %1</translation>
    </message>
    <message>
        <source>invalid JSON response from rendezvous</source>
        <translation>réponse JSON non valide du rendezvous</translation>
    </message>
    <message>
        <source>rendezvous returned no code</source>
        <translation>le rendezvous n&apos;a renvoyé aucun code</translation>
    </message>
    <message>
        <source>session record expired on rendezvous</source>
        <translation>l&apos;enregistrement de la session a expiré sur le rendezvous</translation>
    </message>
    <message>
        <source>session expired on rendezvous</source>
        <translation>session expirée sur le rendezvous</translation>
    </message>
    <message>
        <source>code expired or not found</source>
        <translation>code expiré ou introuvable</translation>
    </message>
    <message>
        <source>code not found / session expired</source>
        <translation>code introuvable / session expirée</translation>
    </message>
    <message>
        <source>joinerId collision (retry with a fresh ID)</source>
        <translation>collision de joinerId (réessayez avec un nouvel ID)</translation>
    </message>
    <message>
        <source>session is full — host has reached the peer cap</source>
        <translation>la session est pleine — l&apos;hôte a atteint le nombre maximal de participants</translation>
    </message>
    <message>
        <source>timeout waiting for host answer (code %1)</source>
        <translation>délai dépassé en attendant la réponse de l&apos;hôte (code %1)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms (no response)</source>
        <translation>Délai dépassé après %1 ms (aucune réponse)</translation>
    </message>
    <message>
        <source>Timed out after %1 ms — %2</source>
        <translation>Délai dépassé après %1 ms — %2</translation>
    </message>
    <message>
        <source>Aborted</source>
        <translation>Interrompu</translation>
    </message>
    <message>
        <source>Rendezvous returned HTTP %1</source>
        <translation>Le rendezvous a renvoyé HTTP %1</translation>
    </message>
</context>
<context>
    <name>ScissorsTool</name>
    <message>
        <source>Split notes</source>
        <translation>Diviser les notes</translation>
    </message>
</context>
<context>
    <name>SelectTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Sélection modifiée</translation>
    </message>
</context>
<context>
    <name>SelectionNavigator</name>
    <message>
        <source>Tweak selection</source>
        <translation>Ajuster finement la sélection</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
</context>
<context>
    <name>SidImporter</name>
    <message>
        <source>SID Import - No Loop Detected</source>
        <translation>Import SID - aucune boucle détectée</translation>
    </message>
    <message>
        <source>No loop was detected in this tune, so it has no natural end (a SID plays forever).

How many seconds should be imported?
Tip: you can read the length from your SID player.</source>
        <translation>Aucune boucle n&apos;a été détectée dans ce morceau, il n&apos;a donc pas de fin naturelle (un SID joue indéfiniment).

Combien de secondes faut-il importer&#xa0;?
Astuce&#xa0;: vous pouvez lire la durée dans votre lecteur SID.</translation>
    </message>
</context>
<context>
    <name>SizeChangeTool</name>
    <message>
        <source>Change Event Duration</source>
        <translation>Modifier la durée de l&apos;événement</translation>
    </message>
</context>
<context>
    <name>SongBuilder</name>
    <message>
        <source>a second run</source>
        <extracomment>the run that fills a section&apos;s empty end (after the section&apos;s own run); inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;, as %3 into &quot;%1 - filled %2 with %3&quot;, as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>une deuxième exécution</translation>
    </message>
    <message>
        <source>a third run</source>
        <extracomment>the second run that fills a section&apos;s empty end; inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;</extracomment>
        <translation>une troisième exécution</translation>
    </message>
    <message>
        <source>The run that filled a section&apos;s end was cancelled - the section stays as it is; Resume continues with the next one.</source>
        <translation>L&apos;exécution qui a rempli la fin d&apos;une section a été annulée - la section reste telle quelle&#xa0;; Reprendre continue avec la suivante.</translation>
    </message>
    <message>
        <source>The generation was cancelled - Resume builds the section again.</source>
        <translation>La génération a été annulée - Reprendre construit à nouveau la section.</translation>
    </message>
    <message>
        <source>A song is being built - its next section needs the MIDI model. Wait until it is done, or stop it in the Song Plan tab.</source>
        <translation>Un morceau est en cours de création - sa prochaine section a besoin du modèle MIDI. Attendez la fin, ou arrêtez-le dans l&apos;onglet Song Plan.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.</source>
        <translation>Le planificateur est occupé par une demande de l&apos;onglet Song Plan - attendez la fin ou annulez-la là-bas.</translation>
    </message>
    <message>
        <source>The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.</source>
        <translation>Le planificateur est occupé par une demande émise par %1 - attendez la fin, ou annulez-la dans l&apos;onglet Song Plan.</translation>
    </message>
    <message>
        <source>Describe the style or the song first.</source>
        <translation>Décrivez d&apos;abord le style ou le morceau.</translation>
    </message>
    <message>
        <source>No language model - choose one in the Song Plan tab or set up MidiPilot&apos;s provider in the Settings.</source>
        <translation>Aucun modèle de langage - choisissez-en un dans l&apos;onglet Song Plan ou configurez le fournisseur de MidiPilot dans les Paramètres.</translation>
    </message>
    <message>
        <source>Planning the song with %1...</source>
        <translation>Planification du morceau avec %1...</translation>
    </message>
    <message>
        <source>Say what should change.</source>
        <translation>Dites ce qui doit changer.</translation>
    </message>
    <message>
        <source>Changing the plan with %1...</source>
        <translation>Modification du plan avec %1...</translation>
    </message>
    <message>
        <source>A song is already being built.</source>
        <translation>Un morceau est déjà en cours de création.</translation>
    </message>
    <message>
        <source>The plan is not valid.</source>
        <translation>Le plan n&apos;est pas valide.</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>Fenêtre principale indisponible.</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>Une génération est en cours - attendez qu&apos;elle se termine.</translation>
    </message>
    <message>
        <source>Song: %1</source>
        <translation>Morceau&#xa0;: %1</translation>
    </message>
    <message>
        <source>you pick the variants, the language model suggests</source>
        <translation>vous choisissez les variantes, le modèle de langage suggère</translation>
    </message>
    <message>
        <source>you pick the variants</source>
        <translation>vous choisissez les variantes</translation>
    </message>
    <message>
        <source>the language model picks the variants</source>
        <translation>le modèle de langage choisit les variantes</translation>
    </message>
    <message>
        <source>the score picks the variants</source>
        <translation>le score choisit les variantes</translation>
    </message>
    <message>
        <source>the Song Builder</source>
        <translation>le Song Builder</translation>
    </message>
    <message>
        <source>MIDI model: %1.</source>
        <translation>Modèle MIDI&#xa0;: %1.</translation>
    </message>
    <message>
        <source>MIDI model: %1; new material and bars with drums only: %2.</source>
        <translation>Modèle MIDI&#xa0;: %1&#xa0;; nouveau matériel et mesures avec batterie seule&#xa0;: %2.</translation>
    </message>
    <message>
        <source>There is no stopped song to continue.</source>
        <translation>Il n&apos;y a aucun morceau arrêté à reprendre.</translation>
    </message>
    <message>
        <source>Resumed with another MIDI model: %1.</source>
        <translation>Reprise avec un autre modèle MIDI&#xa0;: %1.</translation>
    </message>
    <message>
        <source>score %1: %2</source>
        <translation>score %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>L&apos;onglet du morceau a été fermé.</translation>
    </message>
    <message>
        <source>A band track of the song was removed - the build cannot continue.</source>
        <translation>Une piste de groupe du morceau a été supprimée - la création ne peut pas continuer.</translation>
    </message>
    <message>
        <source>Song: %1 (repeat of %2)</source>
        <translation>Morceau&#xa0;: %1 (répétition de %2)</translation>
    </message>
    <message>
        <source>repeat of %1</source>
        <translation>répétition de %1</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 with %5...</source>
        <translation>Section %1/%2&#xa0;: %3 - %4 avec %5...</translation>
    </message>
    <message>
        <source>new material</source>
        <translation>nouveau matériel</translation>
    </message>
    <message>
        <source>continued</source>
        <translation>prolongement</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - waits until this PC&apos;s processor or graphics card is free (%4)</source>
        <translation>Section %1/%2&#xa0;: %3 - attend que le processeur ou la carte graphique de ce PC soit libre (%4)</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the run for its last bars could not start (%4).</source>
        <translation>Section %1/%2&#xa0;: %3 - l&apos;exécution pour ses dernières mesures n&apos;a pas pu démarrer (%4).</translation>
    </message>
    <message>
        <source>no variants</source>
        <translation>aucune variante</translation>
    </message>
    <message>
        <source>score %1 (the only variant that fills the section): %2</source>
        <translation>score %1 (la seule variante qui remplit la section)&#xa0;: %2</translation>
    </message>
    <message>
        <source>score %1 (no AI pick - no language model): %2</source>
        <translation>score %1 (pas de choix de l&apos;IA - aucun modèle de langage)&#xa0;: %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the language model picks a variant...</source>
        <translation>Section %1/%2&#xa0;: %3 - le modèle de langage choisit une variante...</translation>
    </message>
    <message>
        <source>The plan could not be read: %1</source>
        <translation>Le plan n&apos;a pas pu être lu&#xa0;: %1</translation>
    </message>
    <message>
        <source>The language model&apos;s answer could not be read - no suggestion.</source>
        <translation>La réponse du modèle de langage n&apos;a pas pu être lue - aucune suggestion.</translation>
    </message>
    <message>
        <source>AI: %1</source>
        <translation>IA&#xa0;: %1</translation>
    </message>
    <message>
        <source>score %1 (AI answer unusable): %2</source>
        <translation>score %1 (réponse de l&apos;IA inutilisable)&#xa0;: %2</translation>
    </message>
    <message>
        <source>The language model could not suggest a variant: %1</source>
        <translation>Le modèle de langage n&apos;a pas pu suggérer de variante&#xa0;: %1</translation>
    </message>
    <message>
        <source>score %1 (AI error: %2)</source>
        <translation>score %1 (erreur de l&apos;IA&#xa0;: %2)</translation>
    </message>
    <message>
        <source>score %1 (v%2 had nothing to place): %3</source>
        <translation>score %1 (v%2 n&apos;avait rien à placer)&#xa0;: %3</translation>
    </message>
    <message>
        <source>%1: no variant had notes for the section - Resume generates it again.</source>
        <translation>%1&#xa0;: aucune variante n&apos;avait de notes pour la section - Reprendre la génère à nouveau.</translation>
    </message>
    <message>
        <source>Song: %1 (start of %2)</source>
        <translation>Morceau&#xa0;: %1 (début de %2)</translation>
    </message>
    <message>
        <source>Song: %1 (marker)</source>
        <translation>Morceau&#xa0;: %1 (marqueur)</translation>
    </message>
    <message>
        <source>Song: %1 (v%2)</source>
        <translation>Morceau&#xa0;: %1 (v%2)</translation>
    </message>
    <message>
        <source>another generation is running</source>
        <translation>une autre génération est en cours</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - no run for its empty end: %4</source>
        <translation>Section %1/%2&#xa0;: %3 - aucune exécution pour sa fin vide&#xa0;: %4</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.</source>
        <translation>Section %1/%2&#xa0;: %3 - %4 pour ses dernières mesures a échoué (%5)&#xa0;; la section reste telle quelle.</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 had nothing for its last bars.</source>
        <translation>Section %1/%2&#xa0;: %3 - %4 n&apos;a rien produit pour ses dernières mesures.</translation>
    </message>
    <message>
        <source>filled %1 with %2</source>
        <translation>remplissage de %1 avec %2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4</source>
        <translation>Section %1/%2&#xa0;: %3 - %4</translation>
    </message>
    <message>
        <source>Song: %1 (end, v%2)</source>
        <translation>Morceau&#xa0;: %1 (fin, v%2)</translation>
    </message>
    <message>
        <source>two more runs</source>
        <extracomment>inserted as %3 into &quot;%1 - filled %2 with %3&quot; and as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>deux exécutions de plus</translation>
    </message>
    <message>
        <source>a variation of %1</source>
        <translation>variation de %1</translation>
    </message>
    <message>
        <source>continues the song</source>
        <translation>prolonge le morceau</translation>
    </message>
    <message>
        <source>Keeps the selected variant for this section - the next section is built on it.</source>
        <translation>Conserve la variante sélectionnée pour cette section - la section suivante est construite dessus.</translation>
    </message>
    <message>
        <source>Let the Language Model Pick the Rest</source>
        <translation>Laisser le modèle de langage choisir le reste</translation>
    </message>
    <message>
        <source>Let the Score Pick the Rest</source>
        <translation>Laisser le score choisir le reste</translation>
    </message>
    <message>
        <source>The language model picks this section and the remaining ones - the build no longer waits.</source>
        <translation>Le modèle de langage choisit cette section et les suivantes - la création n&apos;attend plus.</translation>
    </message>
    <message>
        <source>The score picks this section and the remaining ones - the build no longer waits.</source>
        <translation>Le score choisit cette section et les suivantes - la création n&apos;attend plus.</translation>
    </message>
    <message>
        <source>No section waits for a pick.</source>
        <translation>Aucune section n&apos;attend un choix.</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>La variante %1 n&apos;existe pas.</translation>
    </message>
    <message>
        <source>v%1 has nothing for the section&apos;s instruments - pick another one.</source>
        <translation>v%1 n&apos;a rien pour les instruments de la section - choisissez-en une autre.</translation>
    </message>
    <message>
        <source>your pick</source>
        <extracomment>why a variant was kept: the user chose it; inserted as the last argument into &quot;compose (%1) v%2 - %3&quot;, &quot;variation of %1 (%2) v%3 - %4&quot; and &quot;continue (%1) v%2 - %3&quot;</extracomment>
        <translation>votre choix</translation>
    </message>
    <message>
        <source>New variants could not be made (%1); the earlier ones wait for your pick again.</source>
        <translation>De nouvelles variantes n&apos;ont pas pu être créées (%1)&#xa0;; les précédentes attendent à nouveau votre choix.</translation>
    </message>
    <message>
        <source>The language model picks the remaining sections.</source>
        <translation>Le modèle de langage choisit les sections restantes.</translation>
    </message>
    <message>
        <source>The score picks the remaining sections.</source>
        <translation>Le score choisit les sections restantes.</translation>
    </message>
    <message numerus="yes">
        <source>the last %n bar(s)</source>
        <translation>
            <numerusform>%n dernière mesure</numerusform>
            <numerusform>%n dernières mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Building &quot;%1&quot; for %2: %n section(s), %3 (weirdness %4%, accuracy %5%, %6).</source>
        <translation>
            <numerusform>Création de «&#xa0;%1&#xa0;» pour %2&#xa0;: %n section, %3 (étrangeté %4%, précision %5%, %6).</numerusform>
            <numerusform>Création de «&#xa0;%1&#xa0;» pour %2&#xa0;: %n sections, %3 (étrangeté %4%, précision %5%, %6).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Building &quot;%1&quot; for %2: %n section(s), %3</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 (%n bar(s))...</source>
        <translation>
            <numerusform>Section %1/%2&#xa0;: %3 (%n mesure)...</numerusform>
            <numerusform>Section %1/%2&#xa0;: %3 (%n mesures)...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; more runs continue it to the end.</source>
        <translation>
            <numerusform>Section %1/%2&#xa0;: %3 - une exécution du modèle écrit environ %4 mesures sur %n mesure de la section pour %5&#xa0;; d&apos;autres exécutions la prolongent jusqu&apos;à la fin.</numerusform>
            <numerusform>Section %1/%2&#xa0;: %3 - une exécution du modèle écrit environ %4 mesures sur %n mesures de la section pour %5&#xa0;; d&apos;autres exécutions la prolongent jusqu&apos;à la fin.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>one run of the model writes about %4 of its %n bar(s) for %5</comment>
        <translation>
            <numerusform>%n voix</numerusform>
            <numerusform>%n voix</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; the last bars may stay empty (shorter sections or fewer instruments fill them).</source>
        <translation>
            <numerusform>Section %1/%2&#xa0;: %3 - une exécution du modèle écrit environ %4 mesures sur %n mesure de la section pour %5&#xa0;; les dernières mesures peuvent rester vides (des sections plus courtes ou moins d&apos;instruments les remplissent).</numerusform>
            <numerusform>Section %1/%2&#xa0;: %3 - une exécution du modèle écrit environ %4 mesures sur %n mesures de la section pour %5&#xa0;; les dernières mesures peuvent rester vides (des sections plus courtes ou moins d&apos;instruments les remplissent).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it from bar %5 with %6...</source>
        <translation>
            <numerusform>Section %1/%2&#xa0;: %3 - %n dernière mesure est restée vide&#xa0;; %4 la prolonge à partir de la mesure %5 avec %6...</numerusform>
            <numerusform>Section %1/%2&#xa0;: %3 - %n dernières mesures sont restées vides&#xa0;; %4 la prolonge à partir de la mesure %5 avec %6...</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 filled %2 of its %n empty bar(s) at the end</source>
        <translation>
            <numerusform>%1 a rempli %2 sur %n mesure vide à la fin</numerusform>
            <numerusform>%1 a rempli %2 sur %n mesures vides à la fin</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - %n variant(s) wait for your pick (listen to them in the pick window).</source>
        <translation>
            <numerusform>Section %1/%2&#xa0;: %3 - %n variante attend votre choix (écoutez-la dans la fenêtre de choix).</numerusform>
            <numerusform>Section %1/%2&#xa0;: %3 - %n variantes attendent votre choix (écoutez-les dans la fenêtre de choix).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Section %1/%2: %3&lt;/b&gt; - %n bar(s) from bar %4, %5. Listen to the variants, then use one.</source>
        <translation>
            <numerusform>&lt;b&gt;Section %1/%2&#xa0;: %3&lt;/b&gt; - %n mesure à partir de la mesure %4, %5. Écoutez les variantes, puis utilisez-en une.</numerusform>
            <numerusform>&lt;b&gt;Section %1/%2&#xa0;: %3&lt;/b&gt; - %n mesures à partir de la mesure %4, %5. Écoutez les variantes, puis utilisez-en une.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1. %2 (bars %3-%4, %n note(s)): %5</source>
        <translation>
            <numerusform>%1. %2 (mesures %3-%4, %n note)&#xa0;: %5</numerusform>
            <numerusform>%1. %2 (mesures %3-%4, %n notes)&#xa0;: %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot; is done: %n section(s), %2, about %3:%4.</source>
        <translation>
            <numerusform>«&#xa0;%1&#xa0;» est terminé&#xa0;: %n section, %2, environ %3:%4.</numerusform>
            <numerusform>«&#xa0;%1&#xa0;» est terminé&#xa0;: %n sections, %2, environ %3:%4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>&quot;%1&quot; is done: %n section(s), %2</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>à partir de sa mesure %1 (décompte ignoré), %2</translation>
    </message>
    <message>
        <source>compose (%1) v%2 - %3</source>
        <translation>composition (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>variation of %1 (%2) v%3 - %4</source>
        <translation>variation de %1 (%2) v%3 - %4</translation>
    </message>
    <message>
        <source>continue (%1) v%2 - %3</source>
        <translation>prolongement (%1) v%2 - %3</translation>
    </message>
    <message>
        <source>%1 - left out (no track of the band for it): %2</source>
        <translation>%1 - omis (aucune piste du groupe pour cela)&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 (an undo step of its own: the song was edited meanwhile)</source>
        <translation>%1 (une étape d&apos;annulation à part&#xa0;: le morceau a été modifié entre-temps)</translation>
    </message>
    <message>
        <source>%1 - filled %2 with %3</source>
        <translation>%1 - remplissage de %2 avec %3</translation>
    </message>
    <message numerus="yes">
        <source>%1 - %2 filled %n more bar(s)</source>
        <translation>
            <numerusform>%1 - %n mesure de plus remplie par %2</numerusform>
            <numerusform>%1 - %n mesures de plus remplies par %2</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty: one run of the model writes about %3 for this band</source>
        <translation>
            <numerusform>%1 - les %2 dernières mesures (sur %n mesure) sont vides&#xa0;: une exécution du modèle écrit environ %3 pour ce groupe</numerusform>
            <numerusform>%1 - les %2 dernières mesures (sur %n mesures) sont vides&#xa0;: une exécution du modèle écrit environ %3 pour ce groupe</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>one run of the model writes about %3 for this band</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty</source>
        <translation>
            <numerusform>%1 - les %2 dernières mesures (sur %n mesure) sont vides</numerusform>
            <numerusform>%1 - les %2 dernières mesures (sur %n mesures) sont vides</numerusform>
        </translation>
    </message>
    <message>
        <source>your pick - the language model&apos;s too: %1</source>
        <translation>votre choix - celui du modèle de langage aussi&#xa0;: %1</translation>
    </message>
    <message>
        <source>your pick (the language model suggested v%1: %2)</source>
        <translation>votre choix (le modèle de langage avait suggéré v%1&#xa0;: %2)</translation>
    </message>
    <message>
        <source>your pick (the score&apos;s: v%1)</source>
        <translation>votre choix (celui du score&#xa0;: v%1)</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) were filled to their end by more runs.</source>
        <translation>
            <numerusform>%n section a été remplie jusqu&apos;à sa fin par d&apos;autres exécutions.</numerusform>
            <numerusform>%n sections ont été remplies jusqu&apos;à leur fin par d&apos;autres exécutions.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) end with empty bars - the list says which.</source>
        <translation>
            <numerusform>%n section se termine par des mesures vides - la liste indique laquelle.</numerusform>
            <numerusform>%n sections se terminent par des mesures vides - la liste indique lesquelles.</numerusform>
        </translation>
    </message>
    <message>
        <source>repeat of %1 (%2)</source>
        <translation>répétition de %1 (%2)</translation>
    </message>
</context>
<context>
    <name>SongPlan</name>
    <message>
        <source>no notes</source>
        <translation>aucune note</translation>
    </message>
    <message>
        <source>no notes for the section&apos;s instruments</source>
        <translation>aucune note pour les instruments de la section</translation>
    </message>
    <message>
        <source>drums no</source>
        <translation>batterie non</translation>
    </message>
    <message>
        <source>no kick</source>
        <extracomment>one thing the drums of a variant lack; these items form the list in &quot;drums %1&quot;</extracomment>
        <translation>pas de grosse caisse</translation>
    </message>
    <message>
        <source>no snare</source>
        <translation>pas de caisse claire</translation>
    </message>
    <message>
        <source>no hats/cymbals</source>
        <translation>pas de charleys/cymbales</translation>
    </message>
    <message>
        <source>drums yes</source>
        <translation>batterie oui</translation>
    </message>
    <message>
        <source>drums %1</source>
        <comment>what the drums of a variant lack: a list</comment>
        <translation>batterie %1</translation>
    </message>
    <message>
        <source>channel %1</source>
        <translation>canal %1</translation>
    </message>
    <message>
        <source>%1 doubles %2 %3%</source>
        <translation>%1 double %2 %3%</translation>
    </message>
    <message>
        <source>lead missing</source>
        <extracomment>the requested lead instrument plays nothing; one item of a variant&apos;s score summary (the list that starts with &quot;covers %1/%2 bars, %3/%4 instruments&quot;)</extracomment>
        <translation>lead absent</translation>
    </message>
    <message>
        <source>no lead</source>
        <translation>pas de lead</translation>
    </message>
    <message>
        <source>lead plays chords, in %1/%2 bars</source>
        <translation>le lead joue des accords, sur %1/%2 mesures</translation>
    </message>
    <message>
        <source>lead plays chords</source>
        <translation>le lead joue des accords</translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure, in %3/%4 bars)</source>
        <translation>
            <numerusform>mélodie du lead %1% (%n hauteur, boucle sur une figure de %2 notes, sur %3/%4 mesures)</numerusform>
            <numerusform>mélodie du lead %1% (%n hauteurs, boucle sur une figure de %2 notes, sur %3/%4 mesures)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure)</source>
        <translation>
            <numerusform>mélodie du lead %1% (%n hauteur, boucle sur une figure de %2 notes)</numerusform>
            <numerusform>mélodie du lead %1% (%n hauteurs, boucle sur une figure de %2 notes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), in %2/%3 bars)</source>
        <translation>
            <numerusform>mélodie du lead %1% (%n hauteur, sur %2/%3 mesures)</numerusform>
            <numerusform>mélodie du lead %1% (%n hauteurs, sur %2/%3 mesures)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es))</source>
        <translation>
            <numerusform>mélodie du lead %1% (%n hauteur)</numerusform>
            <numerusform>mélodie du lead %1% (%n hauteurs)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive, loops a %1-note figure</source>
        <translation>
            <numerusform>lead %n hauteur, répétitif, boucle sur une figure de %1 notes</numerusform>
            <numerusform>lead %n hauteurs, répétitif, boucle sur une figure de %1 notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive</source>
        <translation>
            <numerusform>lead %n hauteur, répétitif</numerusform>
            <numerusform>lead %n hauteurs, répétitif</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), loops a %1-note figure</source>
        <translation>
            <numerusform>lead %n hauteur, boucle sur une figure de %1 notes</numerusform>
            <numerusform>lead %n hauteurs, boucle sur une figure de %1 notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es)</source>
        <translation>
            <numerusform>lead %n hauteur</numerusform>
            <numerusform>lead %n hauteurs</numerusform>
        </translation>
    </message>
    <message>
        <source>first section: the lead is missing</source>
        <translation>première section&#xa0;: le lead est absent</translation>
    </message>
    <message>
        <source>first section: the lead plays chords</source>
        <translation>première section&#xa0;: le lead joue des accords</translation>
    </message>
    <message numerus="yes">
        <source>first section: the lead has only %n pitch(es)</source>
        <translation>
            <numerusform>première section&#xa0;: le lead n&apos;a que %n hauteur</numerusform>
            <numerusform>première section&#xa0;: le lead n&apos;a que %n hauteurs</numerusform>
        </translation>
    </message>
    <message>
        <source>covers %1/%2 bars, %3/%4 instruments</source>
        <translation>couvre %1/%2 mesures, %3/%4 instruments</translation>
    </message>
    <message>
        <source>%1% in key</source>
        <translation>%1% dans la tonalité</translation>
    </message>
    <message>
        <source>fits the song %1%</source>
        <translation>colle au morceau à %1%</translation>
    </message>
    <message>
        <source>%1% off the grid</source>
        <translation>%1% hors grille</translation>
    </message>
    <message>
        <source>a list</source>
        <extracomment>a value of the plan that was a list (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>une liste</translation>
    </message>
    <message>
        <source>an object</source>
        <extracomment>a value of the plan that was an object (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>un objet</translation>
    </message>
    <message>
        <source>%1 %2 is not a number - %3</source>
        <translation>%1 %2 n&apos;est pas un nombre - %3</translation>
    </message>
    <message>
        <source>%1 %2 read as %3</source>
        <translation>%1 %2 lu comme %3</translation>
    </message>
    <message>
        <source>%1 %2 is not true or false - %3</source>
        <translation>%1 %2 n&apos;est pas vrai ou faux - %3</translation>
    </message>
    <message>
        <source>%1 %2 clamped to %3</source>
        <translation>%1 %2 limité à %3</translation>
    </message>
    <message>
        <source>No JSON object found in the plan.</source>
        <translation>Aucun objet JSON trouvé dans le plan.</translation>
    </message>
    <message>
        <source>The plan is not valid JSON: %1</source>
        <translation>Le plan n&apos;est pas un JSON valide&#xa0;: %1</translation>
    </message>
    <message>
        <source>time signature &quot;%1&quot; not available - 4/4</source>
        <translation>signature rythmique «&#xa0;%1&#xa0;» indisponible - 4/4</translation>
    </message>
    <message>
        <source>key &quot;%1&quot; not understood - auto</source>
        <translation>tonalité «&#xa0;%1&#xa0;» non comprise - auto</translation>
    </message>
    <message>
        <source>band entry %1 is not a GM program 0-127 - dropped</source>
        <translation>l&apos;entrée de groupe %1 n&apos;est pas un programme GM 0-127 - ignorée</translation>
    </message>
    <message>
        <source>instrument %1 listed twice - once is kept</source>
        <translation>instrument %1 listé deux fois - un seul est conservé</translation>
    </message>
    <message>
        <source>more than %1 band instruments - the rest dropped</source>
        <translation>plus de %1 instruments de groupe - le reste est ignoré</translation>
    </message>
    <message>
        <source>The plan needs a band: &quot;band&quot;: [GM program numbers].</source>
        <translation>Le plan a besoin d&apos;un groupe&#xa0;: &quot;band&quot;: [numéros de programmes GM].</translation>
    </message>
    <message>
        <source>lead %1 is not a GM program 0-127 - no lead</source>
        <translation>le lead %1 n&apos;est pas un programme GM 0-127 - pas de lead</translation>
    </message>
    <message>
        <source>lead %1 was not in the band - added</source>
        <translation>le lead %1 n&apos;était pas dans le groupe - ajouté</translation>
    </message>
    <message>
        <source>lead %1 is not in the full band - no lead</source>
        <translation>le lead %1 n&apos;est pas dans le groupe complet - pas de lead</translation>
    </message>
    <message>
        <source>drum kit &quot;%1&quot; not available - Standard</source>
        <translation>kit de batterie «&#xa0;%1&#xa0;» indisponible - Standard</translation>
    </message>
    <message>
        <source>The plan has no sections.</source>
        <translation>Le plan n&apos;a aucune section.</translation>
    </message>
    <message>
        <source>more than %1 sections - the rest dropped</source>
        <translation>plus de %1 sections - le reste est ignoré</translation>
    </message>
    <message>
        <source>%1: source &quot;%2&quot; unknown - compose</source>
        <translation>%1&#xa0;: source «&#xa0;%2&#xa0;» inconnue - composer</translation>
    </message>
    <message>
        <source>%1: instrument %2 is not in the band - dropped</source>
        <translation>%1&#xa0;: l&apos;instrument %2 n&apos;est pas dans le groupe - ignoré</translation>
    </message>
    <message>
        <source>%1 repeats &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 répète «&#xa0;%2&#xa0;», qui n&apos;est pas une section antérieure - prolonger</translation>
    </message>
    <message>
        <source>%1 varies &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 varie «&#xa0;%2&#xa0;», qui n&apos;est pas une section antérieure - prolonger</translation>
    </message>
    <message>
        <source>%1 is the first section - compose (nothing to continue yet)</source>
        <translation>%1 est la première section - composer (rien à prolonger pour l&apos;instant)</translation>
    </message>
    <message numerus="yes">
        <source>the plan has %1 bars - at most %2: the last %n section(s) dropped</source>
        <translation>
            <numerusform>le plan compte %1 mesures - %2 au maximum&#xa0;: %n dernière section ignorée</numerusform>
            <numerusform>le plan compte %1 mesures - %2 au maximum&#xa0;: les %n dernières sections ignorées</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SongPlanWidget</name>
    <message>
        <source>The fields show what %1 asked for. &lt;a href=&quot;restore&quot;&gt;Restore your description&lt;/a&gt;</source>
        <translation>Les champs montrent ce que %1 a demandé. &lt;a href=&quot;restore&quot;&gt;Restaurer votre description&lt;/a&gt;</translation>
    </message>
    <message>
        <source>A song is being built from the plan on screen - the new plan waits in &lt;b&gt;Recent plans&lt;/b&gt;; load it from there after the build.</source>
        <translation>Un morceau est en cours de création à partir du plan affiché - le nouveau plan attend dans &lt;b&gt;Plans récents&lt;/b&gt;&#xa0;; chargez-le depuis là après la création.</translation>
    </message>
    <message>
        <source>Plan ready. Check it, change it in the chat line or the JSON, then build.</source>
        <translation>Plan prêt. Vérifiez-le, modifiez-le dans la ligne de chat ou le JSON, puis créez le morceau.</translation>
    </message>
    <message>
        <source>Planner failed: %1</source>
        <translation>Échec du planificateur&#xa0;: %1</translation>
    </message>
    <message>
        <source>Planner: the plan request was cancelled.</source>
        <translation>Planificateur&#xa0;: la demande de plan a été annulée.</translation>
    </message>
    <message>
        <source>The plan request was cancelled - the plan on screen is unchanged.</source>
        <translation>La demande de plan a été annulée - le plan affiché est inchangé.</translation>
    </message>
    <message>
        <source>the Song Plan tab</source>
        <translation>l&apos;onglet Song Plan</translation>
    </message>
    <message>
        <source>Stopped: %1</source>
        <translation>Arrêté&#xa0;: %1</translation>
    </message>
    <message>
        <source>Build stopped: %1</source>
        <translation>Création arrêtée&#xa0;: %1</translation>
    </message>
    <message>
        <source>
For your own GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models, then Resume - or choose a model on this PC as MIDI model and Resume.</source>
        <translation>
Pour votre propre quota GPU, ajoutez un profil Hugging Face dans Paramètres &gt; MidiPilot AI (URL de base https://router.huggingface.co/v1) et choisissez-le dans Paramètres &gt; Modèles MIDI, puis Reprendre - ou choisissez un modèle sur ce PC comme modèle MIDI et Reprendre.</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now. Resume goes on once it is back, or at once with a model on this PC chosen as MIDI model - while the song&apos;s tab stays open (a build cannot be resumed after the editor restarts).</source>
        <translation>
Le quota GPU de votre compte Hugging Face est épuisé pour le moment. Reprendre continue dès qu&apos;il est de retour, ou immédiatement avec un modèle sur ce PC choisi comme modèle MIDI - tant que l&apos;onglet du morceau reste ouvert (une création ne peut pas être reprise après le redémarrage de l&apos;éditeur).</translation>
    </message>
    <message>
        <source>Stopped by you.</source>
        <translation>Arrêté par vous.</translation>
    </message>
    <message>
        <source>Stopped. Resume goes on from there: a section that was being generated is generated again, a waiting pick offers the same variants again.</source>
        <translation>Arrêté. Reprendre continue à partir de là&#xa0;: une section en cours de génération est générée à nouveau, un choix en attente propose à nouveau les mêmes variantes.</translation>
    </message>
    <message>
        <source>Describe a song: a language model plans it, the MIDI model composes it section by section.</source>
        <translation>Décrivez un morceau&#xa0;: un modèle de langage le planifie, le modèle MIDI le compose section par section.</translation>
    </message>
    <message>
        <source>Song</source>
        <translation>Morceau</translation>
    </message>
    <message>
        <source>The language model that plans the song, changes the plan and picks the variants - independent of MidiPilot&apos;s. The list shows the provider profiles of Settings &gt; MidiPilot AI with their model and favourites; the keys stay there.</source>
        <translation>Le modèle de langage qui planifie le morceau, modifie le plan et choisit les variantes - indépendant de celui de MidiPilot. La liste montre les profils de fournisseur de Paramètres &gt; MidiPilot AI avec leur modèle et leurs favoris&#xa0;; les clés y restent.</translation>
    </message>
    <message>
        <source>Language model:</source>
        <translation>Modèle de langage&#xa0;:</translation>
    </message>
    <message>
        <source>pirate metal, accordion and fiddle, fast shanty feel</source>
        <translation>metal pirate, accordéon et violon folk, ambiance de chanson de marins rapide</translation>
    </message>
    <message>
        <source>Style:</source>
        <translation>Style&#xa0;:</translation>
    </message>
    <message>
        <source>An upbeat anthem about a storm at sea: a lonely accordion intro, a big singalong chorus, a heavy breakdown before the last chorus.</source>
        <translation>Un hymne entraînant sur une tempête en mer&#xa0;: une intro d&apos;accordéon solitaire, un grand refrain à chanter en chœur, un breakdown lourd avant le dernier refrain.</translation>
    </message>
    <message>
        <source>Song:</source>
        <translation>Morceau&#xa0;:</translation>
    </message>
    <message>
        <source>no synths, no slow ballad parts</source>
        <translation>pas de synthés, pas de passages de ballade lente</translation>
    </message>
    <message>
        <source>The planner leaves these out, and the variant picker avoids them. The MIDI model itself reads no text.</source>
        <translation>Le planificateur les écarte, et le sélecteur de variantes les évite. Le modèle MIDI lui-même ne lit aucun texte.</translation>
    </message>
    <message>
        <source>Exclude:</source>
        <translation>Exclure&#xa0;:</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>Durée</translation>
    </message>
    <message>
        <source> min</source>
        <translation> min</translation>
    </message>
    <message>
        <source>About how long the song should be.</source>
        <translation>Durée approximative du morceau.</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>Weirdness</source>
        <translation>Étrangeté</translation>
    </message>
    <message>
        <source>How adventurous the generator is: its temperature, top-p and top-k per section (and how unusual the planner may get).</source>
        <translation>Degré d&apos;audace du générateur&#xa0;: sa température, top-p et top-k par section (et à quel point le planificateur peut s&apos;éloigner des sentiers battus).</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Précision</translation>
    </message>
    <message>
        <source>How strictly each section must have the wanted instruments, stay in key and fit the style when one of its variants is picked.</source>
        <translation>Degré d&apos;exigence pour que chaque section ait les instruments voulus, reste dans la tonalité et corresponde au style lorsqu&apos;une de ses variantes est choisie.</translation>
    </message>
    <message>
        <source>Create plan</source>
        <translation>Créer le plan</translation>
    </message>
    <message>
        <source>Planner</source>
        <translation>Planificateur</translation>
    </message>
    <message>
        <source>What the language model is asked and what it answers: your request, its thinking (when the provider sends a summary) and every section as soon as it is written</source>
        <translation>Ce qui est demandé au modèle de langage et ce qu&apos;il répond&#xa0;: votre demande, sa réflexion (quand le fournisseur envoie un résumé) et chaque section dès qu&apos;elle est écrite</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>Effacer</translation>
    </message>
    <message>
        <source>Empties the planner&apos;s conversation (the plan stays) - not while the planner writes</source>
        <translation>Vide la conversation du planificateur (le plan reste) - pas pendant que le planificateur écrit</translation>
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
        <translation>Section</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>Mesures</translation>
    </message>
    <message>
        <source>Result</source>
        <extracomment>column header: what a built section came out as (its bars and notes)</extracomment>
        <translation>Résultat</translation>
    </message>
    <message>
        <source>How</source>
        <extracomment>column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)</extracomment>
        <translation>Méthode</translation>
    </message>
    <message>
        <source>Change the plan, e.g. &quot;longer chorus, add a breakdown after chorus 2&quot;</source>
        <translation>Modifier le plan, p. ex. «&#xa0;refrain plus long, ajouter un breakdown après le refrain 2&#xa0;»</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>Envoyer</translation>
    </message>
    <message>
        <source>Plan as JSON (editable)</source>
        <translation>Plan en JSON (modifiable)</translation>
    </message>
    <message>
        <source>The last plans - created, changed, built here or by MidiPilot or an MCP client. Picking one loads it; the plan on screen is kept in the list, also an edit that is not finished.</source>
        <translation>Les derniers plans - créés, modifiés, construits ici ou par MidiPilot ou un client MCP. En choisir un le charge&#xa0;; le plan affiché est conservé dans la liste, y compris une modification inachevée.</translation>
    </message>
    <message>
        <source>Loaded the plan &quot;%1&quot; from the recent plans.</source>
        <translation>Plan «&#xa0;%1&#xa0;» chargé depuis les plans récents.</translation>
    </message>
    <message>
        <source>Loaded an unfinished edit from the recent plans.</source>
        <translation>Modification inachevée chargée depuis les plans récents.</translation>
    </message>
    <message>
        <source>Build</source>
        <translation>Création</translation>
    </message>
    <message>
        <source>Variant pick:</source>
        <translation>Choix de variante&#xa0;:</translation>
    </message>
    <message>
        <source>The score picks</source>
        <translation>Le score choisit</translation>
    </message>
    <message>
        <source>The language model picks</source>
        <translation>Le modèle de langage choisit</translation>
    </message>
    <message>
        <source>You pick - listen first</source>
        <translation>Vous choisissez - écoutez d&apos;abord</translation>
    </message>
    <message>
        <source>You pick - the language model suggests</source>
        <translation>Vous choisissez - le modèle de langage suggère</translation>
    </message>
    <message>
        <source>Who picks each section&apos;s variant from the ones the MIDI model wrote:
- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - fast, no language-model calls;
- the language model: from the variants&apos; summaries and the section&apos;s intent;
- you: the build waits after every section and a window lists the variants - each one goes into the song for listening, on its own or with the song before it. The next section is built on the one you use. With &quot;the language model suggests&quot; its pick is marked.</source>
        <translation>Qui choisit la variante de chaque section parmi celles écrites par le modèle MIDI&#xa0;:
- le score&#xa0;: une heuristique (mesures couvertes, instruments, batterie, lead mélodique, tonalité) - rapide, sans appel au modèle de langage&#xa0;;
- le modèle de langage&#xa0;: d&apos;après les résumés des variantes et l&apos;intention de la section&#xa0;;
- vous&#xa0;: la création attend après chaque section et une fenêtre liste les variantes - chacune est placée dans le morceau pour l&apos;écoute, seule ou avec le morceau précédent. La section suivante est construite sur celle que vous utilisez. Avec «&#xa0;le modèle de langage suggère&#xa0;», son choix est marqué.</translation>
    </message>
    <message>
        <source>Pick Variant...</source>
        <translation>Choisir une variante...</translation>
    </message>
    <message>
        <source>Opens the pick window again - a section waits for your pick.</source>
        <translation>Rouvre la fenêtre de choix - une section attend votre choix.</translation>
    </message>
    <message>
        <source>MIDI model:</source>
        <translation>Modèle MIDI&#xa0;:</translation>
    </message>
    <message>
        <source>The model that writes the notes. With Orpheus (asigalov61) every continue and variation comes from Orpheus (10 variants, the strongest continuation) while new material (compose) comes from midi-composer (skytnt), which takes tempo, meter, key and instruments natively. &quot;As in the plan&quot; uses the plan&apos;s &quot;model&quot; field. Models marked &quot;(native)&quot; run inside the editor - choose them with &quot;Models...&quot;. An Orpheus model on this PC composes with a midi-composer model on this PC: install one too. The build&apos;s first line names the models and where they run.</source>
        <translation>Le modèle qui écrit les notes. Avec Orpheus (asigalov61), chaque prolongement et chaque variation vient d&apos;Orpheus (10 variantes, le prolongement le plus fort) tandis que le nouveau matériel (composer) vient de midi-composer (skytnt), qui prend nativement en charge tempo, métrique, tonalité et instruments. «&#xa0;Comme dans le plan&#xa0;» utilise le champ «&#xa0;model&#xa0;» du plan. Les modèles marqués «&#xa0;(natif)&#xa0;» s&apos;exécutent dans l&apos;éditeur - choisissez-les avec «&#xa0;Modèles...&#xa0;». Un modèle Orpheus sur ce PC compose avec un modèle midi-composer sur ce PC&#xa0;: installez-en un aussi. La première ligne de la création nomme les modèles et l&apos;endroit où ils s&apos;exécutent.</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modèles...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>Modèles exécutés dans l&apos;éditeur&#xa0;: téléchargement, recherche sur Hugging Face, ajout de votre propre dossier</translation>
    </message>
    <message>
        <source>Build song</source>
        <translation>Créer le morceau</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Ends the build at once: the section being generated is dropped (a run on a Space still counts against its GPU quota). A section whose end is being filled keeps what it has. With no build running it ends a plan request that is being written.</source>
        <translation>Termine la création aussitôt&#xa0;: la section en cours de génération est abandonnée (une exécution sur un Space compte toujours dans son quota GPU). Une section dont la fin est en cours de remplissage garde ce qu&apos;elle a. Sans création en cours, cela termine une demande de plan en cours d&apos;écriture.</translation>
    </message>
    <message>
        <source>Resume</source>
        <translation>Reprendre</translation>
    </message>
    <message>
        <source>Goes on where the build stopped, with the build&apos;s own plan and the MIDI model, variant pick, weirdness and accuracy shown now: the section that was being generated is generated again; a waiting pick offers the same variants again. Works while the song&apos;s tab stays open - a build cannot be resumed after the editor restarts.</source>
        <translation>Continue là où la création s&apos;est arrêtée, avec le plan propre à la création et le modèle MIDI, le choix de variante, l&apos;étrangeté et la précision affichés maintenant&#xa0;: la section en cours de génération est générée à nouveau&#xa0;; un choix en attente propose à nouveau les mêmes variantes. Fonctionne tant que l&apos;onglet du morceau reste ouvert - une création ne peut pas être reprise après le redémarrage de l&apos;éditeur.</translation>
    </message>
    <message>
        <source>Unfinished edit (not a valid plan): %1</source>
        <translation>Modification inachevée (plan non valide)&#xa0;: %1</translation>
    </message>
    <message>
        <source>Recent plans (%1)</source>
        <translation>Plans récents (%1)</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>As in the plan (midi-composer by default)</source>
        <translation>Comme dans le plan (midi-composer par défaut)</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s connection (%1)</source>
        <translation>Connexion de MidiPilot (%1)</translation>
    </message>
    <message>
        <source>Your description is back in the fields.</source>
        <translation>Votre description est revenue dans les champs.</translation>
    </message>
    <message>
        <source>Restored your description.</source>
        <translation>Description restaurée.</translation>
    </message>
    <message>
        <source>Planner (%1): planning &quot;%2&quot;...</source>
        <translation>Planificateur (%1)&#xa0;: planification de «&#xa0;%2&#xa0;»...</translation>
    </message>
    <message>
        <source>You: %1</source>
        <translation>Vous&#xa0;: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Not sent:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Non envoyé&#xa0;:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Planner: %1</source>
        <translation>Planificateur&#xa0;: %1</translation>
    </message>
    <message>
        <source>No plan yet - describe the song and click Create plan (or write the JSON).</source>
        <translation>Aucun plan pour l&apos;instant - décrivez le morceau et cliquez sur Créer le plan (ou écrivez le JSON).</translation>
    </message>
    <message>
        <source>&lt;b&gt;The plan has an error:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Le plan contient une erreur&#xa0;:&lt;/b&gt; %1</translation>
    </message>
    <message>
        <source>Corrected: %1</source>
        <translation>Corrigé&#xa0;: %1</translation>
    </message>
    <message>
        <source>repeat %1</source>
        <translation>répéter %1</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>prolonger</translation>
    </message>
    <message>
        <source>Create plan sends your description to the language model - its answer shows here while it is written.</source>
        <translation>Créer le plan envoie votre description au modèle de langage - sa réponse s&apos;affiche ici pendant qu&apos;elle s&apos;écrit.</translation>
    </message>
    <message>
        <source>You</source>
        <translation>Vous</translation>
    </message>
    <message>
        <source>%1 %2 %3</source>
        <translation>%1 %2 %3</translation>
    </message>
    <message>
        <source>Thinking</source>
        <translation>Réflexion</translation>
    </message>
    <message>
        <source>Nothing changed.</source>
        <translation>Rien n&apos;a changé.</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) changed or new.</source>
        <translation>
            <numerusform>%n section modifiée ou nouvelle.</numerusform>
            <numerusform>%n sections modifiées ou nouvelles.</numerusform>
        </translation>
    </message>
    <message>
        <source>Removed: %1.</source>
        <translation>Supprimé&#xa0;: %1.</translation>
    </message>
    <message>
        <source>Writing the plan... %1 s</source>
        <translation>Écriture du plan... %1 s</translation>
    </message>
    <message>
        <source>Thinking... %1 s</source>
        <translation>Réflexion... %1 s</translation>
    </message>
    <message>
        <source>Waiting for the language model... %1 s (it may think a while before it writes)</source>
        <translation>En attente du modèle de langage... %1 s (il peut réfléchir un moment avant d&apos;écrire)</translation>
    </message>
    <message>
        <source>The plan is not valid: %1</source>
        <translation>Le plan n&apos;est pas valide&#xa0;: %1</translation>
    </message>
    <message>
        <source>Pick a Variant - Song Plan</source>
        <translation>Choisir une variante - Song Plan</translation>
    </message>
    <message>
        <source>Resume continues the plan the build started with - the plan that was on screen is kept in Recent plans.</source>
        <translation>Reprendre continue le plan avec lequel la création a commencé - le plan qui était affiché est conservé dans Plans récents.</translation>
    </message>
    <message>
        <source>Resumed.</source>
        <translation>Repris.</translation>
    </message>
    <message>
        <source>Cancel plan</source>
        <translation>Annuler le plan</translation>
    </message>
    <message>
        <source>Ends the plan request that is being written - the plan on screen stays.</source>
        <translation>Termine la demande de plan en cours d&apos;écriture - le plan affiché reste.</translation>
    </message>
    <message>
        <source>Sends the description to the language model.</source>
        <translation>Envoie la description au modèle de langage.</translation>
    </message>
    <message>
        <source>Models on this PC run on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>Les modèles sur ce PC s&apos;exécutent sur&#xa0;: %1. &lt;a href=&quot;settings&quot;&gt;Paramètres...&lt;/a&gt;</translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.</source>
        <translation>
            <numerusform>Planificateur&#xa0;: plan prêt - %n section, %1&#xa0;; conservé dans les plans récents pendant la création.</numerusform>
            <numerusform>Planificateur&#xa0;: plan prêt - %n sections, %1&#xa0;; conservé dans les plans récents pendant la création.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Planner: plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1.</source>
        <translation>
            <numerusform>Planificateur&#xa0;: plan prêt - %n section, %1.</numerusform>
            <numerusform>Planificateur&#xa0;: plan prêt - %n sections, %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MIDI model: %n variant(s) in %1 s (seed %2).</source>
        <translation>
            <numerusform>Modèle MIDI&#xa0;: %n variante en %1 s (seed %2).</numerusform>
            <numerusform>Modèle MIDI&#xa0;: %n variantes en %1 s (seed %2).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - %n section(s), %2</source>
        <translation>
            <numerusform>%1 - %n section, %2</numerusform>
            <numerusform>%1 - %n sections, %2</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>%1 - %n section(s), %2</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>bars %1-%2, %n note(s)</source>
        <translation>
            <numerusform>mesures %1-%2, %n note</numerusform>
            <numerusform>mesures %1-%2, %n notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n generator run(s) (one per compose, continue and vary section) - repeats are copied.</source>
        <translation>
            <numerusform>%n exécution du générateur (une par section de composition, prolongement et variation) - les répétitions sont copiées.</numerusform>
            <numerusform>%n exécutions du générateur (une par section de composition, prolongement et variation) - les répétitions sont copiées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s))</source>
        <translation>
            <numerusform>varier %1 (%n première mesure)</numerusform>
            <numerusform>varier %1 (%n premières mesures)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Writing the plan...&lt;/b&gt; %1 - %2 BPM, %3, key %4, %n section(s) so far&lt;br&gt;Band: %5</source>
        <translation>
            <numerusform>&lt;b&gt;Écriture du plan...&lt;/b&gt; %1 - %2 BPM, %3, tonalité %4, %n section jusqu&apos;ici&lt;br&gt;Groupe&#xa0;: %5</numerusform>
            <numerusform>&lt;b&gt;Écriture du plan...&lt;/b&gt; %1 - %2 BPM, %3, tonalité %4, %n sections jusqu&apos;ici&lt;br&gt;Groupe&#xa0;: %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4, %n bar(s), about %5:%6&lt;br&gt;Band: %7</source>
        <translation>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalité %4, %n mesure, environ %5:%6&lt;br&gt;Groupe&#xa0;: %7</numerusform>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalité %4, %n mesures, environ %5:%6&lt;br&gt;Groupe&#xa0;: %7</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n mesure</numerusform>
            <numerusform>%n mesures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the changed plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Écriture du plan modifié - %n section jusqu&apos;ici... %1 s</numerusform>
            <numerusform>Écriture du plan modifié - %n sections jusqu&apos;ici... %1 s</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>Écriture du plan - %n section jusqu&apos;ici... %1 s</numerusform>
            <numerusform>Écriture du plan - %n sections jusqu&apos;ici... %1 s</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 + drums (%2) - lead: %3</source>
        <translation>%1 + batterie (%2) - lead&#xa0;: %3</translation>
    </message>
    <message>
        <source>%1 + drums (%2)</source>
        <translation>%1 + batterie (%2)</translation>
    </message>
    <message>
        <source>%1 - lead: %2</source>
        <translation>%1 - lead&#xa0;: %2</translation>
    </message>
    <message>
        <source>%1 Play it - every section is one undo step.</source>
        <comment>%1: what was built</comment>
        <translation>%1 Lancez la lecture - chaque section est une étape d&apos;annulation.</translation>
    </message>
    <message>
        <source>repeat %1 (%2)</source>
        <translation>répéter %1 (%2)</translation>
    </message>
    <message>
        <source>continue: %1 + drums</source>
        <translation>prolonger&#xa0;: %1 + batterie</translation>
    </message>
    <message>
        <source>continue: %1</source>
        <translation>prolonger&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2 + drums</source>
        <translation>
            <numerusform>varier %1 (%n première mesure)&#xa0;: %2 + batterie</numerusform>
            <numerusform>varier %1 (%n premières mesures)&#xa0;: %2 + batterie</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2</source>
        <translation>
            <numerusform>varier %1 (%n première mesure)&#xa0;: %2</numerusform>
            <numerusform>varier %1 (%n premières mesures)&#xa0;: %2</numerusform>
        </translation>
    </message>
    <message>
        <source>compose: %1 + drums</source>
        <translation>composer&#xa0;: %1 + batterie</translation>
    </message>
    <message>
        <source>compose: %1</source>
        <translation>composer&#xa0;: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4&lt;br&gt;Band: %5</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, tonalité %4&lt;br&gt;Groupe&#xa0;: %5</translation>
    </message>
    <message numerus="yes">
        <source>%1. &lt;b&gt;%2&lt;/b&gt; - %n bar(s), %3</source>
        <translation>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n mesure, %3</numerusform>
            <numerusform>%1. &lt;b&gt;%2&lt;/b&gt; - %n mesures, %3</numerusform>
        </translation>
    </message>
    <message>
        <source>changed: %1</source>
        <comment>a section of the plan</comment>
        <translation>modifiée&#xa0;: %1</translation>
    </message>
    <message>
        <source>new: %1</source>
        <comment>a section of the plan</comment>
        <translation>nouvelle&#xa0;: %1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt; (%1 s)</source>
        <translation>&lt;b&gt;Annulé&lt;/b&gt; (%1 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt;</source>
        <translation>&lt;b&gt;Annulé&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1 (%2 s)</source>
        <translation>&lt;b&gt;Échec&#xa0;:&lt;/b&gt; %1 (%2 s)</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;Échec&#xa0;:&lt;/b&gt; %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3 (%4 s).</source>
        <translation>
            <numerusform>&lt;b&gt;Plan prêt&lt;/b&gt; - %n section, %1, environ %2:%3 (%4 s).</numerusform>
            <numerusform>&lt;b&gt;Plan prêt&lt;/b&gt; - %n sections, %1, environ %2:%3 (%4 s).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3.</source>
        <translation>
            <numerusform>&lt;b&gt;Plan prêt&lt;/b&gt; - %n section, %1, environ %2:%3.</numerusform>
            <numerusform>&lt;b&gt;Plan prêt&lt;/b&gt; - %n sections, %1, environ %2:%3.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SplitChannelsDialog</name>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Répartir les canaux en pistes</translation>
    </message>
    <message>
        <source>This will create a separate track for each MIDI channel.
Track names are derived from GM Program Change events.</source>
        <translation>Cela crée une piste distincte pour chaque canal MIDI.
Les noms de piste sont déduits des événements de changement de programme GM.</translation>
    </message>
    <message>
        <source>Channels found</source>
        <translation>Canaux trouvés</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>Canal</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>Programme</translation>
    </message>
    <message>
        <source>Track Name</source>
        <translation>Nom de piste</translation>
    </message>
    <message>
        <source>Notes</source>
        <extracomment>column header: the number of notes in the channel</extracomment>
        <translation>Notes</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>Batterie</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Options</translation>
    </message>
    <message>
        <source>Keep Channel 9 (Drums) on original track</source>
        <translation>Garder le canal 9 (batterie) sur la piste d&apos;origine</translation>
    </message>
    <message>
        <source>When checked, drum events stay on the source track instead of getting their own track</source>
        <translation>Si cette case est cochée, les événements de batterie restent sur la piste source au lieu d&apos;avoir leur propre piste</translation>
    </message>
    <message>
        <source>Remove empty source track after split</source>
        <translation>Supprimer la piste source vide après la répartition</translation>
    </message>
    <message>
        <source>Deletes the original track if no events remain on it</source>
        <translation>Supprime la piste d&apos;origine s&apos;il n&apos;y reste aucun événement</translation>
    </message>
    <message>
        <source>New track position</source>
        <translation>Position des nouvelles pistes</translation>
    </message>
    <message>
        <source>Insert after source track</source>
        <translation>Insérer après la piste source</translation>
    </message>
    <message>
        <source>Insert at end of track list</source>
        <translation>Insérer à la fin de la liste des pistes</translation>
    </message>
    <message>
        <source>None (single drum track)</source>
        <translation>Aucun (une seule piste de batterie)</translation>
    </message>
    <message>
        <source>Drum Kit Preset</source>
        <translation>Préréglage de kit de batterie</translation>
    </message>
    <message>
        <source>Split Channel 9 (Drums) into separate tracks by instrument group:</source>
        <translation>Répartir le canal 9 (batterie) en pistes distinctes par groupe d&apos;instruments&#xa0;:</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>Séparer</translation>
    </message>
</context>
<context>
    <name>StandardTool</name>
    <message>
        <source>Selection changed</source>
        <translation>Sélection modifiée</translation>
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
        <translation>Début (timing)</translation>
    </message>
    <message>
        <source>Strength (ms):</source>
        <translation>Force (ms)&#xa0;:</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the start of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Décalage en millisecondes appliqué au début des notes.
Les valeurs positives font le strum du grave vers l&apos;aigu.
Les valeurs négatives font le strum de l&apos;aigu vers le grave.</translation>
    </message>
    <message>
        <source>Tension (-1.0 to 1.0):</source>
        <translation>Tension (-1.0 à 1.0)&#xa0;:</translation>
    </message>
    <message>
        <source>Controls the acceleration of the strum.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Contrôle l&apos;accélération du strum.
0 est linéaire.
Les valeurs positives accélèrent (départ lent, fin rapide).
Les valeurs négatives ralentissent (départ rapide, fin lente).</translation>
    </message>
    <message>
        <source>End (Timing)</source>
        <translation>Fin (timing)</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the end of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>Décalage en millisecondes appliqué à la fin des notes.
Les valeurs positives font le strum du grave vers l&apos;aigu.
Les valeurs négatives font le strum de l&apos;aigu vers le grave.</translation>
    </message>
    <message>
        <source>Controls the acceleration of the end offset.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>Contrôle l&apos;accélération du décalage de fin.
0 est linéaire.
Les valeurs positives accélèrent (départ lent, fin rapide).
Les valeurs négatives ralentissent (départ rapide, fin lente).</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>Vélocité</translation>
    </message>
    <message>
        <source>Strength:</source>
        <translation>Force&#xa0;:</translation>
    </message>
    <message>
        <source>Velocity change applied across the strum.
Positive: increases velocity (crescendo).
Negative: decreases velocity (diminuendo).</source>
        <translation>Variation de vélocité appliquée sur le strum.
Positive&#xa0;: augmente la vélocité (crescendo).
Négative&#xa0;: diminue la vélocité (diminuendo).</translation>
    </message>
    <message>
        <source>Tension:</source>
        <translation>Tension&#xa0;:</translation>
    </message>
    <message>
        <source>Controls the curve of velocity change.</source>
        <translation>Contrôle la courbe de variation de vélocité.</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Options</translation>
    </message>
    <message>
        <source>Preserve end</source>
        <translation>Conserver la fin</translation>
    </message>
    <message>
        <source>If checked, note endings are fixed, so changing start time changes note duration.
If unchecked, note duration is preserved (end moves with start).</source>
        <translation>Si cette case est cochée, les fins de notes sont fixes&#xa0;: modifier le début change donc la durée des notes.
Si elle est décochée, la durée des notes est conservée (la fin suit le début).</translation>
    </message>
    <message>
        <source>Alternate direction</source>
        <translation>Alterner le sens</translation>
    </message>
    <message>
        <source>If checked, strum direction alternates (Up, Down, Up...) for consecutive chords.</source>
        <translation>Si cette case est cochée, le sens du strum alterne (haut, bas, haut...) pour des accords consécutifs.</translation>
    </message>
    <message>
        <source>Relative strength (per note)</source>
        <translation>Force relative (par note)</translation>
    </message>
    <message>
        <source>If checked, the strength value is applied per note step (e.g. 0, 1s, 2s...).
If unchecked, strength is the total range (e.g. 0, 0.33s, 0.66s, 1s).</source>
        <translation>Si cette case est cochée, la valeur de force est appliquée par pas de note (p. ex. 0, 1s, 2s...).
Si elle est décochée, la force est la plage totale (p. ex. 0, 0.33s, 0.66s, 1s).</translation>
    </message>
    <message>
        <source>Strum across tracks</source>
        <translation>Strummer sur plusieurs pistes</translation>
    </message>
    <message>
        <source>If checked, selected notes from different tracks are treated as a single chord.
Notes keep their original track assignment.</source>
        <translation>Si cette case est cochée, les notes sélectionnées de pistes différentes sont traitées comme un seul accord.
Les notes gardent leur piste d&apos;origine.</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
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
        <translation>Strum des notes</translation>
    </message>
</context>
<context>
    <name>SystemPromptDialog</name>
    <message>
        <source>Load Default</source>
        <translation>Charger la valeur par défaut</translation>
    </message>
    <message>
        <source>Restore the hardcoded default for the current tab</source>
        <translation>Rétablit le prompt par défaut intégré pour l&apos;onglet actuel</translation>
    </message>
    <message>
        <source>Export to JSON</source>
        <translation>Exporter en JSON</translation>
    </message>
    <message>
        <source>Save all prompts to a JSON file</source>
        <translation>Enregistre tous les prompts dans un fichier JSON</translation>
    </message>
    <message>
        <source>Import from JSON</source>
        <translation>Importer depuis JSON</translation>
    </message>
    <message>
        <source>Load prompts from a JSON file</source>
        <translation>Charge les prompts depuis un fichier JSON</translation>
    </message>
    <message>
        <source>Reset All to Defaults</source>
        <translation>Tout rétablir par défaut</translation>
    </message>
    <message>
        <source>Restore all prompts to hardcoded defaults and delete the JSON file</source>
        <translation>Rétablit tous les prompts aux valeurs par défaut intégrées et supprime le fichier JSON</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <source>Reset to Defaults</source>
        <translation>Rétablir les valeurs par défaut</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>Échec de l&apos;exportation</translation>
    </message>
    <message>
        <source>Import Failed</source>
        <translation>Échec de l&apos;importation</translation>
    </message>
    <message>
        <source>Validation Error</source>
        <translation>Erreur de validation</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <source>System Prompt Editor</source>
        <translation>Éditeur de prompt système</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>Simple</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>Agent</translation>
    </message>
    <message>
        <source>FFXIV Compact</source>
        <translation>FFXIV compact</translation>
    </message>
    <message>
        <source>Custom prompts active from: %1</source>
        <translation>Prompts personnalisés actifs depuis&#xa0;: %1</translation>
    </message>
    <message>
        <source>Using hardcoded default prompts. Edit and save to create a custom system_prompts.json.</source>
        <translation>Prompts par défaut intégrés en cours d&apos;utilisation. Modifiez et enregistrez pour créer un system_prompts.json personnalisé.</translation>
    </message>
    <message>
        <source>This will restore all prompts to hardcoded defaults and delete the custom JSON file.

Continue?</source>
        <translation>Cela rétablira tous les prompts aux valeurs par défaut intégrées et supprimera le fichier JSON personnalisé.

Continuer&#xa0;?</translation>
    </message>
    <message>
        <source>Reset to defaults. Custom prompts file removed.</source>
        <translation>Valeurs par défaut rétablies. Fichier de prompts personnalisés supprimé.</translation>
    </message>
    <message>
        <source>Export System Prompts</source>
        <translation>Exporter les prompts système</translation>
    </message>
    <message>
        <source>JSON Files (*.json)</source>
        <translation>Fichiers JSON (*.json)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>Impossible d&apos;écrire dans&#xa0;:
%1</translation>
    </message>
    <message>
        <source>Exported to: %1</source>
        <translation>Exporté vers&#xa0;: %1</translation>
    </message>
    <message>
        <source>Import System Prompts</source>
        <translation>Importer les prompts système</translation>
    </message>
    <message>
        <source>Imported from: %1</source>
        <translation>Importé depuis&#xa0;: %1</translation>
    </message>
    <message>
        <source>Could not load the JSON file. Make sure it has:
- Valid JSON syntax
- &quot;version&quot;: 1
- &quot;prompts&quot; object with prompt keys</source>
        <translation>Impossible de charger le fichier JSON. Vérifiez qu&apos;il contient&#xa0;:
- une syntaxe JSON valide
- &quot;version&quot;: 1
- un objet &quot;prompts&quot; avec des clés de prompt</translation>
    </message>
    <message>
        <source>All prompts must be non-empty. Use &apos;Load Default&apos; to restore a default prompt.</source>
        <extracomment>&apos;Load Default&apos; is the button of this dialog</extracomment>
        <translation>Tous les prompts doivent être non vides. Utilisez «&#xa0;Charger la valeur par défaut&#xa0;» pour restaurer un prompt par défaut.</translation>
    </message>
    <message>
        <source>Could not write to:
%1

Check file permissions.</source>
        <translation>Impossible d&apos;écrire dans&#xa0;:
%1

Vérifiez les autorisations du fichier.</translation>
    </message>
</context>
<context>
    <name>TempoConversionDialog</name>
    <message>
        <source>Convert Tempo (Preserve Duration)</source>
        <translation>Convertir le tempo (en conservant la durée)</translation>
    </message>
    <message>
        <source>Source BPM (detected):</source>
        <translation>BPM source (détecté)&#xa0;:</translation>
    </message>
    <message>
        <source>Target BPM:</source>
        <translation>BPM cible&#xa0;:</translation>
    </message>
    <message>
        <source>Whole project</source>
        <translation>Projet entier</translation>
    </message>
    <message>
        <source>Selected tracks</source>
        <translation>Pistes sélectionnées</translation>
    </message>
    <message>
        <source>Selected channels</source>
        <translation>Canaux sélectionnés</translation>
    </message>
    <message>
        <source>Selected events</source>
        <translation>Événements sélectionnés</translation>
    </message>
    <message>
        <source>Open this dialog from a track, channel or selection context menu to use this scope.</source>
        <translation>Ouvrez cette boîte de dialogue depuis le menu contextuel d&apos;une piste, d&apos;un canal ou d&apos;une sélection pour utiliser cette étendue.</translation>
    </message>
    <message>
        <source>Apply to:</source>
        <translation>Appliquer à&#xa0;:</translation>
    </message>
    <message>
        <source>Pre-filled tracks: %1</source>
        <translation>Pistes présélectionnées&#xa0;: %1</translation>
    </message>
    <message>
        <source>Pre-filled channels: %1</source>
        <translation>Canaux présélectionnés&#xa0;: %1</translation>
    </message>
    <message>
        <source>Tempo map handling</source>
        <translation>Gestion de la carte des tempos</translation>
    </message>
    <message>
        <source>Replace with single fixed tempo at tick 0</source>
        <translation>Remplacer par un tempo fixe unique au tick 0</translation>
    </message>
    <message>
        <source>Scale existing tempo map (preserve curves)</source>
        <translation>Mettre à l&apos;échelle la carte des tempos existante (conserver les courbes)</translation>
    </message>
    <message>
        <source>Scale events only (leave tempo map untouched)</source>
        <translation>Mettre à l&apos;échelle les événements uniquement (laisser la carte des tempos intacte)</translation>
    </message>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope.</source>
        <translation>La carte des tempos est partagée&#xa0;: la modifier avec une étendue partielle changerait le timing de tout ce qui est hors de l&apos;étendue.</translation>
    </message>
    <message>
        <source>(preview)</source>
        <translation>(aperçu)</translation>
    </message>
    <message>
        <source>Convert</source>
        <translation>Convertir</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>Erreur&#xa0;: %1</translation>
    </message>
    <message>
        <source>
Tempo events: −%1 / +%2</source>
        <translation>
Événements de tempo&#xa0;: −%1 / +%2</translation>
    </message>
    <message numerus="yes">
        <source>Pre-filled with %n selected event(s).</source>
        <translation>
            <numerusform>Présélection de %n événement sélectionné.</numerusform>
            <numerusform>Présélection de %n événements sélectionnés.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Scale: %1× — %n event(s) affected
Duration: %2 → %3</source>
        <translation>
            <numerusform>Échelle&#xa0;: %1× — %n événement concerné
Durée&#xa0;: %2 → %3</numerusform>
            <numerusform>Échelle&#xa0;: %1× — %n événements concernés
Durée&#xa0;: %2 → %3</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoConversionService</name>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope. Use &quot;%1&quot; for partial scopes.</source>
        <translation>La carte des tempos est partagée&#xa0;: la modifier avec une étendue partielle changerait le timing de tout ce qui est hors de l&apos;étendue. Utilisez «&#xa0;%1&#xa0;» pour les étendues partielles.</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>Source and target BPM must be &gt; 0.</source>
        <translation>Les BPM source et cible doivent être &gt; 0.</translation>
    </message>
    <message>
        <source>Source and target BPM must be between 1 and 999.</source>
        <translation>Les BPM source et cible doivent être compris entre 1 et 999.</translation>
    </message>
    <message>
        <source>Source and target BPM are identical — nothing to convert.</source>
        <translation>Les BPM source et cible sont identiques — rien à convertir.</translation>
    </message>
    <message>
        <source>The scaled tick positions would leave the representable range. Use a smaller target BPM.</source>
        <translation>Les positions de tick mises à l&apos;échelle sortiraient de la plage représentable. Utilisez un BPM cible plus petit.</translation>
    </message>
    <message>
        <source>The tempo map stores whole BPM values: converting to %1 BPM instead of %2.</source>
        <translation>La carte des tempos ne stocke que des valeurs de BPM entières&#xa0;: conversion à %1 BPM au lieu de %2.</translation>
    </message>
    <message>
        <source>Convert tempo (preserve duration): %1 → %2 BPM</source>
        <translation>Convertir le tempo (conserver la durée)&#xa0;: %1 → %2 BPM</translation>
    </message>
    <message numerus="yes">
        <source>%n tempo event(s) would scale beyond the 1-999 BPM range and are clamped, so those passages do NOT keep their duration.</source>
        <translation>
            <numerusform>%n événement de tempo dépasserait la plage de 1-999 BPM une fois mis à l&apos;échelle et est limité, donc ces passages ne conservent PAS leur durée.</numerusform>
            <numerusform>%n événements de tempo dépasseraient la plage de 1-999 BPM une fois mis à l&apos;échelle et sont limités, donc ces passages ne conservent PAS leur durée.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoDialog</name>
    <message>
        <source>Edit Tempo</source>
        <translation>Modifier le tempo</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Tempo&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Modifier le tempo&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Smooth Transition</source>
        <translation>Transition progressive</translation>
    </message>
    <message>
        <source>Beats (Quarters) per Minute:</source>
        <translation>Temps (noires) par minute&#xa0;:</translation>
    </message>
    <message>
        <source>Starting From:</source>
        <translation>À partir de&#xa0;:</translation>
    </message>
    <message>
        <source>New Tempo:</source>
        <translation>Nouveau tempo&#xa0;:</translation>
    </message>
    <message>
        <source>Curve:</source>
        <translation>Courbe&#xa0;:</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>Linéaire</translation>
    </message>
    <message>
        <source>Ease-in (gentle start)</source>
        <translation>Entrée progressive (début en douceur)</translation>
    </message>
    <message>
        <source>Ease-out (gentle end)</source>
        <translation>Sortie progressive (fin en douceur)</translation>
    </message>
    <message>
        <source>S-curve (gentle start and end)</source>
        <translation>Courbe en S (début et fin en douceur)</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
</context>
<context>
    <name>TempoMapThinner</name>
    <message>
        <source>No file loaded.</source>
        <translation>Aucun fichier chargé.</translation>
    </message>
    <message>
        <source>This file has no tempo channel.</source>
        <translation>Ce fichier n&apos;a pas de canal de tempo.</translation>
    </message>
    <message numerus="yes">
        <source>Thin tempo map: %1 -&gt; %2 event(s)</source>
        <translation>
            <numerusform>Alléger la carte des tempos&#xa0;: %1 -&gt; %2 événement(s)</numerusform>
            <numerusform>Alléger la carte des tempos&#xa0;: %1 -&gt; %2 événement(s)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TentativePlacement</name>
    <message>
        <source>%1 - taken back</source>
        <translation>%1 - retiré</translation>
    </message>
</context>
<context>
    <name>Terminal</name>
    <message>
        <source>Started process</source>
        <translation>Processus démarré</translation>
    </message>
    <message>
        <source>Trying to set Input Port to %1</source>
        <translation>Tentative de définition du port d&apos;entrée sur %1</translation>
    </message>
    <message>
        <source>Found port %1</source>
        <translation>Port %1 trouvé</translation>
    </message>
    <message>
        <source>Trying to set Output Port to %1</source>
        <translation>Tentative de définition du port de sortie sur %1</translation>
    </message>
    <message>
        <source>Giving up: MIDI port not found</source>
        <translation>Abandon&#xa0;: port MIDI introuvable</translation>
    </message>
</context>
<context>
    <name>TextEvent</name>
    <message>
        <source>General text</source>
        <translation>Texte général</translation>
    </message>
    <message>
        <source>Copyright</source>
        <translation>Copyright</translation>
    </message>
    <message>
        <source>Trackname</source>
        <translation>Nom de la piste</translation>
    </message>
    <message>
        <source>Instrument name</source>
        <translation>Nom de l&apos;instrument</translation>
    </message>
    <message>
        <source>Lyric</source>
        <translation>Parole</translation>
    </message>
    <message>
        <source>Marker</source>
        <translation>Marqueur</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>Commentaire</translation>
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
        <translation>LONG</translation>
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
        <translation>MES</translation>
    </message>
</context>
<context>
    <name>TimeDisplayWidget</name>
    <message>
        <source>Cursor / playback time.
Left-click: cycle readout (position, length, remaining, BPM, bar).
Right-click: cycle colour theme.</source>
        <translation>Temps du curseur / de lecture.
Clic gauche&#xa0;: changer l&apos;affichage (position, durée, reste, BPM, mesure).
Clic droit&#xa0;: changer le thème de couleurs.</translation>
    </message>
</context>
<context>
    <name>TimeSignatureDialog</name>
    <message>
        <source>Change Meter</source>
        <translation>Changer la signature rythmique</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Time Signature&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;Modifier la signature rythmique&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Number of Beats:</source>
        <translation>Nombre de temps&#xa0;:</translation>
    </message>
    <message>
        <source>Beat Type:</source>
        <translation>Valeur du temps&#xa0;:</translation>
    </message>
    <message>
        <source>Use new Time Signature...</source>
        <translation>Utiliser la nouvelle signature rythmique...</translation>
    </message>
    <message>
        <source>... Until End of Song</source>
        <translation>... jusqu&apos;à la fin du morceau</translation>
    </message>
    <message>
        <source>... Until Next Time Signature</source>
        <translation>... jusqu&apos;à la prochaine signature rythmique</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message>
        <source>Cannot read input field for number of beats.</source>
        <translation>Impossible de lire le champ de saisie du nombre de temps.</translation>
    </message>
    <message>
        <source>The next Time Signature Event would not be on Downbeat.</source>
        <translation>Le prochain événement de signature rythmique ne tomberait pas sur un premier temps.</translation>
    </message>
    <message>
        <source>Change Time Signature</source>
        <translation>Changer la signature rythmique</translation>
    </message>
</context>
<context>
    <name>ToolDefinitions</name>
    <message>
        <source>%1: Delete colliding notes</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client)</extracomment>
        <translation>%1&#xa0;: Supprimer les notes en collision</translation>
    </message>
    <message>
        <source>%1: Agent setup channel pattern</source>
        <translation>%1&#xa0;: Agent - configurer le motif de canaux</translation>
    </message>
    <message>
        <source>%1: Agent transpose notes - %2 semitones</source>
        <translation>%1&#xa0;: Agent - transposer les notes - %2 demi-tons</translation>
    </message>
    <message>
        <source>%1: Agent split chords to tracks - Track %2</source>
        <translation>%1&#xa0;: Agent - séparer les accords en pistes - Piste %2</translation>
    </message>
    <message>
        <source>%1: Agent copy notes to track - Track %2 to Track %3</source>
        <translation>%1&#xa0;: Agent - copier les notes vers une piste - Piste %2 vers Piste %3</translation>
    </message>
</context>
<context>
    <name>ToolNames</name>
    <message>
        <source>Standard Tool</source>
        <translation>Outil standard</translation>
    </message>
    <message>
        <source>Create new Events</source>
        <translation>Créer de nouveaux événements</translation>
    </message>
    <message>
        <source>Eraser (remove Events)</source>
        <translation>Gomme (supprimer des événements)</translation>
    </message>
    <message>
        <source>Select single Events</source>
        <translation>Sélectionner des événements individuels</translation>
    </message>
    <message>
        <source>Select Events (Box)</source>
        <translation>Sélectionner des événements (zone)</translation>
    </message>
    <message>
        <source>Select all Events on the left side</source>
        <translation>Sélectionner tous les événements à gauche</translation>
    </message>
    <message>
        <source>Select all Events on the right side</source>
        <translation>Sélectionner tous les événements à droite</translation>
    </message>
    <message>
        <source>Move Events (all directions)</source>
        <translation>Déplacer des événements (toutes directions)</translation>
    </message>
    <message>
        <source>Move Events (up and down)</source>
        <translation>Déplacer des événements (vers le haut et le bas)</translation>
    </message>
    <message>
        <source>Move Events (left and right)</source>
        <translation>Déplacer des événements (vers la gauche et la droite)</translation>
    </message>
    <message>
        <source>Change the duration of the selected event</source>
        <translation>Modifier la durée de l&apos;événement sélectionné</translation>
    </message>
    <message>
        <source>Insert or delete measures</source>
        <translation>Insérer ou supprimer des mesures</translation>
    </message>
    <message>
        <source>Edit time signatures</source>
        <translation>Modifier les signatures rythmiques</translation>
    </message>
    <message>
        <source>Edit tempo</source>
        <translation>Modifier le tempo</translation>
    </message>
    <message>
        <source>Glue notes</source>
        <translation>Lier les notes</translation>
    </message>
    <message>
        <source>Split notes</source>
        <translation>Diviser les notes</translation>
    </message>
    <message>
        <source>Delete overlapping notes</source>
        <translation>Supprimer les notes qui se chevauchent</translation>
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
        <translation>Nouvelle piste</translation>
    </message>
    <message>
        <source>Track visible</source>
        <translation>Piste visible</translation>
    </message>
    <message>
        <source>Track audible</source>
        <translation>Piste audible</translation>
    </message>
    <message>
        <source>Rename track</source>
        <translation>Renommer la piste</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>Supprimer la piste</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>Masquer la piste</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>Afficher la piste</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>Couper le son de la piste</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>Piste %1</translation>
    </message>
</context>
<context>
    <name>TrackListWidget</name>
    <message>
        <source>Reorder tracks</source>
        <translation>Réorganiser les pistes</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>Cloner la piste</translation>
    </message>
    <message>
        <source>Merge Track Into</source>
        <translation>Fusionner la piste dans</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>Piste %1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Move Track</source>
        <translation>Déplacer la piste</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>Monter</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>Descendre</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>Quantifier la piste</translation>
    </message>
    <message>
        <source>Transpose Track</source>
        <translation>Transposer la piste</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>Transposer...</translation>
    </message>
    <message>
        <source>Octave Up</source>
        <translation>Monter d&apos;une octave</translation>
    </message>
    <message>
        <source>Octave Down</source>
        <translation>Descendre d&apos;une octave</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>Séparer les accords en pistes</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>Répartir les canaux en pistes</translation>
    </message>
    <message>
        <source>Select All Events</source>
        <translation>Sélectionner tous les événements</translation>
    </message>
    <message>
        <source>Move Events to Channel</source>
        <translation>Déplacer les événements vers le canal</translation>
    </message>
    <message>
        <source>Channel %1 (Drums)</source>
        <translation>Canal %1 (batterie)</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>Canal %1</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>Supprimer les événements</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>Convertir le tempo en conservant la durée...</translation>
    </message>
</context>
<context>
    <name>TranscribeCheck</name>
    <message>
        <source>No document is open.</source>
        <translation>Aucun document n&apos;est ouvert.</translation>
    </message>
    <message>
        <source>There is no reading of the recording to compare with.</source>
        <translation>Il n&apos;y a aucune passe de l&apos;enregistrement à comparer.</translation>
    </message>
    <message>
        <source>The document has no notes.</source>
        <translation>Le document ne contient aucune note.</translation>
    </message>
    <message>
        <source>%1: Check against the recording - %2 removed, %3 added</source>
        <translation>%1&#xa0;: Vérification par rapport à l&apos;enregistrement - %2 supprimées, %3 ajoutées</translation>
    </message>
    <message>
        <source>Nothing was changed: the document has no marker of its shift against the recording, and the shift that fits best (%1 s) fits hardly better than another one - music that repeats every beat or bar does that.</source>
        <translation>Rien n&apos;a été modifié&#xa0;: le document n&apos;a pas de marqueur de son décalage par rapport à l&apos;enregistrement, et le décalage qui convient le mieux (%1 s) ne convient guère mieux qu&apos;un autre - une musique qui se répète à chaque temps ou à chaque mesure produit cet effet.</translation>
    </message>
    <message>
        <source>Nothing was changed: none of the document&apos;s notes is of an instrument every reading could write, so nothing tells whether it lines up with the recording.</source>
        <translation>Rien n&apos;a été modifié&#xa0;: aucune note du document n&apos;appartient à un instrument que toutes les passes pouvaient écrire, donc rien n&apos;indique si elle est alignée sur l&apos;enregistrement.</translation>
    </message>
    <message numerus="yes">
        <source>Nothing was changed: %1 of this document&apos;s %n note(s) are in no reading, so it is not a transcription of this recording as it stands (the wrong document, or it does not line up).</source>
        <translation>
            <numerusform>Rien n&apos;a été modifié&#xa0;: parmi les %n note de ce document, %1 ne figurent dans aucune passe, donc ce n&apos;est pas une transcription de cet enregistrement en l&apos;état (mauvais document, ou il n&apos;est pas aligné).</numerusform>
            <numerusform>Rien n&apos;a été modifié&#xa0;: parmi les %n notes de ce document, %1 ne figurent dans aucune passe, donc ce n&apos;est pas une transcription de cet enregistrement en l&apos;état (mauvais document, ou il n&apos;est pas aligné).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeCheckDialog</name>
    <message>
        <source>Check Against the Recording</source>
        <translation>Vérifier par rapport à l&apos;enregistrement</translation>
    </message>
    <message>
        <source>The recording the document is checked against. Empty: the one transcribed or checked last.</source>
        <translation>L&apos;enregistrement par rapport auquel le document est vérifié. Vide&#xa0;: le dernier transcrit ou vérifié.</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Enregistrement&#xa0;:</translation>
    </message>
    <message>
        <source>How often the model reads the recording, cut at other places each time. Readings that exist from this session are used again; each new one takes as long as a transcription. One reading misses about half of the notes.</source>
        <translation>Nombre de fois où le modèle lit l&apos;enregistrement, découpé à chaque fois à d&apos;autres endroits. Les passes existantes de cette session sont réutilisées&#xa0;; chaque nouvelle passe prend autant de temps qu&apos;une transcription. Une seule passe manque environ la moitié des notes.</translation>
    </message>
    <message>
        <source>Readings:</source>
        <translation>Passes&#xa0;:</translation>
    </message>
    <message>
        <source>start</source>
        <extracomment>the &quot;from&quot; measure field at its lowest value: from the start of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>début</translation>
    </message>
    <message>
        <source>end</source>
        <extracomment>the &quot;to&quot; measure field at its lowest value: up to the end of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>fin</translation>
    </message>
    <message>
        <source>Measures</source>
        <translation>Mesures</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>between the two measure fields: &quot;Measures 3 to 8&quot;</extracomment>
        <translation>à</translation>
    </message>
    <message>
        <source>Scope:</source>
        <translation>Étendue&#xa0;:</translation>
    </message>
    <message>
        <source>Track:</source>
        <translation>Piste&#xa0;:</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>How far a note&apos;s start may be from where a reading heard it. A transcription snapped to the grid here gets the extra room by itself.</source>
        <translation>Écart maximal entre le début d&apos;une note et l&apos;endroit où une passe l&apos;a entendue. Une transcription calée sur la grille obtient ici automatiquement une marge supplémentaire.</translation>
    </message>
    <message>
        <source>Tolerance:</source>
        <translation>Tolérance&#xa0;:</translation>
    </message>
    <message>
        <source>A note counts in any octave (for arrangements that moved parts)</source>
        <translation>Une note compte dans n&apos;importe quelle octave (pour les arrangements qui ont déplacé des parties)</translation>
    </message>
    <message>
        <source>The document is later than the recording by</source>
        <translation>Le document est en retard sur l&apos;enregistrement de</translation>
    </message>
    <message>
        <source>Off: the shift a transcription made here notes in its file, or else the one that fits the notes best.</source>
        <translation>Désactivé&#xa0;: le décalage qu&apos;une transcription faite ici note dans son fichier, sinon celui qui convient le mieux aux notes.</translation>
    </message>
    <message>
        <source> s</source>
        <translation> s</translation>
    </message>
    <message>
        <source>Clean up (one undo step)</source>
        <translation>Nettoyer (une seule étape d&apos;annulation)</translation>
    </message>
    <message>
        <source>Remove the notes in scope that fewer readings have than</source>
        <translation>Supprimer les notes de l&apos;étendue que moins de passes contiennent que</translation>
    </message>
    <message>
        <source>1 = the notes no reading has</source>
        <translation>1 = les notes qu&apos;aucune passe ne contient</translation>
    </message>
    <message>
        <source>Add the missing notes in scope that at least this many readings heard:</source>
        <translation>Ajouter les notes manquantes de l&apos;étendue qu&apos;au moins ce nombre de passes ont entendues&#xa0;:</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>Vérifier</translation>
    </message>
    <message>
        <source>Cancel Listening</source>
        <translation>Annuler l&apos;écoute</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>L&apos;écoute de l&apos;enregistrement a été annulée.</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>Le document a été fermé.</translation>
    </message>
    <message>
        <source>Every track</source>
        <translation>Toutes les pistes</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1&#xa0;: %2</translation>
    </message>
    <message>
        <source>Recording to Check Against</source>
        <translation>Enregistrement pour la vérification</translation>
    </message>
    <message>
        <source>Document: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>Document&#xa0;: &lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;The document was closed.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Le document a été fermé.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Check and Clean Up</source>
        <translation>Vérifier et nettoyer</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>Le fichier «&#xa0;%1&#xa0;» n&apos;existe pas.</translation>
    </message>
    <message>
        <source>The scope ends before it starts.</source>
        <translation>L&apos;étendue se termine avant son début.</translation>
    </message>
    <message>
        <source>Checking...</source>
        <translation>Vérification...</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Done - the clean-up is one undo step (Edit &gt; Undo). The numbers describe the document before it.</source>
        <translation>Terminé - le nettoyage est une seule étape d&apos;annulation (Édition &gt; Annuler). Les chiffres décrivent le document avant le nettoyage.</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>Terminé.</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) removed</source>
        <translation>
            <numerusform>%n note supprimée</numerusform>
            <numerusform>%n notes supprimées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) added</source>
        <translation>
            <numerusform>%n note ajoutée</numerusform>
            <numerusform>%n notes ajoutées</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: no track plays their instrument.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n note manquante n&apos;a pas été ajoutée&#xa0;: aucune piste ne joue son instrument.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notes manquantes n&apos;ont pas été ajoutées&#xa0;: aucune piste ne joue leur instrument.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: a note of that pitch already starts there.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n note manquante n&apos;a pas été ajoutée&#xa0;: une note de cette hauteur commence déjà à cet endroit.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notes manquantes n&apos;ont pas été ajoutées&#xa0;: une note de cette hauteur commence déjà à cet endroit.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n held note(s) now end where an added note of the same pitch starts.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n note tenue se termine maintenant là où commence une note ajoutée de même hauteur.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;%n notes tenues se terminent maintenant là où commence une note ajoutée de même hauteur.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>Notes in scope: %1 - heard by every reading: %2 - by none: %3</source>
        <translation>Notes dans l&apos;étendue&#xa0;: %1 - entendues par toutes les passes&#xa0;: %2 - par aucune&#xa0;: %3</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) not judged: some readings were limited to %1 and could not write their instrument.</source>
        <translation>
            <numerusform>%n note non jugée&#xa0;: certaines passes étaient limitées à %1 et n&apos;ont pas pu écrire leur instrument.</numerusform>
            <numerusform>%n notes non jugées&#xa0;: certaines passes étaient limitées à %1 et n&apos;ont pas pu écrire leur instrument.</numerusform>
        </translation>
    </message>
    <message>
        <source>Missing (heard, not written): %1</source>
        <translation>Manquantes (entendues, non écrites)&#xa0;: %1</translation>
    </message>
    <message>
        <source>The document&apos;s shift against the recording is unclear: no shift was used. Give it above if you know it.</source>
        <translation>Le décalage du document par rapport à l&apos;enregistrement n&apos;est pas clair&#xa0;: aucun décalage n&apos;a été utilisé. Indiquez-le ci-dessus si vous le connaissez.</translation>
    </message>
    <message>
        <source>The document is %1 s later than the recording (%2).</source>
        <translation>Le document est en retard de %1 s sur l&apos;enregistrement (%2).</translation>
    </message>
    <message>
        <source>A snapped transcription: notes on the grid are compared with extra room.</source>
        <translation>Transcription calée sur la grille&#xa0;: les notes sur la grille sont comparées avec une marge supplémentaire.</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Per track&lt;/b&gt; (notes / heard by none / heard by all)&lt;br&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Par piste&lt;/b&gt; (notes / entendues par aucune / entendues par toutes)&lt;br&gt;</translation>
    </message>
    <message>
        <source>%1 %2: %3 / %4 / %5</source>
        <translation>%1 %2&#xa0;: %3 / %4 / %5</translation>
    </message>
    <message>
        <source>%1 (%2 unheard, %3 missing)</source>
        <translation>%1 (%2 non entendues, %3 manquantes)</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Measures that fit worst:&lt;/b&gt; %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Mesures qui correspondent le moins bien&#xa0;:&lt;/b&gt; %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>drum %1</source>
        <translation>batterie %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;One reading only misses about half of what is played: &quot;no reading has it&quot; means little.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Une seule passe manque environ la moitié de ce qui est joué&#xa0;: «&#xa0;aucune passe ne la contient&#xa0;» signifie peu de chose.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;A note no reading has is probably not in the recording - but a reading misses notes too: keep one that the harmony, the rhythm or a repeat of the passage asks for.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Une note qu&apos;aucune passe ne contient n&apos;est probablement pas dans l&apos;enregistrement - mais une passe manque aussi des notes&#xa0;: conservez celle que l&apos;harmonie, le rythme ou une répétition du passage demande.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>argument</source>
        <extracomment>where the shift of the document came from: given in the dialog (or by the AI)</extracomment>
        <translation>argument</translation>
    </message>
    <message>
        <source>the file&apos;s marker</source>
        <extracomment>where the shift of the document came from: a marker stored in the MIDI file</extracomment>
        <translation>le marqueur du fichier</translation>
    </message>
    <message>
        <source>estimated from the notes</source>
        <extracomment>where the shift of the document came from</extracomment>
        <translation>estimé d&apos;après les notes</translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>(sans titre)</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>programme %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s), used again.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; vérifié par rapport à &lt;b&gt;%2&lt;/b&gt; - %n passe, réutilisée.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; vérifié par rapport à &lt;b&gt;%2&lt;/b&gt; - %n passes, réutilisées.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s).&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; vérifié par rapport à &lt;b&gt;%2&lt;/b&gt; - %n passe.&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; vérifié par rapport à &lt;b&gt;%2&lt;/b&gt; - %n passes.&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>%1; %2</source>
        <comment>notes in a list: the ones so far, the next one</comment>
        <translation>%1&#xa0;; %2</translation>
    </message>
    <message>
        <source>measure %1, %2 (track %3)</source>
        <translation>mesure %1, %2 (piste %3)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Notes qu&apos;aucune passe ne contient&lt;/b&gt; (les premières)&#xa0;: %1 - et %n autre&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Notes qu&apos;aucune passe ne contient&lt;/b&gt; (les premières)&#xa0;: %1 - et %n autres&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Notes qu&apos;aucune passe ne contient&lt;/b&gt; (les premières)&#xa0;: %1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>measure %1, %2 (%3, heard by %4)</source>
        <translation>mesure %1, %2 (%3, entendue par %4)</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;Notes manquantes&lt;/b&gt; (celles de plus de passes d&apos;abord)&#xa0;: %1 - et %n autre&lt;/p&gt;</numerusform>
            <numerusform>&lt;p&gt;&lt;b&gt;Notes manquantes&lt;/b&gt; (celles de plus de passes d&apos;abord)&#xa0;: %1 - et %n autres&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;Notes manquantes&lt;/b&gt; (celles de plus de passes d&apos;abord)&#xa0;: %1&lt;/p&gt;</translation>
    </message>
</context>
<context>
    <name>TranscribeService</name>
    <message>
        <source>Audio files (%1);;All files (*)</source>
        <translation>Fichiers audio (%1);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <source>The file&apos;s name does not say which audio format it is - this installation reads %1.</source>
        <translation>Le nom du fichier n&apos;indique pas son format audio - cette installation lit %1.</translation>
    </message>
    <message>
        <source>.%1 is not an audio format this installation reads - it reads %2.</source>
        <translation>.%1 n&apos;est pas un format audio lu par cette installation - elle lit %2.</translation>
    </message>
    <message>
        <source>A transcription is already running.</source>
        <translation>Une transcription est déjà en cours.</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>Cette version n&apos;inclut pas ONNX Runtime - la transcription n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>No transcription model is installed - add a folder with a MuScriptor export with &quot;Models...&quot;.</source>
        <translation>Aucun modèle de transcription n&apos;est installé - ajoutez un dossier contenant un export MuScriptor avec «&#xa0;Modèles...&#xa0;».</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>Le fichier «&#xa0;%1&#xa0;» n&apos;existe pas.</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>La transcription annulée termine encore sa dernière étape - réessayez dans un instant.</translation>
    </message>
    <message>
        <source>Qt Multimedia has no audio decoder in this installation.</source>
        <translation>Qt Multimedia n&apos;a aucun décodeur audio dans cette installation.</translation>
    </message>
    <message>
        <source>The audio file could not be read: %1</source>
        <translation>Impossible de lire le fichier audio&#xa0;: %1</translation>
    </message>
    <message>
        <source>A cover picture inside the file can be the reason: save the recording without it, or convert it to WAV.</source>
        <translation>Une image de pochette dans le fichier peut en être la cause&#xa0;: enregistrez l&apos;enregistrement sans elle, ou convertissez-le en WAV.</translation>
    </message>
    <message>
        <source>Reading %1...</source>
        <translation>Chargement de %1...</translation>
    </message>
    <message>
        <source>The recording&apos;s sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the file may be damaged.</source>
        <translation>La fréquence d&apos;échantillonnage de %1 Hz de l&apos;enregistrement n&apos;est pas une fréquence valide pour un enregistrement (%2 à %3 Hz) - le fichier est peut-être endommagé.</translation>
    </message>
    <message>
        <source>Not enough memory for this recording.</source>
        <translation>Mémoire insuffisante pour cet enregistrement.</translation>
    </message>
    <message>
        <source>Reading %1... %2 %</source>
        <translation>Chargement de %1... %2 %</translation>
    </message>
    <message>
        <source>bar %1 (at %2:%3) in %4/4</source>
        <translation>mesure %1 (à %2:%3) en %4/4</translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the bar lines follow them: %1.</source>
        <translation>
            <numerusform>%n mesure a une autre longueur, parce que les premiers temps passent à un autre temps de la mesure à cet endroit et que les barres de mesure les suivent&#xa0;: %1.</numerusform>
            <numerusform>%n mesures ont une autre longueur, parce que les premiers temps passent à un autre temps de la mesure à cet endroit et que les barres de mesure les suivent&#xa0;: %1.</numerusform>
        </translation>
    </message>
    <message>
        <source>The file holds no audio that could be read.</source>
        <translation>Le fichier ne contient aucun audio lisible.</translation>
    </message>
    <message>
        <source>%1:%2 min</source>
        <translation>%1:%2 min</translation>
    </message>
    <message>
        <source>Preparing %1 of audio...</source>
        <translation>Préparation de %1 d&apos;audio...</translation>
    </message>
    <message>
        <source>Preparing %1 of audio... %2 %</source>
        <translation>Préparation de %1 d&apos;audio... %2 %</translation>
    </message>
    <message>
        <source>No beat tracker is installed (download it with &quot;Models...&quot;) - written at %1 BPM in the recording&apos;s own time.</source>
        <translation>Aucun détecteur de temps n&apos;est installé (téléchargez-le avec «&#xa0;Modèles...&#xa0;») - écrit à %1 BPM dans le temps propre de l&apos;enregistrement.</translation>
    </message>
    <message>
        <source>Finding the beat...</source>
        <translation>Recherche du temps...</translation>
    </message>
    <message>
        <source>%1 Written at %2 BPM in the recording&apos;s own time.</source>
        <translation>%1 Écrit à %2 BPM dans le temps propre de l&apos;enregistrement.</translation>
    </message>
    <message>
        <source>No beat was found.</source>
        <translation>Aucun temps n&apos;a été trouvé.</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>Chargement du modèle...</translation>
    </message>
    <message>
        <source>on the graphics card</source>
        <translation>sur la carte graphique</translation>
    </message>
    <message>
        <source>on the processor</source>
        <translation>sur le processeur</translation>
    </message>
    <message>
        <source>The model found no notes in this recording.</source>
        <translation>Le modèle n&apos;a trouvé aucune note dans cet enregistrement.</translation>
    </message>
    <message>
        <source>The transcription failed: %1</source>
        <translation>Échec de la transcription&#xa0;: %1</translation>
    </message>
    <message>
        <source>The transcription failed.</source>
        <translation>Échec de la transcription.</translation>
    </message>
    <message numerus="yes">
        <source>The recording is longer than %n minute(s).</source>
        <translation>
            <numerusform>L&apos;enregistrement dépasse %n minute.</numerusform>
            <numerusform>L&apos;enregistrement dépasse %n minutes.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Transcribing %1: %2 of %3 s, %n note(s)</source>
        <translation>
            <numerusform>Transcription de %1&#xa0;: %2 sur %3 s, %n note</numerusform>
            <numerusform>Transcription de %1&#xa0;: %2 sur %3 s, %n notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)</source>
        <translation>
            <numerusform>Passe %1 sur %2 - transcription de %3&#xa0;: %4 sur %5 s, %n note</numerusform>
            <numerusform>Passe %1 sur %2 - transcription de %3&#xa0;: %4 sur %5 s, %n notes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 and %n more</source>
        <comment>bars in a list: the listed ones, how many are not listed</comment>
        <translation>
            <numerusform>%1 et %n autre</numerusform>
            <numerusform>%1 et %n autres</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeTools</name>
    <message>
        <source>No recording was transcribed or compared in this session yet: choose the recording to compare with.</source>
        <translation>Aucun enregistrement n&apos;a encore été transcrit ou comparé dans cette session&#xa0;: choisissez l&apos;enregistrement à comparer.</translation>
    </message>
    <message>
        <source>The document was closed meanwhile.</source>
        <translation>Le document a été fermé entre-temps.</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>L&apos;écoute de l&apos;enregistrement a été annulée.</translation>
    </message>
</context>
<context>
    <name>TranscribeWidget</name>
    <message>
        <source>Cancelled.</source>
        <translation>Annulé.</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with the MuScriptor model, on this PC. The result opens as a new tab, one track per instrument.</source>
        <translation>Transforme un enregistrement en MIDI avec le modèle MuScriptor, sur ce PC. Le résultat s&apos;ouvre dans un nouvel onglet, une piste par instrument.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC (it was built without ONNX Runtime): transcription is not available.</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC (elle a été compilée sans ONNX Runtime)&#xa0;: la transcription n&apos;est pas disponible.</translation>
    </message>
    <message>
        <source>An audio file - or drop one here</source>
        <translation>Un fichier audio - ou déposez-en un ici</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>Enregistrement&#xa0;:</translation>
    </message>
    <message>
        <source>None installed yet - see &quot;Models...&quot;</source>
        <translation>Aucun installé pour l&apos;instant - voir «&#xa0;Modèles...&#xa0;»</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>Modèles...</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download MuScriptor and the beat tracker, or add the folder of an export of your own</source>
        <translation>Modèles qui s&apos;exécutent dans l&apos;éditeur&#xa0;: téléchargez MuScriptor et le détecteur de temps, ou ajoutez le dossier d&apos;un export personnel</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message>
        <source>No transcription model is installed yet. &lt;a href=&quot;setup&quot;&gt;Set it up for me&lt;/a&gt; downloads what a transcription needs: &quot;MuScriptor medium&quot; (about 600 MB; or the lighter &quot;MuScriptor small&quot;) and, for tempo and bars, &quot;Beat This!&quot; (80 MB). &quot;Models...&quot; shows every model, or adds the folder of an export of your own.</source>
        <translation>Aucun modèle de transcription n&apos;est encore installé. &lt;a href=&quot;setup&quot;&gt;Configurer pour moi&lt;/a&gt; télécharge ce qu&apos;il faut pour transcrire&#xa0;: «&#xa0;MuScriptor medium&#xa0;» (environ 600 MB&#xa0;; ou le plus léger «&#xa0;MuScriptor small&#xa0;») et, pour le tempo et les mesures, «&#xa0;Beat This!&#xa0;» (80 MB). «&#xa0;Modèles...&#xa0;» affiche tous les modèles, ou ajoute le dossier d&apos;un export personnel.</translation>
    </message>
    <message>
        <source>Tempo and bars</source>
        <translation>Tempo et mesures</translation>
    </message>
    <message>
        <source>Detect tempo, bars and time signature</source>
        <translation>Détecter le tempo, les mesures et la signature rythmique</translation>
    </message>
    <message>
        <source>A beat tracker listens for the beats: the file gets the song&apos;s tempo (a tempo map when the band speeds up or slows down), a time signature, and bar lines on the downbeats. For that the music is delayed by a part of a bar, and the notes are moved onto the beats by the few milliseconds they lag. Where the downbeats move to another beat of the bar later in the song, one bar gets another length so that the bar lines stay on them - the summary names these bars.</source>
        <translation>Un détecteur de temps écoute les temps&#xa0;: le fichier reçoit le tempo du morceau (une carte des tempos quand le groupe accélère ou ralentit), une signature rythmique et des barres de mesure sur les premiers temps. Pour cela, la musique est décalée d&apos;une fraction de mesure, et les notes sont ramenées sur les temps des quelques millisecondes dont elles traînent. Là où les premiers temps passent plus tard dans le morceau à un autre temps de la mesure, une mesure prend une autre longueur pour que les barres de mesure restent sur eux - le résumé nomme ces mesures.</translation>
    </message>
    <message>
        <source>Tempo changes: automatic</source>
        <translation>Changements de tempo&#xa0;: automatique</translation>
    </message>
    <message>
        <source>Follow the performance</source>
        <translation>Suivre l&apos;interprétation</translation>
    </message>
    <message>
        <source>One tempo for the song</source>
        <translation>Un seul tempo pour le morceau</translation>
    </message>
    <message>
        <source>Automatic writes one tempo for a steady song and a tempo map for one that drifts.</source>
        <translation>Automatique écrit un seul tempo pour un morceau régulier et une carte des tempos pour un morceau qui dérive.</translation>
    </message>
    <message>
        <source>Time signature: detect</source>
        <translation>Signature rythmique&#xa0;: détection</translation>
    </message>
    <message>
        <source>%1/4</source>
        <translation>%1/4</translation>
    </message>
    <message>
        <source>Detected from where the downbeats fall. When the bars come out with the wrong length, give the number of quarter beats in a bar here and transcribe again.</source>
        <translation>Détectée d&apos;après la position des premiers temps. Quand les mesures ont la mauvaise longueur, indiquez ici le nombre de noires par mesure et transcrivez de nouveau.</translation>
    </message>
    <message>
        <source>Beat: as tracked</source>
        <translation>Temps&#xa0;: tel que suivi</translation>
    </message>
    <message>
        <source>Beat: half as fast</source>
        <translation>Temps&#xa0;: moitié moins rapide</translation>
    </message>
    <message>
        <source>Beat: twice as fast</source>
        <translation>Temps&#xa0;: deux fois plus rapide</translation>
    </message>
    <message>
        <source>A beat tracker can count a song at twice or at half the tempo it is felt in. &quot;Half as fast&quot; takes every other tracked beat as the beat, &quot;twice as fast&quot; puts a beat between every two. The notes stay where they are: the tempo, the beat lines and the bars change. Set it when the tempo in the summary is twice or half the song&apos;s, and transcribe again.</source>
        <translation>Un détecteur de temps peut compter un morceau au double ou à la moitié du tempo ressenti. «&#xa0;Moitié moins rapide&#xa0;» prend un temps suivi sur deux comme temps, «&#xa0;deux fois plus rapide&#xa0;» en place un entre deux temps. Les notes restent où elles sont&#xa0;: le tempo, les lignes de temps et les mesures changent. Réglez-le quand le tempo du résumé est le double ou la moitié de celui du morceau, et transcrivez de nouveau.</translation>
    </message>
    <message>
        <source>Bar lines: on the downbeats</source>
        <translation>Barres de mesure&#xa0;: sur les premiers temps</translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) later</source>
        <translation>
            <numerusform>Barres de mesure&#xa0;: %n temps plus tard</numerusform>
            <numerusform>Barres de mesure&#xa0;: %n temps plus tard</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) earlier</source>
        <translation>
            <numerusform>Barres de mesure&#xa0;: %n temps plus tôt</numerusform>
            <numerusform>Barres de mesure&#xa0;: %n temps plus tôt</numerusform>
        </translation>
    </message>
    <message>
        <source>The bar lines go where the beat tracker hears the downbeats, through the whole song. When every bar starts on the wrong beat, move the bar lines by whole beats here and transcribe again.</source>
        <translation>Les barres de mesure se placent là où le détecteur de temps entend les premiers temps, dans tout le morceau. Quand chaque mesure commence sur le mauvais temps, décalez ici les barres de mesure par temps entiers et transcrivez de nouveau.</translation>
    </message>
    <message>
        <source>No beat tracker is installed: &quot;Models...&quot; downloads &quot;Beat This!&quot; (80 MB), or adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, beat_this.json).</source>
        <translation>Aucun détecteur de temps n&apos;est installé&#xa0;: «&#xa0;Modèles...&#xa0;» télécharge «&#xa0;Beat This!&#xa0;» (80 MB), ou ajoute le dossier d&apos;un export personnel (beat_frontend.onnx, beat_model.onnx, beat_this.json).</translation>
    </message>
    <message>
        <source>The recording&apos;s own time at one tempo</source>
        <translation>Le temps propre de l&apos;enregistrement, à un seul tempo</translation>
    </message>
    <message>
        <source>Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the file. The tempo only decides where the bar lines fall.</source>
        <translation>Rien n&apos;est déplacé&#xa0;: une note à la seconde 12.34 de l&apos;enregistrement se trouve à la seconde 12.34 du fichier. Le tempo décide seulement de l&apos;emplacement des barres de mesure.</translation>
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
        <translation>Aimanter à la grille</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>off</source>
        <translation>désactivé</translation>
    </message>
    <message>
        <source>Moves note starts and ends towards the subdivision of the beat they sit on (eighths, sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy for editing and notation, less of the performance&apos;s feel.</source>
        <translation>Rapproche les débuts et les fins de notes de la subdivision du temps sur laquelle elles se trouvent (croches, doubles croches, triolets - mesurée d&apos;après les notes)&#xa0;: 100 % jusqu&apos;au bout, 50 % à mi-chemin. Propre pour l&apos;édition et la notation, moins fidèle au jeu de l&apos;interprète.</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>Précision</translation>
    </message>
    <message>
        <source>Readings</source>
        <translation>Passes</translation>
    </message>
    <message>
        <source>How often the model reads the recording. Every reading cuts the music into its 5 s pieces at other places, so the readings miss and make up different notes - and a note most of them have is far more often right. On the test songs two readings (the first finding the instruments) found clearly more of the notes and far more of the drum hits; three and four free readings gave fewer wrong notes. Each reading takes as long as one transcription.</source>
        <translation>Nombre de fois où le modèle lit l&apos;enregistrement. Chaque passe découpe la musique en morceaux de 5 s à d&apos;autres endroits, si bien que les passes manquent et inventent des notes différentes - et une note que la plupart contiennent est bien plus souvent juste. Sur les morceaux de test, deux passes (la première trouvant les instruments) ont trouvé nettement plus de notes et bien plus de coups de batterie&#xa0;; trois et quatre passes libres ont donné moins de fausses notes. Chaque passe prend autant de temps qu&apos;une transcription.</translation>
    </message>
    <message>
        <source>Keep: automatic</source>
        <translation>Conserver&#xa0;: automatique</translation>
    </message>
    <message>
        <source>Keep what any reading heard</source>
        <translation>Conserver ce que n&apos;importe quelle passe a entendu</translation>
    </message>
    <message>
        <source>Keep what two readings heard</source>
        <translation>Conserver ce que deux passes ont entendu</translation>
    </message>
    <message>
        <source>Keep what three readings heard</source>
        <translation>Conserver ce que trois passes ont entendu</translation>
    </message>
    <message>
        <source>Keep what all four heard</source>
        <translation>Conserver ce que les quatre ont entendu</translation>
    </message>
    <message>
        <source>Automatic keeps a note that two of three or four readings have (with two readings: that either has) and every drum hit any reading heard - drums are rarely made up and often missed. Fewer readings asked for = more notes, more wrong ones among them; more = fewer notes, nearly all of them right.</source>
        <translation>Automatique conserve une note que deux passes sur trois ou quatre contiennent (avec deux passes&#xa0;: que l&apos;une ou l&apos;autre contient) et chaque coup de batterie qu&apos;une passe a entendu - les coups de batterie sont rarement inventés et souvent manqués. Moins de passes exigées = plus de notes, dont plus de fausses&#xa0;; plus de passes = moins de notes, presque toutes justes.</translation>
    </message>
    <message>
        <source>Unsure notes quieter</source>
        <translation>Notes incertaines plus douces</translation>
    </message>
    <message>
        <source>A note that not every reading had gets a lower velocity: the unsure ones show in the velocity lane and can be picked out there.</source>
        <translation>Une note que toutes les passes n&apos;ont pas contenue reçoit une vélocité plus basse&#xa0;: les notes incertaines apparaissent dans la bande de vélocité et peuvent y être repérées.</translation>
    </message>
    <message>
        <source>First find the instruments</source>
        <translation>Trouver d&apos;abord les instruments</translation>
    </message>
    <message>
        <source>With two readings or more and &quot;Let the model decide&quot;: the first reading finds out which instruments play (those with at least 2 % of the notes), the others are limited to them. Without it the model spreads notes over instruments that are not there. On the test songs this was the strongest single lever - above all for the drums. Naming the instruments under &quot;Only these&quot; is more accurate still: an instrument the first reading missed cannot come back.</source>
        <translation>Avec deux passes ou plus et «&#xa0;Laisser le modèle décider&#xa0;»&#xa0;: la première passe détermine quels instruments jouent (ceux qui ont au moins 2 % des notes), les autres y sont limitées. Sans cela, le modèle répartit des notes sur des instruments absents. Sur les morceaux de test, c&apos;était le levier le plus efficace - surtout pour la batterie. Nommer les instruments sous «&#xa0;Uniquement ceux-ci&#xa0;» est encore plus précis&#xa0;: un instrument manqué par la première passe ne peut pas revenir.</translation>
    </message>
    <message>
        <source>Instruments</source>
        <translation>Instruments</translation>
    </message>
    <message>
        <source>Let the model decide</source>
        <translation>Laisser le modèle décider</translation>
    </message>
    <message>
        <source>Only these:</source>
        <translation>Uniquement ceux-ci&#xa0;:</translation>
    </message>
    <message>
        <source>A hard limit: no other instrument can come out. Naming the instruments that really play helps a lot when the model hears everything as piano.</source>
        <translation>Une limite stricte&#xa0;: aucun autre instrument ne peut ressortir. Nommer les instruments qui jouent réellement aide beaucoup quand le modèle entend tout comme du piano.</translation>
    </message>
    <message>
        <source>Use Found Instruments</source>
        <translation>Utiliser les instruments trouvés</translation>
    </message>
    <message>
        <source>After a run in which the model chose the instruments: checks the ones it found under &quot;Only these&quot;. Add what it missed - it often hears wind and string melodies as organ - and transcribe again: a list that names what plays gives the most accurate result.</source>
        <translation>Après une exécution où le modèle a choisi les instruments&#xa0;: coche ceux qu&apos;il a trouvés sous «&#xa0;Uniquement ceux-ci&#xa0;». Ajoutez ce qu&apos;il a manqué - il entend souvent les mélodies de vents et de cordes comme de l&apos;orgue - et transcrivez de nouveau&#xa0;: une liste qui nomme ce qui joue donne le résultat le plus précis.</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>Transcribe</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Open Again</source>
        <translation>Rouvrir</translation>
    </message>
    <message>
        <source>Opens the last transcription as a new tab once more</source>
        <translation>Rouvre la dernière transcription dans un nouvel onglet</translation>
    </message>
    <message>
        <source>Select Unsure</source>
        <translation>Sélectionner les incertaines</translation>
    </message>
    <message>
        <source>Selects the notes of the transcription that not every reading heard (the quieter ones) - to listen to them, check them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;. Needs several readings and &quot;Unsure notes quieter&quot;.</source>
        <translation>Sélectionne les notes de la transcription que toutes les passes n&apos;ont pas entendues (les plus douces) - pour les écouter, les vérifier dans la bande de vélocité, ou interroger MidiPilot sur «&#xa0;les notes sélectionnées&#xa0;». Nécessite plusieurs passes et «&#xa0;Notes incertaines plus douces&#xa0;».</translation>
    </message>
    <message>
        <source>Check...</source>
        <translation>Vérifier...</translation>
    </message>
    <message>
        <source>Checks the transcription (or, when its tab is closed, the document in front) against the recording: the notes no reading has and the notes several readings heard that are missing - and removes or adds them on request, one undo step. Needs no AI provider.</source>
        <translation>Vérifie la transcription (ou, si son onglet est fermé, le document au premier plan) par rapport à l&apos;enregistrement&#xa0;: les notes qu&apos;aucune passe ne contient et les notes manquantes que plusieurs passes ont entendues - et les supprime ou les ajoute sur demande, en une seule étape d&apos;annulation. Ne nécessite aucun fournisseur d&apos;IA.</translation>
    </message>
    <message>
        <source>MuScriptor&apos;s weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and Kyutai). Transcribe only recordings you have the rights to. The model hears no dynamics: the velocities say nothing about how loud a note was played.</source>
        <translation>Les poids de MuScriptor sont libres pour un usage non commercial (CC BY-NC 4.0, Mirelo et Kyutai). Ne transcrivez que des enregistrements dont vous détenez les droits. Le modèle n&apos;entend aucune dynamique&#xa0;: les vélocités ne disent rien de la force avec laquelle une note a été jouée.</translation>
    </message>
    <message>
        <source>Checked under &quot;Only these&quot;: %1. Add the instruments that play but are missing - the model often hears wind and string melodies as organ - and transcribe again.</source>
        <translation>Cochés sous «&#xa0;Uniquement ceux-ci&#xa0;»&#xa0;: %1. Ajoutez les instruments qui jouent mais manquent - le modèle entend souvent les mélodies de vents et de cordes comme de l&apos;orgue - et transcrivez de nouveau.</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>Cette version de l&apos;éditeur ne peut pas exécuter de modèles sur ce PC.</translation>
    </message>
    <message>
        <source>Used only when no beat can be found.</source>
        <translation>Utilisé seulement quand aucun temps ne peut être trouvé.</translation>
    </message>
    <message>
        <source>The tempo the notes are written at: with the song&apos;s real tempo they sit near the grid.</source>
        <translation>Le tempo auquel les notes sont écrites&#xa0;: avec le vrai tempo du morceau, elles se placent près de la grille.</translation>
    </message>
    <message>
        <source>Check at least one instrument, or let the model decide</source>
        <translation>Cochez au moins un instrument, ou laissez le modèle décider</translation>
    </message>
    <message>
        <source>Choose a Recording</source>
        <translation>Choisir un enregistrement</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>graphics card</source>
        <translation>carte graphique</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>processeur</translation>
    </message>
    <message>
        <source>no clear time signature (give one under &quot;Time signature&quot; if the bars matter)</source>
        <translation>aucune signature rythmique claire (indiquez-en une sous «&#xa0;Signature rythmique&#xa0;» si les mesures comptent)</translation>
    </message>
    <message>
        <source>%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)</source>
        <translation>%1/4 (probable&#xa0;: %2 % des mesures concordent - réglez-la à la main si c&apos;est faux)</translation>
    </message>
    <message>
        <source>%1 BPM, %2.</source>
        <translation>%1 BPM, %2.</translation>
    </message>
    <message>
        <source>Every other tracked beat is counted as a beat (half as fast).</source>
        <translation>Un temps suivi sur deux est compté comme un temps (moitié moins rapide).</translation>
    </message>
    <message>
        <source>A beat is counted between every two tracked beats (twice as fast).</source>
        <translation>Un temps est compté entre deux temps suivis (deux fois plus rapide).</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so bar lines fall on the downbeats.</source>
        <translation>La musique commence %1 s plus tard que dans l&apos;enregistrement, afin que les barres de mesure tombent sur les premiers temps.</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so beat lines fall on the beats.</source>
        <translation>La musique commence %1 s plus tard que dans l&apos;enregistrement, afin que les lignes de temps tombent sur les temps.</translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) later than the tracked downbeats.</source>
        <translation>
            <numerusform>Les barres de mesure sont placées %n temps plus tard que les premiers temps suivis.</numerusform>
            <numerusform>Les barres de mesure sont placées %n temps plus tard que les premiers temps suivis.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) earlier than the tracked downbeats.</source>
        <translation>
            <numerusform>Les barres de mesure sont placées %n temps plus tôt que les premiers temps suivis.</numerusform>
            <numerusform>Les barres de mesure sont placées %n temps plus tôt que les premiers temps suivis.</numerusform>
        </translation>
    </message>
    <message>
        <source>Snapped %1 % of the way to 1/%2 of a beat.</source>
        <translation>Calé à %1 % du chemin vers 1/%2 de temps.</translation>
    </message>
    <message>
        <source>Not snapped: the notes sit on no clear subdivision.</source>
        <translation>Non calé&#xa0;: les notes ne se placent sur aucune subdivision claire.</translation>
    </message>
    <message numerus="yes">
        <source>Snapping put %n note(s) onto the next one of the same key: they are one note in the file.</source>
        <translation>
            <numerusform>Le calage a placé %n note sur la suivante de même hauteur&#xa0;: elles ne forment qu&apos;une note dans le fichier.</numerusform>
            <numerusform>Le calage a placé %n notes sur la suivante de même hauteur&#xa0;: elles ne forment qu&apos;une seule note dans le fichier.</numerusform>
        </translation>
    </message>
    <message>
        <source>The bars are %1/4, as asked.</source>
        <translation>Les mesures sont à %1/4, comme demandé.</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>programme %1</translation>
    </message>
    <message>
        <source>More instruments than MIDI channels: %1 share the track &quot;%2&quot;, which plays them all with one sound.</source>
        <translation>Plus d&apos;instruments que de canaux MIDI&#xa0;: %1 se partagent la piste «&#xa0;%2&#xa0;», qui les joue tous avec un seul son.</translation>
    </message>
    <message numerus="yes">
        <source>The first reading found %1; the other %n reading(s) were limited to them.</source>
        <translation>
            <numerusform>La première passe a trouvé %1&#xa0;; %n autre passe y a été limitée.</numerusform>
            <numerusform>La première passe a trouvé %1&#xa0;; les %n autres passes y ont été limitées.</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;Use Found Instruments&quot; checks them under &quot;Only these&quot; - add what is missing and transcribe again for a more accurate result.</source>
        <translation>«&#xa0;Utiliser les instruments trouvés&#xa0;» les coche sous «&#xa0;Uniquement ceux-ci&#xa0;» - ajoutez ce qui manque et transcrivez de nouveau pour un résultat plus précis.</translation>
    </message>
    <message>
        <source>%1 in all %2</source>
        <translation>%1 dans les %2</translation>
    </message>
    <message>
        <source>%1 in %2</source>
        <translation>%1 dans %2</translation>
    </message>
    <message numerus="yes">
        <source>The %n note(s) not every reading had are quieter - &quot;Select Unsure&quot; picks them out.</source>
        <translation>
            <numerusform>La %n note que toutes les passes n&apos;ont pas contenue est plus douce - «&#xa0;Sélectionner les incertaines&#xa0;» la repère.</numerusform>
            <numerusform>Les %n notes que toutes les passes n&apos;ont pas contenues sont plus douces - «&#xa0;Sélectionner les incertaines&#xa0;» les repère.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) were too dense for the model to finish.</source>
        <translation>
            <numerusform>%n passage était trop dense pour que le modèle le termine.</numerusform>
            <numerusform>%n passages étaient trop denses pour que le modèle les termine.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) gave the model no usable numbers and have no notes - the audio file may be damaged there.</source>
        <translation>
            <numerusform>%n passage n&apos;a donné au modèle aucun nombre exploitable et n&apos;a aucune note - le fichier audio est peut-être endommagé à cet endroit.</numerusform>
            <numerusform>%n passages n&apos;ont donné au modèle aucun nombre exploitable et n&apos;ont aucune note - le fichier audio est peut-être endommagé à ces endroits.</numerusform>
        </translation>
    </message>
    <message>
        <source>Everything came out as piano. If other instruments play, check them under &quot;Only these&quot; and transcribe again.</source>
        <translation>Tout est ressorti en piano. Si d&apos;autres instruments jouent, cochez-les sous «&#xa0;Uniquement ceux-ci&#xa0;» et transcrivez de nouveau.</translation>
    </message>
    <message>
        <source>The transcription is kept: &quot;Open Again&quot; opens it after the session.</source>
        <translation>La transcription est conservée&#xa0;: «&#xa0;Rouvrir&#xa0;» l&apos;ouvre après la session.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab was closed - &quot;Open Again&quot; opens it once more.</source>
        <translation>L&apos;onglet de la transcription a été fermé - «&#xa0;Rouvrir&#xa0;» le rouvre.</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab could not be brought to the front.</source>
        <translation>L&apos;onglet de la transcription n&apos;a pas pu être amené au premier plan.</translation>
    </message>
    <message numerus="yes">
        <source>The %n unsure note(s) are on hidden channels or tracks - show them to select them.</source>
        <translation>
            <numerusform>La %n note incertaine est sur des canaux ou des pistes masqués - affichez-les pour la sélectionner.</numerusform>
            <numerusform>Les %n notes incertaines sont sur des canaux ou des pistes masqués - affichez-les pour les sélectionner.</numerusform>
        </translation>
    </message>
    <message>
        <source>No note of the transcription is below full velocity (%1) any more.</source>
        <translation>Plus aucune note de la transcription n&apos;est en dessous de la vélocité maximale (%1).</translation>
    </message>
    <message>
        <source>Select unsure notes</source>
        <translation>Sélectionner les notes incertaines</translation>
    </message>
    <message numerus="yes">
        <source>%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;.</source>
        <translation>
            <numerusform>%n note incertaine sélectionnée (vélocité inférieure à %1) - écoutez-la, regardez-la dans la bande de vélocité, ou interrogez MidiPilot sur «&#xa0;les notes sélectionnées&#xa0;».</numerusform>
            <numerusform>%n notes incertaines sélectionnées (vélocité inférieure à %1) - écoutez-les, regardez-les dans la bande de vélocité, ou interrogez MidiPilot sur «&#xa0;les notes sélectionnées&#xa0;».</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n more on hidden channels or tracks were left out.</source>
        <translation>
            <numerusform>%n autre sur des canaux ou des pistes masqués a été ignorée.</numerusform>
            <numerusform>%n autres sur des canaux ou des pistes masqués ont été ignorées.</numerusform>
        </translation>
    </message>
    <message>
        <source>Set up Transcribe</source>
        <translation>Configurer Transcribe</translation>
    </message>
    <message>
        <source>&lt;b&gt;Transcribe turns a recording into MIDI - with a model that runs on this PC.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Transcribe transforme un enregistrement en MIDI - avec un modèle qui s&apos;exécute sur ce PC.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Take the smaller model instead (MuScriptor small) - for an older PC</source>
        <translation>Prendre plutôt le modèle plus petit (MuScriptor small) - pour un PC plus ancien</translation>
    </message>
    <message>
        <source>A third of the size and clearly faster, a little less accurate. The larger one can be added later with &quot;Models...&quot;.</source>
        <translation>Un tiers de la taille et nettement plus rapide, un peu moins précis. Le plus grand peut être ajouté plus tard avec «&#xa0;Modèles...&#xa0;».</translation>
    </message>
    <message>
        <source>The editor can set it up for you now:&lt;ul&gt;%1&lt;/ul&gt;About %2 MB, downloaded once from Hugging Face. After that, transcribing needs no connection and no recording leaves this PC. Other models can be added or removed at any time with &quot;Models...&quot;.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;More information&lt;/a&gt;</source>
        <translation>L&apos;éditeur peut le configurer pour vous maintenant&#xa0;:&lt;ul&gt;%1&lt;/ul&gt;Environ %2 MB, téléchargés une seule fois depuis Hugging Face. Ensuite, la transcription ne nécessite aucune connexion et aucun enregistrement ne quitte ce PC. D&apos;autres modèles peuvent être ajoutés ou retirés à tout moment avec «&#xa0;Modèles...&#xa0;».&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;Plus d&apos;informations&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>Télécharger</translation>
    </message>
    <message>
        <source>Not now</source>
        <translation>Pas maintenant</translation>
    </message>
    <message>
        <source>Setting up Transcribe</source>
        <translation>Configuration de Transcribe</translation>
    </message>
    <message>
        <source>Transcribe is ready: choose a recording - or drop one here - and press Transcribe.</source>
        <translation>Transcribe est prêt&#xa0;: choisissez un enregistrement - ou déposez-en un ici - et appuyez sur Transcribe.</translation>
    </message>
    <message>
        <source>Runs on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>S&apos;exécute avec&#xa0;: %1. &lt;a href=&quot;settings&quot;&gt;Paramètres...&lt;/a&gt;</translation>
    </message>
    <message>
        <source>%1 is not a recording - Transcribe takes audio files (%2).</source>
        <translation>%1 n&apos;est pas un enregistrement - Transcribe accepte les fichiers audio (%2).</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>Cet enregistrement ne peut pas être lu</translation>
    </message>
    <message>
        <source>Not a recording</source>
        <translation>Pas un enregistrement</translation>
    </message>
    <message>
        <source>A transcription is running - this recording is set for the next one.</source>
        <translation>Une transcription est en cours - cet enregistrement est prévu pour la suivante.</translation>
    </message>
    <message>
        <source>Release to set it as the recording, then click Transcribe.</source>
        <translation>Relâchez pour le définir comme enregistrement, puis cliquez sur Transcribe.</translation>
    </message>
    <message>
        <source>Drop the recording here</source>
        <translation>Déposez l&apos;enregistrement ici</translation>
    </message>
    <message numerus="yes">
        <source>Listened to %1 (%n reading(s)) for a comparison.</source>
        <translation>
            <numerusform>%1 écouté (%n passe) pour une comparaison.</numerusform>
            <numerusform>%1 écouté (%n passes) pour une comparaison.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on %1 in %2 s (%3 s of audio, %4): %5</source>
        <translation>
            <numerusform>%n note sur %1 en %2 s (%3 s d&apos;audio, %4)&#xa0;: %5</numerusform>
            <numerusform>%n notes sur %1 en %2 s (%3 s d&apos;audio, %4)&#xa0;: %5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n note(s) on %1 in %2 s</comment>
        <translation>
            <numerusform>%n piste</numerusform>
            <numerusform>%n pistes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 BPM on average, %2; the tempo follows the performance (%n change(s)).</source>
        <translation>
            <numerusform>%1 BPM en moyenne, %2&#xa0;; le tempo suit l&apos;interprétation (%n changement).</numerusform>
            <numerusform>%1 BPM en moyenne, %2&#xa0;; le tempo suit l&apos;interprétation (%n changements).</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard: %2.</source>
        <translation>
            <numerusform>%n passe fusionnée, conservé ce qu&apos;au moins %1 ont entendu&#xa0;: %2.</numerusform>
            <numerusform>%n passes fusionnées, conservé ce qu&apos;au moins %1 ont entendu&#xa0;: %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.</source>
        <translation>
            <numerusform>%n passe fusionnée, conservé ce qu&apos;au moins %1 ont entendu (coups de batterie&#xa0;: %2)&#xa0;: %3.</numerusform>
            <numerusform>%n passes fusionnées, conservé ce qu&apos;au moins %1 ont entendu (coups de batterie&#xa0;: %2)&#xa0;: %3.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - up to %n minute(s)</source>
        <translation>
            <numerusform>%1 - jusqu&apos;à %n minute</numerusform>
            <numerusform>%1 - jusqu&apos;à %n minutes</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TransposeDialog</name>
    <message>
        <source>Transpose Selection</source>
        <translation>Transposer la sélection</translation>
    </message>
    <message>
        <source>Number of semitones: </source>
        <translation>Nombre de demi-tons&#xa0;: </translation>
    </message>
    <message>
        <source>up</source>
        <translation>vers le haut</translation>
    </message>
    <message>
        <source>down</source>
        <translation>vers le bas</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>Accepter</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>Transposer la sélection</translation>
    </message>
</context>
<context>
    <name>TweakTarget</name>
    <message>
        <source>Tweak</source>
        <comment>undo step: a value changed by the tweak keys</comment>
        <translation>Ajustement fin</translation>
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
        <translation>Mise à jour disponible</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Update Available&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;Mise à jour disponible&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Version %1&lt;/b&gt; is available &amp;nbsp; (current: %2)</source>
        <translation>&lt;b&gt;La version %1&lt;/b&gt; est disponible &amp;nbsp; (actuelle&#xa0;: %2)</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading changelog...&lt;/i&gt;</source>
        <translation>&lt;i&gt;Chargement de la liste des modifications...&lt;/i&gt;</translation>
    </message>
    <message>
        <source>The app will save your work and restart automatically.</source>
        <translation>L&apos;application enregistrera votre travail et redémarrera automatiquement.</translation>
    </message>
    <message>
        <source>Update Now</source>
        <translation>Mettre à jour maintenant</translation>
    </message>
    <message>
        <source>After Exit</source>
        <translation>Après la fermeture</translation>
    </message>
    <message>
        <source>Download Manual</source>
        <translation>Télécharger le manuel</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>Ignorer</translation>
    </message>
    <message>
        <source>&lt;i&gt;No changelog details available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Aucun détail de la liste des modifications n&apos;est disponible pour cette version.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href=&apos;%1&apos;&gt;Liste complète des modifications&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Site web&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load changelog. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Impossible de charger la liste des modifications. Consultez le &lt;a href=&apos;%1&apos;&gt;site web&lt;/a&gt; pour plus de détails.&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>UsageGraph</name>
    <message>
        <source>not available</source>
        <translation>indisponible</translation>
    </message>
</context>
<context>
    <name>VariantPickDialog</name>
    <message>
        <source>Pick a Variant</source>
        <translation>Choisir une variante</translation>
    </message>
    <message>
        <source>Variant</source>
        <translation>Variante</translation>
    </message>
    <message>
        <source>Score</source>
        <extracomment>column header: the rating the editor gave a variant (a number, not sheet music)</extracomment>
        <translation>Score</translation>
    </message>
    <message>
        <source>Notes</source>
        <translation>Notes</translation>
    </message>
    <message>
        <source>Pick</source>
        <extracomment>column header (a noun): who recommends the variant - the score, the language model or both</extracomment>
        <translation>Recommandation</translation>
    </message>
    <message>
        <source>What the score says</source>
        <translation>Ce que dit le score</translation>
    </message>
    <message>
        <source>The variants in the score&apos;s order (the ones that fill the range first). The selected one is in the document for listening, exactly as it would be used. Double-click plays it.</source>
        <translation>Les variantes dans l&apos;ordre du score (celles qui remplissent la plage en premier). La variante sélectionnée est dans le document pour l&apos;écoute, exactement comme elle serait utilisée. Un double-clic la lit.</translation>
    </message>
    <message>
        <source>Play Alone</source>
        <translation>Lire seule</translation>
    </message>
    <message>
        <source>Plays only the range with the selected variant. Space plays again (as the last Play) or stops.</source>
        <translation>Lit uniquement la plage avec la variante sélectionnée. Espace relit (comme la dernière lecture) ou arrête.</translation>
    </message>
    <message>
        <source>Play in Context</source>
        <translation>Lire en contexte</translation>
    </message>
    <message>
        <source>Plays bars of the piece before the range, the range, and - where the piece goes on - bars after it: to hear whether the transitions fit.</source>
        <translation>Lit des mesures du morceau avant la plage, la plage, et - là où le morceau continue - des mesures après elle&#xa0;: pour entendre si les transitions s&apos;enchaînent.</translation>
    </message>
    <message>
        <source>1 bar</source>
        <translation>1 mesure</translation>
    </message>
    <message>
        <source>2 bars</source>
        <translation>2 mesures</translation>
    </message>
    <message>
        <source>4 bars</source>
        <translation>4 mesures</translation>
    </message>
    <message>
        <source>8 bars</source>
        <translation>8 mesures</translation>
    </message>
    <message>
        <source>From the start</source>
        <translation>Depuis le début</translation>
    </message>
    <message>
        <source>How much of the piece around the range &quot;Play in Context&quot; plays</source>
        <translation>Quelle part du morceau autour de la plage est lue par «&#xa0;Lire en contexte&#xa0;»</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Play a variant when it is selected (compare them with the arrow keys)</source>
        <translation>Lire une variante dès qu&apos;elle est sélectionnée (comparez-les avec les touches fléchées)</translation>
    </message>
    <message>
        <source>Use This Variant</source>
        <translation>Utiliser cette variante</translation>
    </message>
    <message>
        <source>Generate Again</source>
        <translation>Générer à nouveau</translation>
    </message>
    <message>
        <source>New variants for the same range</source>
        <translation>Nouvelles variantes pour la même plage</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting; the panel that asked opens it again.</source>
        <translation>Masque cette fenêtre - les variantes restent en attente&#xa0;; le panneau qui les a demandées la rouvre.</translation>
    </message>
    <message>
        <source>No variant is in the document right now - one that is only there for listening is not saved with it. Select or play a variant to put it in again.</source>
        <translation>Aucune variante n&apos;est dans le document pour le moment - une variante présente seulement pour l&apos;écoute n&apos;est pas enregistrée avec lui. Sélectionnez ou lisez une variante pour la remettre.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Waiting for the next variants...&lt;/b&gt;</source>
        <translation>&lt;b&gt;En attente des prochaines variantes...&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;No variants wait for a pick.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Aucune variante n&apos;attend de choix.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>The language model suggests v%1: %2</source>
        <translation>Le modèle de langage suggère v%1&#xa0;: %2</translation>
    </message>
    <message>
        <source>score</source>
        <translation>score</translation>
    </message>
    <message>
        <source>language model</source>
        <translation>modèle de langage</translation>
    </message>
    <message>
        <source>Keeps the selected variant.</source>
        <translation>Conserve la variante sélectionnée.</translation>
    </message>
    <message>
        <source>none</source>
        <translation>aucun</translation>
    </message>
    <message>
        <source>Known once it was put into the document</source>
        <translation>Connu une fois placée dans le document</translation>
    </message>
    <message>
        <source>Nothing of it fits the range</source>
        <translation>Rien n&apos;entre dans la plage</translation>
    </message>
    <message>
        <source>Notes it places in the range</source>
        <translation>Notes qu&apos;elle place dans la plage</translation>
    </message>
    <message>
        <source>v%1 has nothing that fits the range - pick another one.</source>
        <translation>v%1 n&apos;a rien qui entre dans la plage - choisissez-en une autre.</translation>
    </message>
    <message>
        <source>v%1 plays in context - Space or Stop ends it.</source>
        <translation>v%1 est lue en contexte - Espace ou Stop l&apos;arrête.</translation>
    </message>
    <message>
        <source>v%1 plays - Space or Stop ends it.</source>
        <translation>v%1 est lue - Espace ou Stop l&apos;arrête.</translation>
    </message>
    <message>
        <source>New variants are being generated...</source>
        <translation>De nouvelles variantes sont en cours de génération...</translation>
    </message>
    <message numerus="yes">
        <source>v%1 is in the document for listening: %n note(s). &quot;Use This Variant&quot; keeps it.</source>
        <translation>
            <numerusform>v%1 est dans le document pour l&apos;écoute&#xa0;: %n note. «&#xa0;Utiliser cette variante&#xa0;» la conserve.</numerusform>
            <numerusform>v%1 est dans le document pour l&apos;écoute&#xa0;: %n notes. «&#xa0;Utiliser cette variante&#xa0;» la conserve.</numerusform>
        </translation>
    </message>
    <message>
        <source>score + language model</source>
        <translation>score + modèle de langage</translation>
    </message>
</context>
<context>
    <name>VariantPicker</name>
    <message>
        <source>Not available here.</source>
        <translation>Indisponible ici.</translation>
    </message>
</context>
<context>
    <name>VariantPreview</name>
    <message>
        <source>Nothing to play.</source>
        <translation>Rien à lire.</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>L&apos;onglet du morceau a été fermé.</translation>
    </message>
    <message>
        <source>No MIDI output - choose one in the Settings (MIDI I/O).</source>
        <translation>Aucune sortie MIDI - choisissez-en une dans les Paramètres (Entrées/sorties MIDI).</translation>
    </message>
    <message>
        <source>The song&apos;s tab could not be brought to the front.</source>
        <translation>L&apos;onglet du morceau n&apos;a pas pu être amené au premier plan.</translation>
    </message>
    <message>
        <source>The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen to the variants.</source>
        <translation>L&apos;émulation SID est armée (bouton C64)&#xa0;: Lecture joue la mélodie d&apos;origine. Désactivez-la pour écouter les variantes.</translation>
    </message>
    <message>
        <source>The comparison&apos;s sync lock plays the left document: unlock it, or show the song on the left.</source>
        <translation>Le verrou de synchronisation de la comparaison lit le document de gauche&#xa0;: déverrouillez-le, ou affichez le morceau à gauche.</translation>
    </message>
    <message>
        <source>Playback did not start - is a MIDI output chosen (Settings &gt; MIDI I/O)?</source>
        <translation>La lecture n&apos;a pas démarré - une sortie MIDI est-elle choisie (Paramètres &gt; Entrées/sorties MIDI)&#xa0;?</translation>
    </message>
    <message>
        <source>The variant could not be read.</source>
        <translation>La variante n&apos;a pas pu être lue.</translation>
    </message>
</context>
<context>
    <name>WanConnectionTest</name>
    <message>
        <source>Test exceeded the overall %1 s budget.</source>
        <translation>Le test a dépassé le budget global de %1 s.</translation>
    </message>
    <message>
        <source>Probing rendezvous /health…</source>
        <translation>Sondage de /health sur le rendezvous…</translation>
    </message>
    <message>
        <source>Rendezvous /health failed: %1</source>
        <translation>Échec de /health sur le rendezvous&#xa0;: %1</translation>
    </message>
    <message>
        <source>Posting session to rendezvous…</source>
        <translation>Envoi de la session au rendezvous…</translation>
    </message>
    <message>
        <source>Code %1 received — peer verifying…</source>
        <translation>Code %1 reçu — vérification du participant…</translation>
    </message>
    <message>
        <source>Generating answer for joiner…</source>
        <translation>Génération de la réponse pour le participant qui rejoint…</translation>
    </message>
    <message>
        <source>ICE + DTLS handshake in progress…</source>
        <translation>Handshake ICE + DTLS en cours…</translation>
    </message>
    <message>
        <source>Peer generating offer…</source>
        <translation>Le participant génère l&apos;offre…</translation>
    </message>
    <message>
        <source>Connection up — measuring latency…</source>
        <translation>Connexion établie — mesure de la latence…</translation>
    </message>
    <message>
        <source>Starting host transport…</source>
        <translation>Démarrage du transport hôte…</translation>
    </message>
    <message>
        <source>Test cancelled.</source>
        <translation>Test annulé.</translation>
    </message>
    <message>
        <source>timeout</source>
        <translation>délai dépassé</translation>
    </message>
    <message>
        <source>rendezvous (health)</source>
        <translation>rendezvous (health)</translation>
    </message>
    <message>
        <source>rendezvous (host %1)</source>
        <translation>rendezvous (hôte %1)</translation>
    </message>
    <message>
        <source>rendezvous (peer %1)</source>
        <translation>rendezvous (participant %1)</translation>
    </message>
    <message>
        <source>transport (host)</source>
        <translation>transport (hôte)</translation>
    </message>
    <message>
        <source>transport (peer)</source>
        <translation>transport (participant)</translation>
    </message>
    <message>
        <source>aborted</source>
        <translation>interrompu</translation>
    </message>
</context>
<context>
    <name>WebRtcJoinDialog</name>
    <message>
        <source>Join WAN Live Session</source>
        <translation>Rejoindre une session en direct WAN</translation>
    </message>
    <message>
        <source>Enter the 4-character code your peer shared with you. The connection runs directly between your machines once the rendezvous matches you up — your edits don&apos;t pass through any server.</source>
        <translation>Saisissez le code à 4 caractères que votre participant vous a communiqué. La connexion passe directement entre vos machines une fois que le rendezvous vous a mis en relation — vos modifications ne transitent par aucun serveur.</translation>
    </message>
    <message>
        <source>Session code:</source>
        <translation>Code de session&#xa0;:</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>Connecter</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>Le code doit comporter exactement 4 caractères.</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>Recherche du code %1…</translation>
    </message>
    <message>
        <source>remote peer</source>
        <translation>participant distant</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ Connecté à %1.</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message numerus="yes">
        <source>⚠ Could not connect within %n second(s). Double-check the code, or have your peer click Start again to mint a fresh one.</source>
        <translation>
            <numerusform>⚠ Impossible de se connecter en %n seconde. Vérifiez le code, ou demandez à votre participant de cliquer à nouveau sur Démarrer pour en générer un nouveau.</numerusform>
            <numerusform>⚠ Impossible de se connecter en %n secondes. Vérifiez le code, ou demandez à votre participant de cliquer à nouveau sur Démarrer pour en générer un nouveau.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>WebRtcStartDialog</name>
    <message>
        <source>WAN Live Session</source>
        <translation>Session en direct WAN</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a WAN Live Session.&lt;/b&gt;&lt;br&gt;Send the code to one peer over chat or voice. They paste it into &lt;i&gt;Join WAN Live Session…&lt;/i&gt; and you&apos;re connected — edits flow directly between your machines, no server in the middle.</source>
        <translation>&lt;b&gt;Vous hébergez une session en direct WAN.&lt;/b&gt;&lt;br&gt;Envoyez le code à un participant par chat ou de vive voix. Il le colle dans &lt;i&gt;Rejoindre une session en direct WAN…&lt;/i&gt; et vous voilà connectés — les modifications circulent directement entre vos machines, sans serveur au milieu.</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>Copier le code</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>Copier uniquement le code à 4 caractères dans le presse-papiers.</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>Copier l&apos;invitation</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>Copier un message d&apos;invitation convivial à coller dans Discord, un chat ou un e-mail.</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peer&lt;/b&gt;</source>
        <translation>&lt;b&gt;Participant connecté&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>Arrêter la session</translation>
    </message>
    <message>
        <source>Contacting rendezvous…</source>
        <translation>Contact du rendezvous…</translation>
    </message>
    <message>
        <source>Share this code with your peer — waiting for them to join…</source>
        <translation>Partagez ce code avec votre participant — en attente de son arrivée…</translation>
    </message>
    <message>
        <source>(waiting for peer…)</source>
        <translation>(en attente du participant…)</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ Code %1 copié dans le presse-papiers.</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI live session.

In MidiEditor: Collab → Join WAN Live Session…
Code: %1

(Code expires in 5 minutes.)</source>
        <translation>Rejoignez ma session en direct MidiEditor AI.

Dans MidiEditor&#xa0;: Collaboration → Rejoindre une session en direct WAN…
Code&#xa0;: %1

(Le code expire dans 5 minutes.)</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ Invitation copiée — collez-la dans Discord, un chat ou un e-mail.</translation>
    </message>
</context>
<context>
    <name>WebhookClient</name>
    <message>
        <source>Webhook URL is not a valid http(s) URL.</source>
        <translation>L&apos;URL du webhook n&apos;est pas une URL http(s) valide.</translation>
    </message>
    <message>
        <source>Posted to Discord webhook (HTTP %1).</source>
        <translation>Publié sur le webhook Discord (HTTP %1).</translation>
    </message>
    <message>
        <source>Discord webhook returned HTTP %1.</source>
        <translation>Le webhook Discord a renvoyé HTTP %1.</translation>
    </message>
    <message>
        <source>Webhook error: %1 returned HTTP %2.</source>
        <translation>Erreur de webhook&#xa0;: %1 a renvoyé HTTP %2.</translation>
    </message>
    <message>
        <source>Webhook error: could not reach %1 (network error %2).</source>
        <translation>Erreur de webhook&#xa0;: impossible de joindre %1 (erreur réseau %2).</translation>
    </message>
</context>
<context>
    <name>WelcomeBackDialog</name>
    <message>
        <source>Welcome back</source>
        <translation>Bon retour</translation>
    </message>
    <message>
        <source>&lt;b&gt;Welcome back to the session hosted by %1.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Bon retour dans la session hébergée par %1.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No host-side changes to apply.</source>
        <translation>Aucune modification côté hôte à appliquer.</translation>
    </message>
    <message>
        <source>OK, got it</source>
        <translation>OK, compris</translation>
    </message>
    <message numerus="yes">
        <source>Applied &lt;b&gt;%n change(s)&lt;/b&gt; from the host into your file.</source>
        <translation>
            <numerusform>&lt;b&gt;%n modification&lt;/b&gt; de l&apos;hôte a été appliquée à votre fichier.</numerusform>
            <numerusform>&lt;b&gt;%n modifications&lt;/b&gt; de l&apos;hôte ont été appliquées à votre fichier.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;span style=&apos;color:#c66;&apos;&gt;The host turned down %n of your commit(s).&lt;/span&gt; Your pre-merge state has been saved to the same folder so you can recover any rejected work manually:</source>
        <translation>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;L&apos;hôte a refusé %n de vos commits.&lt;/span&gt; Votre état avant fusion a été enregistré dans le même dossier afin que vous puissiez récupérer manuellement le travail rejeté&#xa0;:</numerusform>
            <numerusform>&lt;span style=&apos;color:#c66;&apos;&gt;L&apos;hôte a refusé %n de vos commits.&lt;/span&gt; Votre état avant fusion a été enregistré dans le même dossier afin que vous puissiez récupérer manuellement le travail rejeté&#xa0;:</numerusform>
        </translation>
    </message>
</context>
</TS>
