<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_TW" sourcelanguage="en">
<context>
    <name>AboutDialog</name>
    <message>
        <source>About</source>
        <translation>關於</translation>
    </message>
    <message>
        <source>Version: %1 (%2-Bit)</source>
        <extracomment>%1 = version number, %2 = 32 or 64</extracomment>
        <translation>版本：%1（%2 位）</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>MIT License - runs the models on this PC, downloaded on demand with its LICENSE.txt and ThirdPartyNotices.txt</source>
        <translation>MIT 許可證 — 在本機執行模型，按需下載並附帶其 LICENSE.txt 和 ThirdPartyNotices.txt</translation>
    </message>
    <message>
        <source>Models</source>
        <comment>About dialog: heading</comment>
        <translation>模型</translation>
    </message>
    <message>
        <source>The models for MidiCreator, Song Plan and Transcribe are downloaded on demand and are licensed by their authors. The Native models window (Models...) shows each model&apos;s license; its Hugging Face page button opens the model&apos;s page.</source>
        <translation>MidiCreator、歌曲規劃和轉錄所用的模型按需下載，並由其作者授權。本機模型視窗（模型…）會顯示每個模型的許可證；其 Hugging Face 頁面按鈕會開啟該模型頁面。</translation>
    </message>
    <message>
        <source>AI-powered fork by %1</source>
        <translation>由 %1 開發的 AI 增強分支</translation>
    </message>
    <message>
        <source>the models converted for the editor and its ONNX Runtime</source>
        <translation>為編輯器轉換的模型及其 ONNX Runtime</translation>
    </message>
    <message>
        <source>Based on MidiEditor by %1</source>
        <translation>基於 %1 的 MidiEditor</translation>
    </message>
    <message>
        <source>Original MidiEditor by</source>
        <comment>About dialog heading: the author&apos;s name follows</comment>
        <translation>原版 MidiEditor 作者：</translation>
    </message>
    <message>
        <source>Website: %1</source>
        <translation>網站：%1</translation>
    </message>
    <message>
        <source>Fork Heritage</source>
        <comment>About dialog heading: the projects this one comes from</comment>
        <translation>分支淵源</translation>
    </message>
    <message>
        <source>Contributors</source>
        <comment>About dialog: heading</comment>
        <translation>貢獻者</translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>About dialog: heading</comment>
        <translation>致謝</translation>
    </message>
    <message>
        <source>3D icons by %1</source>
        <translation>3D 圖示：%1</translation>
    </message>
    <message>
        <source>Flat icons designed by %1</source>
        <translation>扁平圖示設計：%1</translation>
    </message>
    <message>
        <source>Metronome sound by %1</source>
        <translation>節拍器音效：%1</translation>
    </message>
    <message>
        <source>Third party Libraries</source>
        <comment>About dialog: heading</comment>
        <translation>第三方庫</translation>
    </message>
</context>
<context>
    <name>AdditionalMidiSettingsWidget</name>
    <message>
        <source>Additional Midi Settings</source>
        <translation>附加 MIDI 設定</translation>
    </message>
    <message>
        <source>Default ticks per quarter note:</source>
        <translation>每四分音符預設 tick 數：</translation>
    </message>
    <message>
        <source>Note: There aren&apos;t many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files.</source>
        <translation>注意：沒有太多理由修改此項。MIDI 檔案有一個解析度，表示一個四分音符能容納多少 tick。數值越高 = 細節越多。為相容性可能需要較低的數值。僅影響新檔案。</translation>
    </message>
    <message>
        <source>Manually stop notes</source>
        <translation>手動停止音符</translation>
    </message>
    <message>
        <source>Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly).</source>
        <translation>注意：通常不應啟用上述選項。僅當停止按鈕無法按預期停止播放（例如某些音符未被正確停止）時才需要。</translation>
    </message>
    <message>
        <source>Smooth playback scrolling</source>
        <translation>平滑播放滾動</translation>
    </message>
    <message>
        <source>Modern grid snap (snap to the nearest grid line)</source>
        <translation>現代網格吸附（吸附到最近的網格線）</translation>
    </message>
    <message>
        <source>With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line).</source>
        <translation>啟用磁吸時：現代模式會將音符硬吸附到最近的網格線（類似 DAW）— 包括繪製新音符時。關閉則使用傳統行為（僅在網格線附近產生磁吸）。</translation>
    </message>
    <message>
        <source>Metronome loudness:</source>
        <translation>節拍器音量：</translation>
    </message>
    <message>
        <source>Start command:</source>
        <translation>啟動命令：</translation>
    </message>
    <message>
        <source>The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below.</source>
        <translation>啟動命令可用於在每次啟動 MidiEditor 時啟動其他軟體元件（例如 MIDI 合成器）。可在下方欄位中檢視所啟動軟體/指令碼的輸出。</translation>
    </message>
</context>
<context>
    <name>AgentRunner</name>
    <message>
        <source>Model does not support tool calling — pick a different model in Settings → AI, or switch to Simple mode for this request. (Provider response: %1)</source>
        <translation>模型不支援工具呼叫 — 請在 設定 → AI 中選擇其他模型，或為此請求切換到簡單模式。（服務商響應：%1）</translation>
    </message>
    <message>
        <source>Agent stopped because the model repeated the same write tool call without making progress. Try again with a shorter request or a different model.</source>
        <translation>代理已停止，因為模型重複發起相同的寫入工具呼叫而沒有進展。請嘗試更短的請求或其他模型。</translation>
    </message>
    <message>
        <source>Agent stopped: setup steps were applied but the model did not produce musical notes after repeated attempts. Try a different model (Claude, Gemini, GPT-5.4) or refine the prompt.</source>
        <translation>代理已停止：設定步驟已應用，但模型在多次嘗試後仍未產生音符。請嘗試其他模型（Claude、Gemini、GPT-5.4）或最佳化提示詞。</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1（重試 %n 次後）</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent is already running.</source>
        <translation>代理已在執行。</translation>
    </message>
    <message>
        <source>Agent cancelled by user.</source>
        <translation>代理已被使用者取消。</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step of the Agent Steps pane, %2 = the title of the tab the step works in</extracomment>
        <translation>%1 [於 %2]</translation>
    </message>
    <message>
        <source>%1 (dry run)</source>
        <extracomment>a step label of a tool call that only reports what it would change</extracomment>
        <translation>%1（試執行）</translation>
    </message>
    <message>
        <source>New track</source>
        <translation>新建軌道</translation>
    </message>
    <message>
        <source>New track — %1</source>
        <translation>新建軌道 — %1</translation>
    </message>
    <message>
        <source>Write — bars %1-%2 (pick a variant in the window)</source>
        <translation>寫入 — 第 %1-%2 小節（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Write: %1 — bars %2-%3 (pick a variant in the window)</source>
        <translation>寫入：%1 — 第 %2-%3 小節（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Write — from bar %1 (pick a variant in the window)</source>
        <translation>寫入 — 從第 %1 小節開始（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Write: %1 — from bar %2 (pick a variant in the window)</source>
        <translation>寫入：%1 — 從第 %2 小節開始（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Write (pick a variant in the window)</source>
        <translation>寫入（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Write: %1 (pick a variant in the window)</source>
        <translation>寫入：%1（在視窗中挑選一個變體）</translation>
    </message>
    <message>
        <source>Create track</source>
        <translation>建立軌道</translation>
    </message>
    <message>
        <source>Create track — %1</source>
        <translation>建立軌道 — %1</translation>
    </message>
    <message numerus="yes">
        <source>Insert events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>插入事件 — 軌道 %1（%n 個事件）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Replace events — Track %1 (%n event(s))</source>
        <translation>
            <numerusform>替換事件 — 軌道 %1（%n 個事件）</numerusform>
        </translation>
    </message>
    <message>
        <source>Delete events — Track %1</source>
        <translation>刪除事件 — 軌道 %1</translation>
    </message>
    <message numerus="yes">
        <source>Delete selected events — %n by index</source>
        <translation>
            <numerusform>刪除選中事件 — 按索引 %n 個</numerusform>
        </translation>
    </message>
    <message>
        <source>Rename track — Track %1 → %2</source>
        <translation>重新命名軌道 — 軌道 %1 → %2</translation>
    </message>
    <message>
        <source>Set channel — Track %1 → Ch %2</source>
        <translation>設定通道 — 軌道 %1 → 通道 %2</translation>
    </message>
    <message>
        <source>Remove track — Track %1</source>
        <translation>移除軌道 — 軌道 %1</translation>
    </message>
    <message>
        <source>Read selection</source>
        <translation>讀取選區</translation>
    </message>
    <message>
        <source>Set tempo — %1 µs/quarter</source>
        <translation>設定速度 — %1 微秒/四分音符</translation>
    </message>
    <message>
        <source>Set tempo — %1 BPM</source>
        <translation>設定速度 — %1 BPM</translation>
    </message>
    <message>
        <source>Set tempo</source>
        <translation>設定速度</translation>
    </message>
    <message>
        <source>Read timing map</source>
        <translation>讀取速度對映</translation>
    </message>
    <message>
        <source>Set time signature — %1/%2</source>
        <translation>設定拍號 — %1/%2</translation>
    </message>
    <message>
        <source>Set time signature</source>
        <translation>設定拍號</translation>
    </message>
    <message>
        <source>Move events — Track %1 → Track %2</source>
        <translation>移動事件 — 軌道 %1 → 軌道 %2</translation>
    </message>
    <message>
        <source>Search manual</source>
        <translation>搜尋手冊</translation>
    </message>
    <message>
        <source>Search manual — &quot;%1&quot;</source>
        <translation>搜尋手冊 — “%1”</translation>
    </message>
    <message>
        <source>Read manual — %1</source>
        <translation>閱讀手冊 — %1</translation>
    </message>
    <message>
        <source>Read MidiCreator guide — %1</source>
        <translation>閱讀 MidiCreator 指南 — %1</translation>
    </message>
    <message>
        <source>Transpose %1 st + fold to C3-C6</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>移調 %1 個半音 + 摺疊到 C3-C6</translation>
    </message>
    <message>
        <source>Transpose %1 st</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation>移調 %1 個半音</translation>
    </message>
    <message>
        <source>Split chords — Track %1 → voice tracks</source>
        <translation>拆分和絃 — 軌道 %1 → 聲部軌道</translation>
    </message>
    <message>
        <source>Copy notes — Track %1 → Track %2</source>
        <translation>複製音符 — 軌道 %1 → 軌道 %2</translation>
    </message>
    <message>
        <source>Convert tempo — %1 → %2 BPM</source>
        <translation>轉換速度 — %1 → %2 BPM</translation>
    </message>
    <message>
        <source>Convert tempo — to %1 BPM</source>
        <translation>轉換速度 — 轉換為 %1 BPM</translation>
    </message>
    <message>
        <source>Convert tempo</source>
        <translation>轉換速度</translation>
    </message>
    <message>
        <source>Thin tempo map</source>
        <translation>精簡速度對映</translation>
    </message>
    <message>
        <source>Query events — Track %1</source>
        <translation>查詢事件 — 軌道 %1</translation>
    </message>
    <message>
        <source>Get track info</source>
        <translation>獲取軌道資訊</translation>
    </message>
    <message>
        <source>Get editor state</source>
        <translation>獲取編輯器狀態</translation>
    </message>
    <message>
        <source>List open documents</source>
        <translation>列出已開啟的文件</translation>
    </message>
    <message>
        <source>Read document overview — #%1</source>
        <translation>讀取文件概覽 — #%1</translation>
    </message>
    <message numerus="yes">
        <source>Import %n track(s) — from document #%1</source>
        <translation>
            <numerusform>匯入 %n 條軌道 — 來自文件 #%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Import tracks — from document #%1</source>
        <translation>匯入軌道 — 來自文件 #%1</translation>
    </message>
    <message>
        <source>Save document</source>
        <translation>儲存文件</translation>
    </message>
    <message>
        <source>Save as new file</source>
        <translation>另存為新檔案</translation>
    </message>
    <message>
        <source>Save as — %1</source>
        <translation>另存為 — %1</translation>
    </message>
    <message>
        <source>New document</source>
        <translation>新建文件</translation>
    </message>
    <message>
        <source>Open document</source>
        <translation>開啟文件</translation>
    </message>
    <message>
        <source>Open document — %1</source>
        <translation>開啟文件 — %1</translation>
    </message>
    <message>
        <source>Close document — #%1</source>
        <translation>關閉文件 — #%1</translation>
    </message>
    <message>
        <source>⇄ SWITCH DOCUMENT → #%1</source>
        <extracomment>written in capitals on purpose - it stands out among the other steps</extracomment>
        <translation>⇄ 切換文件 → #%1</translation>
    </message>
    <message>
        <source>Validate FFXIV constraints</source>
        <translation>驗證 FFXIV 約束</translation>
    </message>
    <message>
        <source>Delete colliding notes (FFXIV)</source>
        <translation>刪除衝突音符（FFXIV）</translation>
    </message>
    <message>
        <source>Setup channel pattern &amp; guitar switches</source>
        <translation>設定通道模式與吉他切換</translation>
    </message>
    <message>
        <source>Convert GM drums — Track %1</source>
        <translation>轉換 GM 鼓組 — 軌道 %1</translation>
    </message>
    <message>
        <source>Clone document</source>
        <translation>克隆文件</translation>
    </message>
    <message numerus="yes">
        <source>Agent stopped at step limit (%n step(s)).</source>
        <translation>
            <numerusform>代理在步數上限處停止（%n 步）。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiClient</name>
    <message>
        <source>No API key configured. Please set your API key in Settings.</source>
        <translation>未設定 API 金鑰。請在設定中設定你的 API 金鑰。</translation>
    </message>
    <message>
        <source>A request is already in progress.</source>
        <translation>已有請求正在進行中。</translation>
    </message>
    <message>
        <source>No API key configured.</source>
        <translation>未設定 API 金鑰。</translation>
    </message>
    <message>
        <source>Connection test timed out. The server did not answer in time - with a local model this can simply mean it is still loading.</source>
        <translation>連線測試超時。伺服器未及時響應 — 對於本地模型，這可能只是它仍在載入。</translation>
    </message>
    <message>
        <source>Request timed out. The prompt may be too complex for this model, or the provider is slow. Try a simpler prompt or a different model.</source>
        <translation>請求超時。提示詞對該模型可能過於複雜，或服務商響應緩慢。請嘗試更簡單的提示詞或其他模型。</translation>
    </message>
    <message>
        <source>Invalid API key. Please check your key in Settings.</source>
        <translation>API 金鑰無效。請在設定中檢查你的金鑰。</translation>
    </message>
    <message>
        <source>You exceeded your current quota, please check your plan and billing details.</source>
        <translation>已超出當前配額，請檢查你的套餐和賬單資訊。</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Please wait a moment and try again - if it keeps happening, check your provider quota or switch model.</source>
        <translation>已達到 %1 的速率限制。請稍候再試 — 若持續出現，請檢查服務商配額或切換模型。</translation>
    </message>
    <message>
        <source>The model produced a tool call that %1 could not parse - usually because one call tried to write too much and ran out of context. Ask for a smaller step (one track, a few bars at a time), or give the model a larger context window. Server said: %2</source>
        <translation>模型產生的工具呼叫無法被 %1 解析 — 通常是因為某次呼叫試圖寫入過多內容而導致上下文耗盡。請要求更小的步驟（一次一條軌道、每次幾小節），或為模型提供更大的上下文視窗。伺服器返回：%2</translation>
    </message>
    <message>
        <source>%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.</source>
        <translation>%1 正忙或暫時不可用（HTTP %2）。請稍後重試。</translation>
    </message>
    <message>
        <source>Can&apos;t reach the Ollama server at %1. Is Ollama installed and running? Start it (run &quot;ollama serve&quot; or launch the Ollama app), then try again. See the manual for local-AI setup.</source>
        <translation>無法連線到 %1 上的 Ollama 伺服器。Ollama 是否已安裝並執行？請啟動它（執行 &quot;ollama serve&quot; 或開啟 Ollama 應用），然後重試。本地 AI 設定見使用手冊。</translation>
    </message>
    <message>
        <source>Unable to connect to the API. Please check your internet connection.</source>
        <translation>無法連線到 API。請檢查網路連線。</translation>
    </message>
    <message>
        <source>Network hiccup talking to %1. Please try again.</source>
        <translation>與 %1 通訊時網路出現波動。請重試。</translation>
    </message>
    <message>
        <source>API error (HTTP %1): %2</source>
        <translation>API 錯誤（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Rate limited - retrying in %1 s (%2/%3)...</source>
        <translation>觸發速率限制 — 將在 %1 秒後重試（%2/%3）…</translation>
    </message>
    <message>
        <source>Service busy - retrying in %1 s (%2/%3)...</source>
        <translation>服務繁忙 — 將在 %1 秒後重試（%2/%3）…</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Try again in about %2 s - this is your provider account&apos;s limit, not a bug. Check your quota or switch model if it persists.</source>
        <translation>已達到 %1 的速率限制。請在約 %2 秒後重試 — 這是你服務商賬戶的限制，不是程式缺陷。若持續出現，請檢查配額或切換模型。</translation>
    </message>
    <message>
        <source>Invalid response from API.</source>
        <translation>API 返回了無效響應。</translation>
    </message>
    <message>
        <source>Connection successful! Model: %1</source>
        <translation>連線成功！模型：%1</translation>
    </message>
    <message>
        <source>Claude ended without output (stop_reason=%1) - the model returned no text and no tool call.</source>
        <translation>Claude 在無輸出情況下結束（stop_reason=%1）— 模型既未返回文字也未返回工具呼叫。</translation>
    </message>
    <message>
        <source>Empty response from API.</source>
        <translation>API 返回了空響應。</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). Try a simpler request, reduce the number of tracks/measures, or increase the token limit in Settings.</source>
        <translation>響應被截斷（達到輸出 token 上限）。請嘗試更簡單的請求、減少軌道/小節數量，或在設定中提高 token 上限。</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). This request may be too complex for Simple mode. Switch to Agent mode for large compositions.</source>
        <translation>響應被截斷（達到輸出 token 上限）。該請求對簡單模式可能過於複雜。大型作品請切換到代理模式。</translation>
    </message>
    <message>
        <source>Request timed out - no more data arrived from the server. With a local model the answer may simply need longer than the current limit; with a remote provider the connection dropped.</source>
        <translation>請求超時 — 伺服器不再返回資料。對於本地模型，答案可能只是需要超過當前時限；對於遠端服務商，則是連線中斷了。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection changed to the ChatGPT plan meanwhile. Please send the request again.</source>
        <translation>流式傳輸失敗（%1），且期間 AI 連線已切換為 ChatGPT 套餐。請重新傳送請求。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection settings changed meanwhile. Please send the request again.</source>
        <translation>流式傳輸失敗（%1），且期間 AI 連線設定已更改。請重新傳送請求。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) — retrying without streaming…</source>
        <translation>流式傳輸失敗（%1）— 正在改為非流式重試…</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2 %3</source>
        <translation>流式傳輸錯誤（HTTP %1）：%2 %3</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2</source>
        <translation>流式傳輸錯誤（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Gemini streaming error (HTTP %1): %2
%3</source>
        <translation>Gemini 流式傳輸錯誤（HTTP %1）：%2
%3</translation>
    </message>
    <message>
        <source>The answer reached the output token limit before it was complete. Ask for less at once, raise or switch off the token limit in Settings, or use Agent mode for large compositions.</source>
        <translation>回答在完成前達到了輸出 token 上限。請一次少要一些，或在設定中提高/關閉 token 上限，或對大型作品使用代理模式。</translation>
    </message>
    <message>
        <source>Streaming error: %1</source>
        <translation>流式傳輸錯誤：%1</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.</source>
        <translation>Claude 在回答中途停止（%1，HTTP %2）：%3 請重試。</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1): %2</source>
        <translation>Claude 在回答中途停止（%1）：%2</translation>
    </message>
    <message>
        <source>No model selected for the ChatGPT plan. Pick one of your plan&apos;s models in Settings &gt; MidiPilot AI.</source>
        <translation>未為 ChatGPT 套餐選擇模型。請在 設定 &gt; MidiPilot AI 中選擇你套餐中的一個模型。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Please check your internet connection.</source>
        <translation>無法連線 ChatGPT 登入服務。請檢查你的網路連線。</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1). The request was not sent on.</source>
        <translation>ChatGPT 套餐 API 返回了意外的重定向（HTTP %1）。請求未繼續傳送。</translation>
    </message>
    <message>
        <source>Unable to connect to the ChatGPT plan API. Please check your internet connection.</source>
        <translation>無法連線 ChatGPT 套餐 API。請檢查你的網路連線。</translation>
    </message>
    <message>
        <source>Network error talking to the ChatGPT plan API: %1</source>
        <translation>與 ChatGPT 套餐 API 通訊時發生網路錯誤：%1</translation>
    </message>
    <message>
        <source>The model stopped its answer (content filter).</source>
        <translation>模型中止了回答（內容過濾）。</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended incomplete (%1).</source>
        <translation>ChatGPT 套餐的回答不完整（%1）。</translation>
    </message>
    <message>
        <source>no reason given</source>
        <translation>未說明原因</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended without output - the model returned no text and no tool call.</source>
        <translation>ChatGPT 套餐的回答沒有輸出 — 模型未返回文字，也未返回工具呼叫。</translation>
    </message>
    <message>
        <source>ChatGPT plan busy - retrying in %1 s (%2/%3)...</source>
        <translation>ChatGPT 套餐繁忙 — %1 秒後重試（%2/%3）…</translation>
    </message>
    <message>
        <source>Signed out of ChatGPT - the test was stopped.</source>
        <translation>已退出 ChatGPT 登入 — 測試已停止。</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Use &quot;Continue with ChatGPT&quot; first.</source>
        <translation>未透過 ChatGPT 登入。請先使用「使用 ChatGPT 繼續」。</translation>
    </message>
    <message>
        <source>Signed in, but plan usage was not granted for MidiEditor AI. Grant access in the account card.</source>
        <translation>已登入，但未授予 MidiEditor AI 套餐用量許可權。請在賬戶卡片中授予訪問許可權。</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登入已過期。請重新登入。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>無法連線 ChatGPT 登入服務。</translation>
    </message>
    <message>
        <source>Connection test timed out.</source>
        <translation>連線測試超時。</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1).</source>
        <translation>ChatGPT 套餐 API 返回了意外的重定向（HTTP %1）。</translation>
    </message>
    <message>
        <source>Unable to reach the ChatGPT plan API: %1</source>
        <translation>無法訪問 ChatGPT 套餐 API：%1</translation>
    </message>
    <message>
        <source>Signed in, but your plan lists no models for MidiEditor AI.</source>
        <translation>已登入，但你的套餐沒有為 MidiEditor AI 列出任何模型。</translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>已登入 — 你的套餐中有 %n 個可用模型。</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 未登入。請在 設定 &gt; MidiPilot AI 中透過 ChatGPT 登入。</translation>
    </message>
    <message>
        <source>ChatGPT plan - plan usage was not granted for this sign-in. Grant access in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 此次登入未授予套餐用量許可權。請在 設定 &gt; MidiPilot AI 中授予訪問許可權。</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 你的登入已過期。請在 設定 &gt; MidiPilot AI 中重新登入。</translation>
    </message>
    <message>
        <source>ChatGPT plan - the request was stopped because you signed out of ChatGPT.</source>
        <translation>ChatGPT 套餐 — 由於你已退出 ChatGPT 登入，請求已停止。</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (Gemini produced an invalid function call — try a different model or simpler prompt)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）（Gemini 生成了無效的函式呼叫 — 請嘗試其他模型或更簡單的提示詞）</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (response cut off — increase max tokens or reduce request size)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）（響應被截斷 — 請增大最大 token 數或減小請求規模）</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）（被 Gemini 安全過濾器攔截）</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (model spent its budget on hidden thinking — try disabling thinking or lowering reasoning effort)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）（模型把額度都花在了隱藏思考上 — 請嘗試關閉思考或降低推理強度）</translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (the model returned no text and no tool call — try rephrasing the prompt)</source>
        <translation>Gemini 未輸出任何內容即結束（finishReason=%1）（模型既未返回文字也未呼叫工具 — 請嘗試換個說法重新表述提示詞）</translation>
    </message>
    <message>
        <source>Your Hugging Face credits are used up (HTTP 402). Wait until the next month&apos;s free credits arrive, or add credits at %1</source>
        <translation>你的 Hugging Face 額度已用完（HTTP 402）。請等待下個月的免費額度到賬，或在 %1 充值</translation>
    </message>
    <message>
        <source>Hugging Face refused the access token (HTTP 403). It needs the permission &quot;Make calls to Inference Providers&quot;. Edit the token at %1 and try again.</source>
        <translation>Hugging Face 拒絕了這個訪問令牌（HTTP 403）。它需要“Make calls to Inference Providers”許可權。請在 %1 編輯令牌後重試。</translation>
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
        <translation>已命名的端點設定：服務商、基礎 URL、API 金鑰和模型。
選擇一項會填充下方欄位 — 在你按“確定”之前不會儲存任何內容。
之後編輯任一欄位會切回（無設定）。
不要與提示詞設定混淆，
後者是將系統提示詞繫結到模型。</translation>
    </message>
    <message>
        <source>Save as…</source>
        <translation>另存為…</translation>
    </message>
    <message>
        <source>Store the current provider, base URL, API key and model under a name.
This is also how a profile is edited: the name of the profile on
screen is pre-filled - keep it to update that profile (you are
asked first), or type a new one to save a copy or rename it.</source>
        <translation>將當前的服務商、基礎 URL、API 金鑰和模型以名稱儲存。
這也是編輯設定的方式：螢幕上顯示的設定名稱會預填 —
保持不變即更新該設定（會先詢問），
或輸入新名稱以儲存副本或重新命名。</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Delete the selected provider profile. The fields keep their values.</source>
        <translation>刪除所選的服務商設定。欄位會保留其值。</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider profile
appears as its own entry - picking one fills base URL, API key and
model from that profile, exactly like picking it in the row above.
The plain &quot;Custom&quot; entry is the unsaved, ad-hoc endpoint.</source>
        <translation>請求發往的地址。
分隔線下方，每個已儲存的服務商設定都作為獨立條目出現 —
選擇一項會從該設定填充基礎 URL、API 金鑰和模型，與在上方行中選擇完全一樣。
普通的“自定義”條目是未儲存的臨時端點。</translation>
    </message>
    <message>
        <source>Use:</source>
        <extracomment>label before the choice how OpenAI is paid for: &quot;ChatGPT plan&quot; or &quot;API key&quot;</extracomment>
        <translation>使用方式：</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT 套餐</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>API 金鑰</translation>
    </message>
    <message>
        <source>Sign in with your ChatGPT account. Eligible usage counts toward your
ChatGPT plan instead of being billed to an API key.</source>
        <translation>使用你的 ChatGPT 賬戶登入。符合條件的用量會計入你的
ChatGPT 套餐，而不是透過 API 金鑰計費。</translation>
    </message>
    <message>
        <source>Use your OpenAI API key. Requests are billed to your OpenAI API account.</source>
        <translation>使用你的 OpenAI API 金鑰。請求會計入你的 OpenAI API 賬戶。</translation>
    </message>
    <message>
        <source>Not available on this system: signing in with ChatGPT needs a
system signature check that this platform does not provide.</source>
        <translation>此係統不可用：透過 ChatGPT 登入需要
系統簽名校驗，而此平臺不提供。</translation>
    </message>
    <message>
        <source>Account:</source>
        <translation>賬戶：</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>從服務商重新整理模型列表</translation>
    </message>
    <message>
        <source>Streaming OK</source>
        <translation>流式傳輸正常</translation>
    </message>
    <message>
        <source>Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request.</source>
        <translation>清除所選模型的臨時流式回退封鎖，並在下次請求時再次嘗試實時流式傳輸。</translation>
    </message>
    <message>
        <source>Manage favourites…</source>
        <translation>管理收藏…</translation>
    </message>
    <message>
        <source>Pick the models that should appear in the dropdowns.
Image / audio / video / embedding models are filtered out automatically.</source>
        <translation>選擇應出現在下拉選單中的模型。
影象/音訊/影片/嵌入模型會被自動過濾。</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>提示詞設定…</translation>
    </message>
    <message>
        <source>Bind a custom system prompt to specific models.
Useful when one model needs different rules than others
(e.g. the shipped &apos;GPT-5.5 Decisive&apos; built-in).</source>
        <translation>將自定義系統提示詞繫結到指定模型。
當一個模型需要與其他模型不同的規則時很有用
（例如內建的“GPT-5.5 Decisive”）。</translation>
    </message>
    <message>
        <source>Automatic (the model&apos;s maximum)</source>
        <translation>自動（模型的最大值）</translation>
    </message>
    <message>
        <source>The most tokens one answer may use - thinking counts toward it.
Automatic lets the model use its full output capacity (recommended).
A step caps the cost of a single answer; a step above what the selected
model can write is lowered to the model&apos;s maximum.
Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic.</source>
        <translation>單次回答最多可用的 token 數 — 思考也計入其中。
自動會使用模型的完整輸出容量（推薦）。
設定上限可限制單次回答的成本；
若設定超過所選模型可寫入的上限，會自動降到模型最大值。
Agent 模式下使用 OpenAI GPT-5 和 GPT-6 模型時始終為自動。</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>重新整理失敗：%1</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>ChatGPT 登入無法儲存為服務商設定。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT first (Continue with ChatGPT above).</source>
        <translation>請先透過 ChatGPT 登入（在上方點選「使用 ChatGPT 繼續」）。</translation>
    </message>
    <message>
        <source>Already loading your plan&apos;s models...</source>
        <translation>正在載入你套餐的模型…</translation>
    </message>
    <message>
        <source>Checking your ChatGPT sign-in (loads the model list, uses no plan usage)...</source>
        <translation>正在檢查你的 ChatGPT 登入（會載入模型列表，不消耗套餐用量）…</translation>
    </message>
    <message>
        <source>Loading your plan&apos;s models…</source>
        <translation>正在載入你套餐的模型…</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登入已過期，請重新登入。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>無法連線 ChatGPT 登入服務。</translation>
    </message>
    <message>
        <source>ChatGPT plan: %1</source>
        <translation>ChatGPT 套餐：%1</translation>
    </message>
    <message>
        <source>ChatGPT plan check failed: %1</source>
        <translation>ChatGPT 套餐檢查失敗：%1</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.</source>
        <translation>本次會話中，該模型在簡單和代理兩種模式下實時流式傳輸均失敗。選中它並點選“強制流式傳輸”重試。</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.</source>
        <translation>本次會話中簡單模式的實時流式傳輸失敗。代理模式仍可流式傳輸。選中它並點選“強制流式傳輸”以重試簡單模式。</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.</source>
        <translation>本次會話中代理模式的實時流式傳輸失敗。簡單模式仍可流式傳輸。選中它並點選“強制流式傳輸”以重試代理模式。</translation>
    </message>
    <message>
        <source>(click refresh to load your plan&apos;s models)</source>
        <translation>（點選重新整理以載入你套餐的模型）</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>（登入以載入你套餐的模型）</translation>
    </message>
    <message>
        <source>Force Streaming (Simple + Agent blocked)</source>
        <translation>強制流式傳輸（簡單+代理均被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for this model in both Simple and Agent mode this session.</source>
        <translation>本次會話中該模型在簡單和代理模式下流式傳輸均已被禁用。</translation>
    </message>
    <message>
        <source>Force Streaming (Simple Mode blocked)</source>
        <translation>強制流式傳輸（簡單模式被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for Simple Mode this session. Agent Mode still streams.</source>
        <translation>本次會話中簡單模式的流式傳輸已被禁用。代理模式仍可流式傳輸。</translation>
    </message>
    <message>
        <source>Force Streaming (Agent Mode blocked)</source>
        <translation>強制流式傳輸（代理模式被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for Agent Mode this session. Simple Mode still streams.</source>
        <translation>本次會話中代理模式的流式傳輸已被禁用。簡單模式仍可流式傳輸。</translation>
    </message>
    <message>
        <source>Not used with the ChatGPT plan</source>
        <translation>不適用於 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>This model: up to %1 - used instead</source>
        <translation>此模型：最多 %1 — 已改用該值</translation>
    </message>
    <message>
        <source>This model: up to %1</source>
        <translation>此模型：最多 %1</translation>
    </message>
    <message>
        <source>Models: enter a base URL, then click 🔄 to fetch them</source>
        <translation>模型：輸入基礎 URL，然後點選 🔄 獲取</translation>
    </message>
    <message>
        <source>Models: sign in, then click 🔄 to load your plan&apos;s models</source>
        <translation>模型：登入後點選 🔄 載入你套餐的模型</translation>
    </message>
    <message>
        <source>Models: built-in list (click 🔄 to fetch from provider)</source>
        <translation>模型：內建列表（點選 🔄 從服務商獲取）</translation>
    </message>
    <message>
        <source>today</source>
        <translation>今天</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>昨天</translation>
    </message>
    <message>
        <source>Enter the endpoint&apos;s base URL first.</source>
        <translation>請先輸入端點的基礎 URL。</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>正在從 %1 獲取模型…</translation>
    </message>
    <message>
        <source>(not used with the ChatGPT plan)</source>
        <translation>（不適用於 ChatGPT 套餐）</translation>
    </message>
    <message>
        <source>(not required for Ollama)</source>
        <translation>（Ollama 不需要）</translation>
    </message>
    <message>
        <source>(not required for a local endpoint)</source>
        <translation>（本地端點不需要）</translation>
    </message>
    <message>
        <source>(No profile)</source>
        <translation>（無設定）</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI 模型</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile&apos;s token - chosen on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲規劃）使用此設定的令牌在 Space 上執行 — 在 %1 頁面中選擇。</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this profile&apos;s token: choose it on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲規劃）可以使用此設定的令牌在 Space 上執行：在 %1 頁面中選擇它。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; loaded into the fields.</source>
        <translation>已將服務商設定“%1”載入欄位。</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>儲存服務商設定</translation>
    </message>
    <message>
        <source>Save or update provider profile</source>
        <translation>儲存或更新服務商設定</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model).
Keep the name to update that profile, or type a new one to save a copy:</source>
        <translation>此端點的名稱（服務商、基礎 URL、API 金鑰和模型）。
保持不變以更新該設定，或輸入新名稱以儲存副本：</translation>
    </message>
    <message>
        <source>Please enter a name for the profile.</source>
        <translation>請輸入設定名稱。</translation>
    </message>
    <message>
        <source>Update provider profile</source>
        <translation>更新服務商設定</translation>
    </message>
    <message>
        <source>Update the provider profile &quot;%1&quot;?

Its provider, base URL, API key and model are replaced by what the fields show now.</source>
        <translation>更新服務商設定“%1”？

其服務商、基礎 URL、API 金鑰和模型將被當前欄位中的內容替換。</translation>
    </message>
    <message>
        <source>Could not store the profile.</source>
        <translation>無法儲存該設定。</translation>
    </message>
    <message>
        <source>Rename provider profile</source>
        <translation>重新命名服務商設定</translation>
    </message>
    <message>
        <source>&quot;%1&quot; was saved, and the profile &quot;%2&quot; still describes the same endpoint.

Delete &quot;%2&quot; as well, so &quot;%1&quot; simply replaces it? Answer No to keep both.</source>
        <translation>“%1”已儲存，而設定“%2”仍描述同一端點。

是否同時刪除“%2”，讓“%1”直接取代它？選擇“否”則兩者都保留。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; saved.</source>
        <translation>服務商設定“%1”已儲存。</translation>
    </message>
    <message>
        <source>Delete provider profile</source>
        <translation>刪除服務商設定</translation>
    </message>
    <message>
        <source>Delete the provider profile &quot;%1&quot;? The fields keep their current values.</source>
        <translation>刪除服務商設定“%1”？欄位會保留當前值。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; deleted.</source>
        <translation>服務商設定“%1”已刪除。</translation>
    </message>
    <message numerus="yes">
        <source>%Ln token(s)</source>
        <translation>
            <numerusform>%Ln 個 token</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation>
            <numerusform>已登入 — 你的套餐中有 %n 個可用模型。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n 天前</numerusform>
        </translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1 — refresh recommended</source>
        <translation>來自你的 ChatGPT 套餐的模型，更新於 %1 — 建議重新整理</translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1</source>
        <translation>來自你的 ChatGPT 套餐的模型，更新於 %1</translation>
    </message>
    <message>
        <source>Models updated %1 — refresh recommended</source>
        <translation>模型更新於 %1 — 建議重新整理</translation>
    </message>
    <message>
        <source>Models updated %1</source>
        <translation>模型更新於 %1</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>Plan usage is not granted yet - use &quot;Grant access&quot; above.</source>
        <translation>套餐用量尚未授權 — 請使用上方的“授予訪問許可權”。</translation>
    </message>
    <message>
        <source>The selected model &quot;%1&quot; is not on your plan&apos;s list.</source>
        <translation>所選模型“%1”不在你的套餐列表中。</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1（簡單+代理）</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1（簡單）</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1（代理）</translation>
    </message>
    <message>
        <source>Ollama (local)</source>
        <translation>Ollama（本地）</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定義</translation>
    </message>
    <message>
        <source>Provider profile:</source>
        <translation>服務商設定：</translation>
    </message>
    <message>
        <source>Provider:</source>
        <translation>服務商：</translation>
    </message>
    <message>
        <source>Base URL:</source>
        <translation>基礎 URL：</translation>
    </message>
    <message>
        <source>API Key:</source>
        <translation>API 金鑰：</translation>
    </message>
    <message>
        <source>Show</source>
        <extracomment>button: show the API key in plain text</extracomment>
        <translation>顯示</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>Token Limit:</source>
        <translation>Token 上限：</translation>
    </message>
    <message>
        <source>Thinking:</source>
        <translation>思考：</translation>
    </message>
    <message>
        <source>Enable reasoning (for o-series and GPT-5.x models)</source>
        <translation>啟用推理（適用於 o 系列與 GPT-5.x 模型）</translation>
    </message>
    <message>
        <source>Reasoning Effort:</source>
        <translation>推理強度：</translation>
    </message>
    <message>
        <source>None (no reasoning, fastest)</source>
        <translation>無（不推理，最快）</translation>
    </message>
    <message>
        <source>Low (fast, less thorough)</source>
        <translation>低（快，較不深入）</translation>
    </message>
    <message>
        <source>Medium (balanced)</source>
        <translation>中（均衡）</translation>
    </message>
    <message>
        <source>High (thorough, slower)</source>
        <translation>高（深入，較慢）</translation>
    </message>
    <message>
        <source>Extra High (most thorough)</source>
        <translation>極高（最深入）</translation>
    </message>
    <message>
        <source>Max (GPT-6 Astra, Claude; other models use Extra High)</source>
        <translation>最高（GPT-6 Astra、Claude；其他模型使用「極高」）</translation>
    </message>
    <message>
        <source>Live Streaming:</source>
        <translation>實時流式傳輸：</translation>
    </message>
    <message>
        <source>Context Range:</source>
        <translation>上下文範圍：</translation>
    </message>
    <message>
        <source>FFXIV Mode:</source>
        <translation>FFXIV 模式：</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode</source>
        <translation>啟用 FFXIV 詩人演奏模式</translation>
    </message>
    <message>
        <source>System Prompts:</source>
        <translation>系統提示詞：</translation>
    </message>
    <message>
        <source>Edit System Prompts...</source>
        <translation>編輯系統提示詞…</translation>
    </message>
    <message>
        <source>Open the system prompt editor to customize AI behavior</source>
        <translation>開啟系統提示詞編輯器以自定義 AI 行為</translation>
    </message>
    <message>
        <source>Agent Max Steps:</source>
        <translation>代理最大步數：</translation>
    </message>
    <message>
        <source>Limit steps per request</source>
        <translation>限制每次請求的步數</translation>
    </message>
    <message>
        <source>AI saves your file:</source>
        <translation>AI 儲存你的檔案時：</translation>
    </message>
    <message>
        <source>Ask each time</source>
        <translation>每次詢問</translation>
    </message>
    <message>
        <source>Always save a copy</source>
        <translation>總是儲存副本</translation>
    </message>
    <message>
        <source>Always overwrite</source>
        <translation>總是覆蓋</translation>
    </message>
    <message>
        <source>No extra context</source>
        <translation>無額外上下文</translation>
    </message>
    <message>
        <source>&lt;b&gt;MCP Server&lt;/b&gt;</source>
        <translation>&lt;b&gt;MCP 伺服器&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Enable:</source>
        <translation>啟用：</translation>
    </message>
    <message>
        <source>Start MCP server on launch</source>
        <translation>啟動時開啟 MCP 伺服器</translation>
    </message>
    <message>
        <source>Port:</source>
        <translation>埠：</translation>
    </message>
    <message>
        <source>TCP port for the MCP server (localhost only).</source>
        <translation>MCP 伺服器的 TCP 埠（僅本機）。</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>已停止</translation>
    </message>
    <message>
        <source>Auth Token:</source>
        <translation>認證令牌：</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>生成</translation>
    </message>
    <message>
        <source>Client Config:</source>
        <translation>客戶端設定：</translation>
    </message>
    <message>
        <source>Copy MCP Config to Clipboard</source>
        <translation>複製 MCP 設定到剪貼簿</translation>
    </message>
    <message>
        <source>Copied!</source>
        <translation>已複製！</translation>
    </message>
    <message>
        <source>Test Connection</source>
        <translation>測試連線</translation>
    </message>
    <message>
        <source>Please enter an API key first.</source>
        <translation>請先輸入 API 金鑰。</translation>
    </message>
    <message>
        <source>Testing connection...</source>
        <translation>正在測試連線…</translation>
    </message>
    <message>
        <source>Hide</source>
        <extracomment>button: hide the API key again</extracomment>
        <translation>隱藏</translation>
    </message>
    <message>
        <source>MidiPilot AI</source>
        <translation>MidiPilot AI</translation>
    </message>
    <message>
        <source>Configure the AI API connection for MidiPilot. Select your provider, enter an API key (if required), and choose a model.</source>
        <translation>設定 MidiPilot 的 AI API 連線。選擇服務商，輸入 API 金鑰（如需要），然後選擇模型。</translation>
    </message>
    <message>
        <source>Stream agent responses live (text + tool-call arguments)</source>
        <translation>實時流式顯示代理響應（文字 + 工具呼叫引數）</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot streams the AI&apos;s response token-by-token instead of waiting for the full reply. Recommended; turn off only if your network is flaky or your provider&apos;s SSE implementation is buggy.
The ChatGPT plan always streams - OpenAI requires it for plan requests - whatever this setting says.</source>
        <translation>啟用後，MidiPilot 會逐 token 流式顯示 AI 響應，而不是等待完整回覆。推薦開啟；僅當網路不穩定或服務商的 SSE 實現有問題時才關閉。
無論此設定如何，ChatGPT 套餐始終使用流式傳輸 — OpenAI 對套餐請求有此要求。</translation>
    </message>
    <message numerus="yes">
        <source> measure(s)</source>
        <comment>spin box suffix</comment>
        <extracomment>spin box suffix after the number of measures (with its leading space)</extracomment>
        <translation>
            <numerusform> 小節</numerusform>
        </translation>
    </message>
    <message>
        <source>Off (no surrounding context)</source>
        <translation>關閉（無周圍上下文）</translation>
    </message>
    <message>
        <source>Number of measures before and after the cursor to include as context.
Higher values give the AI more musical context but cost more tokens.
Set to 0 to disable surrounding context.</source>
        <translation>游標前後納入上下文的小節數。
數值越大，AI 獲得的音樂上下文越多，但消耗的 token 也越多。
設為 0 可禁用周圍上下文。</translation>
    </message>
    <message>
        <source>When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:
- All notes in C3-C6 (MIDI 48-84), player auto-transposes
- Monophonic per track (one note at a time)
- Track names must match valid instrument names
- Drums are separate tonal tracks (no GM drum kit)
- Each track needs its own channel with program_change at tick 0</source>
        <translation>啟用後，MidiPilot 會將輸出限制為 FFXIV 吟遊詩人演奏規則：
- 所有音符都在 C3-C6（MIDI 48-84）範圍內，由玩家自動移調
- 每條軌道為單音（同一時間只有一個音符）
- 軌道名稱必須匹配有效的樂器名稱
- 鼓組使用獨立的音高軌道（不使用 GM 鼓組）
- 每條軌道需要自己的通道，並在 tick 0 處設定 program_change</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>system prompts: customised</comment>
        <translation>自定義</translation>
    </message>
    <message>
        <source>Default</source>
        <comment>system prompts: the built-in ones</comment>
        <translation>預設</translation>
    </message>
    <message>
        <source>Off: the Agent keeps working until the task is done - Stop in the panel
ends a run at any time. On: at the number set, the Agent asks whether
to continue.</source>
        <translation>關閉：代理會持續工作直到任務完成 — 隨時可在面板中按「停止」
結束本次執行。開啟：達到設定數值時，代理會詢問
是否繼續。</translation>
    </message>
    <message>
        <source>Steps (rounds of tool calls) per request before the Agent asks whether
to continue (1-999).</source>
        <translation>在代理詢問是否繼續之前，每次請求的步數（工具呼叫輪次，
1-999）。</translation>
    </message>
    <message>
        <source>When MidiPilot or an MCP client saves a document you opened from a MIDI file:
- Ask each time: the AI asks you whether to overwrite the file or save a copy
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); your answer counts for that tab.
- Always save a copy: the file stays untouched, the tab continues on the copy.
- Always overwrite: the file itself is saved, like Ctrl+S.
Other files are never overwritten by the AI.</source>
        <extracomment>the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)</extracomment>
        <translation>當 MidiPilot 或 MCP 客戶端要儲存你從 MIDI 檔案開啟的文件時：
- 每次詢問：AI 會詢問你是覆蓋檔案還是另存副本
  （&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid）；你的回答對該標籤頁生效。
- 始終另存副本：原檔案保持不變，標籤頁繼續在副本上工作。
- 始終覆蓋：直接儲存原檔案，等同於 Ctrl+S。
其他檔案絕不會被 AI 覆蓋。</translation>
    </message>
    <message numerus="yes">
        <source>±%n measure(s) around cursor</source>
        <translation>
            <numerusform>游標周圍 ±%n 小節</numerusform>
        </translation>
    </message>
    <message>
        <source>When enabled, MidiEditor exposes its MIDI editing tools via the
Model Context Protocol (MCP). Any MCP-compatible AI client
(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect
and use the tools to edit MIDI files.</source>
        <translation>啟用後，MidiEditor 會透過模型上下文協議（MCP）
提供其 MIDI 編輯工具。任何相容 MCP 的 AI 客戶端
（Claude Desktop、VS Code Copilot、Cursor 等）都可以連線
並使用這些工具編輯 MIDI 檔案。</translation>
    </message>
    <message>
        <source>(optional - leave empty for no auth)</source>
        <translation>（可選 — 留空表示不認證）</translation>
    </message>
    <message>
        <source>Optional Bearer token for authentication.
If set, MCP clients must include it in the Authorization header.</source>
        <translation>可選的 Bearer 令牌，用於身份認證。
設定後，MCP 客戶端必須在 Authorization 頭中包含它。</translation>
    </message>
    <message>
        <source>Copies the JSON config snippet that MCP clients need.
Paste it into your client&apos;s MCP configuration file.</source>
        <translation>複製 MCP 客戶端所需的 JSON 設定片段。
將其貼上到你的客戶端 MCP 設定檔中。</translation>
    </message>
    <message>
        <source>Running on port %1</source>
        <translation>正在埠 %1 上執行</translation>
    </message>
    <message>
        <source>(enter model name)</source>
        <translation>（輸入模型名稱）</translation>
    </message>
    <message>
        <source>Enter a Hugging Face access token. Create one at %1 and give it the permission &quot;Make calls to Inference Providers&quot;.</source>
        <translation>輸入 Hugging Face 訪問令牌。請在 %1 建立一個，並授予其“Make calls to Inference Providers”許可權。</translation>
    </message>
    <message>
        <source>Task:</source>
        <translation>任務：</translation>
    </message>
    <message>
        <source>Instructions you write once for a recurring job. Choose a task, and from then on a
short request is enough - MidiPilot and connected MCP clients know the rest.
Tasks are written in the prompt profiles.</source>
        <translation>為反覆出現的任務一次寫好的指令。選擇一個任務後，從此只需
簡短請求即可 — MidiPilot 和已連線的 MCP 客戶端知道其餘細節。
任務在提示詞設定檔中編寫。</translation>
    </message>
    <message>
        <source>None</source>
        <comment>task</comment>
        <extracomment>no task chosen</extracomment>
        <translation>無</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered below - chosen on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲規劃）使用下面輸入的令牌在 Space 上執行 — 在 %1 頁面中選擇。</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token entered below: choose it on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲規劃）可以使用下面輸入的令牌在 Space 上執行：在 %1 頁面中選擇它。</translation>
    </message>
</context>
<context>
    <name>AnthropicMessages</name>
    <message>
        <source>Claude: %1 With the API credits of a Max or Team plan, the key must belong to the Console organization linked to the plan (platform.claude.com, Settings &gt; Billing).</source>
        <translation>Claude：%1 若使用 Max 或 Team 套餐的 API 額度，金鑰必須屬於與該套餐關聯的 Console 組織（platform.claude.com，設定 &gt; 賬單）。</translation>
    </message>
    <message>
        <source>Claude API error (HTTP 404): %1 - check the model name.</source>
        <translation>Claude API 錯誤（HTTP 404）：%1 - 請檢查模型名稱。</translation>
    </message>
    <message>
        <source>Claude API error (HTTP %1): %2</source>
        <translation>Claude API 錯誤（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Claude declined this request (refusal, category: %1). Rephrase the request or pick another model.</source>
        <translation>Claude 拒絕了此請求（拒絕，類別：%1）。請改寫請求或選擇其他模型。</translation>
    </message>
    <message>
        <source>The connection closed before the answer was complete.</source>
        <translation>連線在回答完成前已關閉。</translation>
    </message>
    <message>
        <source>Claude produced a tool call with invalid JSON arguments (%1) - usually because one call tried to write too much at once.</source>
        <translation>Claude 返回了引數 JSON 無效的工具呼叫（%1）— 通常是因為某次呼叫試圖一次寫入過多內容。</translation>
    </message>
</context>
<context>
    <name>Appearance</name>
    <message>
        <source>Default</source>
        <comment>colour preset</comment>
        <translation>預設</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <comment>colour preset</comment>
        <translation>彩虹</translation>
    </message>
    <message>
        <source>Neon</source>
        <comment>colour preset</comment>
        <translation>霓虹</translation>
    </message>
    <message>
        <source>Fire</source>
        <comment>colour preset</comment>
        <translation>火焰</translation>
    </message>
    <message>
        <source>Ocean</source>
        <comment>colour preset</comment>
        <translation>海洋</translation>
    </message>
    <message>
        <source>Pastel</source>
        <comment>colour preset</comment>
        <translation>粉彩</translation>
    </message>
    <message>
        <source>Sakura</source>
        <comment>colour preset</comment>
        <translation>櫻花</translation>
    </message>
    <message>
        <source>AMOLED</source>
        <comment>colour preset</comment>
        <translation>AMOLED</translation>
    </message>
    <message>
        <source>Emerald</source>
        <comment>colour preset</comment>
        <translation>翡翠</translation>
    </message>
    <message>
        <source>Punk</source>
        <comment>colour preset</comment>
        <translation>朋克</translation>
    </message>
    <message>
        <source>Unknown</source>
        <comment>colour preset</comment>
        <translation>未知</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsWidget</name>
    <message>
        <source>Theme Change</source>
        <translation>主題更改</translation>
    </message>
    <message>
        <source>Changing the theme requires restarting the application.
Your current file will be saved and reopened automatically.</source>
        <translation>更改主題需要重啟程式。
當前檔案將被儲存並自動重新開啟。</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>重啟</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>介面語言</translation>
    </message>
    <message>
        <source>The language changes at the next start.</source>
        <translation>語言將在下次啟動時更改。</translation>
    </message>
    <message>
        <source>Languages...</source>
        <translation>語言…</translation>
    </message>
    <message>
        <source>Download or remove interface languages</source>
        <translation>下載或移除介面語言</translation>
    </message>
    <message>
        <source>The interface changes to %1 when the editor restarts.</source>
        <translation>編輯器重啟後，介面將切換為 %1。</translation>
    </message>
    <message>
        <source>%1 is installed and chosen as the interface language. It is used when the editor restarts.</source>
        <translation>已安裝 %1 並選為介面語言。編輯器重啟後生效。</translation>
    </message>
    <message>
        <source>The interface returns to English when the editor restarts.</source>
        <translation>編輯器重啟後，介面將恢復為英文。</translation>
    </message>
    <message>
        <source>Restart now</source>
        <translation>立即重啟</translation>
    </message>
    <message>
        <source>Later</source>
        <translation>稍後</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>外觀</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>主題</translation>
    </message>
    <message>
        <source>System (Auto)</source>
        <translation>跟隨系統（自動）</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>深色</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>淺色</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>經典</translation>
    </message>
    <message>
        <source>Sakura</source>
        <translation>櫻花</translation>
    </message>
    <message>
        <source>AMOLED</source>
        <translation>AMOLED</translation>
    </message>
    <message>
        <source>Material Dark</source>
        <translation>Material 深色</translation>
    </message>
    <message>
        <source>MidiEditor AI (Default)</source>
        <translation>MidiEditor AI（預設）</translation>
    </message>
    <message>
        <source>Application Style</source>
        <translation>應用樣式</translation>
    </message>
    <message>
        <source>Color Preset</source>
        <translation>配色預設</translation>
    </message>
    <message>
        <source>Strip Style</source>
        <translation>條帶樣式</translation>
    </message>
    <message>
        <source>Highlight between octaves</source>
        <translation>按八度分組高亮</translation>
    </message>
    <message>
        <source>Highlight notes by keys</source>
        <translation>按調性高亮音符</translation>
    </message>
    <message>
        <source>Highlight alternatively</source>
        <translation>交替高亮</translation>
    </message>
    <message>
        <source>Event Opacity</source>
        <translation>事件不透明度</translation>
    </message>
    <message>
        <source>Show C3/C6 Range Lines</source>
        <translation>顯示 C3/C6 音域線</translation>
    </message>
    <message>
        <source>Smooth Playback Scrolling</source>
        <translation>平滑播放滾動</translation>
    </message>
    <message>
        <source>Show Program Change Markers</source>
        <translation>顯示音色切換標記</translation>
    </message>
    <message>
        <source>Show Control Change Markers</source>
        <translation>顯示控制器變化標記</translation>
    </message>
    <message>
        <source>Show Text/Marker Events</source>
        <translation>顯示文字/標記事件</translation>
    </message>
    <message>
        <source>Auto-show Lyric Timeline</source>
        <translation>自動顯示歌詞時間軸</translation>
    </message>
    <message>
        <source>Lyric Color Mode</source>
        <translation>歌詞顏色模式</translation>
    </message>
    <message>
        <source>Fixed Color</source>
        <translation>固定顏色</translation>
    </message>
    <message>
        <source>Track Color</source>
        <translation>軌道顏色</translation>
    </message>
    <message>
        <source>Lyric Block Color</source>
        <translation>歌詞塊顏色</translation>
    </message>
    <message>
        <source>Marker Color Mode</source>
        <translation>標記顏色模式</translation>
    </message>
    <message>
        <source>By Track</source>
        <translation>按軌道</translation>
    </message>
    <message>
        <source>By Channel</source>
        <translation>按通道</translation>
    </message>
    <message>
        <source>Channel Colors</source>
        <translation>通道顏色</translation>
    </message>
    <message>
        <source>Track Colors</source>
        <translation>軌道顏色</translation>
    </message>
    <message>
        <source>Reset Colors</source>
        <translation>重置顏色</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>General Events (affecting all channels)</source>
        <translation>通用事件（影響所有通道）</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>軌道 %1</translation>
    </message>
    <message>
        <source>%1 (cannot be loaded)</source>
        <extracomment>A language in the interface language list whose file is damaged; %1 = the language&apos;s name</extracomment>
        <translation>%1（無法載入）</translation>
    </message>
    <message>
        <source>The language file for %1 is damaged and cannot be loaded. Download it again under Languages...</source>
        <extracomment>%1 = the language&apos;s name; &quot;Languages...&quot; is the button next to the language list</extracomment>
        <translation>%1 的語言檔案已損壞，無法載入。請在「語言…」中重新下載。</translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadDialog</name>
    <message>
        <source>Auto-Fit Voice Load</source>
        <translation>自動適配聲部負載</translation>
    </message>
    <message>
        <source>Thin the selected range so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>稀釋所選範圍，使其符合 FFXIV 混音器限制。聲部按真正同時發聲的音符計算。</translation>
    </message>
    <message>
        <source>Thin the selected range where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>稀釋所選範圍中同時發聲過多或段落過於密集的部分。聲部按真正同時發聲的音符計算。</translation>
    </message>
    <message>
        <source>Thin the song so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>稀釋整首歌曲，使其符合 FFXIV 混音器限制。聲部按真正同時發聲的音符計算。</translation>
    </message>
    <message>
        <source>Thin the song where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>稀釋整首歌曲中同時發聲過多或段落過於密集的部分。聲部按真正同時發聲的音符計算。</translation>
    </message>
    <message>
        <source>Density desaturation (per track)</source>
        <translation>密度稀釋（按軌道）</translation>
    </message>
    <message>
        <source>Thin passages that are too dense for one FFXIV performer</source>
        <translation>稀釋對單個 FFXIV 演奏者來說過於密集的段落</translation>
    </message>
    <message>
        <source>Thin passages where the note rate is too dense</source>
        <translation>稀釋音符密度過高的段落</translation>
    </message>
    <message>
        <source>mild</source>
        <translation>溫和</translation>
    </message>
    <message>
        <source>aggressive</source>
        <translation>激進</translation>
    </message>
    <message>
        <source>In dense runs skip:</source>
        <translation>在密集段落中跳過：</translation>
    </message>
    <message>
        <source>The higher voice of each group survives (in two-voice passages the upper voice carries the melody).</source>
        <translation>每組的較高聲部保留（在雙聲部段落中，高聲部承載旋律）。</translation>
    </message>
    <message>
        <source>Advanced</source>
        <translation>進階</translation>
    </message>
    <message>
        <source>Voice ceiling:</source>
        <translation>聲部上限：</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes. 16 is the documented in-game limit.</source>
        <translation>最大同時發聲音符數。16 是遊戲內文件記載的上限。</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes.</source>
        <translation>最大同時發聲音符數。</translation>
    </message>
    <message>
        <source>simultaneous voices</source>
        <translation>個同時發聲</translation>
    </message>
    <message>
        <source>Limit chords to</source>
        <translation>將和絃限制為</translation>
    </message>
    <message>
        <source>voices per channel (only in overflows)</source>
        <translation>個聲部/通道（僅限溢位時）</translation>
    </message>
    <message>
        <source>Prefer louder notes (accents) - for files WITHOUT normalized velocity</source>
        <translation>優先保留較響的音符（重音）— 適用於力度未歸一化的檔案</translation>
    </message>
    <message>
        <source>After Fix X|V Channels all velocities are 100, so loudness carries no information and the higher voice wins. Enable this only for raw files where accents should survive the thinning.</source>
        <translation>執行“修復 X|V 通道”後所有力度都是 100，響度不再攜帶資訊，較高的聲部會勝出。僅在處理希望保留重音的原始檔案時啟用。</translation>
    </message>
    <message>
        <source>Live preview: highlight affected notes in the editor</source>
        <translation>實時預覽：在編輯器中高亮受影響的音符</translation>
    </message>
    <message>
        <source>Preview as selection</source>
        <translation>以選區形式預覽</translation>
    </message>
    <message>
        <source>Highlights the notes that would be removed. Only needed while &quot;Live preview&quot; is off - with it on the highlight already follows every change.</source>
        <translation>高亮將被移除的音符。僅在“實時預覽”關閉時需要 — 開啟時高亮已隨每次更改更新。</translation>
    </message>
    <message>
        <source>Select in editor</source>
        <translation>在編輯器中選擇</translation>
    </message>
    <message>
        <source>Closes the dialog and leaves these notes selected instead of removing them - then use any editor operation on them (transpose, move to another track, change velocity).</source>
        <translation>關閉對話方塊並保留這些音符為選中狀態，而不是移除它們 — 然後可對它們執行任意編輯操作（移調、移到其他軌道、更改力度）。</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>應用</translation>
    </message>
    <message>
        <source>Apply to tracks</source>
        <translation>應用於軌道</translation>
    </message>
    <message>
        <source>All</source>
        <translation>全部</translation>
    </message>
    <message>
        <source>Visible</source>
        <translation>可見</translation>
    </message>
    <message>
        <source>None</source>
        <translation>無</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Show/hide this track in the editor (undoable)</source>
        <translation>在編輯器中顯示/隱藏此軌道（可復原）</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>顯示軌道</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>隱藏軌道</translation>
    </message>
    <message>
        <source>Analysis failed: %1</source>
        <translation>分析失敗：%1</translation>
    </message>
    <message>
        <source>Target: thin about %1% of each selected track (densest passages first) - overall removes %2% of the notes</source>
        <translation>目標：稀釋每條所選軌道約 %1%（從最密集的段落開始）— 整體移除 %2% 的音符</translation>
    </message>
    <message>
        <source>Nothing to remove - the range already fits.</source>
        <translation>沒有可移除的內容 — 該範圍已符合要求。</translation>
    </message>
    <message>
        <source>Peak afterwards: %1. One Ctrl+Z restores everything.</source>
        <translation>之後的峰值：%1。一次 Ctrl+Z 即可全部恢復。</translation>
    </message>
    <message>
        <source>not applied</source>
        <translation>未應用</translation>
    </message>
    <message>
        <source>no notes in range</source>
        <translation>範圍內沒有音符</translation>
    </message>
    <message>
        <source>Apply failed: %1</source>
        <translation>應用失敗：%1</translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) so they fit the FFXIV mixer limits - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>僅精簡選中的 %n 個音符，使其符合 FFXIV 混音器限制 — 選區之外的內容保持不變。聲部數按真正同時發聲的音符計算。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation>
            <numerusform>僅精簡選中的 %n 個音符 — 選區之外的內容保持不變。聲部數按真正同時發聲的音符計算。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Skips %1 of every %n note(s) in a dense run (about %2% of the run)</source>
        <translation>
            <numerusform>在一段密集音符中每 %n 個跳過 %1 個（約佔該段的 %2%）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Peak %1/%2 sounding voices, %n overflow range(s).</source>
        <translation>
            <numerusform>峰值 %1/%2 個同時發聲的聲部，%n 個溢位區間。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.</source>
        <translation>
            <numerusform>將移除 %n 個音符中的 %1 個（%2%）：%3，%4 和絃限制，%5 聲部上限，%6 音符密度。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n duplicate(s)</source>
        <comment>Will remove %1 of %n note(s) ...</comment>
        <extracomment>inserted as %3 into &quot;Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.&quot;</extracomment>
        <translation>
            <numerusform>%n 個重複音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>not applied (%n note(s))</source>
        <translation>
            <numerusform>未應用（%n 個音符）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>no removals (%n note(s))</source>
        <translation>
            <numerusform>無需移除（%n 個音符）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>target %1% - -%2 of %n note(s) (%3%)</source>
        <translation>
            <numerusform>目標 %1% — 移除 %n 個音符中的 %2 個（%3%）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: %n note(s) selected - unchanged</source>
        <translation>
            <numerusform>自動適配聲部負載：選中 %n 個音符 — 未更改</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: removed %n note(s), peak %1 -&gt; %2 voices</source>
        <translation>
            <numerusform>自動適配聲部負載：移除 %n 個音符，峰值 %1 -&gt; %2 個聲部</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadService</name>
    <message>
        <source>No MIDI file.</source>
        <translation>沒有 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Empty tick range.</source>
        <translation>空的 tick 範圍。</translation>
    </message>
    <message>
        <source>Auto-fit voice load</source>
        <translation>自動適配聲部負載</translation>
    </message>
</context>
<context>
    <name>AutoUpdater</name>
    <message>
        <source>In-place updates are available on Windows only - the releases page has been opened in your browser.</source>
        <translation>原地更新僅在 Windows 上可用 — 已在瀏覽器中開啟發布頁面。</translation>
    </message>
    <message>
        <source>No download URL available for this release.</source>
        <translation>此版本沒有可用的下載地址。</translation>
    </message>
    <message>
        <source>Could not create temporary file for download:
%1</source>
        <translation>無法建立用於下載的臨時檔案：
%1</translation>
    </message>
    <message>
        <source>Downloading update...</source>
        <translation>正在下載更新…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>自動更新</translation>
    </message>
    <message>
        <source>Downloading update (%1 MB)...</source>
        <translation>正在下載更新（%1 MB）…</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>下載失敗：%1</translation>
    </message>
    <message>
        <source>Update Error</source>
        <translation>更新錯誤</translation>
    </message>
    <message>
        <source>Update file not found. Please try again.</source>
        <translation>未找到更新檔案。請重試。</translation>
    </message>
    <message>
        <source>Could not rename the running application.

Make sure you have write permissions to:
%1</source>
        <translation>無法重新命名正在執行的程式。

請確認你對以下目錄有寫入許可權：
%1</translation>
    </message>
    <message>
        <source>Failed to extract the update ZIP.

%1</source>
        <translation>無法解壓更新 ZIP。

%1</translation>
    </message>
    <message>
        <source>Could not start the extractor (PowerShell).</source>
        <translation>無法啟動解壓程式（PowerShell）。</translation>
    </message>
    <message>
        <source>The extractor timed out.</source>
        <translation>解壓程式超時。</translation>
    </message>
    <message>
        <source>The update package did not contain %1.

The previous version was restored.</source>
        <translation>更新包中不包含 %1。

已恢復上一版本。</translation>
    </message>
    <message>
        <source>Update extracted successfully but failed to restart.

Please start %1 manually.</source>
        <translation>更新已成功解壓，但重啟失敗。

請手動啟動 %1。</translation>
    </message>
    <message numerus="yes">
        <source>Downloaded file is too small (%n byte(s)). The download may have failed.</source>
        <translation>
            <numerusform>下載的檔案太小（%n 位元組）。下載可能失敗了。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatGrid</name>
    <message numerus="yes">
        <source>Only %n beat(s) were found - too few to tell a tempo.</source>
        <translation>
            <numerusform>僅找到 %n 個節拍 — 太少，無法判斷速度。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatTracker</name>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 必須是正數</translation>
    </message>
    <message>
        <source>%1 must be at least the hop</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)</extracomment>
        <translation>%1 必須不小於 hop</translation>
    </message>
    <message>
        <source>%1 must not be negative</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 不能為負數</translation>
    </message>
    <message>
        <source>%1 must be longer than its two borders</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 必須長於其兩側邊界</translation>
    </message>
    <message>
        <source>No beat tracker in &quot;%1&quot; (it needs beat_frontend.onnx, beat_model.onnx and beat_this.json).</source>
        <translation>“%1”中沒有節拍追蹤器（需要 beat_frontend.onnx、beat_model.onnx 和 beat_this.json）。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor.</source>
        <translation>“%1”不是編輯器用的 beat-this 匯出。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor: %2.</source>
        <extracomment>%1 the file beat_this.json, %2 what is wrong in it (&quot;hop must be a positive number&quot;)</extracomment>
        <translation>“%1”不是編輯器用的 beat-this 匯出：%2。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - tempo detection is not available.</source>
        <translation>此版本沒有 ONNX Runtime — 速度檢測不可用。</translation>
    </message>
    <message>
        <source>The graphics card failed during tempo detection - it ran on the processor.</source>
        <translation>速度檢測時顯示卡出錯 — 已改用處理器執行。</translation>
    </message>
    <message>
        <source>No beat tracker loaded.</source>
        <translation>未載入節拍追蹤器。</translation>
    </message>
    <message>
        <source>The recording is too short to tell a tempo.</source>
        <translation>錄音太短，無法判斷速度。</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s front end returned an unexpected shape.</source>
        <translation>節拍追蹤器的前端返回了意外的形狀。</translation>
    </message>
    <message>
        <source>The beat tracker&apos;s model returned an unexpected shape.</source>
        <translation>節拍追蹤器的模型返回了意外的形狀。</translation>
    </message>
</context>
<context>
    <name>C64Mode</name>
    <message>
        <source>Commodore 64 Sound</source>
        <translation>Commodore 64 聲音</translation>
    </message>
    <message>
        <source>How should Commodore 64 tunes play?</source>
        <translation>Commodore 64 曲目應如何播放？</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with authentic C64 timbres.
Emulation — play the original .sid through the cycle-accurate engine.

You can switch anytime. The C64 SoundFont (~11 MB) is downloaded in the background so either choice works instantly later.</source>
        <translation>音色庫 — 用原汁原味的 C64 音色播放轉換後的 MIDI。
模擬 — 透過週期精確引擎播放原始 .sid。

可隨時切換。C64 音色庫（約 11 MB）會在後臺下載，因此之後任選一種都能立即使用。</translation>
    </message>
    <message>
        <source>C64 SoundFont</source>
        <translation>C64 音色庫</translation>
    </message>
    <message>
        <source>Emulation</source>
        <translation>模擬</translation>
    </message>
</context>
<context>
    <name>C64ModeSwitchWidget</name>
    <message>
        <source>Emulation needs an imported .sid file — C64 stays on SoundFont (chiptune).</source>
        <translation>模擬需要已匯入的 .sid 檔案 — C64 將保持音色庫（晶片音樂）模式。</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Emulation is locked — it needs an imported .sid file.
Open a .sid to switch to authentic libsidplayfp playback.</source>
        <translation>C64 引擎：音色庫（用 C64 音色播放轉換後的 MIDI）。
模擬已鎖定 — 它需要已匯入的 .sid 檔案。
請開啟 .sid 以切換到原汁原味的 libsidplayfp 播放。</translation>
    </message>
    <message>
        <source>C64 engine: Emulation (plays the original .sid).
Click to switch to SoundFont (converted MIDI with C64 timbres).
The C64 toolbar button still activates playback.</source>
        <translation>C64 引擎：模擬（播放原始 .sid）。
點選切換到音色庫（用 C64 音色播放轉換後的 MIDI）。
C64 工具欄按鈕仍會啟用播放。</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Click to switch to Emulation (plays the original .sid).
The C64 toolbar button still activates playback.</source>
        <translation>C64 引擎：音色庫（用 C64 音色播放轉換後的 MIDI）。
點選切換到模擬（播放原始 .sid）。
C64 工具欄按鈕仍會啟用播放。</translation>
    </message>
</context>
<context>
    <name>C64SoundFontHelper</name>
    <message>
        <source>Download C64 SoundFont</source>
        <translation>下載 C64 音色庫</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode needs a Commodore 64 SoundFont (Commodore_64.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>C64 音色庫模式需要 Commodore 64 音色庫（Commodore_64.sf2），目前尚未安裝。

現在開啟音色庫下載對話方塊嗎？</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色庫模式</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the C64 SoundFont can be used.</source>
        <translation>已將 MIDI 輸出切換為“%1”，以便使用 C64 音色庫。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot;.</source>
        <translation>未載入任何音色庫。已將 MIDI 輸出切換為“%1”。</translation>
    </message>
</context>
<context>
    <name>C64ToggleWidget</name>
    <message>
        <source>Authentic SID mode: ARMED — click to disarm.
Use Play/Stop to play the original .sid (libsidplayfp) from
the cursor, instead of the converted MIDI.</source>
        <translation>原聲 SID 模式：已就緒 — 點選取消。
使用播放/停止從游標位置播放原始 .sid（libsidplayfp），
而不是轉換後的 MIDI。</translation>
    </message>
    <message>
        <source>Authentic SID mode: OFF — click to arm.
Then Play plays the original .sid via libsidplayfp.
(Mode set in Settings → MIDI I/O → Commodore 64 / SID.)</source>
        <translation>原聲 SID 模式：關閉 — 點選啟用。
之後按播放將透過 libsidplayfp 播放原始 .sid。
（模式在 設定 → MIDI 輸入/輸出 → Commodore 64 / SID 中設定。）</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: ON — click to disable.
Remaps to the C64 SoundFont&apos;s waveform presets. Load a C64 .sf2 in the SoundFont manager first.</source>
        <translation>C64 音色庫模式：開啟 — 點選禁用。
重新對映為 C64 音色庫的波形預設。請先在音色庫管理器中載入 C64 .sf2。</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: OFF — click to enable.
Plays imported SID tunes with real C64 timbres (needs a C64 .sf2 loaded).</source>
        <translation>C64 音色庫模式：關閉 — 點選啟用。
用真實的 C64 音色播放匯入的 SID 曲目（需要載入 C64 .sf2）。</translation>
    </message>
</context>
<context>
    <name>ChannelListItem</name>
    <message>
        <source>General Events</source>
        <translation>通用事件</translation>
    </message>
    <message>
        <source>Percussion</source>
        <translation>打擊樂</translation>
    </message>
    <message>
        <source>none</source>
        <translation>無</translation>
    </message>
    <message>
        <source>Channel visible</source>
        <translation>通道可見</translation>
    </message>
    <message>
        <source>Channel audible</source>
        <translation>通道可發聲</translation>
    </message>
    <message>
        <source>Solo mode</source>
        <translation>獨奏模式</translation>
    </message>
    <message>
        <source>Select instrument</source>
        <translation>選擇樂器</translation>
    </message>
    <message>
        <source>Hide channel</source>
        <translation>隱藏通道</translation>
    </message>
    <message>
        <source>Show channel</source>
        <translation>顯示通道</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>靜音通道</translation>
    </message>
    <message>
        <source>Events affecting all channels</source>
        <translation>影響所有通道的事件</translation>
    </message>
    <message>
        <source>Drums and percussion events</source>
        <translation>鼓與打擊樂事件</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>Enter solo mode</source>
        <translation>進入獨奏模式</translation>
    </message>
    <message>
        <source>Exited solo mode</source>
        <translation>已退出獨奏模式</translation>
    </message>
</context>
<context>
    <name>ChannelListWidget</name>
    <message>
        <source>Select All Events</source>
        <translation>選擇所有事件</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>移除事件</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>轉換速度並保持時長…</translation>
    </message>
</context>
<context>
    <name>ChatGptAccountCard</name>
    <message>
        <source>&lt;b&gt;ChatGPT account&lt;/b&gt;</source>
        <translation>&lt;b&gt;ChatGPT 賬戶&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Counted by MidiEditor AI on this computer only - not your plan&apos;s limit or what is left of it. On ChatGPT Plus, a five-hour limit is shared across all apps that use your plan.</source>
        <translation>由 MidiEditor AI 僅在本機統計 — 不是你的套餐上限，也不是剩餘量。在 ChatGPT Plus 上，五小時限額會在所有使用你套餐的應用間共享。</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>管理用量</translation>
    </message>
    <message>
        <source>Opens your ChatGPT usage settings in the browser.</source>
        <translation>在瀏覽器中開啟你的 ChatGPT 用量設定。</translation>
    </message>
    <message>
        <source>Open the sign-in page again</source>
        <translation>重新開啟登入頁面</translation>
    </message>
    <message>
        <source>Continue with ChatGPT</source>
        <translation>使用 ChatGPT 繼續</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>重新登入</translation>
    </message>
    <message>
        <source>Grant access</source>
        <translation>授予訪問許可權</translation>
    </message>
    <message>
        <source>Sign in once more and allow MidiEditor AI to use your plan.</source>
        <translation>再次登入並允許 MidiEditor AI 使用你的套餐。</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>重試套餐</translation>
    </message>
    <message>
        <source>MidiPilot paused plan requests when the usage limit was reached.
Resume them now - the next request tells whether usage is available again.</source>
        <translation>達到用量上限時，MidiPilot 暫停了套餐請求。
現在恢復它們 — 下一次請求會說明用量是否已恢復。</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>改用 API 金鑰</translation>
    </message>
    <message>
        <source>Switch the OpenAI entry to your API key. Requests are then billed to your
OpenAI API account. Takes effect when you press OK.</source>
        <translation>將 OpenAI 條目切換為你的 API 金鑰。請求隨後計入你的
OpenAI API 賬戶。按下「確定」後生效。</translation>
    </message>
    <message>
        <source>Use another account</source>
        <translation>使用其他賬戶</translation>
    </message>
    <message>
        <source>Sign out</source>
        <translation>退出登入</translation>
    </message>
    <message>
        <source>On this system the sign-in is kept only in memory: you&apos;ll sign in again after restarting MidiEditor AI.</source>
        <translation>在此係統上，登入資訊僅儲存在記憶體中：重啟 MidiEditor AI 後需要重新登入。</translation>
    </message>
    <message>
        <source>Sign-in cancelled.</source>
        <translation>登入已取消。</translation>
    </message>
    <message>
        <source>Plan requests resumed.</source>
        <translation>套餐請求已恢復。</translation>
    </message>
    <message>
        <source>Sign-in did not complete.</source>
        <translation>登入未完成。</translation>
    </message>
    <message>
        <source>Signed out.</source>
        <translation>已退出登入。</translation>
    </message>
    <message>
        <source>Signed out on this computer. To be sure, disconnect MidiEditor AI in your ChatGPT settings.</source>
        <translation>已在本機退出登入。若要確保徹底斷開，請在 ChatGPT 設定中斷開 MidiEditor AI。</translation>
    </message>
    <message>
        <source>%1, %2</source>
        <translation>%1，%2</translation>
    </message>
    <message>
        <source>Sign out of ChatGPT</source>
        <translation>退出 ChatGPT 登入</translation>
    </message>
    <message>
        <source>Sign out of your ChatGPT account?

MidiPilot stops using your ChatGPT plan, the sign-in is revoked and removed from this computer. Your OpenAI API key is not affected.</source>
        <translation>要退出你的 ChatGPT 賬戶嗎？

MidiPilot 將停止使用你的 ChatGPT 套餐，登入授權會被復原並從本機移除。你的 OpenAI API 金鑰不受影響。</translation>
    </message>
    <message>
        <source>Signing out...</source>
        <translation>正在退出登入…</translation>
    </message>
    <message>
        <source>Signing in with ChatGPT is not available on this system: it needs the system&apos;s signature check for OpenAI&apos;s sign-in, which this platform does not provide. Use an OpenAI API key instead.</source>
        <translation>此係統不支援使用 ChatGPT 登入：它需要系統對 OpenAI 登入進行簽名校驗，而此平臺不提供。請改用 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan instead of an API key. Eligible usage counts toward your plan.</source>
        <translation>使用你的 ChatGPT 套餐，而不是 API 金鑰。符合條件的用量會計入你的套餐。</translation>
    </message>
    <message>
        <source>Waiting for your browser... Finish signing in on the ChatGPT page, then return here.</source>
        <translation>正在等待你的瀏覽器… 請在 ChatGPT 頁面完成登入，然後回到這裡。</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired or was disconnected. Sign in again to keep using your plan, or use your OpenAI API key.</source>
        <translation>你的 ChatGPT 登入已過期或已斷開。請重新登入以繼續使用套餐，或使用 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin - or use your OpenAI API key instead.</source>
        <translation>此 ChatGPT 賬戶或工作區無法在 MidiEditor AI 中使用其套餐。請檢查套餐，或詢問工作區管理員 — 也可以改用 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>Signed in with ChatGPT. MidiPilot uses your ChatGPT plan.</source>
        <translation>已使用 ChatGPT 登入。MidiPilot 將使用你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>Signed-in ChatGPT account</source>
        <translation>已登入的 ChatGPT 賬戶</translation>
    </message>
    <message>
        <source>Plan usage: granted</source>
        <translation>套餐用量：已授權</translation>
    </message>
    <message>
        <source>Plan usage: not granted - MidiPilot can&apos;t use your plan until you allow it.</source>
        <translation>套餐用量：未授權 — 在你允許之前，MidiPilot 無法使用你的套餐。</translation>
    </message>
    <message>
        <source>The usage available to MidiEditor AI on your plan is used up for now. Manage usage in your ChatGPT settings, try the plan again later, or use your OpenAI API key.</source>
        <translation>MidiEditor AI 在你的套餐上可用的用量目前已用完。請在 ChatGPT 設定中管理用量、稍後重試套餐，或使用 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>Models: not loaded yet - &lt;a href=&quot;refresh&quot;&gt;Load from your plan&lt;/a&gt;</source>
        <translation>模型：尚未載入 — &lt;a href=&quot;refresh&quot;&gt;從你的套餐載入&lt;/a&gt;</translation>
    </message>
    <message>
        <source>today</source>
        <translation>今天</translation>
    </message>
    <message>
        <source>yesterday</source>
        <translation>昨天</translation>
    </message>
    <message>
        <source>Models: %1 from your ChatGPT plan, updated %2 - &lt;a href=&quot;refresh&quot;&gt;Refresh&lt;/a&gt;</source>
        <translation>模型：來自你的 ChatGPT 套餐的 %1 個，更新於 %2 — &lt;a href=&quot;refresh&quot;&gt;重新整理&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Used by MidiEditor AI today: %1. This week: %2.</source>
        <translation>MidiEditor AI 今日已用：%1。本週：%2。</translation>
    </message>
    <message numerus="yes">
        <source>%1 request(s)</source>
        <translation>
            <numerusform>%1 次請求</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 token(s)</source>
        <translation>
            <numerusform>%1 個 token</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n 天前</numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT 套餐</translation>
    </message>
    <message>
        <source>You&apos;re using your ChatGPT plan</source>
        <translation>你正在使用你的 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>Eligible usage in this app uses your ChatGPT plan. Manage usage in your ChatGPT settings.</source>
        <translation>此應用中的合規用量會使用你的 ChatGPT 套餐。請在 ChatGPT 設定中管理用量。</translation>
    </message>
    <message>
        <source>Got it</source>
        <translation>知道了</translation>
    </message>
</context>
<context>
    <name>ChatGptAuth</name>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 你的登入已過期。請在 設定 &gt; MidiPilot AI 中重新登入。</translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 未登入。請在 設定 &gt; MidiPilot AI 中透過 ChatGPT 登入。</translation>
    </message>
    <message>
        <source>Sign-in was cancelled.</source>
        <translation>登入已取消。</translation>
    </message>
    <message>
        <source>Couldn&apos;t save your ChatGPT sign-in on this computer. You may need to sign in again after restarting MidiEditor AI.</source>
        <translation>無法在本機儲存你的 ChatGPT 登入。重啟 MidiEditor AI 後可能需要重新登入。</translation>
    </message>
    <message>
        <source>The ChatGPT sign-in service couldn&apos;t renew your session right now (HTTP %1). Your sign-in is kept; please try again in a moment.</source>
        <translation>ChatGPT 登入服務目前無法續期你的會話（HTTP %1）。你的登入已保留；請稍後再試。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT is not available on this system.</source>
        <translation>此係統不支援透過 ChatGPT 登入。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Check your connection and try again.</source>
        <translation>無法連線 ChatGPT 登入服務。請檢查網路連線後重試。</translation>
    </message>
    <message>
        <source>Sign-in timed out. Please try again.</source>
        <translation>登入超時。請重試。</translation>
    </message>
    <message>
        <source>Couldn&apos;t open your web browser for the sign-in.</source>
        <translation>無法開啟瀏覽器進行登入。</translation>
    </message>
    <message>
        <source>Sign-in did not complete (%1). Please try again.</source>
        <translation>登入未完成（%1）。請重試。</translation>
    </message>
    <message>
        <source>Sign-in could not be completed safely. Please try again.</source>
        <translation>登入無法安全完成。請重試。</translation>
    </message>
    <message>
        <source>Sign-in could not be completed. Please try again.</source>
        <translation>登入未能完成。請重試。</translation>
    </message>
    <message>
        <source>Sign-in did not return a lasting session. Please try again.</source>
        <translation>登入未返回持久會話。請重試。</translation>
    </message>
    <message>
        <source>Sign-in could not be verified. Please try again.</source>
        <translation>無法驗證登入。請重試。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service (network error). Please try again.</source>
        <translation>無法連線 ChatGPT 登入服務（網路錯誤）。請重試。</translation>
    </message>
</context>
<context>
    <name>ChatGptResponses</name>
    <message>
        <source>ChatGPT plan usage is temporarily unavailable. Please try again in a moment.</source>
        <translation>ChatGPT 套餐用量暫時不可用。請稍後再試。</translation>
    </message>
    <message>
        <source>unknown capability</source>
        <translation>未知能力</translation>
    </message>
    <message>
        <source>Rate limit reached for the ChatGPT plan. Please wait a moment and try again.</source>
        <translation>已達到 ChatGPT 套餐的速率限制。請稍候再試。</translation>
    </message>
    <message>
        <source>The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). Please try again in a moment.</source>
        <translation>ChatGPT 套餐服務繁忙或暫時不可用（HTTP %1）。請稍後重試。</translation>
    </message>
    <message>
        <source>The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.</source>
        <translation>ChatGPT 套餐服務在回答中途失敗（%1，HTTP 500）。請重試。</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1).</source>
        <translation>ChatGPT 套餐請求失敗（HTTP %1）。</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1): %2</source>
        <translation>ChatGPT 套餐請求失敗（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed.</source>
        <translation>ChatGPT 套餐回答失敗。</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed: %1</source>
        <translation>ChatGPT 套餐回答失敗：%1</translation>
    </message>
    <message>
        <source>The ChatGPT plan stream was interrupted before it completed (connection closed).</source>
        <translation>ChatGPT 套餐資料流在完成前被中斷（連線已關閉）。</translation>
    </message>
    <message>
        <source>ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in your ChatGPT settings, or switch MidiPilot to your OpenAI API key.</source>
        <translation>ChatGPT 套餐 — MidiEditor AI 可用的用量目前已用完。請在 ChatGPT 設定中管理用量，或將 MidiPilot 切換為你的 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>ChatGPT plan - this account or workspace can&apos;t use its plan in MidiEditor AI (check your plan, or ask your workspace admin). You can switch to an OpenAI API key.</source>
        <translation>ChatGPT 套餐 — 此賬戶或工作區無法在 MidiEditor AI 中使用其套餐（請檢查你的套餐，或詢問工作區管理員）。你可以切換為 OpenAI API 金鑰。</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Remove the attachment and try again.</source>
        <translation>ChatGPT 套餐 — 此請求不受支援：%1。請移除附件後重試。</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Pick another model.</source>
        <translation>ChatGPT 套餐 — 此請求不受支援：%1。請選擇其他模型。</translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1.</source>
        <translation>ChatGPT 套餐 — 此請求不受支援：%1。</translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 你的登入已過期。請在 設定 &gt; MidiPilot AI 中重新登入。</translation>
    </message>
</context>
<context>
    <name>CollabChatWidget</name>
    <message>
        <source>No chat yet. Type a message to start the conversation.</source>
        <translation>暫無聊天。輸入訊息以開始對話。</translation>
    </message>
    <message>
        <source>Type a message — Enter to send</source>
        <translation>輸入訊息 — 回車傳送</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>傳送</translation>
    </message>
    <message>
        <source>No live session. Start or join one to chat.</source>
        <translation>沒有實時會話。請啟動或加入一個會話以聊天。</translation>
    </message>
</context>
<context>
    <name>CollabHistoryWidget</name>
    <message>
        <source>just now</source>
        <translation>剛剛</translation>
    </message>
    <message>
        <source>Show only my commits</source>
        <translation>僅顯示我的提交</translation>
    </message>
    <message>
        <source>Hide commits from other authors. Useful in busy sessions to focus on your own contributions.</source>
        <translation>隱藏其他作者的提交。在繁忙會話中有助於專注於自己的貢獻。</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>作者</translation>
    </message>
    <message>
        <source>When</source>
        <extracomment>column header: when the entry was made (date and time)</extracomment>
        <translation>時間</translation>
    </message>
    <message>
        <source>Message</source>
        <translation>說明</translation>
    </message>
    <message>
        <source>Hash</source>
        <translation>雜湊</translation>
    </message>
    <message>
        <source>Collaboration features are disabled.
Enable them in Settings → Collaboration.</source>
        <translation>協作功能已禁用。
請在 設定 → 協作 中啟用。</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>This file is not initialized for collaboration yet.

Use File → Collaboration → Initialize for this file…
to start tracking changes here.</source>
        <translation>此檔案尚未初始化為協作模式。

請使用 檔案 → 協作 → 為此檔案初始化…
在此開始追蹤更改。</translation>
    </message>
    <message>
        <source>No commits yet.</source>
        <translation>尚無提交。</translation>
    </message>
    <message>
        <source>Machine ID: %1</source>
        <translation>機器 ID：%1</translation>
    </message>
    <message>
        <source>Click to copy full hash:
%1</source>
        <translation>點選複製完整雜湊：
%1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>第 %1 小節</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>第 %1–%2 小節</translation>
    </message>
    <message>
        <source>Tick range: %1–%2
Added: %3   Removed: %4   Modified: %5

Click to select these events on the piano roll.</source>
        <translation>tick 範圍：%1–%2
新增：%3   移除：%4   修改：%5

點選可在鋼琴捲簾中選擇這些事件。</translation>
    </message>
    <message>
        <source>No commits by %1 in this file&apos;s history.

Uncheck &quot;Show only my commits&quot; to see contributions from other peers.</source>
        <translation>此檔案歷史中沒有 %1 的提交。

取消勾選“僅顯示我的提交”即可檢視其他協作者的貢獻。</translation>
    </message>
    <message numerus="yes">
        <source>%n min ago</source>
        <translation>
            <numerusform>%n 分鐘前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n h ago</source>
        <translation>
            <numerusform>%n 小時前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n d ago</source>
        <translation>
            <numerusform>%n 天前</numerusform>
        </translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>通道 %1  軌道 %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
</context>
<context>
    <name>CollabSettingsWidget</name>
    <message>
        <source>Collaboration</source>
        <translation>協作</translation>
    </message>
    <message>
        <source>Collaboration features let you exchange named change-sets (&quot;PRs&quot;) with other MidiEditor users — GitHub-style. Phase 1 ships as file-bundle exchange (no network required); transport over P2P is planned for a later phase.&lt;br&gt;&lt;br&gt;&lt;b&gt;This feature is fully opt-in.&lt;/b&gt; Enabling it here unlocks the menu entries; nothing is written next to your MIDI files until you explicitly click &quot;Initialize for collaboration&quot; on a specific file.</source>
        <translation>協作功能讓你與其他 MidiEditor 使用者交換命名的變更集（“PR”）— 類似 GitHub。第一階段以檔案包形式交換（無需網路）；基於 P2P 的傳輸計劃在後續階段實現。&lt;br&gt;&lt;br&gt;&lt;b&gt;此功能完全可選。&lt;/b&gt;在此啟用後會解鎖選單項；在你對某個檔案明確點選“為協作初始化”之前，不會在 MIDI 檔案旁寫入任何內容。</translation>
    </message>
    <message>
        <source>Enable collaboration features</source>
        <translation>啟用協作功能</translation>
    </message>
    <message>
        <source>When off, no collaboration menu items appear, no signals are connected, and no sidecar files are written.</source>
        <translation>關閉時，不顯示任何協作選單項，不連線任何訊號，也不會寫入任何附屬檔案。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Your identity&lt;/b&gt;</source>
        <translation>&lt;b&gt;你的身份&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Your display name and a per-machine ID are attached to every PR you create. No keys, no certificates, no pairing phrase — same trust model as a Git patch.</source>
        <translation>你建立的每個 PR 都會附帶顯示名稱和機器 ID。無需金鑰、證書或配對短語 — 與 Git 補丁相同的信任模型。</translation>
    </message>
    <message>
        <source>Display name:</source>
        <translation>顯示名稱：</translation>
    </message>
    <message>
        <source>Your display name</source>
        <translation>你的顯示名稱</translation>
    </message>
    <message>
        <source>Machine ID:</source>
        <translation>機器 ID：</translation>
    </message>
    <message>
        <source>Regenerate</source>
        <translation>重新生成</translation>
    </message>
    <message>
        <source>Generate a new machine ID. Existing PRs you already created keep their old ID; new PRs use the new one. Use only if you cloned a VM or want a fresh identity.</source>
        <translation>生成新的機器 ID。你已建立的現有 PR 會保留舊 ID；新 PR 使用新 ID。僅在克隆了虛擬機器或需要全新身份時使用。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Discord webhook (optional)&lt;/b&gt;</source>
        <translation>&lt;b&gt;Discord webhook（可選）&lt;/b&gt;</translation>
    </message>
    <message>
        <source>If set, every save will POST a Discord embed with the smart-paste token + bundle attachment to this URL. Peers in the channel can copy the token and paste it directly into MidiEditor (Ctrl+V).&lt;br&gt;Get one via Discord: &lt;i&gt;Server settings → Integrations → Webhooks&lt;/i&gt;.</source>
        <translation>設定後，每次儲存都會向該 URL POST 一條包含智慧貼上令牌和 bundle 附件的 Discord embed。頻道內的協作者可複製令牌並直接貼上到 MidiEditor（Ctrl+V）。&lt;br&gt;獲取方式：Discord &lt;i&gt;伺服器設定 → 整合 → Webhook&lt;/i&gt;。</translation>
    </message>
    <message>
        <source>Webhook URL:</source>
        <translation>Webhook URL：</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>顯示</translation>
    </message>
    <message>
        <source>Hide</source>
        <translation>隱藏</translation>
    </message>
    <message>
        <source>&lt;b&gt;Hosting&lt;/b&gt;</source>
        <translation>&lt;b&gt;託管&lt;/b&gt;</translation>
    </message>
    <message>
        <source>When you start a Live Session as host, save your file as a copy under &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; first and edit the copy — your original stays untouched. Joining peers always work on a copy; this option gives the host the same safety net.</source>
        <translation>以主持人身份啟動實時會話時，請先將檔案儲存為副本（&lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;名稱&amp;gt;_shared.mid&lt;/code&gt;）並編輯副本 — 你的原始檔案保持不變。加入的協作者始終在副本上工作；此選項為主持人提供同樣的保護。</translation>
    </message>
    <message>
        <source>Work on a copy when hosting (keeps the original safe)</source>
        <translation>託管時在副本上工作（保護原始檔案）</translation>
    </message>
    <message>
        <source>On by default. Turn off if you want hosting to edit your original file directly (matches the pre-2026-05-07 behaviour).</source>
        <translation>預設開啟。若希望託管時直接編輯原始檔案（與 2026-05-07 之前的行為一致），請關閉。</translation>
    </message>
    <message>
        <source>&lt;b&gt;WAN Live Session — rendezvous&lt;/b&gt;</source>
        <translation>&lt;b&gt;網際網路實時會話 — 會合服務&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tiny stateless service that swaps a 4-character code for the WebRTC offer/answer. After the data channel opens it is no longer touched — your edits flow directly peer-to-peer over DTLS-encrypted WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;The bundled default URL is a shared Cloudflare Worker&lt;/b&gt; with the free-tier limit of ~250 sessions / day across all users of this build combined. Fine for casual use; for guilds / classrooms / heavy daily use deploy your own and paste its URL below. Setup walkthrough is in &lt;code&gt;cloudflare/README.md&lt;/code&gt; next to the source — Cloudflare&apos;s web UI deploy is ~5 minutes, no Node.js needed.</source>
        <translation>一種極簡無狀態服務，用 4 位程式碼換取 WebRTC 的 offer/answer。資料通道建立後即不再使用 — 你的編輯透過 DTLS 加密的 WebRTC 直接在點對點之間傳輸。&lt;br&gt;&lt;br&gt;&lt;b&gt;內建預設 URL 是共享的 Cloudflare Worker&lt;/b&gt;，免費額度約為本構建所有使用者合計每天 250 個會話。日常輕度使用足夠；公會/課堂/高頻日常使用請自行部署並將 URL 貼上到下方。部署步驟見原始碼旁的 &lt;code&gt;cloudflare/README.md&lt;/code&gt; — Cloudflare 網頁部署約 5 分鐘，無需 Node.js。</translation>
    </message>
    <message>
        <source>Rendezvous URL:</source>
        <translation>會合 URL：</translation>
    </message>
    <message>
        <source>ICE timeout (ms):</source>
        <translation>ICE 超時（毫秒）：</translation>
    </message>
    <message>
        <source>How long to wait for ICE candidate gathering before publishing the offer/answer. Default 8000 ms. Lower for faster connect on healthy networks; raise on slow / firewalled networks where STUN takes longer.</source>
        <translation>釋出 offer/answer 前等待 ICE 候選收集的時間。預設 8000 毫秒。網路良好時可調低以加快連線；網路緩慢/受限、STUN 較慢時調高。</translation>
    </message>
    <message>
        <source>Auto-reconnect on transport failure</source>
        <translation>傳輸失敗時自動重連</translation>
    </message>
    <message>
        <source>If enabled, the WAN session will automatically retry up to N times when the data channel fails (e.g. transient network blip). Host gets a NEW rendezvous code on each retry; peer reuses the old code (may need a fresh one).</source>
        <translation>啟用後，當資料通道失敗（例如網路瞬時抖動）時，網際網路會話會自動重試最多 N 次。主持人每次重試都會得到新的會合碼；協作者沿用舊碼（可能需要新碼）。</translation>
    </message>
    <message>
        <source>Max retry attempts:</source>
        <translation>最大重試次數：</translation>
    </message>
    <message>
        <source>Test connection</source>
        <translation>測試連線</translation>
    </message>
    <message>
        <source>Pairs two WebRTC transports in this process via the configured rendezvous, then connects them through local-network host candidates (no STUN required). Verifies rendezvous reachability and that the local WebRTC + DTLS stack is functional. It does NOT test STUN servers or your NAT — only an actual two-machine session can do that.</source>
        <translation>在本程序內透過所設定的會合服務配對兩個 WebRTC 傳輸，然後透過本地網路主機候選連線它們（無需 STUN）。可驗證會合服務可達性以及本地 WebRTC + DTLS 棧是否正常。它不會測試 STUN 伺服器或你的 NAT — 只有真實的兩臺機器會話才能做到。</translation>
    </message>
    <message>
        <source>End your live session before running the connection test — the test would close the active data channel.</source>
        <translation>執行連線測試前請先結束實時會話 — 測試會關閉當前資料通道。</translation>
    </message>
    <message>
        <source>Exercises the rendezvous + WebRTC stack with two transports paired in this process. Rendezvous reachability is meaningful here, but the in-process loopback can fail on routers without NAT hairpinning while real two-PC sessions still work — the test surfaces that as an Inconclusive result rather than Failed.</source>
        <translation>在本程序內配對兩個傳輸，以檢驗會合服務 + WebRTC 棧。會合可達性在此有意義，但在沒有 NAT 迴環的路由器上，程序內環回可能失敗，而真實兩臺電腦的會話仍可工作 — 測試會將此標記為“無定論”而非“失敗”。</translation>
    </message>
    <message>
        <source>Not run yet.</source>
        <translation>尚未執行。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Collaboration logging&lt;/b&gt;</source>
        <translation>&lt;b&gt;協作日誌&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Turn this on while reproducing a session issue (sync gap, disconnect, rendezvous error). Logs go to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. The general log level (Qt internals, MIDI engine, AI runner) is configured separately under &lt;i&gt;Settings → Logging&lt;/i&gt;.</source>
        <translation>復現會話問題（同步中斷、斷連、會合錯誤）時請開啟此項。日誌寫入可執行檔案旁的 &lt;i&gt;midieditor_ai.log&lt;/i&gt;。常規日誌級別（Qt 內部、MIDI 引擎、AI 執行器）在 &lt;i&gt;設定 → 日誌&lt;/i&gt; 中單獨設定。</translation>
    </message>
    <message>
        <source>Enable verbose collaboration logging</source>
        <translation>啟用詳細協作日誌</translation>
    </message>
    <message>
        <source>Adds the `midieditor.collab.*=true` rule on top of your global logging level — every collab category logs at every severity, everything else stays at the level you picked in Settings → Logging.</source>
        <translation>在全域性日誌級別之上新增 `midieditor.collab.*=true` 規則 — 所有協作類別按全部嚴重級別記錄，其餘內容保持你在 設定 → 日誌 中選擇的級別。</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>開啟日誌檔案</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor or file viewer.</source>
        <translation>用預設文字編輯器或檔案檢視器開啟 midieditor_ai.log。</translation>
    </message>
    <message>
        <source>Regenerate machine ID?</source>
        <translation>重新生成機器 ID？</translation>
    </message>
    <message>
        <source>This generates a new machine ID for any future PRs you create.

Existing PR bundles you&apos;ve already exported will keep their original ID. Other peers who recognize you by your old ID will see new PRs as coming from a new (untrusted) machine.

Continue?</source>
        <translation>這將為你今後建立的所有 PR 生成新的機器 ID。

你已匯出的現有 PR bundle 會保留原始 ID。透過舊 ID 認識你的其他協作者會將新 PR 視為來自一臺新的（不受信任的）機器。

繼續？</translation>
    </message>
    <message>
        <source>Testing…</source>
        <translation>正在測試…</translation>
    </message>
    <message>
        <source>Starting…</source>
        <translation>正在啟動…</translation>
    </message>
    <message>
        <source>Connection works.</source>
        <translation>連線正常。</translation>
    </message>
    <message>
        <source>Connection works, slower than expected.</source>
        <translation>連線正常，但比預期慢。</translation>
    </message>
    <message>
        <source>Test inconclusive — real two-PC sessions may still work.</source>
        <translation>測試無定論 — 真實的兩臺電腦會話可能仍然可用。</translation>
    </message>
    <message>
        <source>Connection failed: %1</source>
        <translation>連線失敗：%1</translation>
    </message>
    <message>
        <source>code:        %1</source>
        <translation>程式碼：       %1</translation>
    </message>
    <message>
        <source>rendezvous:  %1 ms</source>
        <translation>會合：       %1 毫秒</translation>
    </message>
    <message>
        <source>handshake:   %1 ms</source>
        <translation>握手：       %1 毫秒</translation>
    </message>
    <message>
        <source>ping rtt:    %1 ms</source>
        <translation>Ping RTT：   %1 毫秒</translation>
    </message>
    <message>
        <source>total:       %1 ms</source>
        <translation>總計：       %1 毫秒</translation>
    </message>
    <message>
        <source>failed at:   %1</source>
        <translation>失敗於：     %1</translation>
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
會合服務正常，但程序內 WebRTC 環回
未完成。測試在同一臺機器上執行兩個傳輸，
透過本地網路主機候選連線它們 —
Windows 防火牆、防毒軟體或其他
端點防護產品阻止本應用的程序間 UDP 是最常見的原因。
→ 真實網際網路會話使用不同的網路路徑，
  因此可能仍然可用 —
  可在一臺電腦上託管、在另一臺上加入來驗證。
  若想讓程序內測試透過，
  請在防火牆中允許本應用的 UDP 流量。</translation>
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
會合 URL 在瀏覽器中可訪問，但本應用
無法訪問 — 這是典型的“靜默防火牆攔截”
特徵：出站 HTTPS 被丟棄且沒有“允許此應用”提示。
可嘗試兩件事：
  1) Windows 安全中心 → 防火牆和網路保護 →
     “允許應用透過防火牆” → 新增 MidiEditorAI.exe
     （專用 + 公用都勾選）。
  2) 若安裝了第三方防毒軟體（Bitdefender、Norton、
     Kaspersky 等），請為該 .exe 新增例外。
瀏覽器小技巧：在瀏覽器中開啟上面的 URL。若
瀏覽器顯示 JSON 而此測試失敗，幾乎可以
確定是專門針對該 .exe 的出站攔截。</translation>
    </message>
    <message>
        <source>
Rendezvous service unreachable. Check the URL in
Settings → Collaboration → WAN Live Session — rendezvous,
or your firewall / proxy if the URL is correct.</source>
        <translation>
會合服務不可達。請檢查
設定 → 協作 → 網際網路實時會話 — 會合 中的 URL，
若 URL 正確，請檢查防火牆/代理。</translation>
    </message>
    <message>
        <source>
Test exceeded its overall budget. If your network is
slow, raise ICE timeout in the WAN Live Session section
above and try again.</source>
        <translation>
測試超出總時限。如果網路較慢，
請調高上方網際網路實時會話部分的
ICE 超時後重試。</translation>
    </message>
</context>
<context>
    <name>CompleteMidiSetupDialog</name>
    <message>
        <source>No Sound?</source>
        <translation>沒有聲音？</translation>
    </message>
    <message>
        <source>&lt;h1&gt;Complete MIDI Setup&lt;/h1&gt;</source>
        <translation>&lt;h1&gt;完成 MIDI 設定&lt;/h1&gt;</translation>
    </message>
    <message>
        <source>It appears that you did not complete your midi setup!</source>
        <translation>看起來你還沒有完成 MIDI 設定！</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Output is not connected&lt;/h3&gt;&lt;p&gt;In order to play your music, you have to connect MidiEditor to a midi device (on your computer or externally) which can play your sounds.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;輸出未連線&lt;/h3&gt;&lt;p&gt;要播放音樂，你需要將 MidiEditor 連線到一個能夠播放聲音的 MIDI 裝置（本機或外接）。&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Input is not connected&lt;/h3&gt;&lt;p&gt;In order to record music, MidiEditor must be connected to a midi device that you will record music on.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;輸入未連線&lt;/h3&gt;&lt;p&gt;要錄製音樂，MidiEditor 必須連線到你要用於錄製音樂的 MIDI 裝置。&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;Please refer to the manual for further instructions.&lt;p/&gt;</source>
        <translation>&lt;p&gt;請參閱使用手冊獲取進一步說明。&lt;p/&gt;</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
</context>
<context>
    <name>ComposeFrame</name>
    <message>
        <source>None</source>
        <comment>drum kit</comment>
        <translation>無</translation>
    </message>
    <message>
        <source>Standard</source>
        <comment>drum kit</comment>
        <translation>標準</translation>
    </message>
    <message>
        <source>Room</source>
        <comment>drum kit</comment>
        <translation>房間</translation>
    </message>
    <message>
        <source>Power</source>
        <comment>drum kit</comment>
        <translation>強力</translation>
    </message>
    <message>
        <source>Electric</source>
        <comment>drum kit</comment>
        <translation>電聲</translation>
    </message>
    <message>
        <source>Jazz</source>
        <comment>drum kit</comment>
        <translation>爵士</translation>
    </message>
    <message>
        <source>Orchestra</source>
        <comment>drum kit</comment>
        <translation>管絃</translation>
    </message>
    <message>
        <source>auto</source>
        <comment>meter or key: the model chooses</comment>
        <translation>自動</translation>
    </message>
    <message>
        <source>Brush</source>
        <comment>drum kit</comment>
        <extracomment>the drum kit played with brushes (General MIDI&apos;s &quot;Brush&quot; kit)</extracomment>
        <translation>刷子</translation>
    </message>
</context>
<context>
    <name>ControlChangeSettingsWidget</name>
    <message>
        <source>Control Changes</source>
        <translation>控制器變化</translation>
    </message>
    <message>
        <source>Edit the names of Control Change (CC) messages.</source>
        <translation>編輯控制器變化（CC）訊息的名稱。</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>清除設定</translation>
    </message>
    <message>
        <source>Reset to default names</source>
        <translation>重置為預設名稱</translation>
    </message>
    <message>
        <source>CC #</source>
        <translation>CC #</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
</context>
<context>
    <name>CreatorSession</name>
    <message>
        <source>channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator already works on bars (a generation or a pick) - finish that first.</source>
        <translation>MidiPilot 創作器已在小節上工作（生成或挑選）— 請先完成它。</translation>
    </message>
    <message>
        <source>No document or no bars to write.</source>
        <translation>沒有文件或沒有可寫入的小節。</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>正在生成 — 請先等待完成。</translation>
    </message>
    <message>
        <source>The meter changes inside these bars (at bar %1) - write the bars before and after the change separately.</source>
        <translation>這些小節內部拍號有變化（第 %1 小節）— 請分別寫入變化前後的小節。</translation>
    </message>
    <message>
        <source>The bars before bar %1 cannot be the model&apos;s prompt: %2</source>
        <translation>第 %1 小節之前的小節不能作為模型的提示：%2</translation>
    </message>
    <message>
        <source>Nothing plays before or in bar %1 - name the channels to write (a new track: add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.</source>
        <translation>在第 %1 小節之前及該小節內沒有任何演奏 — 請指定要寫入的通道（新軌道：請先使用 add_instrument_track），或在 MidiCreator 標籤頁或歌曲規劃中創作新內容。</translation>
    </message>
    <message numerus="yes">
        <source>No track of the document plays the channel(s) %1 - nothing could be written there.</source>
        <translation>
            <numerusform>文件中沒有軌道演奏通道 %1 — 無法在該處寫入內容。</numerusform>
        </translation>
    </message>
    <message>
        <source>The MIDI model writes bars %1-%2 (%3) - %4...</source>
        <translation>MIDI 模型正在寫入第 %1-%2 小節（%3）— %4…</translation>
    </message>
    <message>
        <source>MidiPilot (Creator)</source>
        <translation>MidiPilot（創作器）</translation>
    </message>
    <message>
        <source>The model returned no variants.</source>
        <translation>模型未返回任何變體。</translation>
    </message>
    <message>
        <source>New variants could not be made (%1) - the earlier ones are on offer again.</source>
        <translation>無法生成新變體（%1）— 之前的變體會再次提供。</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>文件已關閉。</translation>
    </message>
    <message>
        <source>new bars</source>
        <translation>新小節</translation>
    </message>
    <message>
        <source>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep none.</source>
        <translation>&lt;b&gt;MidiPilot 創作器：%1&lt;/b&gt; — 第 %2-%3 小節（%4）%5。請試聽變體，然後採用一個或不保留。</translation>
    </message>
    <message>
        <source>, composed new (nothing plays before)</source>
        <translation>，全新創作（之前沒有演奏）</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document - MidiPilot hears which one.</source>
        <translation>將選中的變體保留在文件中 — MidiPilot 會得知是哪一個。</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document; more runs then write the bars it leaves empty at the end - MidiPilot hears which one.</source>
        <translation>將選中的變體保留在文件中；隨後更多生成會補寫它結尾留下的空白小節 — MidiPilot 會得知是哪一個。</translation>
    </message>
    <message>
        <source>Keep None</source>
        <translation>不保留</translation>
    </message>
    <message>
        <source>Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.</source>
        <translation>將變體撤回：小節恢復原樣。MidiPilot 會得知未保留任何變體。</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting and the selected one stays in the bars for listening. &quot;Show Pick Window&quot; (right-click the piano roll&apos;s ruler) opens it again; Keep None or MidiPilot&apos;s Stop ends the pick.</source>
        <translation>隱藏此視窗 — 變體繼續等待，選中的變體留在小節中供試聽。右鍵點選鋼琴捲簾的標尺並選擇「顯示選擇視窗」可再次開啟；「不保留」或 MidiPilot 的「停止」會結束選擇。</translation>
    </message>
    <message>
        <source>Pick a Variant - MidiPilot Creator</source>
        <translation>選擇變體 — MidiPilot 創作器</translation>
    </message>
    <message>
        <source>The variants keep waiting for your pick - right-click the piano roll&apos;s ruler: Show Pick Window. Keep None there, or Stop in MidiPilot, ends the pick.</source>
        <translation>變體仍在等待你的挑選 — 右鍵點選鋼琴捲簾的標尺：顯示選擇視窗。在那裡選擇「不保留」，或在 MidiPilot 中點選「停止」，即可結束選擇。</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (v%4)</source>
        <translation>%1 創作器：第 %2-%3 小節（v%4）</translation>
    </message>
    <message>
        <source>No variants wait for a pick.</source>
        <translation>沒有變體在等待挑選。</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>沒有變體 %1。</translation>
    </message>
    <message>
        <source>The document&apos;s meter changed since the variants were made - they no longer fit bars %1-%2. Keep None, then ask again for the bars as they are now.</source>
        <translation>自變體生成以來文件的拍號已改變 — 它們不再適合第 %1-%2 小節。請選擇「不保留」，然後按當前狀態重新請求這些小節。</translation>
    </message>
    <message>
        <source>v%1 has nothing for the written channels - pick another one.</source>
        <translation>v%1 沒有已寫入通道所需的內容 — 請另選一個。</translation>
    </message>
    <message>
        <source>v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars %2-%3 (%4)...</source>
        <translation>已保留 v%1；它停在第 %2 小節之前。MIDI 模型會從那裡續寫，並寫入第 %2-%3 小節（%4）…</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (end, v%4)</source>
        <translation>%1 創作器：第 %2-%3 小節（結尾，v%4）</translation>
    </message>
    <message>
        <source>%1 Creator: remove empty track</source>
        <translation>%1 創作器：移除空軌道</translation>
    </message>
    <message>
        <source>The MIDI model writes new variants for bars %1-%2...</source>
        <translation>MIDI 模型正在為第 %1-%2 小節寫入新變體…</translation>
    </message>
    <message numerus="yes">
        <source>MidiPilot&apos;s Creator stopped: the empty track(s) %1 made for this part were removed again (Undo brings them back).</source>
        <translation>
            <numerusform>MidiPilot 創作器已停止：為這部分建立的空軌道 %1 已被移除（復原可恢復它們）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>the voices the model writes for</comment>
        <translation>
            <numerusform>%n 個聲部</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model writes about %n bar(s) per run for %1</source>
        <translation>
            <numerusform>模型每次執行會為 %1 寫入約 %n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model continues every instrument that plays before the bars (%1), not only the written channels, and writes about %n bar(s) of that per run</source>
        <translation>
            <numerusform>模型會續寫這些小節之前演奏的每個樂器（%1），而不僅是已寫入的通道，並且每次執行寫入約 %n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, then for the next bars from there.</source>
        <translation>
            <numerusform>%n 小節太多了：%1，而單次最多寫入 %2。請先請求 %3，再從那裡請求接下來的小節。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from there.</source>
        <translation>
            <numerusform>一次執行無法處理 %n 小節：%1。請先請求 %2，再從那裡請求接下來的小節。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it to bar %2.</source>
        <translation>
            <numerusform>一次執行會寫入這 %n 小節中的約 %1：採用一個變體後，更多執行會將其續寫到第 %2 小節。</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>從其第 %1 小節開始（跳過預備拍），%2</translation>
    </message>
</context>
<context>
    <name>CreatorTools</name>
    <message>
        <source>%1 Creator: new track - %2</source>
        <translation>%1 創作器：新建軌道 — %2</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsDialog</name>
    <message>
        <source>Delete Overlaps</source>
        <translation>刪除重疊</translation>
    </message>
    <message>
        <source>Delete Mode</source>
        <translation>刪除模式</translation>
    </message>
    <message>
        <source>Delete Overlaps (Mono)</source>
        <translation>刪除重疊（單音）</translation>
    </message>
    <message>
        <source>Delete Overlaps (Poly)</source>
        <translation>刪除重疊（複音）</translation>
    </message>
    <message>
        <source>Delete Doubles</source>
        <translation>刪除重複</translation>
    </message>
    <message>
        <source>Boundary Options</source>
        <translation>邊界選項</translation>
    </message>
    <message>
        <source>Respect track boundaries</source>
        <translation>遵循軌道邊界</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same track.
When unchecked: Process overlaps across all selected tracks.</source>
        <translation>勾選：僅處理同一軌道內的重疊。
不勾選：處理所有所選軌道之間的重疊。</translation>
    </message>
    <message>
        <source>Respect channel boundaries</source>
        <translation>遵循通道邊界</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same MIDI channel.
When unchecked: Process overlaps across all channels.</source>
        <translation>勾選：僅處理同一 MIDI 通道內的重疊。
不勾選：處理所有通道之間的重疊。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Removes overlapping notes of the same pitch. When notes of the same pitch overlap, longer notes are preserved and shorter overlapping notes are removed or shortened. This is useful for cleaning up duplicate notes or notes hidden under long sustains.</source>
        <translation>移除同音高的重疊音符。當同音高音符重疊時，保留較長的音符，移除或縮短較短的重疊音符。適用於清理重複音符或被長音掩蓋的音符。</translation>
    </message>
    <message>
        <source>Makes the part monophonic by shortening all overlapping notes regardless of pitch. No two notes will overlap after this operation. This is useful for preparing parts for monophonic synthesizers or removing unwanted overlaps in solo lines.</source>
        <translation>透過縮短所有重疊音符（不論音高）使該聲部變為單音。此操作後不會有兩個音符重疊。適用於為單音合成器準備聲部，或移除獨奏線條中不需要的重疊。</translation>
    </message>
    <message>
        <source>Removes notes that are exact duplicates (same pitch, start time, end time, and duration). This is useful for cleaning up accidentally duplicated notes or MIDI recording artifacts.</source>
        <translation>移除完全重複的音符（音高、起始時間、結束時間和時值均相同）。適用於清理意外重複的音符或 MIDI 錄製殘留。</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsTool</name>
    <message>
        <source>Delete overlaps (mono)</source>
        <translation>刪除重疊（單音）</translation>
    </message>
    <message>
        <source>Delete overlaps (poly)</source>
        <translation>刪除重疊（複音）</translation>
    </message>
    <message>
        <source>Delete doubles</source>
        <translation>刪除重複</translation>
    </message>
</context>
<context>
    <name>DownloadSoundFontDialog</name>
    <message>
        <source>FFXIV Bard SoundFont (C3-C6 Fixed)</source>
        <translation>FFXIV 詩人音色庫（C3-C6 修正版）</translation>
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
        <translation>FFXIV 詩人音色庫（標準版）</translation>
    </message>
    <message>
        <source>Commodore 64 / SID (C64 Mode)</source>
        <translation>Commodore 64 / SID（C64 模式）</translation>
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
        <translation>MS Basic v2.0（MuseScore 4）</translation>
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
        <translation>MS Basic v2.0（未壓縮）</translation>
    </message>
    <message>
        <source>205 MB</source>
        <translation>205 MB</translation>
    </message>
    <message>
        <source>MS Basic (MuseScore 4)</source>
        <translation>MS Basic（MuseScore 4）</translation>
    </message>
    <message>
        <source>48.9 MB</source>
        <translation>48.9 MB</translation>
    </message>
    <message>
        <source>MS Basic (Uncompressed)</source>
        <translation>MS Basic（未壓縮）</translation>
    </message>
    <message>
        <source>466 MB</source>
        <translation>466 MB</translation>
    </message>
    <message>
        <source>MuseScore_General (MuseScore 3)</source>
        <translation>MuseScore_General（MuseScore 3）</translation>
    </message>
    <message>
        <source>35.9 MB</source>
        <translation>35.9 MB</translation>
    </message>
    <message>
        <source>MuseScore_General (Uncompressed)</source>
        <translation>MuseScore_General（未壓縮）</translation>
    </message>
    <message>
        <source>208 MB</source>
        <translation>208 MB</translation>
    </message>
    <message>
        <source>FluidR3Mono_GM (MuseScore 2)</source>
        <translation>FluidR3Mono_GM（MuseScore 2）</translation>
    </message>
    <message>
        <source>22.6 MB</source>
        <translation>22.6 MB</translation>
    </message>
    <message>
        <source>TimGM6mb (MuseScore 1)</source>
        <translation>TimGM6mb（MuseScore 1）</translation>
    </message>
    <message>
        <source>5.7 MB</source>
        <translation>5.7 MB</translation>
    </message>
    <message>
        <source>Download SoundFonts</source>
        <translation>下載音色庫</translation>
    </message>
    <message>
        <source>Select a SoundFont to download and install automatically.
Files will be saved to the soundfonts folder.</source>
        <translation>選擇要自動下載並安裝的音色庫。
檔案將儲存到 soundfonts 資料夾。</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <source>Format</source>
        <translation>格式</translation>
    </message>
    <message>
        <source>Show Legacy SoundFonts</source>
        <translation>顯示舊版音色庫</translation>
    </message>
    <message>
        <source>Find More Online...</source>
        <translation>線上查詢更多…</translation>
    </message>
    <message>
        <source>Download Selected</source>
        <translation>下載所選</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Already Downloaded</source>
        <translation>已下載</translation>
    </message>
    <message>
        <source>This SoundFont is already downloaded.</source>
        <translation>此音色庫已經下載。</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
    <message>
        <source>Could not create file for writing:
%1</source>
        <translation>無法建立用於寫入的檔案：
%1</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下載 %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下載</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>下載失敗</translation>
    </message>
    <message>
        <source>Could not write to file:
%1

%2</source>
        <translation>無法寫入檔案：
%1

%2</translation>
    </message>
    <message>
        <source>Failed to download SoundFont: %1</source>
        <translation>下載音色庫失敗：%1</translation>
    </message>
    <message>
        <source>Extraction Complete</source>
        <translation>解壓完成</translation>
    </message>
    <message>
        <source>ZIP file extracted successfully. Proceeding to add SoundFont.</source>
        <translation>ZIP 檔案解壓成功。正在繼續新增音色庫。</translation>
    </message>
    <message>
        <source>Extraction Failed</source>
        <translation>解壓失敗</translation>
    </message>
    <message>
        <source>Downloaded the ZIP, but could not extract the SF2 file automatically. You may need to unzip it manually.</source>
        <translation>已下載 ZIP，但無法自動解壓出 SF2 檔案。你可能需要手動解壓。</translation>
    </message>
    <message>
        <source>Download Complete</source>
        <translation>下載完成</translation>
    </message>
    <message>
        <source>SoundFont saved successfully and added to your configuration.</source>
        <translation>音色庫已成功儲存並新增到你的設定。</translation>
    </message>
    <message>
        <source>%1 (Downloaded)</source>
        <translation>%1（已下載）</translation>
    </message>
</context>
<context>
    <name>EraserTool</name>
    <message>
        <source>Remove event</source>
        <translation>移除事件</translation>
    </message>
</context>
<context>
    <name>EventMoveTool</name>
    <message>
        <source>Move events</source>
        <translation>移動事件</translation>
    </message>
</context>
<context>
    <name>EventTool</name>
    <message numerus="yes">
        <source>Paste %n event(s)</source>
        <translation>
            <numerusform>貼上 %n 個事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n event(s) from shared clipboard</source>
        <translation>
            <numerusform>從共享剪貼簿貼上 %n 個事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto another channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 個音色切換事件未貼上到其他通道 — 通道會保留其音色</numerusform>
        </translation>
    </message>
    <message>
        <source>All pasted notes are already present here - nothing pasted</source>
        <translation>所有貼上的音符在此已存在 — 未貼上任何內容</translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n event(s) (%1 skipped)</source>
        <translation>
            <numerusform>已貼上 %n 個事件（跳過 %1 個）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n already-present note(s)</source>
        <comment>Pasted %n event(s) (%1 skipped)</comment>
        <translation>
            <numerusform>%n 個已存在的音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto the edit channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 個音色切換事件未貼上到編輯通道 — 通道會保留其音色</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to track %1</source>
        <translation>
            <numerusform>複製 %n 個事件到軌道 %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to channel %1</source>
        <translation>
            <numerusform>複製 %n 個事件到通道 %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>EventWidget</name>
    <message>
        <source>Property</source>
        <translation>屬性</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>值</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>型別</translation>
    </message>
    <message>
        <source>Midi Event</source>
        <translation>MIDI 事件</translation>
    </message>
    <message>
        <source>Channel Pressure Event</source>
        <translation>通道壓力事件</translation>
    </message>
    <message>
        <source>Control Change Event</source>
        <translation>控制器變化事件</translation>
    </message>
    <message>
        <source>Key Pressure Event</source>
        <translation>鍵壓事件</translation>
    </message>
    <message>
        <source>Key Signature Event</source>
        <translation>調號事件</translation>
    </message>
    <message>
        <source>Note On/Off Event</source>
        <translation>音符開/關事件</translation>
    </message>
    <message>
        <source>Pitch Bend Event</source>
        <translation>彎音事件</translation>
    </message>
    <message>
        <source>Program Change Event</source>
        <translation>音色切換事件</translation>
    </message>
    <message>
        <source>Sysex Event</source>
        <translation>SysEx 事件</translation>
    </message>
    <message>
        <source>Text Event</source>
        <translation>文字事件</translation>
    </message>
    <message>
        <source>Time Signature Event</source>
        <translation>拍號事件</translation>
    </message>
    <message>
        <source>Unknown Event</source>
        <translation>未知事件</translation>
    </message>
    <message>
        <source>On Tick</source>
        <translation>起始 tick</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Control</source>
        <translation>控制器</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>音符</translation>
    </message>
    <message>
        <source>Key</source>
        <translation>鍵</translation>
    </message>
    <message>
        <source>Off Tick</source>
        <translation>結束 tick</translation>
    </message>
    <message>
        <source>Duration</source>
        <translation>時值</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>力度</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>音色</translation>
    </message>
    <message>
        <source>Data</source>
        <translation>資料</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>文字</translation>
    </message>
    <message>
        <source>Numerator</source>
        <translation>分子</translation>
    </message>
    <message>
        <source>Denominator</source>
        <translation>分母</translation>
    </message>
    <message>
        <source>Track</source>
        <translation>軌道</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Tempo Change Event</source>
        <translation>速度變更事件</translation>
    </message>
    <message>
        <source>Edited on tick</source>
        <translation>已編輯起始 tick</translation>
    </message>
    <message>
        <source>Edited off tick</source>
        <translation>已編輯結束 tick</translation>
    </message>
    <message>
        <source>Edited duration</source>
        <translation>已編輯時值</translation>
    </message>
    <message>
        <source>Edited value</source>
        <translation>已編輯值</translation>
    </message>
    <message>
        <source>Edited channel</source>
        <translation>已編輯通道</translation>
    </message>
    <message>
        <source>Edited control</source>
        <translation>已編輯控制器</translation>
    </message>
    <message>
        <source>Edited note</source>
        <translation>已編輯音符</translation>
    </message>
    <message>
        <source>Edited key</source>
        <translation>已編輯鍵</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>已編輯力度</translation>
    </message>
    <message>
        <source>Edited program</source>
        <translation>已編輯音色</translation>
    </message>
    <message>
        <source>Edited data</source>
        <translation>已編輯資料</translation>
    </message>
    <message>
        <source>Edited tempo</source>
        <translation>已編輯速度</translation>
    </message>
    <message>
        <source>Edited type</source>
        <translation>已編輯型別</translation>
    </message>
    <message>
        <source>Edited text</source>
        <translation>已編輯文字</translation>
    </message>
    <message>
        <source>Edited numerator</source>
        <translation>已編輯分子</translation>
    </message>
    <message>
        <source>Edited denominator</source>
        <translation>已編輯分母</translation>
    </message>
    <message>
        <source>Edited track</source>
        <translation>已編輯軌道</translation>
    </message>
    <message>
        <source>Edited event</source>
        <translation>已編輯事件</translation>
    </message>
</context>
<context>
    <name>EventWidgetDelegate</name>
    <message>
        <source>The data must not contain byte 0xF7 (End of SysEx)</source>
        <translation>資料不能包含位元組 0xF7（SysEx 結束）</translation>
    </message>
    <message>
        <source>The entered type refers to known Meta Event (%1)</source>
        <extracomment>%1 is the event type&apos;s name as the MIDI file names it (English, e.g. &quot;Text Event&quot;)</extracomment>
        <translation>輸入的型別指向已知的 Meta 事件（%1）</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
</context>
<context>
    <name>ExplodeChordsDialog</name>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>將和絃拆分為軌道</translation>
    </message>
    <message>
        <source>Chord Detection Strategy</source>
        <translation>和絃識別策略</translation>
    </message>
    <message>
        <source>Same start tick</source>
        <translation>相同起始 tick</translation>
    </message>
    <message>
        <source>Same start tick &amp; note length</source>
        <translation>相同起始 tick 和音符長度</translation>
    </message>
    <message>
        <source>How to identify which notes belong to the same chord</source>
        <translation>如何判斷哪些音符屬於同一個和絃</translation>
    </message>
    <message>
        <source>Grouping Mode</source>
        <translation>分組方式</translation>
    </message>
    <message>
        <source>Group equal parts (voices) into tracks</source>
        <translation>將等量聲部歸為一組並分配到軌道</translation>
    </message>
    <message>
        <source>Each chord into separate track</source>
        <translation>每個和絃單獨一軌</translation>
    </message>
    <message>
        <source>All chords into single track</source>
        <translation>所有和絃放入單一軌道</translation>
    </message>
    <message>
        <source>How to organize the separated chord notes into new tracks</source>
        <translation>如何將拆分出的和絃音符組織到新軌道</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Minimum simultaneous notes:</source>
        <translation>最少同時音符數：</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>選項</translation>
    </message>
    <message>
        <source>Insert new tracks at end of track list</source>
        <translation>在軌道列表末尾插入新軌道</translation>
    </message>
    <message>
        <source>When unchecked, new tracks are inserted directly below the source track</source>
        <translation>不勾選時，新軌道會直接插入到來源軌道下方</translation>
    </message>
    <message>
        <source>Keep original notes on source track</source>
        <translation>在來源軌道上保留原始音符</translation>
    </message>
    <message>
        <source>When checked, chord notes are copied instead of moved</source>
        <translation>勾選後，和絃音符會被複制而非移動</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>預覽</translation>
    </message>
    <message>
        <source>Analysis: ...</source>
        <translation>正在分析……</translation>
    </message>
    <message>
        <source>No chords found matching the criteria.</source>
        <translation>未找到符合條件的和絃。</translation>
    </message>
    <message numerus="yes">
        <source>Found %n chord group(s) with up to %1.
Will create %2.</source>
        <translation>
            <numerusform>找到 %n 組和絃，最多包含 %1 個音。
將建立 %2。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>Found %n chord group(s) with up to %1.</comment>
        <translation>
            <numerusform>%n 個聲部</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n new track(s)</source>
        <comment>Will create %2.</comment>
        <translation>
            <numerusform>%n 條新軌道</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ExportDialog</name>
    <message>
        <source>Export Audio</source>
        <translation>匯出音訊</translation>
    </message>
    <message>
        <source>(no file)</source>
        <translation>（無檔案）</translation>
    </message>
    <message>
        <source>Source: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>來源：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Duration: %1:%2</source>
        <translation>時長：%1:%2</translation>
    </message>
    <message>
        <source>Exporting: &lt;b&gt;Original SID&lt;/b&gt; (authentic Commodore 64 emulation)</source>
        <translation>正在匯出：&lt;b&gt;原始 SID&lt;/b&gt;（原汁原味的 Commodore 64 模擬）</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>範圍</translation>
    </message>
    <message>
        <source>Full song</source>
        <translation>整首歌曲</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>所選範圍</translation>
    </message>
    <message>
        <source>Custom range (measures):</source>
        <translation>自定義範圍（小節）：</translation>
    </message>
    <message>
        <source>From: </source>
        <translation>起始： </translation>
    </message>
    <message>
        <source>To: </source>
        <translation>結束： </translation>
    </message>
    <message>
        <source>Format</source>
        <translation>格式</translation>
    </message>
    <message>
        <source>Format:</source>
        <translation>格式：</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>質量：</translation>
    </message>
    <message>
        <source>OGG Quality:</source>
        <translation>OGG 質量：</translation>
    </message>
    <message>
        <source>Bitrate:</source>
        <translation>位元率：</translation>
    </message>
    <message>
        <source>128 kbps (small file)</source>
        <translation>128 kbps（檔案較小）</translation>
    </message>
    <message>
        <source>192 kbps (recommended)</source>
        <translation>192 kbps（推薦）</translation>
    </message>
    <message>
        <source>256 kbps (high quality)</source>
        <translation>256 kbps（高質量）</translation>
    </message>
    <message>
        <source>320 kbps (maximum)</source>
        <translation>320 kbps（最高）</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>選項</translation>
    </message>
    <message>
        <source>Include reverb tail (2s after last note)</source>
        <translation>包含混響尾音（最後一個音符後 2 秒）</translation>
    </message>
    <message>
        <source>&lt;i&gt;No SoundFont set - add one in Settings &amp;gt; Midi I/O&lt;/i&gt;</source>
        <translation>&lt;i&gt;未設定音色庫 — 請在 設定 &amp;gt; MIDI 輸入/輸出 中新增&lt;/i&gt;</translation>
    </message>
    <message>
        <source>SoundFont: %1</source>
        <translation>音色庫：%1</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;i&gt;Rendered with the built-in FluidSynth and these SoundFonts - the selected MIDI output only plays live.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;使用內建 FluidSynth 和這些音色庫渲染 — 所選的 MIDI 輸出僅用於實時播放。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Authentic SID render - no SoundFont needed&lt;/i&gt;</source>
        <translation>&lt;i&gt;原汁原味的 SID 渲染 — 無需音色庫&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Export...</source>
        <translation>匯出…</translation>
    </message>
    <message>
        <source>WAV — Uncompressed PCM (.wav)</source>
        <translation>WAV — 未壓縮 PCM (.wav)</translation>
    </message>
    <message>
        <source>FLAC — Lossless Compressed (.flac)</source>
        <translation>FLAC — 無失真壓縮 (.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis — Lossy Compressed (.ogg)</source>
        <translation>OGG Vorbis — 有失真壓縮 (.ogg)</translation>
    </message>
    <message>
        <source>MP3 — Lossy Compressed (.mp3)</source>
        <translation>MP3 — 有失真壓縮 (.mp3)</translation>
    </message>
    <message>
        <source>Draft (16-bit, 22050 Hz)</source>
        <translation>草稿（16 位，22050 Hz）</translation>
    </message>
    <message>
        <source>CD Quality (16-bit, 44100 Hz)</source>
        <translation>CD 質量（16 位，44100 Hz）</translation>
    </message>
    <message>
        <source>Studio (24-bit, 48000 Hz)</source>
        <translation>錄音室（24 位，48000 Hz）</translation>
    </message>
    <message>
        <source>Hi-Res (24-bit, 96000 Hz)</source>
        <translation>高解析（24 位，96000 Hz）</translation>
    </message>
    <message>
        <source>Estimated file size: ~%1</source>
        <translation>預計檔案大小：約 %1</translation>
    </message>
    <message>
        <source>Invalid Range</source>
        <translation>範圍無效</translation>
    </message>
    <message>
        <source>The first measure of the export range must not be after the last measure.</source>
        <translation>匯出範圍的起始小節不能晚於結束小節。</translation>
    </message>
    <message>
        <source>Add a SoundFont in Settings &gt; Midi I/O first</source>
        <translation>請先在 設定 &gt; MIDI 輸入/輸出 中新增音色庫</translation>
    </message>
    <message>
        <source>Selection (Measure %1–%2, %3:%4–%5:%6)</source>
        <translation>所選範圍（第 %1–%2 小節，%3:%4–%5:%6）</translation>
    </message>
    <message>
        <source>WAV Audio (*.wav)</source>
        <translation>WAV 音訊 (*.wav)</translation>
    </message>
    <message>
        <source>FLAC Audio (*.flac)</source>
        <translation>FLAC 音訊 (*.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis Audio (*.ogg)</source>
        <translation>OGG Vorbis 音訊 (*.ogg)</translation>
    </message>
    <message>
        <source>MP3 Audio (*.mp3)</source>
        <translation>MP3 音訊 (*.mp3)</translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation>所有檔案 (*)</translation>
    </message>
    <message numerus="yes">
        <source>SoundFont: %1 (+%n more)</source>
        <translation>
            <numerusform>SoundFont：%1（+%n 個）</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVChannelFixer</name>
    <message>
        <source>No FFXIV instrument names detected. Track names must match FFXIV instruments (e.g. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</source>
        <translation>未檢測到 FFXIV 樂器名稱。軌道名稱必須與 FFXIV 樂器匹配（例如 Piano、Flute、ElectricGuitarOverdriven、Snare Drum 等）。</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>No tracks in file.</source>
        <translation>檔案中沒有軌道。</translation>
    </message>
    <message>
        <source>%1 and %2 more</source>
        <translation>%1 以及另外 %2 個</translation>
    </message>
    <message>
        <source>Track %1 is not an FFXIV instrument - rename it first.</source>
        <translation>軌道 %1 不是 FFXIV 樂器 — 請先重新命名它。</translation>
    </message>
    <message>
        <source>Tracks %1 are not FFXIV instruments - rename them first.</source>
        <translation>軌道 %1 不是 FFXIV 樂器 — 請先重新命名它們。</translation>
    </message>
    <message numerus="yes">
        <source>This file has melodic tracks with notes beyond track 16 (MIDI has only 16 channels) - %1 would merge them onto channel 15. Use %2 instead, or merge tracks first. (%n track(s) with notes)</source>
        <translation>
            <numerusform>此檔案中有第 16 條之後的旋律軌道帶有音符（MIDI 只有 16 個通道）— %1 會將它們合併到通道 15。請改用 %2，或先合併軌道。（%n 條帶音符的軌道）</numerusform>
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
        <translation>FFXIV 鼓拆分</translation>
    </message>
    <message>
        <source>Split the drum kit (channel 10) into separate FFXIV percussion tracks.</source>
        <translation>將鼓組（通道 10）拆分為獨立的 FFXIV 打擊樂軌道。</translation>
    </message>
    <message>
        <source>Pitch mapping</source>
        <translation>音高對映</translation>
    </message>
    <message>
        <source>Keep GM drum notes (tracks stay on channel 10)</source>
        <translation>保留 GM 鼓音符（軌道保持在通道 10）</translation>
    </message>
    <message>
        <source>Edit kits...</source>
        <translation>編輯鼓組…</translation>
    </message>
    <message>
        <source>Duplicate a kit and change its note mappings</source>
        <translation>複製鼓組並更改其音符對映</translation>
    </message>
    <message>
        <source>Percussion groups</source>
        <translation>打擊樂分組</translation>
    </message>
    <message>
        <source>Overlapping notes</source>
        <translation>重疊音符</translation>
    </message>
    <message>
        <source>Remove overlapping notes (recommended for FFXIV)</source>
        <translation>移除重疊音符（FFXIV 推薦）</translation>
    </message>
    <message>
        <source>Move overlapping notes to a separate track</source>
        <translation>將重疊音符移到單獨軌道</translation>
    </message>
    <message>
        <source>Keep overlapping notes</source>
        <translation>保留重疊音符</translation>
    </message>
    <message>
        <source>Drum lines often stack same-pitch notes to reinforce a hit. FFXIV plays those sequentially instead of together, which changes the beat, so redundant overlaps are removed by default.</source>
        <translation>鼓軌中常會疊放同音高音符以加強擊打感。FFXIV 會按順序而非同時播放它們，從而改變節奏，因此預設會移除冗餘的重疊音符。</translation>
    </message>
    <message>
        <source>Remove the original drum track if it becomes empty</source>
        <translation>若原始鼓軌道變空則將其移除</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>拆分</translation>
    </message>
    <message>
        <source>Drums are transposed onto the kit&apos;s pitches. All tracks stay on the drum channel; the FFXIV instrument follows the track name. Drums the kit does not map (e.g. hi-hats) go to &quot;Other Percussion&quot; unchanged.</source>
        <translation>鼓被移調到鼓組的音高上。所有軌道都保留在鼓通道；FFXIV 樂器跟隨軌道名稱。鼓組未對映的鼓（如踩鑔）保持不變並歸入“其他打擊樂”。</translation>
    </message>
    <message>
        <source>Notes keep their GM pitches and stay on the drum channel - only the track layout changes.</source>
        <translation>音符保留其 GM 音高並留在鼓通道 — 僅軌道佈局發生變化。</translation>
    </message>
    <message numerus="yes">
        <source>%1  (%n note(s))</source>
        <translation>
            <numerusform>%1（%n 個音符）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Other Percussion  (%n note(s), keeps channel 10)</source>
        <translation>
            <numerusform>其他打擊樂（%n 個音符，保留通道 10）</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVFixerDialog</name>
    <message>
        <source>FFXIV Channel Fixer</source>
        <translation>FFXIV 通道修復</translation>
    </message>
    <message>
        <source>File Analysis</source>
        <translation>檔案分析</translation>
    </message>
    <message>
        <source>Preserve (Minimal Changes)</source>
        <translation>保留（最小更改）</translation>
    </message>
    <message>
        <source>Rebuild (Full Reassignment)</source>
        <translation>重建（完整重新分配）</translation>
    </message>
    <message>
        <source>Select Action</source>
        <translation>選擇操作</translation>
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
        <translation>最小侵入式保留：
• 保留所有現有通道分配
• 保留非吉他通道的音色切換
• 重新整理吉他音色切換（tick 0 + 切換點）
• 移除控制器、彎音、觸後和 SysEx（FFXIV 會忽略它們）
• 若首個音符與軌道名稱不同，自動重新命名吉他軌道
• 將所有音符力度統一為 127（最大）
最適合：已設定但需要微調吉他的檔案。</translation>
    </message>
    <message>
        <source>Re-sync non-guitar channel instruments from track names</source>
        <translation>根據軌道名稱重新同步非吉他通道的樂器</translation>
    </message>
    <message>
        <source>Rewrites a channel&apos;s program change at tick 0 when it no longer matches
the track name (e.g. after renaming Trumpet to Trombone). Only channels
with a mismatch are touched; program changes later in the song are kept,
and running the fixer again changes nothing.
A non-guitar track on a guitar channel (a guitar track renamed to Cello)
gets a free channel of its own and its notes move there; the guitar
tracks and their channels stay as they are.</source>
        <translation>當通道的音色切換與軌道名稱不再匹配時，在 tick 0 重寫它
（例如把 Trumpet 重新命名為 Trombone 之後）。只處理不匹配的通道；
歌曲後段的音色切換會保留，
再次執行修復器不會有任何變化。
位於吉他通道上的非吉他軌道（例如被重新命名為 Cello 的吉他軌道）
會獲得一個獨立的空閒通道，
其音符也會移過去；吉他軌道及其通道保持原樣。</translation>
    </message>
    <message>
        <source>Abort</source>
        <translation>中止</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>繼續</translation>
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
            <numerusform>完整通道重新分配：
• 將每條軌道對映到匹配的通道（T0→CH0、T1→CH1、…）
• 打擊樂軌道 → CH9
• 移除所有現有的 %n 個音色切換事件
• 移除控制器、彎音、觸後和 SysEx（FFXIV 會忽略它們）
• 將所有事件移動到正確的通道
• 在 tick 0 插入新的音色切換事件
最適合：新的或未設定的 MIDI 檔案。</numerusform>
        </translation>
    </message>
    <message>
        <source>Tracks detected: &lt;b&gt;%1&lt;/b&gt;, FFXIV instruments recognized: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>檢測到軌道：&lt;b&gt;%1&lt;/b&gt;，識別為 FFXIV 樂器：&lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tracks with notes: &lt;b&gt;%1&lt;/b&gt;, of them not FFXIV instruments: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation>帶音符的軌道：&lt;b&gt;%1&lt;/b&gt;，其中非 FFXIV 樂器：&lt;b&gt;%2&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Existing program changes: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>現有音色切換事件：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Not FFXIV: &lt;b&gt;%1&lt;/b&gt;</source>
        <extracomment>%1 = track names</extracomment>
        <translation>非 FFXIV：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>controller/pitch bend/aftertouch: %1</source>
        <comment>FFXIV fixer: a number of events</comment>
        <translation>控制器/彎音/觸後：%1</translation>
    </message>
    <message>
        <source>SysEx: %1 (GM/GS/XG resets: %2)</source>
        <comment>FFXIV fixer: numbers of messages</comment>
        <translation>SysEx：%1（GM/GS/XG 重置：%2）</translation>
    </message>
    <message>
        <source>SysEx: %1</source>
        <comment>FFXIV fixer: a number of messages</comment>
        <translation>SysEx：%1</translation>
    </message>
    <message>
        <source>Events FFXIV ignores: &lt;b&gt;%1&lt;/b&gt; - both modes remove them</source>
        <translation>FFXIV 忽略的事件：&lt;b&gt;%1&lt;/b&gt; — 兩種模式都會移除它們</translation>
    </message>
    <message>
        <source>Guitar variants: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>吉他變體：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3)</source>
        <comment>FFXIV fixer: track number, track name, channel</comment>
        <translation>%1 %2（CH%3）</translation>
    </message>
    <message>
        <source>Guitar tracks without a guitar program: &lt;b&gt;%1&lt;/b&gt; - the program is taken from the track name</source>
        <translation>沒有吉他音色的吉他軌道：&lt;b&gt;%1&lt;/b&gt; — 音色將根據軌道名稱獲取</translation>
    </message>
    <message>
        <source>%1 %2 (CH%3, %4)</source>
        <comment>FFXIV fixer: track number, track name, channel, the other instrument</comment>
        <translation>%1 %2（CH%3，%4）</translation>
    </message>
    <message>
        <source>Guitar tracks on another instrument&apos;s channel: &lt;b&gt;%1&lt;/b&gt; - Preserve leaves these channels to that instrument; move the guitar notes onto a guitar channel</source>
        <translation>位於其他樂器通道上的吉他軌道：&lt;b&gt;%1&lt;/b&gt; — “保留”模式會把這些通道留給該樂器；請將吉他音符移到吉他通道</translation>
    </message>
    <message>
        <source>Percussion: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>打擊樂：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Auto-detected: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>自動檢測：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitEditorDialog</name>
    <message>
        <source>Edit FFXIV Drum Kits</source>
        <translation>編輯 FFXIV 鼓組</translation>
    </message>
    <message>
        <source>A kit maps each GM drum onto a pitch of an FFXIV percussion instrument. The shipped kits cannot be changed - pick one and press Duplicate to start your own from it.</source>
        <translation>一個鼓組將每個 GM 鼓對映到 FFXIV 打擊樂器的某個音高。內建鼓組不可更改 — 選擇其中一個並按“複製”以它為基礎建立你自己的鼓組。</translation>
    </message>
    <message>
        <source>Kits</source>
        <translation>鼓組</translation>
    </message>
    <message>
        <source>Duplicate...</source>
        <translation>複製…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Add mapping</source>
        <translation>新增對映</translation>
    </message>
    <message>
        <source>Remove selected</source>
        <translation>移除所選</translation>
    </message>
    <message>
        <source>Preview group</source>
        <translation>預覽整組</translation>
    </message>
    <message>
        <source>Plays this instrument&apos;s mapped FFXIV pitches in drum order - hear whether the mapping makes musical sense as a run.</source>
        <translation>按鼓的順序播放此樂器對映到的 FFXIV 音高 — 聽聽該對映作為一段連續演奏是否合理。</translation>
    </message>
    <message>
        <source>Save kit</source>
        <translation>儲存鼓組</translation>
    </message>
    <message>
        <source>GM drum (source)</source>
        <translation>GM 鼓（來源）</translation>
    </message>
    <message>
        <source>FFXIV pitch (target)</source>
        <translation>FFXIV 音高（目標）</translation>
    </message>
    <message>
        <source>A/B</source>
        <translation>A/B</translation>
    </message>
    <message>
        <source>%1 (program %2)</source>
        <translation>%1（音色 %2）</translation>
    </message>
    <message>
        <source>Preview ready (FFXIV side only): no General MIDI drum kit is loaded, so the GM half of the A/B stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>預覽就緒（僅 FFXIV 側）：未載入 General MIDI 鼓組，因此 A/B 的 GM 部分保持靜音。請與 FFXIV 音色庫一起啟用一個 GM 音色庫（例如透過 設定 &gt; MIDI 輸入/輸出 &gt; 下載預設音色庫… 獲取 GeneralUser GS），即可聽到兩側。</translation>
    </message>
    <message>
        <source>Speaker button: plays the GM drum, then the FFXIV target. &quot;Preview group&quot; plays a tab&apos;s mapped pitches as a run.</source>
        <translation>揚聲器按鈕：先播放 GM 鼓，再播放 FFXIV 目標。“預覽整組”會以連續演奏的方式播放某個標籤頁對映的音高。</translation>
    </message>
    <message>
        <source>%1 (shipped)</source>
        <translation>%1（內建）</translation>
    </message>
    <message>
        <source>No kit selected</source>
        <translation>未選擇鼓組</translation>
    </message>
    <message>
        <source>Editing: %1</source>
        <translation>正在編輯：%1</translation>
    </message>
    <message>
        <source>%1 - shipped kit, read-only</source>
        <translation>%1 — 內建鼓組，只讀</translation>
    </message>
    <message>
        <source>Play the GM drum, then the FFXIV target</source>
        <translation>播放 GM 鼓，然後播放 FFXIV 目標</translation>
    </message>
    <message>
        <source>Editing: %1 *</source>
        <translation>正在編輯：%1 *</translation>
    </message>
    <message>
        <source>Select a mapping row first.</source>
        <translation>請先選擇一行對映。</translation>
    </message>
    <message>
        <source>Duplicate kit</source>
        <translation>複製鼓組</translation>
    </message>
    <message>
        <source>Name for the copy:</source>
        <translation>副本名稱：</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1（副本）</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists. Replace it with a copy of &quot;%2&quot;?</source>
        <translation>已存在名為“%1”的鼓組。是否用“%2”的副本替換它？</translation>
    </message>
    <message>
        <source>Created &quot;%1&quot; - edit its mappings and press Save kit.</source>
        <translation>已建立“%1” — 編輯其對映後按“儲存鼓組”。</translation>
    </message>
    <message>
        <source>Replaced &quot;%1&quot; with a copy of &quot;%2&quot;.</source>
        <translation>已用“%2”的副本替換“%1”。</translation>
    </message>
    <message>
        <source>Delete kit</source>
        <translation>刪除鼓組</translation>
    </message>
    <message>
        <source>Delete the kit &quot;%1&quot;?</source>
        <translation>刪除鼓組“%1”？</translation>
    </message>
    <message>
        <source>Deleted &quot;%1&quot;.</source>
        <translation>已刪除“%1”。</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>未儲存的更改</translation>
    </message>
    <message>
        <source>Save the changes to &quot;%1&quot; first?</source>
        <translation>是否先儲存對“%1”的更改？</translation>
    </message>
    <message>
        <source>Stop playback to hear previews.</source>
        <translation>請停止播放以收聽預覽。</translation>
    </message>
    <message>
        <source>This instrument is muted in the FFXIV SoundFont Equalizer - unmute it to hear the preview.</source>
        <translation>此樂器在 FFXIV 音色庫均衡器中已被靜音 — 請取消靜音以收聽預覽。</translation>
    </message>
    <message>
        <source>FFXIV</source>
        <translation>FFXIV</translation>
    </message>
    <message>
        <source>FFXIV target only - no General MIDI drum kit is loaded, so the GM half of the comparison stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>僅 FFXIV 目標 — 未載入 General MIDI 鼓組，因此對比的 GM 部分保持靜音。請與 FFXIV 音色庫一起啟用一個 GM 音色庫（例如透過 設定 &gt; MIDI 輸入/輸出 &gt; 下載預設音色庫… 獲取 GeneralUser GS），即可聽到兩側。</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4 - note: no FFXIV SoundFont is loaded, the target may not use the in-game sound.</source>
        <translation>正在播放 GM %1（%2），然後在 %4 播放 %3 — 注意：未載入 FFXIV 音色庫，目標可能不會使用遊戲內音色。</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4.</source>
        <translation>正在播放 GM %1（%2），然後在 %4 播放 %3。</translation>
    </message>
    <message>
        <source>This instrument has no mappings to play.</source>
        <translation>此樂器沒有可播放的對映。</translation>
    </message>
    <message numerus="yes">
        <source>Saved &quot;%1&quot; with %n mapping(s).</source>
        <translation>
            <numerusform>已儲存“%1”，包含 %n 個對映。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Playing %n mapped %1 pitch(es) in drum order.</source>
        <translation>
            <numerusform>正在按鼓組順序播放 %n 個已對映的 %1 音高。</numerusform>
        </translation>
    </message>
    <message>
        <source>The built-in synthesizer is not running - select &quot;%1&quot; as the MIDI output to hear previews.</source>
        <translation>內建合成器未執行 — 請選擇“%1”作為 MIDI 輸出以試聽。</translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitStore</name>
    <message>
        <source>The kit needs a name.</source>
        <translation>鼓組需要一個名稱。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be overwritten - save it under a different name.</source>
        <translation>“%1”是內建鼓組，無法覆蓋 — 請換一個名稱儲存。</translation>
    </message>
    <message>
        <source>The kit name cannot contain slashes.</source>
        <translation>鼓組名稱不能包含斜槓。</translation>
    </message>
    <message>
        <source>Group %1 must stay &quot;%2&quot; with program %3.</source>
        <translation>分組 %1 必須保持為“%2”，音色為 %3。</translation>
    </message>
    <message>
        <source>%1: source note %2 is outside the GM drum range %3-%4.</source>
        <translation>%1：源音符 %2 超出 GM 鼓範圍 %3-%4。</translation>
    </message>
    <message>
        <source>%1: target pitch %2 is outside the playable range %3-%4.</source>
        <translation>%1：目標音高 %2 超出可演奏範圍 %3-%4。</translation>
    </message>
    <message>
        <source>Source note %1 is mapped more than once - every drum can only go to one place.</source>
        <translation>源音符 %1 被對映了多次 — 每個鼓只能對映到一個位置。</translation>
    </message>
    <message>
        <source>The kit has no mappings at all.</source>
        <translation>該鼓組沒有任何對映。</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists - kit names only differing in upper/lower case would share the same storage. Use that exact name to overwrite it, or pick a different one.</source>
        <translation>已存在名為“%1”的鼓組 — 僅大小寫不同的鼓組名稱會共用同一儲存。請使用完全相同的名稱進行覆蓋，或選擇其他名稱。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be deleted.</source>
        <translation>“%1”是內建鼓組，無法刪除。</translation>
    </message>
    <message numerus="yes">
        <source>A kit must carry exactly the %n FFXIV percussion group(s).</source>
        <translation>
            <numerusform>鼓組必須恰好包含這 %n 個 FFXIV 打擊樂組。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivEqualizerDialog</name>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV 音色庫均衡器</translation>
    </message>
    <message>
        <source>Preset</source>
        <translation>預設</translation>
    </message>
    <message>
        <source>Active:</source>
        <translation>當前：</translation>
    </message>
    <message>
        <source>Save As...</source>
        <translation>另存為…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Reset to Built-in</source>
        <translation>重置為內建</translation>
    </message>
    <message>
        <source>Master:</source>
        <translation>主音量：</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>篩選：</translation>
    </message>
    <message>
        <source>Type to filter instruments...</source>
        <translation>輸入要篩選的樂器…</translation>
    </message>
    <message>
        <source>Mute</source>
        <translation>靜音</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>▶ Preview</source>
        <translation>▶ 試聽</translation>
    </message>
    <message>
        <source>Plays C-D-E-G with this instrument so you can audition the gain change live.</source>
        <translation>用該樂器演奏 C-D-E-G，以便實時試聽增益變化。</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>應用</translation>
    </message>
    <message>
        <source>Save Equalizer Preset</source>
        <translation>儲存均衡器預設</translation>
    </message>
    <message>
        <source>Preset name:</source>
        <translation>預設名稱：</translation>
    </message>
    <message>
        <source>Reserved Name</source>
        <translation>保留名稱</translation>
    </message>
    <message>
        <source>&apos;%1&apos; is reserved for the built-in preset.</source>
        <translation>“%1”為內建預設保留。</translation>
    </message>
    <message>
        <source>Preset Saved</source>
        <translation>預設已儲存</translation>
    </message>
    <message>
        <source>Preset &apos;%1&apos; has been saved.</source>
        <translation>預設“%1”已儲存。</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>儲存失敗</translation>
    </message>
    <message>
        <source>Could not save preset &apos;%1&apos;. Please try a different name.</source>
        <translation>無法儲存預設“%1”。請換一個名稱。</translation>
    </message>
    <message>
        <source>Delete Preset</source>
        <translation>刪除預設</translation>
    </message>
    <message>
        <source>Delete preset &apos;%1&apos;?</source>
        <translation>刪除預設“%1”？</translation>
    </message>
    <message>
        <source>Reset all instruments to the built-in FFXIV Default values?</source>
        <translation>將所有樂器重置為內建的 FFXIV 預設值？</translation>
    </message>
    <message>
        <source>FFXIV Default</source>
        <translation>FFXIV 預設</translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityDialog</name>
    <message>
        <source>Simultaneous notes (%1)</source>
        <translation>同時音符（%1）</translation>
    </message>
    <message>
        <source>Stacked duplicates (%1)</source>
        <translation>堆疊重複音符（%1）</translation>
    </message>
    <message>
        <source>Notes outside C3-C6 (%1)</source>
        <translation>超出 C3-C6 的音符（%1）</translation>
    </message>
    <message>
        <source>Voice limit (%1)</source>
        <translation>聲部上限（%1）</translation>
    </message>
    <message>
        <source>Note-rate hotspots (%1)</source>
        <translation>音符密度熱點（%1）</translation>
    </message>
    <message>
        <source>Channel spread - editor playback only (%1)</source>
        <translation>通道分散 — 僅影響編輯器播放（%1）</translation>
    </message>
    <message>
        <source>Track names (%1)</source>
        <translation>軌道名稱（%1）</translation>
    </message>
    <message>
        <source>Empty instrument tracks (%1)</source>
        <translation>空樂器軌道（%1）</translation>
    </message>
    <message>
        <source>Tempo map (%1)</source>
        <translation>速度對映（%1）</translation>
    </message>
    <message>
        <source>Events FFXIV ignores - editor playback only (%1)</source>
        <translation>FFXIV 忽略的事件 — 僅影響編輯器播放（%1）</translation>
    </message>
    <message>
        <source>Mid-song program changes - editor playback only (%1)</source>
        <translation>曲中音色切換 — 僅影響編輯器播放（%1）</translation>
    </message>
    <message>
        <source>FFXIV Playability Check</source>
        <translation>FFXIV 可演奏性檢查</translation>
    </message>
    <message>
        <source>Chords</source>
        <translation>和絃</translation>
    </message>
    <message>
        <source>Several different pitches starting on the same tick on one performer. In game a performer plays one note at a time, so these play as a fast arpeggio. Often intentional - switch this off to hide them and look for real defects.</source>
        <translation>同一演奏者的同一 tick 上起始多個不同音高。遊戲中演奏者一次只能演奏一個音，因此它們會作為快速琶音播放。這通常是刻意的 — 關閉此項可隱藏它們，專注於真正的缺陷。</translation>
    </message>
    <message>
        <source>Stacked notes</source>
        <translation>堆疊音符</translation>
    </message>
    <message>
        <source>The same pitch starting twice on the same tick on one performer. Almost always a MIDI defect (a doubled note) - the game plays it once and the duplicate is wasted.</source>
        <translation>同一演奏者的同一 tick 上同一音高起始兩次。幾乎總是 MIDI 缺陷（重複音符）— 遊戲只會演奏一次，重複的那個被浪費。</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>音域</translation>
    </message>
    <message>
        <source>Notes outside C3-C6</source>
        <translation>超出 C3-C6 的音符</translation>
    </message>
    <message>
        <source>Track names</source>
        <translation>軌道名稱</translation>
    </message>
    <message>
        <source>Names matching no FFXIV instrument (in game the track name selects the instrument)</source>
        <translation>不匹配任何 FFXIV 樂器的名稱（遊戲中軌道名稱決定樂器）</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Non-guitar tracks with notes spread over several channels - affects editor playback only</source>
        <translation>非吉他軌道的音符分散在多個通道 — 僅影響編輯器播放</translation>
    </message>
    <message>
        <source>Empty tracks</source>
        <translation>空軌道</translation>
    </message>
    <message>
        <source>Instrument-named tracks without any notes</source>
        <translation>以樂器命名但沒有任何音符的軌道</translation>
    </message>
    <message>
        <source>Tempo map</source>
        <translation>速度對映</translation>
    </message>
    <message>
        <source>Tempo maps dense enough to weigh the file down - a tempo ramp exported by a DAW can carry one event every few ticks, and both the editor and the game pay for every one of them.</source>
        <translation>速度對映過於密集，拖累檔案 — DAW 匯出的速度漸變可能每隔幾個 tick 就有一個事件，編輯器和遊戲都要為每一個付出代價。</translation>
    </message>
    <message>
        <source>Voice limit</source>
        <translation>聲部上限</translation>
    </message>
    <message>
        <source>Raw voice peak vs the 16-voice ceiling and notes/sec hotspots</source>
        <translation>原始聲部峰值與 16 聲部上限的對比，以及每秒音符密度熱點</translation>
    </message>
    <message>
        <source>Editor-only events</source>
        <translation>僅編輯器事件</translation>
    </message>
    <message>
        <source>Controllers, pitch bend, aftertouch and SysEx - FFXIV ignores them, the editor plays them (a GM/GS/XG reset turns every channel into a piano) - and program changes in the middle of the song on non-guitar channels. Affects editor playback only.</source>
        <translation>控制器、彎音、觸後和 SysEx — FFXIV 會忽略它們，編輯器會演奏它們（GM/GS/XG 重置會把所有通道變成鋼琴）— 以及非吉他通道在曲中的音色切換。僅影響編輯器播放。</translation>
    </message>
    <message>
        <source>Run checks</source>
        <translation>執行檢查</translation>
    </message>
    <message>
        <source>Click a finding to select its notes; Ctrl/Shift for several; click a group to take all of it. Right-click for actions.</source>
        <translation>單擊一條結果可選擇其音符；按住 Ctrl/Shift 可選擇多條；單擊分組可全選。右鍵可執行操作。</translation>
    </message>
    <message>
        <source>Click an issue to select its notes and move the cursor there; double-click to jump to the spot with only the affected track shown (the previous visibility returns when this window closes). The buttons below offer the matching repair for what was found. Selecting findings - Ctrl/Shift for several, or a whole group row - limits the delete button and the right-click menu to exactly those.</source>
        <translation>單擊一個問題可選擇其音符並將游標移到那裡；雙擊可跳轉到該位置，並只顯示受影響的軌道（關閉此視窗後恢復之前的可見性）。下方按鈕會針對發現的問題提供相應的修復。選擇結果 — 按住 Ctrl/Shift 選擇多條，或選擇整組 — 會將刪除按鈕和右鍵選單限定為這些結果。</translation>
    </message>
    <message>
        <source>Select all offending notes</source>
        <translation>選擇所有問題音符</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>刪除衝突音符</translation>
    </message>
    <message>
        <source>Channel Fixer</source>
        <translation>通道修復器</translation>
    </message>
    <message>
        <source>Runs Fix X|V Channels: re-syncs the channels and programs of the tracks it recognises as FFXIV instruments. A rejected track name is not renamed for you - rename the track to an FFXIV instrument name instead.</source>
        <translation>執行“修復 X|V 通道”：重新同步被識別為 FFXIV 樂器的軌道的通道和音色。被拒絕的軌道名稱不會自動改名 — 請將軌道重新命名為 FFXIV 樂器名稱。</translation>
    </message>
    <message>
        <source>Auto-Fit...</source>
        <translation>自動適配…</translation>
    </message>
    <message>
        <source>Opens Auto-Fit Voice Load to thin the overloaded passages</source>
        <translation>開啟自動適配聲部負載以稀釋過載段落</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精簡速度對映…</translation>
    </message>
    <message>
        <source>Reduces the tempo map to the events that carry the timing, leaving the music where it is</source>
        <translation>將速度對映精簡為承載時值的事件，音樂位置保持不變</translation>
    </message>
    <message>
        <source>Analyze with MidiPilot</source>
        <translation>用 MidiPilot 分析</translation>
    </message>
    <message>
        <source>Sends the findings to MidiPilot and shows its assessment here</source>
        <translation>將檢查結果傳送給 MidiPilot，並在此顯示其評估</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of every collision in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>一步復原刪除每處衝突的多餘音符：重複音符保留一份，同時和絃保留最高音</translation>
    </message>
    <message>
        <source>Delete selected (nothing to delete)</source>
        <translation>刪除所選（無可刪除項）</translation>
    </message>
    <message>
        <source>The selected findings are not collisions, so there are no surplus notes to remove</source>
        <translation>所選結果不是衝突，沒有多餘音符可移除</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of the selected findings only, in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>僅刪除所選結果的多餘音符，一步復原：重複音符保留一份，同時和絃保留最高音</translation>
    </message>
    <message>
        <source>Select these notes in editor</source>
        <translation>在編輯器中選擇這些音符</translation>
    </message>
    <message>
        <source>Delete surplus notes of selected (%1)</source>
        <translation>刪除所選的多餘音符（%1）</translation>
    </message>
    <message>
        <source>Expand all</source>
        <translation>全部展開</translation>
    </message>
    <message>
        <source>Collapse all</source>
        <translation>全部摺疊</translation>
    </message>
    <message>
        <source>Waiting for MidiPilot...</source>
        <translation>正在等待 MidiPilot…</translation>
    </message>
    <message>
        <source>*Asking MidiPilot...*</source>
        <translation>*正在詢問 MidiPilot…*</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;File is FFXIV-playable.&lt;/b&gt; %n note(s) on %1 checked with the selected checks - nothing found.</source>
        <translation>
            <numerusform>&lt;b&gt;此檔案可在 FFXIV 中演奏。&lt;/b&gt;已用所選檢查項檢查 %1 上的 %n 個音符 — 未發現問題。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>File is FFXIV-playable. %n note(s) on %1 checked</comment>
        <translation>
            <numerusform>%n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%n finding(s)&lt;/b&gt; in %1 on %2. A performer plays one note at a time: chords are rolled as a fast arpeggio, stacked notes waste the duplicate.</source>
        <translation>
            <numerusform>&lt;b&gt;%n 個問題&lt;/b&gt;，位於 %2 的 %1 中。演奏者一次只能演奏一個音符：和絃會被快速琶音滾奏，堆疊的音符會浪費重複音。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation>
            <numerusform>%n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete selected (%n note(s))</source>
        <translation>
            <numerusform>刪除選中項（%n 個音符）</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityValidator</name>
    <message>
        <source>one tempo, repeated over and over</source>
        <translation>單一速度，不斷重複</translation>
    </message>
    <message>
        <source>continuous ramp up</source>
        <translation>持續漸快</translation>
    </message>
    <message>
        <source>continuous ramp down</source>
        <translation>持續漸慢</translation>
    </message>
    <message>
        <source>dense automation</source>
        <translation>密集自動化</translation>
    </message>
    <message>
        <source>%1, %2 distinct tempos</source>
        <translation>%1，%2 個不同速度</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>Track name &apos;%1&apos; doesn&apos;t match any FFXIV instrument</source>
        <translation>軌道名稱“%1”不匹配任何 FFXIV 樂器</translation>
    </message>
    <message>
        <source>Track &apos;%1&apos; is named like an instrument but has no notes</source>
        <translation>軌道“%1”名稱像樂器，但沒有音符</translation>
    </message>
    <message>
        <source>Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3</source>
        <translation>音符 %1（%2）超出 C3-C6（MIDI 48-84），位於 tick %3</translation>
    </message>
    <message>
        <source>Duplicate %1 stacked on tick %2</source>
        <translation>重複的 %1 堆疊在 tick %2</translation>
    </message>
    <message>
        <source>%1 x%2 stacked on tick %3</source>
        <translation>%1 x%2 堆疊在 tick %3</translation>
    </message>
    <message>
        <source>%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels removes them</source>
        <translation>%1 — FFXIV 會忽略它們，編輯器會播放它們；“修復 X|V 通道”會移除它們</translation>
    </message>
    <message>
        <source>Program change to %1 (%2) at tick %3 on CH%4 - the editor plays it from here, in game the track name stays the instrument</source>
        <translation>在 CH%4 的 tick %3 處音色切換為 %1（%2）— 編輯器從此處開始按此演奏，而在遊戲中軌道名稱決定樂器</translation>
    </message>
    <message numerus="yes">
        <source>Track &apos;%1&apos; has notes on %n channel(s) - editor playback will use different sounds for them (in game the track name decides; run the channel fixer to tidy up)</source>
        <translation>
            <numerusform>軌道“%1”的音符分佈在 %n 個通道上 — 編輯器播放時會使用不同音色（遊戲中由軌道名稱決定；請執行通道修復以整理）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n simultaneous note(s) at tick %1 (%2)</source>
        <translation>
            <numerusform>在 tick %1 處有 %n 個同時發聲的音符（%2）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Tempo map: %1 event(s) (%2), about %3 per bar - every one of them costs time in the editor and in game; Thin Tempo Map reduces the map while keeping the timing</source>
        <translation>
            <numerusform>速度對映：%1 個事件（%2），每小節約 %3 個 — 每一個都會在編輯器和遊戲中消耗時間；「精簡速度對映」可在保持時值的同時縮減對映</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx (%1 - played from the start, every channel becomes a piano)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個 SysEx（%1 — 從開頭播放，每個通道都會變成鋼琴）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n GM/GS/XG reset(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個 GM/GS/XG 重置</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個 SysEx</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s) (%1)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個控制器（%1）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bank select(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個音色庫選擇</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個控制器</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n pitch bend(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個彎音事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n aftertouch event(s)</source>
        <comment>editor-only events of a track</comment>
        <translation>
            <numerusform>%n 個觸後事件</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivSoundFontHelper</name>
    <message>
        <source>Download FFXIV SoundFont</source>
        <translation>下載 FFXIV 音色庫</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode needs the FFXIV bard SoundFont (FF14-c3c6-fixed.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>FFXIV 音色庫模式需要 FFXIV 詩人音色庫（FF14-c3c6-fixed.sf2），目前尚未安裝。

現在開啟音色庫下載對話方塊嗎？</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色庫模式</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the FFXIV bard SoundFont can be used.</source>
        <translation>已將 MIDI 輸出切換為“%1”，以便使用 FFXIV 詩人音色庫。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot; so playback keeps working.</source>
        <translation>未載入任何音色庫。已將 MIDI 輸出切換為“%1”以保持播放正常。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded and the MIDI output could not be switched to &quot;%1&quot;. Playback will be silent until you pick another MIDI output or enable a SoundFont in the settings.</source>
        <translation>未載入任何音色庫，且無法將 MIDI 輸出切換為“%1”。在你選擇其他 MIDI 輸出或在設定中啟用音色庫之前，播放將保持靜音。</translation>
    </message>
</context>
<context>
    <name>FfxivToggleWidget</name>
    <message>
        <source>FFXIV SoundFont Mode: ON — click to disable</source>
        <translation>FFXIV 音色庫模式：開啟 — 點選禁用</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode: OFF — click to enable</source>
        <translation>FFXIV 音色庫模式：關閉 — 點選啟用</translation>
    </message>
</context>
<context>
    <name>FfxivVoiceGaugeWidget</name>
    <message>
        <source>FFXIV voices: 0 / %1</source>
        <translation>FFXIV 聲部：0 / %1</translation>
    </message>
    <message>
        <source>FFXIV voices: %1 / %2</source>
        <translation>FFXIV 聲部：%1 / %2</translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s) (overflow: %1)</source>
        <translation>
            <numerusform>全曲最大：%n 個聲部（溢位：%1）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Max in piece: %n voice(s) (overflow: %1)</comment>
        <translation>
            <numerusform>%n 個事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s)</source>
        <translation>
            <numerusform>全曲最大：%n 個聲部</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivVoiceLaneWidget</name>
    <message>
        <source>FFXIV Voice Limiter is disabled</source>
        <translation>FFXIV 聲部限制器已禁用</translation>
    </message>
    <message>
        <source>Auto-fit this overflow range...</source>
        <translation>自動適配此溢位範圍…</translation>
    </message>
    <message>
        <source>Auto-fit this hotspot range...</source>
        <translation>自動適配此熱點範圍…</translation>
    </message>
    <message>
        <source>Auto-fit whole file...</source>
        <translation>自動適配整個檔案…</translation>
    </message>
    <message>
        <source>max %1</source>
        <comment>voice-load lane: the top of the scale</comment>
        <translation>最大 %1</translation>
    </message>
</context>
<context>
    <name>FileLengthDialog</name>
    <message>
        <source>File duration (ms): </source>
        <translation>檔案時長（毫秒）： </translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>File duration</source>
        <translation>檔案時長</translation>
    </message>
    <message>
        <source>Change file duration</source>
        <translation>更改檔案時長</translation>
    </message>
</context>
<context>
    <name>FluidSynthEngine</name>
    <message>
        <source>Failed to create FluidSynth settings</source>
        <translation>無法建立 FluidSynth 設定</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth synthesizer</source>
        <translation>無法建立 FluidSynth 合成器</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth audio driver</source>
        <translation>無法建立 FluidSynth 音訊驅動</translation>
    </message>
</context>
<context>
    <name>GeneratedSplice</name>
    <message>
        <source>The variant could not be read.</source>
        <translation>無法讀取該變體。</translation>
    </message>
    <message>
        <source>The variant only added notes on instruments the prompt does not have.</source>
        <translation>該變體只在提示中沒有的樂器上新增了音符。</translation>
    </message>
    <message>
        <source>The variant contains no new notes.</source>
        <translation>該變體不含新音符。</translation>
    </message>
</context>
<context>
    <name>GeneratorAccount</name>
    <message>
        <source>profile &quot;%1&quot;, shared</source>
        <translation>設定「%1」，共享</translation>
    </message>
</context>
<context>
    <name>GeneratorService</name>
    <message>
        <source>The variant is not a readable MIDI file.</source>
        <translation>該變體不是可讀取的 MIDI 檔案。</translation>
    </message>
    <message>
        <source>this PC</source>
        <extracomment>where a model runs: on this computer; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>本機</translation>
    </message>
    <message>
        <source>the Orpheus server %1</source>
        <translation>Orpheus 伺服器 %1</translation>
    </message>
    <message>
        <source>the Orpheus Space</source>
        <extracomment>where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>Orpheus Space</translation>
    </message>
    <message>
        <source>the midi-composer server %1</source>
        <translation>midi-composer 伺服器 %1</translation>
    </message>
    <message>
        <source>the midi-composer Space</source>
        <translation>midi-composer Space</translation>
    </message>
    <message>
        <source>the default model of %1</source>
        <translation>%1 的預設模型</translation>
    </message>
    <message>
        <source>%1 on %2</source>
        <translation>%2 上的 %1</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>沒有開啟的文件。</translation>
    </message>
    <message>
        <source>No notes are selected.</source>
        <translation>未選中任何音符。</translation>
    </message>
    <message>
        <source>The prompt range needs 0 &lt;= startTick &lt; endTick.</source>
        <translation>提示範圍需要滿足 0 &lt;= startTick &lt; endTick。</translation>
    </message>
    <message>
        <source>Place the cursor (or give atTick) after the music to continue.</source>
        <translation>請把游標（或提供 atTick）放在音樂之後以續寫。</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches.</source>
        <translation>請選中需要新音高的音符。</translation>
    </message>
    <message>
        <source>The selection is too long for one run - select fewer bars.</source>
        <translation>選區對一次生成來說太長 — 請少選幾個小節。</translation>
    </message>
    <message>
        <source>A generation is already running (started by %1). Wait for it, or cancel it in the MidiCreator tab.</source>
        <translation>已有生成正在進行（由 %1 發起）。請等待，或在 MidiCreator 標籤頁中取消。</translation>
    </message>
    <message>
        <source>someone else</source>
        <extracomment>who started the running generation, when that is not known; inserted as %1 into &quot;A generation is already running (started by %1). ...&quot;</extracomment>
        <translation>其他人</translation>
    </message>
    <message>
        <source>The cancelled generation is still stopping - try again in a moment.</source>
        <translation>已取消的生成仍在停止中 — 請稍後再試。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.</source>
        <translation>「%1」屬於轉錄標籤頁（錄音轉 MIDI）— 它不能作曲。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - &quot;%1&quot; cannot run on this PC. Choose a Space model.</source>
        <translation>此版本不含 ONNX Runtime —「%1」無法在本機執行。請選擇 Space 模型。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed on this PC - &quot;Models...&quot; in the MidiCreator tab downloads it, or choose another model.</source>
        <translation>模型「%1」未安裝在本機 — MidiCreator 標籤頁中的「模型…」可下載它，或選擇其他模型。</translation>
    </message>
    <message>
        <source>There is no prompt to continue.</source>
        <translation>沒有可續寫的提示。</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator &gt; Models... downloads one).</source>
        <translation>重新音高使用本機 Orpheus 模型執行：請選擇它作為模型（MidiCreator &gt; 模型… 可下載一個）。</translation>
    </message>
    <message>
        <source>No notes to re-pitch.</source>
        <translation>沒有可重新音高的音符。</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot; - instruments are named as in General MIDI.</source>
        <translation>未知樂器「%1」— 樂器名稱與 General MIDI 一致。</translation>
    </message>
    <message>
        <source>At most 15 instruments (%1 were asked for, names and program numbers together).</source>
        <translation>最多 15 種樂器（請求了 %1 個，名稱和音色編號合計）。</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>Unknown jobId %1 (only the last %2 jobs of each caller are kept).</source>
        <translation>未知的 jobId %1（每個呼叫方僅保留最近 %2 個任務）。</translation>
    </message>
    <message>
        <source>Job %1 is still running.</source>
        <translation>任務 %1 仍在執行。</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself - open the variant as a new document to look at it.</source>
        <translation>任務 %1 屬於歌曲規劃或 MidiPilot 創作器，其變體已由它們自行放置 — 請將變體作為新文件開啟檢視。</translation>
    </message>
    <message>
        <source>Insert is for continue jobs - open a compose variant as a new document.</source>
        <translation>「插入」僅適用於續寫任務 — 請將作曲變體作為新文件開啟。</translation>
    </message>
    <message>
        <source>The source document of job %1 was closed - open the variant as a new document instead.</source>
        <translation>任務 %1 的源文件已關閉 — 請改為將變體作為新文件開啟。</translation>
    </message>
    <message>
        <source>Variant %1 of job %2 has no new pitches.</source>
        <translation>任務 %2 的變體 %1 沒有新音高。</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself.</source>
        <translation>任務 %1 屬於歌曲規劃或 MidiPilot 創作器，其變體已由它們自行放置。</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>主視窗不可用。</translation>
    </message>
    <message>
        <source>MidiCreator #%1 v%2</source>
        <translation>MidiCreator #%1 v%2</translation>
    </message>
    <message>
        <source>The MidiCreator is generating on this PC - wait for it or cancel it first.</source>
        <translation>MidiCreator 正在本機生成 — 請先等待或取消。</translation>
    </message>
    <message>
        <source>A song is being built on this PC - wait for it or stop it first.</source>
        <translation>正在本機構建歌曲 — 請先等待或停止。</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>已取消的轉錄仍在完成最後一步 — 請稍後再試。</translation>
    </message>
    <message>
        <source>A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.</source>
        <translation>正在本機轉錄 — 請等待，或在轉錄標籤頁中取消。</translation>
    </message>
    <message>
        <source>The MidiCreator features are not available during a live collaboration session - end the session first.</source>
        <translation>實時協作會話期間無法使用 MidiCreator 功能 — 請先結束會話。</translation>
    </message>
    <message numerus="yes">
        <source>Invalid track index %1 (the document has %n track(s)).</source>
        <translation>
            <numerusform>無效的軌道索引 %1（文件有 %n 條軌道）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Variant %1 does not exist (the job has %n variant(s)).</source>
        <translation>
            <numerusform>變體 %1 不存在（該任務有 %n 個變體）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MidiCreator: re-pitch v%1 (%n note(s))</source>
        <translation>
            <numerusform>MidiCreator：重新音高 v%1（%n 個音符）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1: MidiCreator re-pitch v%2 (%n note(s))</source>
        <translation>
            <numerusform>%1：MidiCreator 重新音高 v%2（%n 個音符）</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GlueTool</name>
    <message>
        <source>Glue notes</source>
        <translation>粘連音符</translation>
    </message>
</context>
<context>
    <name>GradioClient</name>
    <message>
        <source>The server&apos;s answer is larger than %1 MB.</source>
        <translation>伺服器的回答超過 %1 MB。</translation>
    </message>
    <message>
        <source>The Space is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Space 正在啟動（或其佇列已滿）— %1 秒後重試…</translation>
    </message>
    <message>
        <source>The server is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>伺服器正在啟動（或其佇列已滿）— %1 秒後重試…</translation>
    </message>
    <message>
        <source>No answer from the server for %1 s.</source>
        <translation>伺服器在 %1 秒內沒有響應。</translation>
    </message>
    <message>
        <source>The connection failed.</source>
        <translation>連線失敗。</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token)</source>
        <translation>HTTP %1 — 伺服器拒絕了 Hugging Face 令牌（設定 &gt; MIDI 模型 &gt; Hugging Face 賬戶：請檢查該設定的令牌）</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login</source>
        <translation>HTTP %1 — 伺服器拒絕未登入的訪問</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too)</source>
        <translation>HTTP 404 — 未找到（請檢查伺服器地址；被重新命名或刪除的 Space 也會這樣回答）</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again</source>
        <translation>HTTP 429 — 請求過多；請稍候再試</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly</source>
        <translation>HTTP %1 — 伺服器忙碌或正在啟動（休眠的 Space 喚醒約需一分鐘）；請稍後重試</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own</source>
        <translation>HTTP %1 — 伺服器自身發生了錯誤</translation>
    </message>
    <message>
        <source>The server did not answer with JSON.</source>
        <translation>伺服器未返回 JSON 格式的回答。</translation>
    </message>
    <message>
        <source>The server address %1 cannot be used: a server on another computer needs an https address (plain http works only for a server on this computer, for example http://127.0.0.1:7860).</source>
        <translation>伺服器地址 %1 不可用：另一臺電腦上的伺服器需要 https 地址（純 http 僅適用於本機的伺服器，例如 http://127.0.0.1:7860）。</translation>
    </message>
    <message>
        <source>The Space did not accept the request.</source>
        <translation>Space 未接受該請求。</translation>
    </message>
    <message>
        <source>The Space did not accept the request. %1</source>
        <translation>Space 未接受該請求。%1</translation>
    </message>
    <message>
        <source>The server sent more than %1 MB without completing a message.</source>
        <translation>伺服器在訊息完成前傳送了超過 %1 MB 的資料。</translation>
    </message>
    <message>
        <source>The connection to the Space timed out (no data for %1 s).</source>
        <translation>與 Space 的連線超時（%1 秒無資料）。</translation>
    </message>
    <message>
        <source>The Space closed the connection before the result arrived.</source>
        <translation>Space 在結果到達前關閉了連線。</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer. %1</source>
        <translation>伺服器指定的檔案地址未被獲取。生成的檔案僅透過 https 從伺服器本身獲取，或透過 http 從本機伺服器獲取。%1</translation>
    </message>
    <message>
        <source>The file is larger than %1 MB.</source>
        <translation>檔案超過 %1 MB。</translation>
    </message>
    <message>
        <source>Unexpected upload answer.</source>
        <translation>意外的上傳回答。</translation>
    </message>
    <message>
        <source>Unexpected upload answer. %1</source>
        <translation>意外的上傳回答。%1</translation>
    </message>
    <message>
        <source>The Space reported an error without a message (a wrong input or an exhausted GPU quota are the usual causes).</source>
        <translation>Space 報告了錯誤但未說明原因（通常原因是輸入錯誤或 GPU 配額耗盡）。</translation>
    </message>
    <message>
        <source>The Space reported an error. %1</source>
        <translation>Space 報告了錯誤。%1</translation>
    </message>
    <message>
        <source>The Space closed the stream before the result arrived.</source>
        <translation>Space 在結果到達前關閉了資料流。</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error.</source>
        <translation>Space 報告了意外錯誤。</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error. %1</source>
        <translation>Space 報告了意外錯誤。%1</translation>
    </message>
    <message>
        <source>The Space stopped (restart or sleep). Try again in a minute.</source>
        <translation>Space 已停止（重啟或休眠）。請在一分鐘後重試。</translation>
    </message>
    <message>
        <source>Server text: &quot;%1&quot;</source>
        <translation>伺服器原文：「%1」</translation>
    </message>
    <message>
        <source>The connection failed. %1</source>
        <translation>連線失敗。%1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token). %2</source>
        <translation>HTTP %1 — 伺服器拒絕了這個 Hugging Face 令牌（設定 &gt; MIDI 模型 &gt; Hugging Face 賬戶：請檢查設定中的令牌）。%2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login. %2</source>
        <translation>HTTP %1 — 伺服器拒絕未登入的訪問。%2</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too). %1</source>
        <translation>HTTP 404 — 未找到（請檢查伺服器地址；被重新命名或刪除的 Space 也會這樣回應）。%1</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again. %1</source>
        <translation>HTTP 429 — 請求過多；請稍等片刻再試。%1</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly. %2</source>
        <translation>HTTP %1 — 伺服器繁忙或正在啟動（休眠的 Space 喚醒約需一分鐘）；請稍後重試。%2</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own. %2</source>
        <translation>HTTP %1 — 伺服器自身出錯。%2</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer.</source>
        <translation>伺服器給出了一個不予獲取的檔案地址。生成的檔案只會透過 https 從伺服器本身獲取，或透過 http 從本機上的伺服器獲取。</translation>
    </message>
</context>
<context>
    <name>InstrumentChooser</name>
    <message>
        <source>Instrument: </source>
        <translation>樂器： </translation>
    </message>
    <message>
        <source>&lt;b&gt;Warning:&lt;/b&gt; this will edit the event at tick 0 of the file.&lt;br&gt;If there is a Program Change Event after this tick,&lt;br&gt;the instrument selected there will be audible!&lt;br&gt;If you want all other Program Change Events to be&lt;br&gt;removed, select the box below.</source>
        <translation>&lt;b&gt;警告：&lt;/b&gt;這將編輯檔案中 tick 0 處的事件。&lt;br&gt;如果此 tick 之後還有音色切換事件，&lt;br&gt;在那裡選擇的樂器將會發聲！&lt;br&gt;如果你希望移除其他所有音色切換事件，&lt;br&gt;請勾選下方選項。</translation>
    </message>
    <message>
        <source>Remove other Program Change Events</source>
        <translation>移除其他音色切換事件</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Edited instrument for channel</source>
        <translation>已編輯通道的樂器</translation>
    </message>
    <message>
        <source>Choose Instrument for Channel %1</source>
        <translation>為通道 %1 選擇樂器</translation>
    </message>
</context>
<context>
    <name>InstrumentSettingsWidget</name>
    <message>
        <source>Instruments</source>
        <translation>樂器</translation>
    </message>
    <message>
        <source>Load an instrument definition file (.ins) to map MIDI program numbers to instrument names. You can also edit names in the table below.</source>
        <translation>載入樂器定義檔案（.ins）以將 MIDI 音色編號對映到樂器名稱。你也可以在下表中編輯名稱。</translation>
    </message>
    <message>
        <source>Definition file:</source>
        <translation>定義檔案：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>瀏覽…</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>清除設定</translation>
    </message>
    <message>
        <source>Reset to default (no instrument definitions)</source>
        <translation>重置為預設（不使用樂器定義）</translation>
    </message>
    <message>
        <source>Instrument:</source>
        <translation>樂器：</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>音色</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名稱</translation>
    </message>
    <message>
        <source>Open Instrument Definition</source>
        <translation>開啟樂器定義</translation>
    </message>
    <message>
        <source>Instrument Definitions (*.ins);;All Files (*)</source>
        <translation>樂器定義 (*.ins);;所有檔案 (*)</translation>
    </message>
</context>
<context>
    <name>KeySignatureEvent</name>
    <message>
        <source>C major</source>
        <extracomment>a key: the root, then major or minor (a lower-case root is a minor key)</extracomment>
        <translation>C大調</translation>
    </message>
    <message>
        <source>G major</source>
        <translation>G大調</translation>
    </message>
    <message>
        <source>D major</source>
        <translation>D大調</translation>
    </message>
    <message>
        <source>A major</source>
        <translation>A大調</translation>
    </message>
    <message>
        <source>E major</source>
        <translation>E大調</translation>
    </message>
    <message>
        <source>B major</source>
        <translation>B大調</translation>
    </message>
    <message>
        <source>F sharp major</source>
        <translation>升F大調</translation>
    </message>
    <message>
        <source>F major</source>
        <translation>F大調</translation>
    </message>
    <message>
        <source>B flat major</source>
        <translation>降B大調</translation>
    </message>
    <message>
        <source>E flat major</source>
        <translation>降E大調</translation>
    </message>
    <message>
        <source>A flat major</source>
        <translation>降A大調</translation>
    </message>
    <message>
        <source>D flat major</source>
        <translation>降D大調</translation>
    </message>
    <message>
        <source>G flat major</source>
        <translation>降G大調</translation>
    </message>
    <message>
        <source>C sharp major</source>
        <translation>升C大調</translation>
    </message>
    <message>
        <source>C flat major</source>
        <translation>降C大調</translation>
    </message>
    <message>
        <source>a minor</source>
        <translation>a小調</translation>
    </message>
    <message>
        <source>e minor</source>
        <translation>e小調</translation>
    </message>
    <message>
        <source>b minor</source>
        <translation>b小調</translation>
    </message>
    <message>
        <source>f sharp minor</source>
        <translation>升f小調</translation>
    </message>
    <message>
        <source>c sharp minor</source>
        <translation>升c小調</translation>
    </message>
    <message>
        <source>g sharp minor</source>
        <translation>升g小調</translation>
    </message>
    <message>
        <source>d sharp minor</source>
        <translation>升d小調</translation>
    </message>
    <message>
        <source>d minor</source>
        <translation>d小調</translation>
    </message>
    <message>
        <source>g minor</source>
        <translation>g小調</translation>
    </message>
    <message>
        <source>c minor</source>
        <translation>c小調</translation>
    </message>
    <message>
        <source>f minor</source>
        <translation>f小調</translation>
    </message>
    <message>
        <source>b flat minor</source>
        <translation>降b小調</translation>
    </message>
    <message>
        <source>e flat minor</source>
        <translation>降e小調</translation>
    </message>
    <message>
        <source>a sharp minor</source>
        <translation>升a小調</translation>
    </message>
    <message>
        <source>a flat minor</source>
        <translation>降a小調</translation>
    </message>
</context>
<context>
    <name>KeybindsSettingsWidget</name>
    <message>
        <source>Customize keyboard shortcuts for actions.</source>
        <translation>自定義操作的鍵盤快捷鍵。</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>操作</translation>
    </message>
    <message>
        <source>Shortcut</source>
        <translation>快捷鍵</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>Restore All Defaults</source>
        <translation>恢復所有預設值</translation>
    </message>
    <message>
        <source>Duplicate shortcut</source>
        <translation>快捷鍵重複</translation>
    </message>
    <message>
        <source>Shortcut &apos;%1&apos; assigned to: %2</source>
        <translation>快捷鍵“%1”已分配給：%2</translation>
    </message>
    <message>
        <source>Duplicate Shortcuts</source>
        <translation>快捷鍵重複</translation>
    </message>
    <message>
        <source>The following shortcuts are assigned to multiple actions:

%1

Please resolve these conflicts before saving.</source>
        <translation>以下快捷鍵被分配給了多個操作：

%1

請在儲存前解決這些衝突。</translation>
    </message>
    <message>
        <source>Keybinds</source>
        <translation>快捷鍵</translation>
    </message>
</context>
<context>
    <name>KnobWidget</name>
    <message>
        <source>Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.</source>
        <translation>上下拖動（Shift：更精細），或使用滾輪。雙擊：預設值。回車：輸入數值。</translation>
    </message>
</context>
<context>
    <name>LanLiveJoinDialog</name>
    <message>
        <source>Join LAN Live Session</source>
        <translation>加入區域網實時會話</translation>
    </message>
    <message>
        <source>Enter the 4-character pairing code your host shared with you. Both peers must be on the same local network.</source>
        <translation>輸入主持人分享給你的 4 位配對程式碼。雙方必須處於同一區域網。</translation>
    </message>
    <message>
        <source>Pairing code:</source>
        <translation>配對程式碼：</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>連線</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>程式碼必須恰好為 4 個字元。</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>正在區域網中搜尋程式碼 %1…</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ 已連線到 %1。</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message>
        <source>⚠ No host with code %1 found in 30 seconds. Make sure both peers are on the same network and the host has clicked Start.</source>
        <translation>⚠ 30 秒內未找到程式碼為 %1 的主持人。請確認雙方在同一網路，且主持人已點選“開始”。</translation>
    </message>
</context>
<context>
    <name>LanLiveSession</name>
    <message>
        <source>LAN session ended — file was closed.</source>
        <translation>區域網會話已結束 — 檔案已關閉。</translation>
    </message>
    <message>
        <source>Could not open a TCP port for the LAN session.</source>
        <translation>無法為區域網會話開啟 TCP 埠。</translation>
    </message>
    <message>
        <source>Could not bind multicast announce socket. Other peers in your LAN won&apos;t auto-discover this session.</source>
        <translation>無法繫結組播通告套接字。區域網內的其他協作者將無法自動發現此會話。</translation>
    </message>
    <message>
        <source>Hosting LAN session — code %1, port %2.</source>
        <translation>正在主持區域網會話 — 程式碼 %1，埠 %2。</translation>
    </message>
    <message>
        <source>A pairing code is required.</source>
        <translation>需要配對碼。</translation>
    </message>
    <message>
        <source>Could not bind to the multicast group. Try the manual-IP fallback if your network blocks UDP multicast.</source>
        <translation>無法繫結組播組。如果網路遮蔽了 UDP 組播，請嘗試手動 IP 方式。</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>正在區域網中搜尋程式碼 %1…</translation>
    </message>
    <message>
        <source>Sharing code %1 — waiting for peer(s)…</source>
        <translation>正在共享程式碼 %1 — 等待協作者…</translation>
    </message>
    <message>
        <source>Peer joining — establishing connection…</source>
        <translation>協作者正在加入 — 正在建立連線…</translation>
    </message>
    <message>
        <source>WAN session failed (%1): %2</source>
        <translation>網際網路會話失敗（%1）：%2</translation>
    </message>
    <message>
        <source>Reconnecting (attempt %1 of %2)…</source>
        <translation>正在重連（第 %1 次，共 %2 次）…</translation>
    </message>
    <message>
        <source>WAN connection failed: %1</source>
        <translation>網際網路連線失敗：%1</translation>
    </message>
    <message>
        <source>Starting WAN session — contacting rendezvous…</source>
        <translation>正在啟動網際網路會話 — 聯絡會合服務…</translation>
    </message>
    <message>
        <source>A rendezvous code is required.</source>
        <translation>需要會合碼。</translation>
    </message>
    <message>
        <source>Code verified — gathering candidates…</source>
        <translation>程式碼已驗證 — 正在收集候選地址…</translation>
    </message>
    <message>
        <source>Host answered — establishing connection…</source>
        <translation>主持人已響應 — 正在建立連線…</translation>
    </message>
    <message>
        <source>Rendezvous (%1): %2</source>
        <translation>會合（%1）：%2</translation>
    </message>
    <message>
        <source>Transport: %1</source>
        <translation>傳輸：%1</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>正在查詢程式碼 %1…</translation>
    </message>
    <message>
        <source>LAN session ended.</source>
        <translation>區域網會話已結束。</translation>
    </message>
    <message>
        <source>Host-takeover is a host-only privilege.</source>
        <translation>收回編輯權是主持人專屬許可權。</translation>
    </message>
    <message>
        <source>Only the current presenter can transfer the hat.</source>
        <translation>只有當前演示者才能轉交編輯權。</translation>
    </message>
    <message>
        <source>%1 has disconnected — the hat stays with you.</source>
        <translation>%1 已斷開連線 — 編輯權仍在你手中。</translation>
    </message>
    <message>
        <source>the target peer</source>
        <translation>目標協作者</translation>
    </message>
    <message>
        <source>message too large</source>
        <translation>訊息過大</translation>
    </message>
    <message>
        <source>rate limit</source>
        <translation>觸發頻率限制</translation>
    </message>
    <message>
        <source>Session is now in Show mode. You are the presenter.</source>
        <translation>會話已切換到演示模式。你是演示者。</translation>
    </message>
    <message>
        <source>Session is now in Edit mode. All peers can edit again.</source>
        <translation>會話已切換到編輯模式。所有協作者都可以編輯了。</translation>
    </message>
    <message>
        <source>Host switched the session to Show mode.</source>
        <translation>主持人已將會話切換到演示模式。</translation>
    </message>
    <message>
        <source>Host switched the session back to Edit mode.</source>
        <translation>主持人已將會話切回編輯模式。</translation>
    </message>
    <message>
        <source>Live sync paused — last edit was too large to send. Save and split the change, or leave the session and rejoin.</source>
        <translation>實時同步已暫停 — 上次編輯過大，無法傳送。請儲存並拆分改動，或離開會話後重新加入。</translation>
    </message>
    <message>
        <source>Connecting to %1 (%2:%3)…</source>
        <translation>正在連線 %1（%2:%3）…</translation>
    </message>
    <message>
        <source>Joined LAN session hosted by %1.</source>
        <translation>已加入由 %1 主持的區域網會話。</translation>
    </message>
    <message>
        <source>Disconnected from host. LAN session ended.</source>
        <translation>與主持人斷開連線。區域網會話已結束。</translation>
    </message>
    <message>
        <source>Peer connected — %1 total.</source>
        <translation>協作者已連線 — 共 %1 位。</translation>
    </message>
    <message>
        <source>Peer disconnected — %1 remaining.</source>
        <translation>協作者已斷開 — 剩餘 %1 位。</translation>
    </message>
    <message>
        <source>Peer %1 reconnected at the same commit — no merge needed.</source>
        <translation>協作者 %1 在同一提交上重新連線 — 無需合併。</translation>
    </message>
    <message>
        <source>Host file is too large for the LAN transport (over 24 MB). Save a slimmer .mid before sharing.</source>
        <translation>主持人檔案超出區域網傳輸上限（超過 24 MB）。請先儲存為更精簡的 .mid 再共享。</translation>
    </message>
    <message>
        <source>Host hasn&apos;t saved this file yet. Tell the host to save the .mid before joining.</source>
        <translation>主持人尚未儲存此檔案。請讓主持人先儲存 .mid 再加入。</translation>
    </message>
    <message>
        <source>Joined LAN session — synced from %1</source>
        <translation>已加入區域網會話 — 已從 %1 同步</translation>
    </message>
    <message>
        <source>Sync: extend file length</source>
        <translation>同步：延長檔案長度</translation>
    </message>
    <message>
        <source>Sync: shrink file length</source>
        <translation>同步：縮短檔案長度</translation>
    </message>
    <message>
        <source>Host rejected the connection.</source>
        <translation>主持人拒絕了連線。</translation>
    </message>
    <message>
        <source>Couldn&apos;t build a merge bundle from your history.</source>
        <translation>無法根據你的歷史構建合併 bundle。</translation>
    </message>
    <message>
        <source>Merge was not applied - the peer is no longer connected.</source>
        <translation>未應用合併 — 協作者已斷開連線。</translation>
    </message>
    <message>
        <source>Merge was not applied - the session has ended.</source>
        <translation>未應用合併 — 會話已結束。</translation>
    </message>
    <message>
        <source>Merge from %1 was not applied - the session has ended.</source>
        <translation>未應用來自 %1 的合併 — 會話已結束。</translation>
    </message>
    <message>
        <source>Host doesn&apos;t want to merge your changes right now.</source>
        <translation>主持人不希望現在合併你的更改。</translation>
    </message>
    <message>
        <source>host</source>
        <translation>主機</translation>
    </message>
    <message>
        <source>(anonymous)</source>
        <translation>（匿名）</translation>
    </message>
    <message numerus="yes">
        <source>Peer %1 reconnected, fast-forwarded by %n commit(s).</source>
        <translation>
            <numerusform>對端 %1 已重新連線，已快進 %n 個提交。</numerusform>
        </translation>
    </message>
    <message>
        <source>Peer %1 has unmerged commits — awaiting their bundle…</source>
        <translation>對端 %1 有未合併的提交 — 正在等待其捆綁包…</translation>
    </message>
    <message numerus="yes">
        <source>Live edits paused for review: %n hunk(s) waiting from %1.</source>
        <translation>
            <numerusform>實時編輯已暫停以供審閱：有 %n 個差異塊等待處理，來自 %1。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Live sync from %1: %n hunk(s) applied, %2 skipped.</source>
        <translation>
            <numerusform>來自 %1 的實時同步：已應用 %n 個差異塊，跳過 %2 個。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Warning: host&apos;s file has more tracks (%1) than yours (%2). %n event(s) will be skipped — open the same .mid on both PCs.</source>
        <translation>
            <numerusform>警告：主機的檔案軌道數（%1）比你的（%2）多。將跳過 %n 個事件 — 請在兩臺電腦上開啟同一個 .mid 檔案。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 accepted %n change(s).</source>
        <translation>
            <numerusform>✓ %1 已接受 %n 項更改。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ %1 拒絕了全部 %n 項更改 — 請檢視日誌。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 accepted %2 of %n change(s) — %3 skipped.</source>
        <translation>
            <numerusform>⚠ %1 接受了 %n 項更改中的 %2 項 — 跳過 %3 項。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Collaboration history synced from host (%n entry(ies)).</source>
        <translation>
            <numerusform>已從主機同步協作歷史（%n 條記錄）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Host has %n collaboration entry(ies) but Collaboration is disabled in your Settings — entries not adopted.</source>
        <translation>
            <numerusform>主機有 %n 條協作記錄，但你的設定中已禁用協作 — 未採用這些記錄。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Could not adopt host&apos;s %n collaboration entry(ies) — see midieditor_ai.log for details.</source>
        <translation>
            <numerusform>無法採用主機的 %n 條協作記錄 — 詳情請檢視 midieditor_ai.log。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Welcome back — fast-forwarded %n change(s) from %1.</source>
        <translation>
            <numerusform>歡迎回來 — 已快進 %n 項更改，來自 %1。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ The peer accepted %n change(s).</source>
        <translation>
            <numerusform>✓ 對端已接受 %n 項更改。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer rejected all %n change(s) — see log.</source>
        <translation>
            <numerusform>⚠ 對端拒絕了全部 %n 項更改 — 請檢視日誌。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer accepted %1 of %n change(s) — %2 skipped.</source>
        <translation>
            <numerusform>⚠ 對端接受了 %n 項更改中的 %1 項 — 跳過 %2 項。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LanLiveStartDialog</name>
    <message>
        <source>LAN Live Session</source>
        <translation>區域網實時會話</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a LAN Live Session.&lt;/b&gt;&lt;br&gt;Share the code with peers on the same network. Their edits will flow into your file every second, and yours into theirs.</source>
        <translation>&lt;b&gt;你正在主持一個區域網實時會話。&lt;/b&gt;&lt;br&gt;把程式碼分享給同一網路中的協作者。他們的編輯會每秒流入你的檔案，你的編輯也會流入他們的檔案。</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>複製程式碼</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>僅將 4 位程式碼複製到剪貼簿。</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>複製邀請</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>複製一段友好的邀請文字，可貼上到 Discord / 聊天 / 郵件中。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peers&lt;/b&gt;</source>
        <translation>&lt;b&gt;已連線的協作者&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>結束會話</translation>
    </message>
    <message>
        <source>(waiting for someone to join…)</source>
        <translation>（等待有人加入…）</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ 程式碼 %1 已複製到剪貼簿。</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI LAN live session.

In MidiEditor: Collab → Join LAN Live Session…
Code: %1

(Both PCs must be on the same local network.)</source>
        <translation>加入我的 MidiEditor AI 區域網實時會話。

在 MidiEditor 中：協作 → 加入區域網實時會話…
程式碼：%1

（兩臺電腦必須在同一區域網內。）</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ 邀請已複製 — 可貼上到 Discord、聊天或郵件中。</translation>
    </message>
</context>
<context>
    <name>LanguagesDialog</name>
    <message>
        <source>Languages</source>
        <translation>語言</translation>
    </message>
    <message>
        <source>English is built in. Other languages are downloaded here when you want them. A downloaded language is chosen in the Language list and is used after a restart of the editor.</source>
        <translation>英文已內建。其他語言可在需要時從此處下載。下載的語言會在「語言」列表中選擇，並在編輯器重啟後生效。</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>介面語言</translation>
    </message>
    <message>
        <source>Texts</source>
        <translation>文字</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>狀態</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下載</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>開啟資料夾</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>已取消</translation>
    </message>
    <message>
        <source>This is a development build (version %1): languages are offered for released versions only. Languages put into the languages folder by hand are listed below.</source>
        <translation>這是開發版本（版本 %1）：僅已釋出版本提供語言下載。手動放入 languages 資料夾的語言列於下方。</translation>
    </message>
    <message>
        <source>Asking which languages version %1 offers...</source>
        <translation>正在查詢版本 %1 提供哪些語言…</translation>
    </message>
    <message>
        <source>the list is larger than allowed</source>
        <translation>列表超出允許的大小</translation>
    </message>
    <message>
        <source>the server sent the request on to a place that is not allowed</source>
        <translation>伺服器將請求轉發到了不允許的位置</translation>
    </message>
    <message>
        <source>No languages are offered for version %1 - a version that is not released, or a release without languages. Languages put into the languages folder by hand are listed below.</source>
        <translation>版本 %1 未提供任何語言 — 可能是尚未釋出的版本，或該釋出不含語言。手動放入 languages 資料夾的語言列於下方。</translation>
    </message>
    <message>
        <source>the server answered %1</source>
        <translation>伺服器返回了 %1</translation>
    </message>
    <message>
        <source>Version %1 offers no other language yet.</source>
        <translation>版本 %1 暫未提供其他語言。</translation>
    </message>
    <message>
        <source>Languages offered for version %1:</source>
        <translation>版本 %1 提供的語言：</translation>
    </message>
    <message>
        <source>the list of languages is not valid (%1)</source>
        <translation>語言列表無效（%1）</translation>
    </message>
    <message>
        <source>The list of languages could not be loaded: %1. Languages that are installed are listed below.</source>
        <translation>無法載入語言列表：%1。已安裝的語言列於下方。</translation>
    </message>
    <message>
        <source>%L1 of %L2 texts</source>
        <translation>%L2 條文字中的 %L1 條</translation>
    </message>
    <message>
        <source>available</source>
        <translation>可用</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>已安裝</translation>
    </message>
    <message>
        <source>update available</source>
        <translation>有可用更新</translation>
    </message>
    <message>
        <source>installed by hand</source>
        <translation>手動安裝</translation>
    </message>
    <message>
        <source>%1, in use</source>
        <translation>%1，正在使用</translation>
    </message>
    <message>
        <source>Update</source>
        <translation>更新</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下載 %1…</translation>
    </message>
    <message>
        <source>the languages folder %1 cannot be created</source>
        <translation>無法建立 languages 資料夾 %1</translation>
    </message>
    <message>
        <source>%1 cannot be replaced</source>
        <translation>無法替換 %1</translation>
    </message>
    <message>
        <source>%1 cannot be written</source>
        <translation>無法寫入 %1</translation>
    </message>
    <message>
        <source>not an allowed file name: %1</source>
        <translation>不允許的檔名：%1</translation>
    </message>
    <message>
        <source>%1 cannot be written: %2</source>
        <translation>無法寫入 %1：%2</translation>
    </message>
    <message>
        <source>%1 is larger than the list says</source>
        <translation>%1 比列表所標明的大</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>無法寫入磁碟</translation>
    </message>
    <message>
        <source>%1 is not the expected file (%2)</source>
        <translation>%1 不是預期的檔案（%2）</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 已安裝。</translation>
    </message>
    <message>
        <source>%1 was not installed: %2</source>
        <translation>%1 未安裝：%2</translation>
    </message>
    <message>
        <source>Remove language</source>
        <translation>移除語言</translation>
    </message>
    <message>
        <source>Remove %1 from the languages folder?</source>
        <translation>要從 languages 資料夾中移除 %1 嗎？</translation>
    </message>
    <message>
        <source>%1 was removed.</source>
        <translation>%1 已移除。</translation>
    </message>
    <message>
        <source>%1 could not be removed completely: %2</source>
        <translation>%1 未能完全移除：%2</translation>
    </message>
    <message>
        <source>The languages folder %1 cannot be created.</source>
        <translation>無法建立 languages 資料夾 %1。</translation>
    </message>
</context>
<context>
    <name>LayoutSettingsWidget</name>
    <message>
        <source>%1 (Essential)</source>
        <extracomment>%1 = the name of a toolbar action that cannot be removed</extracomment>
        <translation>%1（基礎）</translation>
    </message>
    <message>
        <source>Customize Toolbar</source>
        <translation>自定義工具欄</translation>
    </message>
    <message>
        <source>Enable Customize Toolbar</source>
        <translation>啟用自定義工具欄</translation>
    </message>
    <message>
        <source>Enable this to customize individual actions and their order. When disabled, uses ideal default layouts.</source>
        <translation>啟用後可自定義各操作及其順序。禁用時使用理想的預設佈局。</translation>
    </message>
    <message>
        <source>Toolbar Layout</source>
        <translation>工具欄佈局</translation>
    </message>
    <message>
        <source>Single row (compact)</source>
        <translation>單行（緊湊）</translation>
    </message>
    <message>
        <source>Double row (larger icons with text)</source>
        <translation>雙行（較大圖示帶文字）</translation>
    </message>
    <message>
        <source>Toolbar Icon Size:</source>
        <translation>工具欄圖示大小：</translation>
    </message>
    <message>
        <source>Toolbar Actions (drag to reorder):</source>
        <translation>工具欄操作（可拖動排序）：</translation>
    </message>
    <message>
        <source>Row 1:</source>
        <translation>第一行：</translation>
    </message>
    <message>
        <source>Row 2:</source>
        <translation>第二行：</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>恢復預設</translation>
    </message>
    <message>
        <source>Standard Tool</source>
        <translation>標準工具</translation>
    </message>
    <message>
        <source>Select Left</source>
        <translation>向左選擇</translation>
    </message>
    <message>
        <source>Select Right</source>
        <translation>向右選擇</translation>
    </message>
    <message>
        <source>Select Single</source>
        <translation>單選</translation>
    </message>
    <message>
        <source>Select Box</source>
        <translation>框選</translation>
    </message>
    <message>
        <source>--- Separator ---</source>
        <translation>--- 分隔符 ---</translation>
    </message>
    <message>
        <source>New Note</source>
        <translation>新建音符</translation>
    </message>
    <message>
        <source>Remove Notes</source>
        <translation>刪除音符</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>複製</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>貼上</translation>
    </message>
    <message>
        <source>Glue Notes (Same Channel)</source>
        <translation>連線音符（同一通道）</translation>
    </message>
    <message>
        <source>Glue Notes (All Channels)</source>
        <translation>連線音符（所有通道）</translation>
    </message>
    <message>
        <source>Scissors</source>
        <translation>剪刀</translation>
    </message>
    <message>
        <source>Delete Overlaps</source>
        <translation>刪除重疊音符</translation>
    </message>
    <message>
        <source>Back to Begin</source>
        <translation>回到開頭</translation>
    </message>
    <message>
        <source>Back Marker</source>
        <translation>回到標記</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>後退</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>暫停</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>錄製</translation>
    </message>
    <message>
        <source>Forward</source>
        <translation>前進</translation>
    </message>
    <message>
        <source>Forward Marker</source>
        <translation>前進到標記</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>節拍器</translation>
    </message>
    <message>
        <source>Align Left</source>
        <translation>左對齊</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>均衡</translation>
    </message>
    <message>
        <source>Align Right</source>
        <translation>右對齊</translation>
    </message>
    <message>
        <source>Zoom Horizontal In</source>
        <translation>水平放大</translation>
    </message>
    <message>
        <source>Zoom Horizontal Out</source>
        <translation>水平縮小</translation>
    </message>
    <message>
        <source>Zoom Vertical In</source>
        <translation>垂直放大</translation>
    </message>
    <message>
        <source>Zoom Vertical Out</source>
        <translation>垂直縮小</translation>
    </message>
    <message>
        <source>Lock Screen</source>
        <translation>鎖定螢幕</translation>
    </message>
    <message>
        <source>Quantize</source>
        <translation>量化</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>吸附</translation>
    </message>
    <message>
        <source>MIDI Thru</source>
        <translation>MIDI 直通</translation>
    </message>
    <message>
        <source>Measure</source>
        <translation>小節</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>拍號</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Move All Directions</source>
        <translation>全方向移動</translation>
    </message>
    <message>
        <source>Move Left/Right</source>
        <translation>左右移動</translation>
    </message>
    <message>
        <source>Move Up/Down</source>
        <translation>上下移動</translation>
    </message>
    <message>
        <source>Size Change</source>
        <translation>改變大小</translation>
    </message>
    <message>
        <source>MIDI Panic</source>
        <translation>MIDI 緊急停止</translation>
    </message>
    <message>
        <source>Transpose Selection</source>
        <translation>移調所選</translation>
    </message>
    <message>
        <source>Transpose Up</source>
        <translation>升調</translation>
    </message>
    <message>
        <source>Transpose Down</source>
        <translation>降調</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>將和絃拆分到軌道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>將通道拆分到軌道</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>修復 X|V 通道</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV 鼓音拆分</translation>
    </message>
    <message>
        <source>Check FFXIV Playability</source>
        <translation>檢查 FFXIV 可演奏性</translation>
    </message>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI 視覺化器</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>歌詞視覺化器</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 伺服器</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色庫模式</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色庫模式</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64 引擎切換（SF2/EMU）</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV 聲部表</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>游標時間</translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>歌曲規劃</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>轉錄</translation>
    </message>
    <message>
        <source>Monitor</source>
        <translation>監視器</translation>
    </message>
    <message>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>開啟</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>儲存</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>復原</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
</context>
<context>
    <name>LoggingSettingsWidget</name>
    <message>
        <source>Logging</source>
        <translation>日誌</translation>
    </message>
    <message>
        <source>Controls how much detail the app writes to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. Pick the lowest level that still surfaces what you&apos;re investigating &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; can produce hundreds of lines per second on a busy session.&lt;br&gt;&lt;br&gt;These rules apply to the whole app (Qt internals, MIDI engine, AI runner, collaboration, &amp;hellip;). For just-collab verbose logging use &lt;i&gt;Settings &amp;rarr; Collaboration &amp;rarr; Enable verbose collaboration logging&lt;/i&gt; instead.</source>
        <translation>控制程式向可執行檔案旁的 &lt;i&gt;midieditor_ai.log&lt;/i&gt; 寫入多少細節。請選擇仍能呈現你所排查內容的最低階別 &amp;mdash; 在繁忙會話中，&lt;i&gt;除錯&lt;/i&gt; 每秒可能產生數百行。&lt;br&gt;&lt;br&gt;這些規則作用於整個程式（Qt 內部、MIDI 引擎、AI 執行器、協作等）。若只想為協作啟用詳細日誌，請改用 &lt;i&gt;設定 &amp;rarr; 協作 &amp;rarr; 啟用協作詳細日誌&lt;/i&gt;。</translation>
    </message>
    <message>
        <source>&lt;b&gt;What gets logged&lt;/b&gt;</source>
        <translation>&lt;b&gt;記錄內容&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>No logging. The file stops growing entirely.</source>
        <translation>不記錄。檔案完全停止增長。</translation>
    </message>
    <message>
        <source>Errors only</source>
        <translation>僅錯誤</translation>
    </message>
    <message>
        <source>Critical / fatal entries. Catches crashes; misses everything else.</source>
        <translation>嚴重/致命記錄。可捕獲崩潰；其他內容一律不記錄。</translation>
    </message>
    <message>
        <source>Warnings (default)</source>
        <translation>警告（預設）</translation>
    </message>
    <message>
        <source>+ recoverable issues, suspect state, network warnings.</source>
        <translation>另加可恢復的問題、可疑狀態、網路警告。</translation>
    </message>
    <message>
        <source>Info (verbose)</source>
        <translation>資訊（詳細）</translation>
    </message>
    <message>
        <source>+ lifecycle events: session start/stop, file load, sync ticks.</source>
        <translation>另加生命週期事件：會話開始/停止、檔案載入、同步 tick。</translation>
    </message>
    <message>
        <source>Debug (very verbose)</source>
        <translation>除錯（非常詳細）</translation>
    </message>
    <message>
        <source>+ per-frame trace, every tool call, ICE candidates, raw frames.</source>
        <translation>另加逐幀追蹤、每次工具呼叫、ICE 候選、原始幀。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview&lt;/b&gt; &amp;mdash; sample lines you&apos;d see at the selected level</source>
        <translation>&lt;b&gt;預覽&lt;/b&gt; &amp;mdash; 所選級別下會看到的樣例行</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>開啟日誌檔案</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor / file viewer.</source>
        <translation>用預設文字編輯器/檔案檢視器開啟 midieditor_ai.log。</translation>
    </message>
    <message>
        <source>&lt;i&gt;Rotates at 10 MB &amp;middot; .log.1 / .2 / .3 backups&lt;/i&gt;</source>
        <translation>&lt;i&gt;達 10 MB 時輪轉 &amp;middot; .log.1 / .2 / .3 備份&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Advanced &amp;mdash; per-category overrides (one Qt filter rule per line)&lt;/i&gt;</source>
        <translation>&lt;i&gt;進階 &amp;mdash; 按類別覆蓋（每行一條 Qt 過濾規則）&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Standard Qt logging filter rules. Per-category overrides take precedence over the level above. One rule per line. Empty = no overrides.

Examples:
  midieditor.collab.diff=true        — enable a single category
  midieditor.collab.rtc.*.debug=false — silence rtc-only debug
  qt.*=false                          — silence all of Qt</source>
        <translation>標準 Qt 日誌過濾規則。按類別覆蓋優先於上方的級別設定。每行一條規則。留空 = 不覆蓋。

示例：
  midieditor.collab.diff=true        — 啟用單個類別
  midieditor.collab.rtc.*.debug=false — 遮蔽僅 rtc 的除錯
  qt.*=false                          — 遮蔽所有 Qt 日誌</translation>
    </message>
    <message>
        <source>(no log lines emitted at any severity)</source>
        <translation>（任何嚴重級別都不輸出日誌行）</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: none.&lt;/b&gt; No entries written. Pick this if you don&apos;t need a log at all.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;檔案增長：無。&lt;/b&gt; 不寫入任何記錄。如果你完全不需要日誌，請選擇此項。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: minimal.&lt;/b&gt; Only critical / fatal lines (~kilobytes per session). Best when you want to keep the log file tiny but still capture crashes.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;檔案增長：極少。&lt;/b&gt; 僅記錄嚴重/致命行（每會話約幾 KB）。適合希望日誌檔案保持很小但仍能捕獲崩潰的場景。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: small.&lt;/b&gt; A few hundred lines per typical session (~tens of KB). The default and the right choice for normal use.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;檔案增長：較少。&lt;/b&gt; 典型會話約幾百行（約幾十 KB）。預設值，也是日常使用的正確選擇。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E1; &lt;b&gt;File growth: moderate.&lt;/b&gt; Sync-tick summaries, session lifecycle, traffic counters &amp;mdash; roughly a few MB per hour of active editing. Useful when reproducing a Live-Mode issue.</source>
        <translation>&amp;#x1F7E1; &lt;b&gt;檔案增長：中等。&lt;/b&gt; 同步 tick 摘要、會話生命週期、流量計數 &amp;mdash; 活躍編輯時約每小時幾 MB。復現實時模式問題時很有用。</translation>
    </message>
    <message>
        <source>&amp;#x1F534; &lt;b&gt;File growth: large + perf hit.&lt;/b&gt; Every frame, every ICE candidate, every diff iteration &amp;mdash; tens to hundreds of MB per hour, can lag the editor while writing. Use only briefly while debugging; switch back to &lt;i&gt;Warnings&lt;/i&gt; afterwards. Files rotate at 10&amp;nbsp;MB so disk usage caps at ~40&amp;nbsp;MB.</source>
        <translation>&amp;#x1F534; &lt;b&gt;檔案增長：較大 + 效能下降。&lt;/b&gt; 每一幀、每個 ICE 候選、每次 diff 迭代 &amp;mdash; 每小時數十到數百 MB，寫入時可能導致編輯器卡頓。僅在排查問題時短暫使用，之後請切回 &lt;i&gt;警告&lt;/i&gt;。檔案在 10&amp;nbsp;MB 時輪轉，因此磁碟佔用上限約 40&amp;nbsp;MB。</translation>
    </message>
</context>
<context>
    <name>LyricImportDialog</name>
    <message>
        <source>Import Lyrics</source>
        <translation>匯入歌詞</translation>
    </message>
    <message>
        <source>Paste or type your lyrics below (one line = one phrase):</source>
        <translation>在下方貼上或輸入歌詞（一行 = 一個樂句）：</translation>
    </message>
    <message>
        <source>Verse 1:
I walk along the empty road
The only one that I have ever known

Chorus:
And the stars are shining bright</source>
        <translation>主歌 1：
我獨自走在這條空蕩的路上
那是我唯一熟悉的路

副歌：
群星正閃耀明亮</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>選項</translation>
    </message>
    <message>
        <source>Skip empty lines (treat as phrase separators)</source>
        <translation>跳過空行（視為樂句分隔）</translation>
    </message>
    <message>
        <source>Skip lines starting with [ ] (section headers)</source>
        <translation>跳過以 [ ] 開頭的行（段落標題）</translation>
    </message>
    <message>
        <source>Default phrase duration:</source>
        <translation>預設樂句時長：</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Start offset:</source>
        <translation>起始偏移：</translation>
    </message>
    <message>
        <source>Preview: 0 phrases detected</source>
        <translation>預覽：檢測到 0 個樂句</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Later</source>
        <translation>匯入並稍後同步</translation>
    </message>
    <message>
        <source>Creates blocks with placeholder timings.
Use Tap-to-Sync later to set precise timings.</source>
        <translation>建立帶佔位時間的塊。
稍後使用“點按同步”設定精確時間。</translation>
    </message>
    <message>
        <source>Import with Even Spacing</source>
        <translation>按均等間隔匯入</translation>
    </message>
    <message>
        <source>Distributes phrases evenly across the file duration.</source>
        <translation>將樂句均勻分佈到檔案總時長內。</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Now</source>
        <translation>匯入並立即同步</translation>
    </message>
    <message>
        <source>Import with placeholder timings and immediately
open the Tap-to-Sync dialog.</source>
        <translation>以佔位時間匯入，並立即
開啟“點按同步”對話方塊。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message numerus="yes">
        <source>Preview: %n phrase(s) detected</source>
        <translation>
            <numerusform>預覽：檢測到 %n 個樂句</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricManager</name>
    <message>
        <source>Edit Lyric Metadata</source>
        <translation>編輯歌詞後設資料</translation>
    </message>
    <message>
        <source>Add Lyric Block</source>
        <translation>新增歌詞塊</translation>
    </message>
    <message>
        <source>Remove Lyric Block</source>
        <translation>移除歌詞塊</translation>
    </message>
    <message>
        <source>Move Lyric Block</source>
        <translation>移動歌詞塊</translation>
    </message>
    <message>
        <source>Edit Lyric Text</source>
        <translation>編輯歌詞文字</translation>
    </message>
    <message>
        <source>Import Lyrics from Text</source>
        <translation>從文字匯入歌詞</translation>
    </message>
    <message>
        <source>Import Lyrics from SRT</source>
        <translation>從 SRT 匯入歌詞</translation>
    </message>
    <message>
        <source>Export Lyrics to MIDI</source>
        <translation>匯出歌詞到 MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>清除所有歌詞</translation>
    </message>
</context>
<context>
    <name>LyricMetadataDialog</name>
    <message>
        <source>Lyric Settings</source>
        <translation>歌詞設定</translation>
    </message>
    <message>
        <source>These fields are used when exporting to LRC format.
They correspond to standard LRC header tags.</source>
        <translation>匯出為 LRC 格式時會用到這些欄位。
它們對應標準 LRC 頭部標籤。</translation>
    </message>
    <message>
        <source>e.g. Happy Tunes</source>
        <translation>例如：Happy Tunes</translation>
    </message>
    <message>
        <source>Artist [ar]:</source>
        <translation>藝術家 [ar]：</translation>
    </message>
    <message>
        <source>e.g. Saufen</source>
        <translation>例如：Saufen</translation>
    </message>
    <message>
        <source>Title [ti]:</source>
        <translation>標題 [ti]：</translation>
    </message>
    <message>
        <source>e.g. Greatest Hits</source>
        <translation>例如：Greatest Hits</translation>
    </message>
    <message>
        <source>Album [al]:</source>
        <translation>專輯 [al]：</translation>
    </message>
    <message>
        <source>e.g. John Doe</source>
        <translation>例如：John Doe</translation>
    </message>
    <message>
        <source>Lyrics by [by]:</source>
        <translation>作詞 [by]：</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>Positive = lyrics appear later, Negative = earlier</source>
        <translation>正值 = 歌詞顯示更晚，負值 = 更早</translation>
    </message>
    <message>
        <source>Offset [offset]:</source>
        <translation>偏移 [offset]：</translation>
    </message>
</context>
<context>
    <name>LyricSyncDialog</name>
    <message>
        <source>Sync Lyrics</source>
        <translation>同步歌詞</translation>
    </message>
    <message>
        <source>Stopped: 00:00 / %1</source>
        <translation>已停止：00:00 / %1</translation>
    </message>
    <message>
        <source>Current phrase (%1 / %2):</source>
        <translation>當前樂句（%1 / %2）：</translation>
    </message>
    <message>
        <source>Upcoming:</source>
        <translation>即將到來：</translation>
    </message>
    <message>
        <source>HOLD [Space] while the phrase is being sung
Press = phrase starts    Release = phrase ends</source>
        <translation>樂句演唱期間按住 [空格]
按下 = 樂句開始    鬆開 = 樂句結束</translation>
    </message>
    <message>
        <source>Scroll editor</source>
        <translation>滾動編輯器</translation>
    </message>
    <message>
        <source>Scroll the background editor during playback</source>
        <translation>播放時滾動背景編輯器</translation>
    </message>
    <message>
        <source>Rewind 5s</source>
        <translation>後退 5 秒</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Undo Last</source>
        <translation>復原上一步</translation>
    </message>
    <message>
        <source>Done</source>
        <translation>完成</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Playing: %1 / %2</source>
        <translation>正在播放：%1 / %2</translation>
    </message>
    <message>
        <source>Stopped: %1 / %2</source>
        <translation>已停止：%1 / %2</translation>
    </message>
    <message>
        <source>All phrases synced!</source>
        <translation>所有樂句已同步！</translation>
    </message>
    <message>
        <source>No lyrics available</source>
        <translation>沒有可用的歌詞</translation>
    </message>
    <message>
        <source>--- end of lyrics ---</source>
        <translation>--- 歌詞結束 ---</translation>
    </message>
    <message>
        <source>All phrases synced! Press Done to apply timings.</source>
        <translation>所有樂句已同步！按“完成”以應用時間。</translation>
    </message>
    <message numerus="yes">
        <source>Synced: %1 / %n phrase(s)</source>
        <translation>
            <numerusform>已同步：%1 / %n 個樂句</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricTimelineWidget</name>
    <message>
        <source>Edit Text...</source>
        <translation>編輯文字…</translation>
    </message>
    <message>
        <source>Delete Block</source>
        <translation>刪除塊</translation>
    </message>
    <message>
        <source>Split at Cursor</source>
        <translation>在游標處拆分</translation>
    </message>
    <message>
        <source>Merge with Next</source>
        <translation>與下一塊合併</translation>
    </message>
    <message>
        <source>Insert Block Before</source>
        <translation>在前插入塊</translation>
    </message>
    <message>
        <source>Insert Block After</source>
        <translation>在後插入塊</translation>
    </message>
    <message>
        <source>Edit Lyric</source>
        <translation>編輯歌詞</translation>
    </message>
    <message>
        <source>Lyric text:</source>
        <translation>歌詞文字：</translation>
    </message>
    <message>
        <source>Insert Block Here</source>
        <translation>在此插入塊</translation>
    </message>
    <message>
        <source>Lyric Settings...</source>
        <translation>歌詞設定…</translation>
    </message>
    <message>
        <source>No lyrics — add Text or Lyric events to see them here</source>
        <translation>沒有歌詞 — 新增文字或歌詞事件即可在此檢視</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Edit Lyric Block</source>
        <translation>編輯歌詞塊</translation>
    </message>
    <message>
        <source>Delete Lyric Blocks</source>
        <translation>刪除歌詞塊</translation>
    </message>
    <message>
        <source>Split Lyric Block</source>
        <translation>拆分歌詞塊</translation>
    </message>
    <message>
        <source>Merge Lyric Blocks</source>
        <translation>合併歌詞塊</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI 視覺化</translation>
    </message>
    <message>
        <source>MIDI activity visualizer - shows per-channel velocity during playback</source>
        <translation>MIDI 活動視覺化 — 播放時顯示各通道的力度</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>游標時間</translation>
    </message>
    <message>
        <source>Retro time display — cursor / playback time, length, remaining, BPM, bar; click to cycle</source>
        <translation>復古時間顯示 — 游標/播放時間、總長、剩餘、BPM、小節；單擊切換</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>歌詞視覺化</translation>
    </message>
    <message>
        <source>Live lyric display — shows current lyrics during playback (karaoke-style)</source>
        <translation>實時歌詞顯示 — 播放時顯示當前歌詞（卡拉 OK 風格）</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 伺服器</translation>
    </message>
    <message>
        <source>Toggle MCP Server on/off</source>
        <translation>開啟/關閉 MCP 伺服器</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色庫模式</translation>
    </message>
    <message>
        <source>Toggle FFXIV SoundFont Mode on/off</source>
        <translation>開啟/關閉 FFXIV 音色庫模式</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色庫模式</translation>
    </message>
    <message>
        <source>Toggle C64 SoundFont Mode (SID waveform presets) on/off</source>
        <translation>開啟/關閉 C64 音色庫模式（SID 波形預設）</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64 引擎切換（SF2/EMU）</translation>
    </message>
    <message>
        <source>Retro toolbar switch to pick the C64 engine: SoundFont or Emulation</source>
        <translation>復古工具欄開關：選擇 C64 引擎（音色庫或模擬）</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV 聲部計</translation>
    </message>
    <message>
        <source>FFXIV voice-load gauge — shows how many of the 16 simultaneous voices are in use</source>
        <translation>FFXIV 聲部負載計 — 顯示 16 個同時發聲的聲部已用多少個</translation>
    </message>
    <message>
        <source>New tab (new empty document)</source>
        <translation>新建標籤頁（新建空白文件）</translation>
    </message>
    <message>
        <source>A second editor group is collapsed here - click to restore it</source>
        <translation>此處的第二編輯區已摺疊 — 單擊恢復</translation>
    </message>
    <message>
        <source>Close the collapsed second editor group and its tabs</source>
        <translation>關閉已摺疊的第二編輯區及其標籤頁</translation>
    </message>
    <message>
        <source>Lyrics</source>
        <translation>歌詞</translation>
    </message>
    <message>
        <source>FFXIV
Voices</source>
        <translation>FFXIV
聲部</translation>
    </message>
    <message>
        <source>Add track</source>
        <translation>新增軌道</translation>
    </message>
    <message>
        <source>All tracks audible</source>
        <translation>所有軌道可聽</translation>
    </message>
    <message>
        <source>Mute all tracks</source>
        <translation>靜音所有軌道</translation>
    </message>
    <message>
        <source>Show all tracks</source>
        <translation>顯示所有軌道</translation>
    </message>
    <message>
        <source>Hide all tracks</source>
        <translation>隱藏所有軌道</translation>
    </message>
    <message>
        <source>Tracks</source>
        <translation>軌道</translation>
    </message>
    <message>
        <source>All channels audible</source>
        <translation>所有通道可聽</translation>
    </message>
    <message>
        <source>Mute all channels</source>
        <translation>靜音所有通道</translation>
    </message>
    <message>
        <source>Show all channels</source>
        <translation>顯示所有通道</translation>
    </message>
    <message>
        <source>Hide all channels</source>
        <translation>隱藏所有通道</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>事件記錄</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>事件</translation>
    </message>
    <message>
        <source>Collaboration</source>
        <translation>協作</translation>
    </message>
    <message>
        <source>Chat</source>
        <translation>聊天</translation>
    </message>
    <message>
        <source>Chat (%1)</source>
        <translation>聊天（%1）</translation>
    </message>
    <message>
        <source>Your last chat message wasn&apos;t delivered (%1). Other peers didn&apos;t see it.</source>
        <translation>你最後一條聊天訊息未送達（%1），其他協作者沒有看到。</translation>
    </message>
    <message>
        <source>Add new events to ...</source>
        <translation>新增新事件到…</translation>
    </message>
    <message>
        <source>Channel: </source>
        <translation>通道： </translation>
    </message>
    <message>
        <source>Percussion channel</source>
        <translation>打擊樂通道</translation>
    </message>
    <message>
        <source>Track: </source>
        <translation>軌道： </translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>歌曲規劃</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>A whole song from a description - the language model plans, the MIDI model composes</source>
        <translation>用一段描述生成整首歌曲 — 語言模型負責規劃，MIDI 模型負責作曲</translation>
    </message>
    <message>
        <source>MIDI generation with music-generation models: continue, compose, re-pitch - several variants per run</source>
        <translation>使用音樂生成模型的 MIDI 生成：續寫、創作、重新音高 — 每次執行生成多個變體</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>轉錄</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with a model that runs on this PC</source>
        <translation>用本機執行的模型將錄音轉換為 MIDI</translation>
    </message>
    <message>
        <source>CPU, memory, GPU and video memory, and what the local model servers use</source>
        <translation>CPU、記憶體、GPU 與視訊記憶體，以及本地模型服務的佔用情況</translation>
    </message>
    <message>
        <source>Auto-saved</source>
        <translation>已自動儲存</translation>
    </message>
    <message>
        <source>Undo history of the active document and the undo-snapshot memory of all open tabs (structural estimate; Task Manager shows more).
It is a running total: it does not drop on Undo (undone steps stay in memory so Redo can restore them) and it does not drop when redo steps are discarded by a new edit - read it as an upper bound. Closed tabs leave the figure, but their history stays in memory until the app closes.</source>
        <translation>當前文件的復原歷史，以及所有已開啟標籤頁的復原快照記憶體（結構估算；工作管理員顯示的會更多）。
這是一個累計值：復原時不會下降（被復原的步驟仍留在記憶體中，以便重做時恢復），新編輯丟棄重做步驟時也不會下降 —— 請把它理解為上限值。已關閉的標籤頁不再計入，但它們的歷史會一直留在記憶體中，直到程式關閉。</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>本地</translation>
    </message>
    <message>
        <source>Online</source>
        <translation>線上</translation>
    </message>
    <message>
        <source>%1: hosting (%2) — waiting for peers</source>
        <translation>%1：正在主持（%2）— 等待協作者</translation>
    </message>
    <message>
        <source>%1: joined %2</source>
        <translation>%1：已加入 %2</translation>
    </message>
    <message>
        <source>Tabs are locked for the live collaboration session</source>
        <translation>實時協作會話期間標籤頁已鎖定</translation>
    </message>
    <message>
        <source>%1 cannot be opened. %2</source>
        <translation>無法開啟 %1。%2</translation>
    </message>
    <message>
        <source>Tabs are locked</source>
        <translation>標籤頁已鎖定</translation>
    </message>
    <message>
        <source>The live collaboration session keeps the editor on one document.</source>
        <translation>實時協作會話期間，編輯器只能停留在同一份文件上。</translation>
    </message>
    <message>
        <source>Drop to transcribe</source>
        <translation>拖放以轉錄</translation>
    </message>
    <message>
        <source>The recording goes to the Transcribe tab.</source>
        <translation>錄音將放入「轉錄」標籤頁。</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>無法讀取此錄音</translation>
    </message>
    <message>
        <source>Drop to open</source>
        <translation>拖放以開啟</translation>
    </message>
    <message>
        <source>Opens in a new tab in this group.</source>
        <translation>在此分組的新標籤頁中開啟。</translation>
    </message>
    <message>
        <source>Opens in a new tab.</source>
        <translation>在新標籤頁中開啟。</translation>
    </message>
    <message>
        <source>This file type cannot be opened</source>
        <translation>無法開啟此檔案型別</translation>
    </message>
    <message>
        <source>Presenter is using: %1</source>
        <translation>演示者正在使用：%1</translation>
    </message>
    <message>
        <source>New tab in this editor group</source>
        <translation>在此編輯區新建標籤頁</translation>
    </message>
    <message>
        <source>Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only</source>
        <translation>將此檢視同步到左側以便對比：滾動、游標與播放都跟隨左側檢視，右側變為只讀</translation>
    </message>
    <message>
        <source>Collapse this group (keep its tabs; Split restores it)</source>
        <translation>摺疊此編輯區（保留標籤頁；分屏可恢復）</translation>
    </message>
    <message>
        <source>Close this group and all its tabs</source>
        <translation>關閉此編輯區及其所有標籤頁</translation>
    </message>
    <message>
        <source>Editor Groups</source>
        <translation>編輯區</translation>
    </message>
    <message>
        <source>Open a second file in another tab, then split to move it into a second editor group.</source>
        <translation>在另一個標籤頁中開啟第二個檔案，然後分屏將其移入第二編輯區。</translation>
    </message>
    <message>
        <source>Moved %1 into a second editor group (click a pane to focus it)</source>
        <translation>已將 %1 移入第二編輯區（單擊窗格可聚焦）</translation>
    </message>
    <message>
        <source>Group 2 (%1)</source>
        <translation>編輯區 2（%1）</translation>
    </message>
    <message>
        <source>Second editor group collapsed - its tabs are kept (Split restores it)</source>
        <translation>第二編輯區已摺疊 — 標籤頁已保留（分屏可恢復）</translation>
    </message>
    <message>
        <source>Second editor group restored</source>
        <translation>第二編輯區已恢復</translation>
    </message>
    <message>
        <source>Second editor group closed</source>
        <translation>第二編輯區已關閉</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>未命名</translation>
    </message>
    <message>
        <source>New Tab</source>
        <translation>新建標籤頁</translation>
    </message>
    <message>
        <source>Open a new empty document in a tab (in the focused group)</source>
        <translation>在標籤頁中新建空白文件（位於當前聚焦的編輯區）</translation>
    </message>
    <message>
        <source>Split into a second editor group / close it again</source>
        <translation>分屏到第二編輯區 / 再次關閉</translation>
    </message>
    <message>
        <source>Duplicate the current document into a new tab</source>
        <translation>將當前文件複製到新標籤頁</translation>
    </message>
    <message>
        <source>Close All Tabs</source>
        <translation>關閉所有標籤頁</translation>
    </message>
    <message>
        <source>Close all tabs in both editor groups (with save prompts), then start fresh</source>
        <translation>關閉兩個編輯區中的所有標籤頁（會提示儲存），然後重新開始</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1（副本）</translation>
    </message>
    <message>
        <source>Clone Tab</source>
        <translation>克隆標籤頁</translation>
    </message>
    <message>
        <source>Could not duplicate the current document.</source>
        <translation>無法複製當前文件。</translation>
    </message>
    <message>
        <source>The editor is shutting down.</source>
        <translation>編輯器正在關閉。</translation>
    </message>
    <message>
        <source>A live collaboration session keeps the editor on one document - the result can be opened as a tab when the session has ended.</source>
        <translation>實時協作會話期間，編輯器只能停留在同一份文件上 — 會話結束後，結果可以作為標籤頁開啟。</translation>
    </message>
    <message>
        <source>The generated file could not be read.</source>
        <translation>無法讀取生成的檔案。</translation>
    </message>
    <message>
        <source>A live session began: what the generator had under way was stopped. A song build can be resumed after the session.</source>
        <translation>實時會話已開始：生成器正在進行的任務已停止。會話結束後可以繼續構建歌曲。</translation>
    </message>
    <message>
        <source>No variants of MidiPilot&apos;s Creator wait for a pick.</source>
        <translation>MidiPilot 創作器沒有待選的變體。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus model running here.</source>
        <translation>此版本不含 ONNX Runtime，無法在本機執行模型：重新音高需要在本機執行 Orpheus 模型。</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - set one up in Settings &gt; MidiPilot AI.</source>
        <translation>MidiPilot 尚未設定 AI 服務商 — 請在「設定 &gt; MidiPilot AI」中設定。</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator still works on other bars - pick a variant (or keep none) first.</source>
        <translation>MidiPilot 創作器仍在處理其他小節 — 請先選擇一個變體（或選擇不保留）。</translation>
    </message>
    <message>
        <source>MidiPilot is still answering - wait for it, or click Stop.</source>
        <translation>MidiPilot 仍在回答 — 請稍候，或點選「停止」。</translation>
    </message>
    <message>
        <source>MidiPilot stays in its current chat (the Creator mode starts a new one), or it is busy.</source>
        <translation>MidiPilot 仍停留在當前對話中（創作器模式會新建對話），或它正忙。</translation>
    </message>
    <message>
        <source>Select notes of the bars to write anew first.</source>
        <translation>請先選中要重新編寫的小節中的音符。</translation>
    </message>
    <message>
        <source>bar %1</source>
        <translation>第 %1 小節</translation>
    </message>
    <message>
        <source>bars %1-%2</source>
        <translation>第 %1-%2 小節</translation>
    </message>
    <message>
        <source>Write %1 anew: </source>
        <translation>重新編寫 %1： </translation>
    </message>
    <message>
        <source>Creator mode: say how %1 should sound - e.g. &quot;more drive&quot;, &quot;calmer&quot;, &quot;like before but wilder&quot;. With only some instruments&apos; notes selected, only those are written anew; the MIDI model writes variants, you listen and keep one or none.</source>
        <translation>創作器模式：描述 %1 應該是什麼感覺 — 例如“更有衝勁”“更平靜”“像之前但更狂野”。如果只選中了部分樂器的音符，則只重寫這些音符；MIDI 模型會生成多個變體，你試聽後保留一個或不保留。</translation>
    </message>
    <message>
        <source>From bar %1, write 8 bars: </source>
        <translation>從第 %1 小節起，編寫 8 小節： </translation>
    </message>
    <message>
        <source>Creator mode: say what should come from bar %1 on - e.g. &quot;a calm interlude&quot;, &quot;4 bars, build up to the chorus&quot;. The MIDI model continues the music before it; you listen and keep one or none.</source>
        <translation>創作器模式：描述從第 %1 小節起應該出現什麼 — 例如“一段平靜的間奏”“4 小節，逐漸推向副歌”。MIDI 模型會接著前面的音樂續寫；你試聽後保留一個或不保留。</translation>
    </message>
    <message>
        <source>A check against the recording is still listening - wait for it or cancel it.</source>
        <translation>與錄音的比對仍在監聽 — 請稍候或取消。</translation>
    </message>
    <message>
        <source>Closed all tabs</source>
        <translation>已關閉所有標籤頁</translation>
    </message>
    <message>
        <source>Collaboration session ended - tabs unlocked</source>
        <translation>協作會話已結束 — 標籤頁已解鎖</translation>
    </message>
    <message>
        <source>Sync on - the right view follows the left (scroll, cursor &amp; playback); right is read-only</source>
        <translation>同步已開啟 — 右側檢視跟隨左側（滾動、游標與播放）；右側為只讀</translation>
    </message>
    <message>
        <source>Sync off - both views are independent again</source>
        <translation>同步已關閉 — 兩個檢視恢復獨立</translation>
    </message>
    <message>
        <source>The primary group must keep at least one tab</source>
        <translation>主編輯區必須至少保留一個標籤頁</translation>
    </message>
    <message>
        <source>%1 overwrote %2</source>
        <translation>%1 覆蓋了 %2</translation>
    </message>
    <message>
        <source>%1 saved %2</source>
        <translation>%1 已儲存 %2</translation>
    </message>
    <message>
        <source>%1 created a new document</source>
        <translation>%1 新建了文件</translation>
    </message>
    <message>
        <source>%1 opened %2</source>
        <translation>%1 開啟了 %2</translation>
    </message>
    <message>
        <source>%1 closed %2</source>
        <translation>%1 關閉了 %2</translation>
    </message>
    <message>
        <source>Could not start SID playback — check the audio output device.</source>
        <translation>無法啟動 SID 播放 — 請檢查音訊輸出裝置。</translation>
    </message>
    <message>
        <source>Information</source>
        <translation>提示</translation>
    </message>
    <message>
        <source>No events recorded.</source>
        <translation>未錄製到任何事件。</translation>
    </message>
    <message>
        <source>Save as MIDI</source>
        <translation>另存為 MIDI</translation>
    </message>
    <message>
        <source>This file was imported from a format that can&apos;t be saved back in place (SID / Guitar Pro / MusicXML / MuseScore).

It will be saved as a Standard MIDI file (.mid). Your original file stays untouched.</source>
        <translation>此檔案來自無法原地儲存的格式（SID / Guitar Pro / MusicXML / MuseScore）。

它將被儲存為標準 MIDI 檔案（.mid），你的原始檔案保持不變。</translation>
    </message>
    <message>
        <source>Channels/Tracks mute</source>
        <translation>通道/軌道靜音</translation>
    </message>
    <message>
        <source>One or more channels/tracks are not audible. They will be audible in the saved file.</source>
        <translation>一個或多個通道/軌道當前不可聽，儲存的檔案中它們將恢復可聽。</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
    <message>
        <source>The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.</source>
        <translation>檔案無法儲存。請確認目標目錄存在，且你有寫入該目錄的許可權。</translation>
    </message>
    <message>
        <source>Saved without the variant that was placed for listening - select it again in the pick window to hear it</source>
        <translation>已儲存，但不包含試聽時放置的變體 — 請在選擇視窗中重新選中它以試聽</translation>
    </message>
    <message>
        <source>Save file as...</source>
        <translation>另存為…</translation>
    </message>
    <message>
        <source>MIDI files (*.mid *.midi);;All files (*)</source>
        <translation>MIDI 檔案 (*.mid *.midi);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>Open file</source>
        <translation>開啟檔案</translation>
    </message>
    <message>
        <source>Auto-Save Recovery</source>
        <translation>自動儲存恢復</translation>
    </message>
    <message>
        <source>A more recent auto-saved backup was found for:
%1

Backup from: %2
Original from: %3

Would you like to recover the backup?</source>
        <translation>發現較新的自動儲存備份：
%1

備份時間：%2
原始檔案：%3

是否恢復該備份？</translation>
    </message>
    <message>
        <source>Rendering SID via the libsidplayfp engine…</source>
        <translation>正在透過 libsidplayfp 引擎渲染 SID…</translation>
    </message>
    <message>
        <source>Importing SID</source>
        <translation>正在匯入 SID</translation>
    </message>
    <message>
        <source>Recovered from auto-save backup</source>
        <translation>已從自動儲存備份恢復</translation>
    </message>
    <message>
        <source>The MusicXML file could not be imported. It may be malformed, empty, or use unsupported features.</source>
        <translation>無法匯入 MusicXML 檔案。它可能已損壞、內容為空，或使用了不支援的特性。</translation>
    </message>
    <message>
        <source>The MuseScore file could not be imported. It may be malformed, password-protected, or use an unsupported version.</source>
        <translation>無法匯入 MuseScore 檔案。它可能已損壞、受密碼保護，或版本不受支援。</translation>
    </message>
    <message>
        <source>The Guitar Pro file could not be imported. It may be damaged or use an unsupported version.</source>
        <translation>無法匯入 Guitar Pro 檔案。它可能已損壞，或版本不受支援。</translation>
    </message>
    <message>
        <source>The MML file could not be imported. It may contain syntax errors.</source>
        <translation>無法匯入 MML 檔案。它可能存在語法錯誤。</translation>
    </message>
    <message>
        <source>The SID tune could not be imported. It may use a player the converter can&apos;t run yet (e.g. an RSID that installs its own IRQ with no play address).</source>
        <translation>無法匯入 SID 曲目。它可能使用了轉換器尚不支援的播放器（例如自帶 IRQ 且沒有播放地址的 RSID）。</translation>
    </message>
    <message>
        <source>The file is damaged and cannot be opened.</source>
        <translation>檔案已損壞，無法開啟。</translation>
    </message>
    <message>
        <source>All channels visible</source>
        <translation>所有通道可見</translation>
    </message>
    <message>
        <source>Untitled document</source>
        <translation>未命名文件</translation>
    </message>
    <message>
        <source>Save file?</source>
        <translation>儲存檔案？</translation>
    </message>
    <message>
        <source>Save &quot;%1&quot; before closing?</source>
        <translation>關閉前儲存“%1”？</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>儲存</translation>
    </message>
    <message>
        <source>Close without saving</source>
        <translation>不儲存並關閉</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Scalefactor</source>
        <translation>縮放係數</translation>
    </message>
    <message>
        <source>Scalefactor:</source>
        <translation>縮放係數：</translation>
    </message>
    <message>
        <source>Scale events</source>
        <translation>縮放事件</translation>
    </message>
    <message>
        <source>Align left</source>
        <translation>左對齊</translation>
    </message>
    <message>
        <source>Align right</source>
        <translation>右對齊</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>均衡</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>修復 X|V 通道</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>Fixing channels...</source>
        <translation>正在修復通道…</translation>
    </message>
    <message>
        <source>Fix X|V Channels - Result</source>
        <translation>修復 X|V 通道 — 結果</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV 音色庫均衡器</translation>
    </message>
    <message>
        <source>FluidSynth support is not compiled in.</source>
        <translation>未編譯 FluidSynth 支援。</translation>
    </message>
    <message>
        <source>Remove event(s)</source>
        <translation>刪除事件</translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) stayed on their channel - a channel keeps its instrument</source>
        <translation>
            <numerusform>%n 個音色切換事件仍保留在原通道 — 通道會保留其音色</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not copied - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 個音色切換事件未複製 — 通道會保留其音色</numerusform>
        </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>新事件與所選事件相同</translation>
    </message>
    <message>
        <source>Keep track</source>
        <translation>保留軌道</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>靜音通道</translation>
    </message>
    <message>
        <source>Select solo channel</source>
        <translation>選擇獨奏通道</translation>
    </message>
    <message>
        <source>Channel visibility changed</source>
        <translation>通道可見性已更改</translation>
    </message>
    <message>
        <source>Set Track Name</source>
        <translation>設定軌道名稱</translation>
    </message>
    <message>
        <source>Edit Track Name</source>
        <translation>編輯軌道名稱</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>刪除軌道</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed!
 It&apos;s the last track of the file.</source>
        <translation>無法刪除所選軌道！
 它是檔案中的最後一條軌道。</translation>
    </message>
    <message>
        <source>Track name (New Track)</source>
        <translation>軌道名稱（新軌道）</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>顯示軌道</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>靜音軌道</translation>
    </message>
    <message>
        <source>±2 semitones (General MIDI default)</source>
        <translation>±2 個半音（General MIDI 預設）</translation>
    </message>
    <message>
        <source>±12 semitones (Guitar/Bass VSTs)</source>
        <translation>±12 個半音（吉他/貝斯 VST 常用）</translation>
    </message>
    <message>
        <source>±24 semitones (Extreme pitch modulation)</source>
        <translation>±24 個半音（極端音高調製）</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>自定義…</translation>
    </message>
    <message>
        <source>Pitch Bend Range</source>
        <translation>彎音範圍</translation>
    </message>
    <message>
        <source>Select pitch bend sensitivity range:</source>
        <translation>選擇彎音靈敏度範圍：</translation>
    </message>
    <message>
        <source>Custom Pitch Bend Range</source>
        <translation>自定義彎音範圍</translation>
    </message>
    <message>
        <source>Enter pitch bend range in semitones (±):</source>
        <translation>輸入彎音範圍（半音，±）：</translation>
    </message>
    <message>
        <source>Convert pitch bends to notes</source>
        <translation>將彎音轉換為音符</translation>
    </message>
    <message>
        <source>Explode chords to tracks</source>
        <translation>將和絃拆分為軌道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>將通道拆分為軌道</translation>
    </message>
    <message>
        <source>This track only uses one channel - nothing to split.</source>
        <translation>此軌道只使用了一個通道 — 無需拆分。</translation>
    </message>
    <message>
        <source>Split channels to tracks</source>
        <translation>將通道拆分為軌道</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV 鼓組拆分</translation>
    </message>
    <message>
        <source>This track looks like the result of a previous drum split. Splitting it again can re-map notes that are already correct.

Continue anyway?</source>
        <translation>此軌道看起來是之前鼓組拆分的結果。再次拆分可能會重新對映已經正確的音符。

仍要繼續嗎？</translation>
    </message>
    <message>
        <source>The current track has no drum notes on channel 10 to split.</source>
        <translation>當前軌道在通道 10 上沒有可拆分的鼓音符。</translation>
    </message>
    <message>
        <source>FFXIV drum split</source>
        <translation>FFXIV 鼓組拆分</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load: no notes selected</source>
        <translation>自動適配聲部負載：未選擇任何音符</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - use &quot;Open Settings&quot; in the panel to set one up.</source>
        <translation>MidiPilot 尚未設定 AI 服務商 — 請使用面板中的“開啟設定”進行設定。</translation>
    </message>
    <message>
        <source>MidiPilot is busy - try again when the current request finishes.</source>
        <translation>MidiPilot 正忙 — 請等當前請求完成後再試。</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>刪除衝突音符</translation>
    </message>
    <message>
        <source>MidiPilot could not take the request right now (busy or not configured). Try again in a moment.</source>
        <translation>MidiPilot 目前無法處理該請求（正忙或未設定）。請稍後再試。</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>克隆軌道</translation>
    </message>
    <message>
        <source>Merge Track</source>
        <translation>合併軌道</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed.</source>
        <translation>無法刪除所選軌道。</translation>
    </message>
    <message>
        <source>Move Track Up</source>
        <translation>上移軌道</translation>
    </message>
    <message>
        <source>Move Track Down</source>
        <translation>下移軌道</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>量化軌道</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>升高八度</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>降低八度</translation>
    </message>
    <message>
        <source>Clear Track Events</source>
        <translation>清除軌道事件</translation>
    </message>
    <message>
        <source>Move Track Events to Channel</source>
        <translation>將軌道事件移動到通道</translation>
    </message>
    <message>
        <source>PR token</source>
        <translation>PR 令牌</translation>
    </message>
    <message>
        <source>Could not decode the smart-paste token.

%1

Falling back to a regular paste.</source>
        <translation>無法解碼智慧貼上令牌。

%1

將回退為普通貼上。</translation>
    </message>
    <message>
        <source>Smart-paste token</source>
        <translation>智慧貼上令牌</translation>
    </message>
    <message>
        <source>This PR was created against a different file you have locally:

%1

Switch to it and apply the PR there?</source>
        <translation>此 PR 是針對另一個本地檔案建立的：

%1

是否切換到該檔案並在那裡應用 PR？</translation>
    </message>
    <message>
        <source>Paste Special</source>
        <translation>選擇性貼上</translation>
    </message>
    <message>
        <source>No cross-instance clipboard data is available.
Copy events in another MidiEditor window first.</source>
        <translation>沒有可用的跨例項剪貼簿資料。
請先在另一個 MidiEditor 視窗中複製事件。</translation>
    </message>
    <message>
        <source>Auto-saved - the variant that was placed for listening was taken out for the backup; select it again in the pick window to hear it</source>
        <translation>已自動儲存 — 試聽時放置的變體已從備份中移除；請在選擇視窗中重新選中它以試聽</translation>
    </message>
    <message numerus="yes">
        <source>... and %n more</source>
        <translation>
            <numerusform>…以及另外 %n 條</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-saved backups of %n document(s) that had not been saved to a file were found:</source>
        <translation>
            <numerusform>發現 %n 份未儲存到檔案的文件的自動儲存備份：</numerusform>
        </translation>
    </message>
    <message>
        <source>Recover them? Each one opens in a tab of its own. &quot;No&quot; deletes the backups.</source>
        <translation>要恢復它們嗎？每個文件會單獨開啟在一個標籤頁中。選擇“否”將刪除這些備份。</translation>
    </message>
    <message numerus="yes">
        <source>%n backup(s) could not be read and were deleted.</source>
        <translation>
            <numerusform>%n 份備份無法讀取，已被刪除。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Recovered %n document(s) from auto-save backups</source>
        <translation>
            <numerusform>已從自動儲存備份中恢復 %n 份文件</numerusform>
        </translation>
    </message>
    <message>
        <source>Set spread-time</source>
        <translation>設定散佈時間</translation>
    </message>
    <message>
        <source>Spread time [ms]</source>
        <translation>散佈時間 [毫秒]</translation>
    </message>
    <message>
        <source>Spread events</source>
        <translation>散佈事件</translation>
    </message>
    <message>
        <source>Spreading done</source>
        <translation>散佈完成</translation>
    </message>
    <message>
        <source>File</source>
        <translation>檔案</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>編輯</translation>
    </message>
    <message>
        <source>Tools</source>
        <translation>工具</translation>
    </message>
    <message>
        <source>View</source>
        <translation>檢視</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Midi</source>
        <translation>MIDI</translation>
    </message>
    <message>
        <source>Help</source>
        <translation>幫助</translation>
    </message>
    <message>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <source>Open...</source>
        <translation>開啟…</translation>
    </message>
    <message>
        <source>Open recent...</source>
        <translation>開啟最近…</translation>
    </message>
    <message>
        <source>Save as...</source>
        <translation>另存為…</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>匯出音訊…</translation>
    </message>
    <message>
        <source>Export MusicXML...</source>
        <translation>匯出 MusicXML…</translation>
    </message>
    <message>
        <source>Transcribe Audio...</source>
        <translation>轉錄音訊…</translation>
    </message>
    <message>
        <source>Turn a recording (wav, mp3, ...) into MIDI on this PC</source>
        <translation>在本機將錄音（wav、mp3…）轉換為 MIDI</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it cannot transcribe recordings</source>
        <translation>此版本的編輯器無法在本機執行模型，因此無法轉錄錄音</translation>
    </message>
    <message>
        <source>Create PR...</source>
        <translation>建立 PR…</translation>
    </message>
    <message>
        <source>Create a shareable PR from the current file&apos;s latest commit — copy as token or save as bundle file.</source>
        <translation>從當前檔案的最新提交建立一個可共享的 PR — 可複製為令牌或儲存為 bundle 檔案。</translation>
    </message>
    <message>
        <source>Save first</source>
        <translation>請先儲存</translation>
    </message>
    <message>
        <source>Save the file first — collaboration history is stored in a sidecar next to the .mid on disk.</source>
        <translation>請先儲存檔案 — 協作歷史會存放在 .mid 同目錄下的附屬檔案中。</translation>
    </message>
    <message>
        <source>Could not initialize collaboration</source>
        <translation>無法初始化協作</translation>
    </message>
    <message>
        <source>Could not write the collaboration sidecar. Check directory permissions for the folder containing the MIDI file.</source>
        <translation>無法寫入協作附屬檔案。請檢查 MIDI 檔案所在資料夾的目錄許可權。</translation>
    </message>
    <message>
        <source>Compact history...</source>
        <translation>壓縮歷史…</translation>
    </message>
    <message>
        <source>Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved.</source>
        <translation>從較舊的提交中剔除差異資料，以縮小附屬檔案。作者、提交資訊與雜湊鏈都會保留。</translation>
    </message>
    <message>
        <source>Compact collaboration history?</source>
        <translation>壓縮協作歷史？</translation>
    </message>
    <message>
        <source>This strips diff data (hunks) from commits older than the last %1.

Author, message, and hash chain are preserved — only the bulky before/after event arrays are dropped. This is one-way: removed hunks cannot be restored.

Continue?</source>
        <translation>這會從最近 %1 次之前的提交中剔除差異資料（hunk）。

作者、提交資訊與雜湊鏈都會保留 — 只丟棄體積較大的前後事件陣列。此操作不可逆：被移除的 hunk 無法恢復。

繼續？</translation>
    </message>
    <message>
        <source>Compact history</source>
        <translation>壓縮歷史</translation>
    </message>
    <message>
        <source>No older commits had hunk data — nothing to compact.</source>
        <translation>沒有較舊提交包含 hunk 資料 — 無需壓縮。</translation>
    </message>
    <message>
        <source>Import PR...</source>
        <translation>匯入 PR…</translation>
    </message>
    <message>
        <source>Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging.</source>
        <translation>匯入 PR bundle 檔案（.midiedit-pr.json），並在合併前審閱其 hunk。</translation>
    </message>
    <message>
        <source>Import PR bundle</source>
        <translation>匯入 PR bundle</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)</source>
        <translation>MidiEditor PR bundle (*.midiedit-pr.json);;所有檔案 (*.*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>匯入失敗</translation>
    </message>
    <message>
        <source>Could not load the PR bundle.

%1</source>
        <translation>無法載入 PR bundle。

%1</translation>
    </message>
    <message>
        <source>This file hasn&apos;t been saved yet. Save it first — &quot;work on a copy when hosting&quot; needs the original on disk to base the copy off.</source>
        <translation>此檔案尚未儲存。請先儲存 — “託管時在副本上工作”需要磁碟上的原始檔案作為副本基礎。</translation>
    </message>
    <message>
        <source>Could not write the session copy to %1. The session has not started.</source>
        <translation>無法將會話副本寫入 %1。會話未啟動。</translation>
    </message>
    <message>
        <source>Wrote the session copy to %1 but couldn&apos;t open it. Try opening it manually.</source>
        <translation>已將會話副本寫入 %1，但無法開啟。請嘗試手動開啟。</translation>
    </message>
    <message>
        <source>Hosting on a copy: %1 (original unchanged)</source>
        <translation>已在副本上託管：%1（原始檔案未改動）</translation>
    </message>
    <message>
        <source>How should peers be able to edit?</source>
        <translation>協作者應如何編輯？</translation>
    </message>
    <message>
        <source>Edit mode: every peer can edit and broadcast changes (the original co-editing behaviour).

Show mode: only you can edit; other peers see your edits live but cannot contribute. The hat (= editing rights) can be passed to a peer later, one at a time. Useful for tutorials, demos, and walkthroughs.</source>
        <translation>編輯模式：每位協作者都可編輯並廣播更改（原有的共同編輯行為）。

演示模式：只有你能編輯；其他協作者可實時看到你的編輯，但不能參與。之後可以把“帽子”（編輯權）轉交給某位協作者，一次一位。適合教程、演示和講解。</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>演示</translation>
    </message>
    <message>
        <source>Start LAN Live Session...</source>
        <translation>開始區域網實時會話…</translation>
    </message>
    <message>
        <source>Host a real-time co-editing session for peers on the same local network.</source>
        <translation>與同一區域網內的協作者進行實時共同編輯。</translation>
    </message>
    <message>
        <source>LAN Live Session</source>
        <translation>區域網實時會話</translation>
    </message>
    <message>
        <source>Open a MIDI file first — there&apos;s nothing to sync yet.</source>
        <translation>請先開啟一個 MIDI 檔案 — 目前沒有可同步的內容。</translation>
    </message>
    <message>
        <source>Could not start the LAN session (TCP port or multicast bind failed).</source>
        <translation>無法啟動區域網會話（TCP 埠或組播繫結失敗）。</translation>
    </message>
    <message>
        <source>Join LAN Live Session...</source>
        <translation>加入區域網實時會話…</translation>
    </message>
    <message>
        <source>Connect to a peer on the same local network using their pairing code.</source>
        <translation>使用配對碼連線同一區域網內的協作者。</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot; — your currently loaded file is not touched.
Choosing No ends the session.</source>
        <translation>主持人想分享此 MIDI 檔案：

%1

是否開啟？它會以“&lt;name&gt;_shared.mid”儲存到你的共享資料夾 — 你當前載入的檔案不受影響。
選擇“否”將結束會話。</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file with you:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot;.
Choosing No ends the session — there&apos;s nothing to edit without a file.</source>
        <translation>主持人想與你分享此 MIDI 檔案：

%1

是否開啟？它會以“&lt;name&gt;_shared.mid”儲存到你的共享資料夾。
選擇“否”將結束會話 — 沒有檔案就無從編輯。</translation>
    </message>
    <message>
        <source>Could not write the received MIDI to %1.</source>
        <translation>無法將收到的 MIDI 寫入 %1。</translation>
    </message>
    <message>
        <source>Could not open the received MIDI file. The session has been ended.</source>
        <translation>無法開啟收到的 MIDI 檔案。會話已結束。</translation>
    </message>
    <message>
        <source>Opened local copy of session file before connecting</source>
        <translation>連線前已開啟會話檔案的本地副本</translation>
    </message>
    <message>
        <source>Leave Live Session</source>
        <translation>離開實時會話</translation>
    </message>
    <message>
        <source>End the current Live Session.</source>
        <translation>結束當前實時會話。</translation>
    </message>
    <message>
        <source>Leave Local Live Session</source>
        <translation>離開本地實時會話</translation>
    </message>
    <message>
        <source>End the current Local Live Session.</source>
        <translation>結束當前本地實時會話。</translation>
    </message>
    <message>
        <source>Leave Online Live Session</source>
        <translation>離開線上實時會話</translation>
    </message>
    <message>
        <source>End the current Online Live Session.</source>
        <translation>結束當前線上實時會話。</translation>
    </message>
    <message>
        <source>Start WAN Live Session…</source>
        <translation>開始網際網路實時會話…</translation>
    </message>
    <message>
        <source>Host a live session over the internet — share a 4-character code with one peer to connect.</source>
        <translation>透過網際網路主持實時會話 — 與一位協作者共享 4 位程式碼即可連線。</translation>
    </message>
    <message>
        <source>Checking rendezvous…</source>
        <translation>正在檢查會合服務…</translation>
    </message>
    <message>
        <source>Could not reach the rendezvous service.

Reason: %1
URL:    %2

Open Settings → Collaboration → WAN Live Session — rendezvous to switch to a different URL or clear the field to use the bundled default.</source>
        <translation>無法連線會合服務。

原因：%1
URL：    %2

開啟 設定 → 協作 → 網際網路實時會話 — 會合 可切換為其他 URL，或清空該欄位以使用內建預設值。</translation>
    </message>
    <message>
        <source>WAN Live Session</source>
        <translation>網際網路實時會話</translation>
    </message>
    <message>
        <source>Could not start the WAN session (transport setup failed).</source>
        <translation>無法啟動網際網路會話（傳輸設定失敗）。</translation>
    </message>
    <message>
        <source>Join WAN Live Session…</source>
        <translation>加入網際網路實時會話…</translation>
    </message>
    <message>
        <source>Connect to a peer over the internet using the 4-character code they shared with you.</source>
        <translation>使用對方分享的 4 位程式碼，透過網際網路連線協作者。</translation>
    </message>
    <message>
        <source>Join WAN Live Session</source>
        <translation>加入網際網路實時會話</translation>
    </message>
    <message>
        <source>Pause incoming live edits for review</source>
        <translation>暫停接收實時編輯以便審閱</translation>
    </message>
    <message>
        <source>Queue incoming live edits (LAN and WAN) instead of applying them immediately. Use &apos;Review pending live edits…&apos; to inspect and apply.</source>
        <translation>將收到的實時編輯（區域網和網際網路）排隊，而不是立即應用。使用“審閱待處理的實時編輯…”進行檢查並應用。</translation>
    </message>
    <message>
        <source>Review pending live edits…</source>
        <translation>審閱待處理的實時編輯…</translation>
    </message>
    <message>
        <source>Open the cherry-pick review dialog for incoming live edits (LAN or WAN) that have been paused.</source>
        <translation>開啟揀選式審閱對話方塊，檢視已暫停的實時編輯（區域網或網際網路）。</translation>
    </message>
    <message>
        <source>Review pending live edits</source>
        <translation>審閱待處理的實時編輯</translation>
    </message>
    <message>
        <source>No queued live edits to review.</source>
        <translation>沒有待審閱的排隊實時編輯。</translation>
    </message>
    <message>
        <source>Open a MIDI file first.</source>
        <translation>請先開啟一個 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Switch session mode</source>
        <translation>切換會話模式</translation>
    </message>
    <message>
        <source>Host-only: flip the active session between Edit (everyone edits) and Show (you become the presenter, others watch). Useful for ad-hoc demos in the middle of a co-edit session.</source>
        <translation>僅主持人：在當前會話的“編輯”（所有人可編輯）與“演示”（你成為演示者，其他人觀看）之間切換。適合共同編輯過程中臨時演示。</translation>
    </message>
    <message>
        <source>Pass the hat to...</source>
        <translation>將編輯權交給…</translation>
    </message>
    <message>
        <source>Show Mode: hand editing rights to a peer. Only the current presenter can transfer the hat.</source>
        <translation>演示模式：把編輯權交給某位協作者。只有當前演示者才能轉交。</translation>
    </message>
    <message>
        <source>Pass the hat</source>
        <translation>轉交編輯權</translation>
    </message>
    <message>
        <source>No peers are currently connected to pass the hat to.</source>
        <translation>當前沒有已連線的協作者可轉交編輯權。</translation>
    </message>
    <message>
        <source>Choose a peer to hand editing rights to:</source>
        <translation>選擇要移交編輯權的協作者：</translation>
    </message>
    <message>
        <source>Yield the hat</source>
        <translation>交還編輯權</translation>
    </message>
    <message>
        <source>Show Mode: hand the hat back to the host without picking a specific successor. Useful when you&apos;re done presenting and have no particular next presenter in mind.</source>
        <translation>演示模式：把編輯權交還主持人，無需指定繼任者。適合演示完畢且沒有特定下一位演示者時。</translation>
    </message>
    <message>
        <source>Request the hat</source>
        <translation>請求編輯權</translation>
    </message>
    <message>
        <source>Show Mode: ask the current presenter for editing rights. They will see a prompt and can accept or decline.</source>
        <translation>演示模式：向當前演示者申請編輯權。對方會看到提示，可接受或拒絕。</translation>
    </message>
    <message>
        <source>Hat request sent to the presenter.</source>
        <translation>編輯權請求已傳送給演示者。</translation>
    </message>
    <message>
        <source>Take the hat</source>
        <translation>收回編輯權</translation>
    </message>
    <message>
        <source>Show Mode: host privilege — reclaim the hat when the current presenter has stopped responding.</source>
        <translation>演示模式：主持人許可權 — 噹噹前演示者無響應時收回編輯權。</translation>
    </message>
    <message>
        <source>Hat request</source>
        <translation>編輯權請求</translation>
    </message>
    <message>
        <source>%1 is requesting the hat.</source>
        <translation>%1 正在請求編輯權。</translation>
    </message>
    <message>
        <source>Accept to hand them editing rights, or decline to keep the hat.</source>
        <translation>接受以移交編輯權，或拒絕以保留編輯權。</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Decline</source>
        <translation>拒絕</translation>
    </message>
    <message>
        <source>Hat request from %1 declined.</source>
        <translation>已拒絕來自 %1 的編輯權請求。</translation>
    </message>
    <message>
        <source>Host took the hat (presenter was silent).</source>
        <translation>主持人收回了編輯權（演示者無響應）。</translation>
    </message>
    <message>
        <source>Presenter yielded the hat back to %1.</source>
        <translation>演示者已將編輯權交還給 %1。</translation>
    </message>
    <message>
        <source>Hat is now held by %1.</source>
        <translation>編輯權現在由 %1 持有。</translation>
    </message>
    <message>
        <source>Older peer connected</source>
        <translation>較舊版本的協作者已連線</translation>
    </message>
    <message>
        <source>Peer %1 is on an older build (pre-%2).

They will not see chat messages, Show Mode locks, or version warnings on their side. Their local edits won&apos;t reach the rest of the session if you&apos;re in Show Mode.

Consider asking them to update and reconnect.</source>
        <translation>協作者 %1 使用的是較舊版本（%2 之前）。

對方將看不到聊天訊息、演示模式鎖定或版本警告。如果你處於演示模式，對方的本地編輯不會同步到會話中的其他人。

建議請對方更新後重新連線。</translation>
    </message>
    <message>
        <source>Peer %1 is on v%2 — you are on v%3. Some features may behave differently between the two builds.</source>
        <translation>協作者 %1 使用 v%2 — 你使用 v%3。兩個版本之間部分功能可能表現不同。</translation>
    </message>
    <message>
        <source>Host is on v%1 — you are on v%2. Some features may behave differently between the two builds.</source>
        <translation>主持人使用 v%1 — 你使用 v%2。兩個版本之間部分功能可能表現不同。</translation>
    </message>
    <message>
        <source>Host is on an older build</source>
        <translation>主持人版本較舊</translation>
    </message>
    <message>
        <source>Host is on an older build (pre-%1).

Chat and Show Mode features won&apos;t work — they also can&apos;t see any warnings on their side.

Ask them to update and rejoin to get the full experience.</source>
        <translation>主持人使用的是較舊版本（%1 之前）。

聊天與演示模式功能將不可用 — 對方也看不到任何警告。

請對方更新並重新加入，以獲得完整體驗。</translation>
    </message>
    <message>
        <source>Switch to Edit mode</source>
        <translation>切換到編輯模式</translation>
    </message>
    <message>
        <source>Switch to Show mode</source>
        <translation>切換到演示模式</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>復原</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全選</translation>
    </message>
    <message>
        <source>Select all visible events</source>
        <translation>選擇所有可見事件</translation>
    </message>
    <message>
        <source>Select all events from channel...</source>
        <translation>選擇通道中的所有事件…</translation>
    </message>
    <message>
        <source>Select all events from track...</source>
        <translation>選擇軌道中的所有事件…</translation>
    </message>
    <message>
        <source>Navigate selection up</source>
        <translation>向上移動選擇</translation>
    </message>
    <message>
        <source>Navigate selection down</source>
        <translation>向下移動選擇</translation>
    </message>
    <message>
        <source>Navigate selection left</source>
        <translation>向左移動選擇</translation>
    </message>
    <message>
        <source>Navigate selection right</source>
        <translation>向右移動選擇</translation>
    </message>
    <message>
        <source>Copy events</source>
        <translation>複製事件</translation>
    </message>
    <message>
        <source>Paste events</source>
        <translation>貼上事件</translation>
    </message>
    <message>
        <source>Paste events at cursor position</source>
        <translation>在游標位置貼上事件</translation>
    </message>
    <message>
        <source>Paste to track...</source>
        <translation>貼上到軌道…</translation>
    </message>
    <message>
        <source>Paste to channel...</source>
        <translation>貼上到通道…</translation>
    </message>
    <message>
        <source>Paste options...</source>
        <translation>貼上選項…</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>保留通道</translation>
    </message>
    <message>
        <source>Paste Special...</source>
        <translation>選擇性貼上…</translation>
    </message>
    <message>
        <source>Choose how to map cross-instance clipboard tracks/channels</source>
        <translation>選擇如何對映跨例項剪貼簿中的軌道/通道</translation>
    </message>
    <message>
        <source>Ask MidiPilot...</source>
        <translation>詢問 MidiPilot…</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Current tool...</source>
        <translation>當前工具…</translation>
    </message>
    <message>
        <source>Tweak...</source>
        <translation>微調…</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>時間</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation>開始時間</translation>
    </message>
    <message>
        <source>End time</source>
        <translation>結束時間</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>音符</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>數值</translation>
    </message>
    <message>
        <source>Small decrease</source>
        <translation>小幅減小</translation>
    </message>
    <message>
        <source>Small increase</source>
        <translation>小幅增大</translation>
    </message>
    <message>
        <source>Medium decrease</source>
        <translation>中幅減小</translation>
    </message>
    <message>
        <source>Medium increase</source>
        <translation>中幅增大</translation>
    </message>
    <message>
        <source>Large decrease</source>
        <translation>大幅減小</translation>
    </message>
    <message>
        <source>Large increase</source>
        <translation>大幅增大</translation>
    </message>
    <message>
        <source>Note Duration...</source>
        <translation>音符時值…</translation>
    </message>
    <message>
        <source>Drag Mode</source>
        <translation>拖動模式</translation>
    </message>
    <message>
        <source>Whole Note (1/1)</source>
        <translation>全音符（1/1）</translation>
    </message>
    <message>
        <source>Half Note (1/2)</source>
        <translation>二分音符（1/2）</translation>
    </message>
    <message>
        <source>Quarter Note (1/4)</source>
        <translation>四分音符（1/4）</translation>
    </message>
    <message>
        <source>8th Note (1/8)</source>
        <translation>八分音符（1/8）</translation>
    </message>
    <message>
        <source>16th Note (1/16)</source>
        <translation>十六分音符（1/16）</translation>
    </message>
    <message>
        <source>32nd Note (1/32)</source>
        <translation>三十二分音符（1/32）</translation>
    </message>
    <message>
        <source>64th Note (1/64)</source>
        <translation>六十四分音符（1/64）</translation>
    </message>
    <message>
        <source>Triplet (1/3)</source>
        <translation>三連音（1/3）</translation>
    </message>
    <message>
        <source>Quintuplet (1/5)</source>
        <translation>五連音（1/5）</translation>
    </message>
    <message>
        <source>Sextuplet (1/6)</source>
        <translation>六連音（1/6）</translation>
    </message>
    <message>
        <source>Septuplet (1/7)</source>
        <translation>七連音（1/7）</translation>
    </message>
    <message>
        <source>Nonuplet (1/9)</source>
        <translation>九連音（1/9）</translation>
    </message>
    <message>
        <source>8th Triplet (1/12)</source>
        <translation>八分三連音（1/12）</translation>
    </message>
    <message>
        <source>16th Triplet (1/24)</source>
        <translation>十六分三連音（1/24）</translation>
    </message>
    <message>
        <source>32nd Triplet (1/48)</source>
        <translation>三十二分三連音（1/48）</translation>
    </message>
    <message>
        <source>Remove events</source>
        <translation>刪除事件</translation>
    </message>
    <message>
        <source>Remove selected events</source>
        <translation>刪除所選事件</translation>
    </message>
    <message>
        <source>Equalize selection</source>
        <translation>均衡所選</translation>
    </message>
    <message>
        <source>Glue notes (same channel)</source>
        <translation>粘連音符（同通道）</translation>
    </message>
    <message>
        <source>Glue notes (all channels)</source>
        <translation>粘連音符（所有通道）</translation>
    </message>
    <message>
        <source>Delete overlaps</source>
        <translation>刪除重疊</translation>
    </message>
    <message>
        <source>Strum selection</source>
        <translation>掃弦所選</translation>
    </message>
    <message>
        <source>Check FFXIV Playability...</source>
        <translation>檢查 FFXIV 可演奏性…</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load...</source>
        <translation>自動適配聲部負載…</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer...</source>
        <translation>FFXIV 音色庫均衡器…</translation>
    </message>
    <message>
        <source>Lyrics...</source>
        <translation>歌詞…</translation>
    </message>
    <message>
        <source>Import Lyrics (SRT)...</source>
        <translation>匯入歌詞（SRT）…</translation>
    </message>
    <message>
        <source>Import Lyrics (Text)...</source>
        <translation>匯入歌詞（文字）…</translation>
    </message>
    <message>
        <source>Sync Lyrics (Tap-to-Sync)...</source>
        <translation>同步歌詞（點選對時）…</translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)...</source>
        <translation>匯入歌詞（LRC）…</translation>
    </message>
    <message>
        <source>Export Lyrics (SRT)...</source>
        <translation>匯出歌詞（SRT）…</translation>
    </message>
    <message>
        <source>Export Lyrics (LRC)...</source>
        <translation>匯出歌詞（LRC）…</translation>
    </message>
    <message>
        <source>Embed Lyrics in MIDI</source>
        <translation>將歌詞嵌入 MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>清除所有歌詞</translation>
    </message>
    <message>
        <source>Tempo Tools</source>
        <translation>速度工具</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>轉換速度並保持時長…</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精簡速度對映…</translation>
    </message>
    <message>
        <source>Quantify selection</source>
        <translation>量化所選</translation>
    </message>
    <message>
        <source>Quantization fractions...</source>
        <translation>量化分數…</translation>
    </message>
    <message>
        <source>Regular Notes</source>
        <translation>普通音符</translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>全音符</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>二分音符</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>四分音符</translation>
    </message>
    <message>
        <source>32nd note</source>
        <translation>三十二分音符</translation>
    </message>
    <message>
        <source>Triplets</source>
        <translation>三連音</translation>
    </message>
    <message>
        <source>Whole note triplets</source>
        <translation>全音符三連音</translation>
    </message>
    <message>
        <source>Half note triplets</source>
        <translation>二分音符三連音</translation>
    </message>
    <message>
        <source>Quarter note triplets</source>
        <translation>四分音符三連音</translation>
    </message>
    <message>
        <source>8th note triplets</source>
        <translation>八分音符三連音</translation>
    </message>
    <message>
        <source>16th note triplets</source>
        <translation>十六分音符三連音</translation>
    </message>
    <message>
        <source>32nd note triplets</source>
        <translation>三十二分音符三連音</translation>
    </message>
    <message>
        <source>Other Tuplets</source>
        <translation>其他連音</translation>
    </message>
    <message>
        <source>Quintuplets</source>
        <translation>五連音</translation>
    </message>
    <message>
        <source>Quarter quintuplets</source>
        <translation>四分音符五連音</translation>
    </message>
    <message>
        <source>8th quintuplets</source>
        <translation>八分音符五連音</translation>
    </message>
    <message>
        <source>16th quintuplets</source>
        <translation>十六分音符五連音</translation>
    </message>
    <message>
        <source>Sextuplets</source>
        <translation>六連音</translation>
    </message>
    <message>
        <source>Quarter sextuplets</source>
        <translation>四分音符六連音</translation>
    </message>
    <message>
        <source>8th sextuplets</source>
        <translation>八分音符六連音</translation>
    </message>
    <message>
        <source>Dotted Notes</source>
        <translation>附點音符</translation>
    </message>
    <message>
        <source>Dotted quarter notes</source>
        <translation>附點四分音符</translation>
    </message>
    <message>
        <source>Dotted 8th notes</source>
        <translation>附點八分音符</translation>
    </message>
    <message>
        <source>Quantify tuplet</source>
        <translation>量化連音</translation>
    </message>
    <message>
        <source>Repeat tuplet quantization</source>
        <translation>重複連音量化</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>移調所選</translation>
    </message>
    <message>
        <source>Transpose octave up</source>
        <translation>升高八度</translation>
    </message>
    <message>
        <source>Transpose octave down</source>
        <translation>降低八度</translation>
    </message>
    <message>
        <source>Remove events from channel...</source>
        <translation>刪除通道中的事件…</translation>
    </message>
    <message>
        <source>Move events to channel...</source>
        <translation>將事件移動到通道…</translation>
    </message>
    <message>
        <source>Move events to track...</source>
        <translation>將事件移動到軌道…</translation>
    </message>
    <message>
        <source>Copy events to channel...</source>
        <translation>將事件複製到通道…</translation>
    </message>
    <message>
        <source>Copy events to track...</source>
        <translation>將事件複製到軌道…</translation>
    </message>
    <message>
        <source>Set file duration</source>
        <translation>設定檔案時長</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>吸附</translation>
    </message>
    <message>
        <source>Zoom...</source>
        <translation>縮放…</translation>
    </message>
    <message>
        <source>Horizontal out</source>
        <translation>水平縮小</translation>
    </message>
    <message>
        <source>Horizontal in</source>
        <translation>水平放大</translation>
    </message>
    <message>
        <source>Vertical out</source>
        <translation>垂直縮小</translation>
    </message>
    <message>
        <source>Vertical in</source>
        <translation>垂直放大</translation>
    </message>
    <message>
        <source>Restore default zoom</source>
        <translation>恢復預設縮放</translation>
    </message>
    <message>
        <source>Zoom to fit</source>
        <translation>縮放至適應</translation>
    </message>
    <message>
        <source>Reset view</source>
        <translation>重置檢視</translation>
    </message>
    <message>
        <source>Reset zoom, scroll position, and cursor to defaults</source>
        <translation>將縮放、滾動位置和游標重置為預設值</translation>
    </message>
    <message>
        <source>Compare View (side by side)</source>
        <translation>對比檢視（並排）</translation>
    </message>
    <message>
        <source>Show another open document next to the editor for comparison</source>
        <translation>在編輯器旁顯示另一個已開啟的文件以便對比</translation>
    </message>
    <message>
        <source>Show the Song Plan tab: a whole song from a description</source>
        <translation>顯示「歌曲規劃」標籤頁：用一段描述生成整首歌曲</translation>
    </message>
    <message>
        <source>Show the MidiCreator tab: continue, compose and re-pitch with MIDI models</source>
        <translation>顯示「MidiCreator」標籤頁：用 MIDI 模型續寫、創作和重新音高</translation>
    </message>
    <message>
        <source>Show the Transcribe tab: a recording to MIDI on this PC</source>
        <translation>顯示「轉錄」標籤頁：在本機將錄音轉換為 MIDI</translation>
    </message>
    <message>
        <source>Show the Monitor tab: processor, memory and graphics card, and what local models use</source>
        <translation>顯示「監視器」標籤頁：處理器、記憶體、顯示卡，以及本地模型的佔用情況</translation>
    </message>
    <message>
        <source>Lyric Timeline</source>
        <translation>歌詞時間軸</translation>
    </message>
    <message>
        <source>Toggle Lyric Timeline panel (Ctrl+L)</source>
        <translation>顯示/隱藏歌詞時間軸面板（Ctrl+L）</translation>
    </message>
    <message>
        <source>Show FFXIV Voice Lane</source>
        <translation>顯示 FFXIV 聲部軌道</translation>
    </message>
    <message>
        <source>Always show the voice-load graph beneath the piano roll.
Plots the simultaneous voice count vs the FFXIV 16-voice ceiling.</source>
        <translation>始終在鋼琴捲簾下方顯示聲部負載圖。
繪製同時發聲數與 FFXIV 16 聲部上限的對比。</translation>
    </message>
    <message>
        <source>Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode</source>
        <translation>在 FFXIV 音色庫模式下自動顯示 FFXIV 聲部軌道</translation>
    </message>
    <message>
        <source>When enabled, the FFXIV Voice Lane appears automatically while
FFXIV SoundFont Mode is on and hides again when you turn it off.
Independent of the explicit &quot;Show FFXIV Voice Lane&quot; toggle above.</source>
        <translation>啟用後，當 FFXIV 音色庫模式開啟時自動顯示 FFXIV 聲部軌道，
關閉時再次隱藏。
與上方顯式的“顯示 FFXIV 聲部軌道”開關相互獨立。</translation>
    </message>
    <message>
        <source>Colors...</source>
        <translation>顏色…</translation>
    </message>
    <message>
        <source>From channels</source>
        <translation>按通道</translation>
    </message>
    <message>
        <source>From tracks</source>
        <translation>按軌道</translation>
    </message>
    <message>
        <source>Raster...</source>
        <translation>網格…</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>16th sextuplets</source>
        <translation>十六分音符六連音</translation>
    </message>
    <message>
        <source>Septuplets</source>
        <translation>七連音</translation>
    </message>
    <message>
        <source>Quarter septuplets</source>
        <translation>四分音符七連音</translation>
    </message>
    <message>
        <source>8th septuplets</source>
        <translation>八分音符七連音</translation>
    </message>
    <message>
        <source>16th septuplets</source>
        <translation>十六分音符七連音</translation>
    </message>
    <message>
        <source>Dotted half notes</source>
        <translation>附點二分音符</translation>
    </message>
    <message>
        <source>Double dotted quarters</source>
        <translation>雙附點四分音符</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>暫停</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>錄製</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Back to begin</source>
        <translation>回到開頭</translation>
    </message>
    <message>
        <source>Previous measure</source>
        <translation>上一小節</translation>
    </message>
    <message>
        <source>Next measure</source>
        <translation>下一小節</translation>
    </message>
    <message>
        <source>Previous marker</source>
        <translation>上一個標記</translation>
    </message>
    <message>
        <source>Next marker</source>
        <translation>下一個標記</translation>
    </message>
    <message>
        <source>Playback speed...</source>
        <translation>播放速度…</translation>
    </message>
    <message>
        <source>Lock screen while playing</source>
        <translation>播放時鎖定介面</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>節拍器</translation>
    </message>
    <message>
        <source>Piano emulation</source>
        <translation>鋼琴模擬</translation>
    </message>
    <message>
        <source>Connect Midi In/Out</source>
        <translation>連線 MIDI 輸入/輸出</translation>
    </message>
    <message>
        <source>Midi panic</source>
        <translation>MIDI 緊急停止</translation>
    </message>
    <message>
        <source>About MidiEditor</source>
        <translation>關於 MidiEditor</translation>
    </message>
    <message>
        <source>Manual</source>
        <translation>使用手冊</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>檢查更新</translation>
    </message>
    <message>
        <source>WebRTC STUN Test (debug)</source>
        <translation>WebRTC STUN 測試（除錯）</translation>
    </message>
    <message>
        <source>WebRTC STUN Test</source>
        <translation>WebRTC STUN 測試</translation>
    </message>
    <message>
        <source>ICE gathering started. Watch the log for &apos;midieditor.collab.rtc.smoke&apos; entries — a candidate with &apos;typ srflx&apos; confirms STUN works.</source>
        <translation>ICE 收集已開始。請在日誌中檢視 &apos;midieditor.collab.rtc.smoke&apos; 條目 — 出現 &apos;typ srflx&apos; 的候選即表示 STUN 工作正常。</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test (debug)</source>
        <translation>WebRTC 環回測試（除錯）</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test</source>
        <translation>WebRTC 環回測試</translation>
    </message>
    <message>
        <source>Two in-process transports started. Watch the log — look for &apos;ROUND-TRIP COMPLETE&apos; confirming framed messages flow bidirectionally over DTLS.</source>
        <translation>已啟動兩個程序內傳輸。請檢視日誌 — 出現 &apos;ROUND-TRIP COMPLETE&apos; 即表示分幀訊息可透過 DTLS 雙向傳輸。</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>自動更新</translation>
    </message>
    <message>
        <source>No downloadable ZIP found in this release.
Opening the release page instead.</source>
        <translation>此版本中沒有可下載的 ZIP。
改為開啟版本釋出頁面。</translation>
    </message>
    <message>
        <source>Update Scheduled</source>
        <translation>已安排更新</translation>
    </message>
    <message>
        <source>The update will be applied when you close the application.</source>
        <translation>關閉應用程式後將應用此更新。</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>下載失敗</translation>
    </message>
    <message>
        <source>Update Check</source>
        <translation>更新檢查</translation>
    </message>
    <message>
        <source>You are using the latest version.</source>
        <translation>你正在使用最新版本。</translation>
    </message>
    <message>
        <source>Update Check Failed</source>
        <translation>更新檢查失敗</translation>
    </message>
    <message>
        <source>Could not check for updates: %1</source>
        <translation>無法檢查更新：%1</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>貼上</translation>
    </message>
    <message>
        <source>Thin Tempo Map</source>
        <translation>精簡速度對映</translation>
    </message>
    <message>
        <source>This file&apos;s tempo map already holds a single event - there is nothing to thin.</source>
        <translation>此檔案的速度對映只有一個事件 — 無需精簡。</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> 毫秒</translation>
    </message>
    <message>
        <source>How far any point of the piece may end up from where it was when the file was opened. Smaller keeps more tempo events, larger keeps fewer.</source>
        <translation>樂曲中任意一點相對檔案開啟時位置的允許偏移量。數值越小保留的速度事件越多，越大保留的越少。</translation>
    </message>
    <message>
        <source>Allowed timing shift:</source>
        <translation>允許的時值偏移：</translation>
    </message>
    <message>
        <source>Nothing to remove at this setting - every tempo event is carrying part of the timing.</source>
        <translation>在當前設定下沒有可移除的事件 — 每個速度事件都承載著一部分時值。</translation>
    </message>
    <message>
        <source>Tempo map unchanged - every event carries part of the timing.</source>
        <translation>速度對映未更改 — 每個事件都承載著一部分時值。</translation>
    </message>
    <message>
        <source>Quantify events</source>
        <translation>量化事件</translation>
    </message>
    <message>
        <source>Undo %1 | ~%2 MB</source>
        <translation>復原 %1 | 約 %2 MB</translation>
    </message>
    <message>
        <source>Import Lyrics</source>
        <translation>匯入歌詞</translation>
    </message>
    <message>
        <source>Import SRT Lyrics</source>
        <translation>匯入 SRT 歌詞</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt);;All Files (*)</source>
        <translation>SRT 字幕檔案 (*.srt);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>Sync Lyrics</source>
        <translation>同步歌詞</translation>
    </message>
    <message>
        <source>No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text).</source>
        <translation>沒有可同步的歌詞。請先使用“匯入歌詞（SRT）”或“匯入歌詞（文字）”。</translation>
    </message>
    <message>
        <source>Export Lyrics</source>
        <translation>匯出歌詞</translation>
    </message>
    <message>
        <source>No lyrics to export.</source>
        <translation>沒有可匯出的歌詞。</translation>
    </message>
    <message>
        <source>Export SRT Lyrics</source>
        <translation>匯出 SRT 歌詞</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt)</source>
        <translation>SRT 字幕檔案 (*.srt)</translation>
    </message>
    <message>
        <source>Failed to export lyrics to SRT file.</source>
        <translation>無法將歌詞匯出到 SRT 檔案。</translation>
    </message>
    <message>
        <source>Import LRC Lyrics</source>
        <translation>匯入 LRC 歌詞</translation>
    </message>
    <message>
        <source>LRC Lyric Files (*.lrc)</source>
        <translation>LRC 歌詞檔案 (*.lrc)</translation>
    </message>
    <message>
        <source>No lyrics found in the LRC file.</source>
        <translation>LRC 檔案中未找到歌詞。</translation>
    </message>
    <message>
        <source>Export LRC Lyrics</source>
        <translation>匯出 LRC 歌詞</translation>
    </message>
    <message>
        <source>Failed to export lyrics to LRC file.</source>
        <translation>無法將歌詞匯出到 LRC 檔案。</translation>
    </message>
    <message>
        <source>Export MusicXML</source>
        <translation>匯出 MusicXML</translation>
    </message>
    <message>
        <source>Nothing to export — this file has no notes.</source>
        <translation>沒有可匯出的內容 — 此檔案沒有音符。</translation>
    </message>
    <message>
        <source>MusicXML (*.musicxml)</source>
        <translation>MusicXML (*.musicxml)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>無法寫入：
%1</translation>
    </message>
    <message>
        <source>Embed Lyrics</source>
        <translation>嵌入歌詞</translation>
    </message>
    <message>
        <source>No lyrics to embed.</source>
        <translation>沒有可嵌入的歌詞。</translation>
    </message>
    <message>
        <source>Clear Lyrics</source>
        <translation>清除歌詞</translation>
    </message>
    <message>
        <source>No lyrics to clear.</source>
        <translation>沒有可清除的歌詞。</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>匯出失敗</translation>
    </message>
    <message>
        <source>Could not prepare MIDI data for export.</source>
        <translation>無法準備用於匯出的 MIDI 資料。</translation>
    </message>
    <message>
        <source>Exporting audio...</source>
        <translation>正在匯出音訊…</translation>
    </message>
    <message>
        <source>Encoding MP3...</source>
        <translation>正在編碼 MP3…</translation>
    </message>
    <message>
        <source>Exporting SID audio...</source>
        <translation>正在匯出 SID 音訊…</translation>
    </message>
    <message>
        <source>Export Complete</source>
        <translation>匯出完成</translation>
    </message>
    <message>
        <source>Audio exported successfully to:
%1</source>
        <translation>音訊已成功匯出到：
%1</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>開啟</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <translation>開啟資料夾</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Failed to export audio to:
%1

Check that SoundFonts are loaded and the output path is writable.</source>
        <translation>無法匯出音訊到：
%1

請確認已載入音色庫，且輸出路徑可寫。</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message numerus="yes">
        <source>%n pending review</source>
        <comment>live session status: hunks waiting for review</comment>
        <translation>
            <numerusform>%n 個待審閱</numerusform>
        </translation>
    </message>
    <message>
        <source>🎩 PRESENTING</source>
        <translation>🎩 正在演示</translation>
    </message>
    <message>
        <source>👀 Watching %1</source>
        <translation>👀 正在觀看 %1</translation>
    </message>
    <message>
        <source>%1  •  %2</source>
        <comment>live session status: two parts of the label</comment>
        <translation>%1  •  %2</translation>
    </message>
    <message numerus="yes">
        <source>%1: hosting (%2) — %n peer(s)</source>
        <translation>
            <numerusform>%1：主持中（%2）— %n 個對端</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only the first of the %n files opens.</source>
        <translation>
            <numerusform>%n 個檔案中只開啟第一個。</numerusform>
        </translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files, and recordings for Transcribe.</source>
        <translation>編輯器可開啟 MIDI 檔案（.mid、.midi、.kar）、Guitar Pro、MusicXML、MuseScore、MML 和 SID 檔案，以及供「轉錄」使用的錄音。</translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files.</source>
        <translation>編輯器可開啟 MIDI 檔案（.mid、.midi、.kar）、Guitar Pro、MusicXML、MuseScore、MML 和 SID 檔案。</translation>
    </message>
    <message>
        <source>%1 v%2 - Untitled Document[*]</source>
        <translation>%1 v%2 - 未命名文件[*]</translation>
    </message>
    <message>
        <source>The file [%1] does not exist!</source>
        <translation>檔案 [%1] 不存在！</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Track name (Track %1)</source>
        <translation>軌道名稱（軌道 %1）</translation>
    </message>
    <message>
        <source>Split %1 into %2 (%3 moved)</source>
        <comment>split channels: channels, tracks, events</comment>
        <translation>將 %1 拆分為 %2（移動 %3）</translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n 個通道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation>
            <numerusform>%n 個事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n percussion track(s)</source>
        <comment>FFXIV drum split: created ...</comment>
        <translation>
            <numerusform>%n 條打擊樂軌道</numerusform>
        </translation>
    </message>
    <message>
        <source>FFXIV drum split: created %1</source>
        <translation>FFXIV 鼓組拆分：已建立 %1</translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, moved %n overlapping note(s)</source>
        <translation>
            <numerusform>FFXIV 鼓組拆分：已建立 %1，移動 %n 個重疊音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, removed %n overlapping note(s)</source>
        <translation>
            <numerusform>FFXIV 鼓組拆分：已建立 %1，移除 %n 個重疊音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Raw peak %1/16 voices in %n overflow range(s) - more notes sound at once than the game mixes; Auto-Fit can thin them</source>
        <translation>
            <numerusform>原始峰值 %1/16 聲部，%n 個溢位區間 — 同時發聲的音符數超過遊戲混音能力；「自動適配」可精簡它們</numerusform>
        </translation>
    </message>
    <message>
        <source>Channel %1: %2 notes/sec around tick %3 (cap %4) - the game drops notes above the rate; Auto-Fit&apos;s density thinning helps</source>
        <translation>通道 %1：tick %3 附近每秒 %2 個音符（上限 %4）— 遊戲會丟棄超過該速率的音符；自動適配的密度稀釋有所幫助</translation>
    </message>
    <message numerus="yes">
        <source>Spread %n event(s)</source>
        <translation>
            <numerusform>分散 %n 個事件</numerusform>
        </translation>
    </message>
    <message>
        <source>Note: %1</source>
        <translation>注意：%1</translation>
    </message>
    <message numerus="yes">
        <source>Stripped hunk data from %n commit(s).</source>
        <translation>
            <numerusform>已從 %n 個提交中剝離差異塊資料。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>%1 分音符</translation>
    </message>
    <message>
        <source>Toggle MidiPilot AI assistant panel (%1)</source>
        <translation>切換 MidiPilot AI 助手面板（%1）</translation>
    </message>
    <message>
        <source>Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, Transcribe and Monitor tabs (%1)</source>
        <translation>切換 MidiPilot 停靠面板 — AI 對話以及歌曲規劃、MidiCreator、轉錄和監視器標籤頁（%1）</translation>
    </message>
    <message numerus="yes">
        <source>Would keep &lt;b&gt;%1&lt;/b&gt; of %Ln event(s) (removing %2). Largest timing shift anywhere in the piece: %L3 ms, end of the file: %L4 ms.</source>
        <translation>
            <numerusform>將保留 %Ln 個事件中的 &lt;b&gt;%1&lt;/b&gt; 個（移除 %2）。全曲最大時值偏移：%L3 毫秒，檔案末尾：%L4 毫秒。</numerusform>
        </translation>
    </message>
    <message>
        <source>This tempo map has already been thinned in this session and sits %L1 ms away from the file as opened - the figures above count from there, not from now.</source>
        <translation>此速度對映在本次會話中已被精簡過，與開啟時的檔案相比偏移了 %L1 毫秒 — 上述數字是從那時算起，而不是從現在算起。</translation>
    </message>
    <message>
        <source>The piece is already further away than %L1 ms and the earlier thinning cannot be taken back from here - undo it first if the timing has to stay closer than that.</source>
        <translation>這首曲子已偏離超過 %L1 毫秒，之前的精簡無法從這裡撤回 — 如果時值必須保持更接近，請先復原它。</translation>
    </message>
    <message numerus="yes">
        <source>Tempo map thinned: %1 -&gt; %Ln event(s), largest timing shift %L2 ms from the file as opened.</source>
        <translation>
            <numerusform>速度對映已精簡：%1 -&gt; %Ln 個事件，與開啟時的檔案相比最大時值偏移 %L2 毫秒。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from SRT file.</source>
        <translation>
            <numerusform>已從 SRT 檔案匯入 %n 個歌詞塊。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric phrase(s).</source>
        <translation>
            <numerusform>已匯入 %n 個歌詞樂句。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to SRT file.</source>
        <translation>
            <numerusform>已將 %n 個歌詞塊匯出到 SRT 檔案。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from LRC file.</source>
        <translation>
            <numerusform>已從 LRC 檔案匯入 %n 個歌詞塊。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to LRC file.</source>
        <translation>
            <numerusform>已將 %n 個歌詞塊匯出到 LRC 檔案。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n part(s) to MusicXML: %1</source>
        <translation>
            <numerusform>已將 %n 個聲部匯出為 MusicXML：%1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Embedded %n lyric event(s) into the MIDI file.</source>
        <translation>
            <numerusform>已將 %n 個歌詞事件嵌入 MIDI 檔案。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Are you sure you want to remove all %n lyric block(s)?
This action can be undone with Ctrl+Z.</source>
        <translation>
            <numerusform>確定要移除全部 %n 個歌詞塊嗎？
此操作可用 Ctrl+Z 復原。</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove all events from channel %1</source>
        <translation>移除通道 %1 的所有事件</translation>
    </message>
    <message>
        <source>Move selected events to channel %1</source>
        <translation>將選中事件移動到通道 %1</translation>
    </message>
    <message>
        <source>Move selected events to track %1</source>
        <translation>將選中事件移動到軌道 %1</translation>
    </message>
    <message numerus="yes">
        <source>This file&apos;s tempo map holds &lt;b&gt;%Ln&lt;/b&gt; tempo event(s). Thinning keeps the events that carry the timing and drops the rest, so the music stays where it is while the editor and the game have far less to read. The timing shift is counted from the file as it was opened, so running this tool a second time cannot move the music twice.</source>
        <translation>
            <numerusform>此檔案的速度對映包含 &lt;b&gt;%Ln&lt;/b&gt; 個速度事件。精簡會保留承載時值的事件並丟棄其餘事件，因此音樂位置保持不變，而編輯器和遊戲需要讀取的內容大大減少。時值偏移以開啟時的檔案為基準計算，所以第二次執行此工具不會讓音樂再次移動。</numerusform>
        </translation>
    </message>
    <message>
        <source>Monitor</source>
        <comment>tab name: the resource monitor</comment>
        <translation>監視器</translation>
    </message>
    <message>
        <source>Sync</source>
        <comment>toggle: this view follows the left one</comment>
        <translation>同步</translation>
    </message>
    <message>
        <source>Split</source>
        <comment>verb: split the editor area</comment>
        <translation>拆分</translation>
    </message>
    <message>
        <source>Clone</source>
        <comment>verb: duplicate the document into a new tab</comment>
        <translation>克隆</translation>
    </message>
    <message>
        <source>Thin</source>
        <comment>verb: thin out the tempo map</comment>
        <translation>精簡</translation>
    </message>
    <message>
        <source>Single mode</source>
        <translation>單音模式</translation>
    </message>
    <message>
        <source>Free-hand mode</source>
        <translation>自由繪製模式</translation>
    </message>
    <message>
        <source>Line mode</source>
        <translation>直線模式</translation>
    </message>
    <message>
        <source>Action not yet implemented: %1</source>
        <extracomment>%1 = the identifier of an unknown toolbar action</extracomment>
        <translation>操作尚未實現：%1</translation>
    </message>
    <message>
        <source>● LIVE</source>
        <comment>live session status</comment>
        <translation>● 實時</translation>
    </message>
    <message>
        <source>● LIVE [%1]</source>
        <comment>live session status; %1 = Local or Online</comment>
        <translation>● 實時 [%1]</translation>
    </message>
    <message>
        <source>Music Files (%1 %2 %3 %4 %5 %6);;MIDI Files (%1);;Guitar Pro Files (%2);;MML Files (%3);;MusicXML Files (%4);;MuseScore Files (%5);;C64 SID Files (%6);;All Files (*)</source>
        <extracomment>the file type list of the Open dialog: names before the brackets, &quot;;;&quot; between the types; %1-%6 = the file patterns</extracomment>
        <translation>音樂檔案 (%1 %2 %3 %4 %5 %6);;MIDI 檔案 (%1);;Guitar Pro 檔案 (%2);;MML 檔案 (%3);;MusicXML 檔案 (%4);;MuseScore 檔案 (%5);;C64 SID 檔案 (%6);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>Success</source>
        <comment>Fix X|V Channels result: heading</comment>
        <translation>成功</translation>
    </message>
    <message>
        <source>Mode:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>模式：</translation>
    </message>
    <message>
        <source>Tracks processed:</source>
        <comment>Fix X|V Channels result</comment>
        <translation>已處理軌道：</translation>
    </message>
    <message>
        <source>Track</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>軌道</translation>
    </message>
    <message>
        <source>Instrument</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>樂器</translation>
    </message>
    <message>
        <source>Channel</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>通道</translation>
    </message>
    <message>
        <source>Program</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation>音色</translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; old program change(s)</source>
        <translation>
            <numerusform>已移除 &lt;b&gt;%n&lt;/b&gt; 箇舊音色切換事件</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; controller, pitch bend and aftertouch event(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>已移除 &lt;b&gt;%n&lt;/b&gt; 個控制器、彎音和觸後事件 — FFXIV 會忽略它們</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; SysEx message(s) - FFXIV ignores them</source>
        <translation>
            <numerusform>已移除 &lt;b&gt;%n&lt;/b&gt; 條 SysEx 訊息 — FFXIV 會忽略它們</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Moved the notes of &lt;b&gt;%n&lt;/b&gt; track(s) off guitar channels:</source>
        <translation>
            <numerusform>已將 &lt;b&gt;%n&lt;/b&gt; 條軌道的音符移出吉他通道：</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3 (new channel, was CH%4)</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels</extracomment>
        <translation>
            <numerusform>T%1 %2：%n 個音符 &amp;rarr; CH%3（新通道，原為 CH%4）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3</source>
        <translation>
            <numerusform>T%1 %2：%n 個音符 &amp;rarr; CH%3</numerusform>
        </translation>
    </message>
    <message>
        <source>No free channel left for these tracks - they still play on a guitar channel:</source>
        <translation>這些軌道沒有剩餘的空閒通道 — 它們仍在吉他通道上播放：</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel</extracomment>
        <translation>
            <numerusform>T%1 %2：%n 個音符位於 CH%3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted &lt;b&gt;%n&lt;/b&gt; mid-song guitar switch(es)</source>
        <translation>
            <numerusform>已插入 &lt;b&gt;%n&lt;/b&gt; 個曲中吉他切換</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Set the velocity of &lt;b&gt;%n&lt;/b&gt; note(s) to 127</source>
        <translation>
            <numerusform>已將 &lt;b&gt;%n&lt;/b&gt; 個音符的力度設為 127</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Renamed &lt;b&gt;%n&lt;/b&gt; track(s):</source>
        <translation>
            <numerusform>已重新命名 &lt;b&gt;%n&lt;/b&gt; 條軌道：</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Program taken from the track name on &lt;b&gt;%n&lt;/b&gt; channel(s):</source>
        <translation>
            <numerusform>已根據軌道名稱在 &lt;b&gt;%n&lt;/b&gt; 個通道上設定音色：</numerusform>
        </translation>
    </message>
    <message>
        <source>T%1 %2 &amp;rarr; CH%3 program %4</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number</extracomment>
        <translation>T%1 %2 &amp;rarr; CH%3 音色 %4</translation>
    </message>
    <message>
        <source>Guitar notes on a channel without a guitar program - no switch was written for them; move them onto a guitar channel:</source>
        <translation>吉他音符位於沒有吉他音色的通道上 — 未為它們寫入切換；請將它們移到吉他通道：</translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3 (%4)</source>
        <translation>
            <numerusform>T%1 %2：%n 個音符位於 CH%3（%4）</numerusform>
        </translation>
    </message>
    <message>
        <source>Press Ctrl+Z to undo all changes.</source>
        <translation>按 Ctrl+Z 復原所有更改。</translation>
    </message>
    <message>
        <source>Select all events from channel %1</source>
        <translation>選擇通道 %1 的所有事件</translation>
    </message>
    <message>
        <source>Select all events from track %1</source>
        <translation>選擇軌道 %1 的所有事件</translation>
    </message>
    <message>
        <source>M:%1 B:%2 | T:%3</source>
        <comment>status bar: measure, beat, tick</comment>
        <translation>M:%1 B:%2 | T:%3</translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>status bar: the selected events</comment>
        <translation>
            <numerusform>%n 個事件</numerusform>
        </translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)</source>
        <translation>匯入歌詞（LRC）</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1（鼓組）</translation>
    </message>
    <message numerus="yes">
        <source>All %n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: every removed message was a reset</extracomment>
        <translation>
            <numerusform>全部 %n 個都是 GM/GS/XG 重置，會在播放時把所有通道切換為鋼琴</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: %n of those messages were resets</extracomment>
        <translation>
            <numerusform>其中 %n 個是 GM/GS/XG 重置，會在播放時把所有通道切換為鋼琴</numerusform>
        </translation>
    </message>
    <message>
        <source>Play / Stop</source>
        <translation>播放 / 停止</translation>
    </message>
    <message>
        <source>%1 cloned %2 into a new tab</source>
        <extracomment>%1 = MidiPilot or the MCP client, %2 = the title of the duplicated document</extracomment>
        <translation>%1 已將 %2 克隆到新標籤頁</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A peer name that occurs more than once in the list; %1 = the name, %2 = a running number</extracomment>
        <translation>%1（%2）</translation>
    </message>
</context>
<context>
    <name>MatrixWidget</name>
    <message>
        <source>Control Change</source>
        <translation>控制器變化</translation>
    </message>
    <message>
        <source>Tempo Change</source>
        <translation>速度變化</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>拍號</translation>
    </message>
    <message>
        <source>Key Signature</source>
        <translation>調號</translation>
    </message>
    <message>
        <source>Program Change</source>
        <translation>音色切換</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>鍵壓</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>通道壓力</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>文字</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>彎音</translation>
    </message>
    <message>
        <source>System Exclusive</source>
        <translation>系統獨佔（SysEx）</translation>
    </message>
    <message>
        <source>(Unknown)</source>
        <translation>（未知）</translation>
    </message>
    <message>
        <source>From PR: %1</source>
        <translation>來自 PR：%1</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>轉換速度並保持時長…</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精簡速度對映…</translation>
    </message>
    <message>
        <source>Zoom to Fit</source>
        <translation>縮放至適應</translation>
    </message>
    <message>
        <source>Continue from Here with MidiCreator...</source>
        <translation>從這裡用 MidiCreator 續寫…</translation>
    </message>
    <message>
        <source>Continue from Here with MidiPilot...</source>
        <translation>從這裡用 MidiPilot 續寫…</translation>
    </message>
    <message>
        <source>Show Pick Window (MidiPilot Creator)</source>
        <translation>顯示選擇視窗（MidiPilot 創作器）</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>選擇不確定的音符</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>與錄音比對…</translation>
    </message>
    <message>
        <source>Quantize Selection</source>
        <translation>量化所選</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load (selection)...</source>
        <translation>自動適配聲部負載（所選）…</translation>
    </message>
    <message>
        <source>Ask MidiPilot about the selection</source>
        <translation>就所選內容詢問 MidiPilot</translation>
    </message>
    <message>
        <source>Continue Selection with MidiCreator...</source>
        <translation>用 MidiCreator 續寫選區…</translation>
    </message>
    <message>
        <source>Re-pitch Selection with Orpheus...</source>
        <translation>用 Orpheus 重新音高選區…</translation>
    </message>
    <message>
        <source>Regenerate These Bars with MidiPilot...</source>
        <translation>用 MidiPilot 重新生成這些小節…</translation>
    </message>
    <message>
        <source>Check Selection Against the Recording...</source>
        <translation>將選區與錄音比對…</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>複製</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>移調…</translation>
    </message>
    <message>
        <source>Transpose Octave Up</source>
        <translation>升高八度</translation>
    </message>
    <message>
        <source>Transpose Octave Down</source>
        <translation>降低八度</translation>
    </message>
    <message>
        <source>Move to Track</source>
        <translation>移動到軌道</translation>
    </message>
    <message>
        <source>Move to Channel</source>
        <translation>移動到通道</translation>
    </message>
    <message>
        <source>Copy to Track</source>
        <translation>複製到軌道</translation>
    </message>
    <message>
        <source>Copy to Channel</source>
        <translation>複製到通道</translation>
    </message>
    <message>
        <source>Scale Selection...</source>
        <translation>縮放所選…</translation>
    </message>
    <message>
        <source>Export Selection as Audio...</source>
        <translation>將所選匯出為音訊…</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>第 %1 小節</translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation>%1（鼓組）</translation>
    </message>
</context>
<context>
    <name>McpToggleWidget</name>
    <message>
        <source>MCP Server running on port %1 - click to stop</source>
        <translation>MCP 伺服器正在埠 %1 上執行 — 點選停止</translation>
    </message>
    <message>
        <source>MCP Server stopped - click to start</source>
        <translation>MCP 伺服器已停止 — 點選啟動</translation>
    </message>
</context>
<context>
    <name>MeasureTool</name>
    <message>
        <source>Insert Measures</source>
        <translation>插入小節</translation>
    </message>
    <message>
        <source>Number of measures:</source>
        <translation>小節數：</translation>
    </message>
    <message>
        <source>Insert measures</source>
        <translation>插入小節</translation>
    </message>
    <message>
        <source>Remove measures</source>
        <translation>移除小節</translation>
    </message>
</context>
<context>
    <name>MidiComposerBackend</name>
    <message>
        <source>The Space no longer offers the expected functions (lambda, lambda_1, run, finish_run) - its API has changed.</source>
        <translation>該 Space 不再提供預期的函式（lambda、lambda_1、run、finish_run）— 其 API 已改變。</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (%1 inputs, expected %2).</source>
        <translation>該 Space 的生成函式已改變（%1 個輸入，預期 %2 個）。</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (input %1 is a %2, expected a %3).</source>
        <translation>該 Space 的生成函式已改變（第 %1 個輸入是 %2，預期為 %3）。</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (%1 inputs, expected 2).</source>
        <translation>該 Space 的結果函式已改變（%1 個輸入，預期為 2 個）。</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (it returns no files).</source>
        <translation>該 Space 的結果函式已改變（未返回任何檔案）。</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>該 Space 未列出任何模型。</translation>
    </message>
    <message>
        <source>Unknown model &quot;%1&quot;. Models: %2.</source>
        <translation>未知模型「%1」。可用的模型：%2。</translation>
    </message>
    <message>
        <source>Instrument program %1 is out of range (0-%2, General MIDI order).</source>
        <translation>樂器音色編號 %1 超出範圍（0-%2，General MIDI 順序）。</translation>
    </message>
    <message>
        <source>At most 15 instruments (got %1).</source>
        <translation>最多 15 種樂器（收到 %1 個）。</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot;.</source>
        <translation>未知樂器「%1」。</translation>
    </message>
    <message>
        <source>Unknown drum kit &quot;%1&quot;. Drum kits: %2.</source>
        <translation>未知鼓組「%1」。可用的鼓組：%2。</translation>
    </message>
    <message>
        <source>Unknown time signature &quot;%1&quot;. Accepted: %2.</source>
        <translation>未知拍號「%1」。可用：%2。</translation>
    </message>
    <message>
        <source>Unknown key &quot;%1&quot;. Accepted: %2.</source>
        <translation>未知調性「%1」。可用：%2。</translation>
    </message>
    <message>
        <source>Could not read the Space&apos;s configuration: %1</source>
        <translation>無法讀取該 Space 的設定：%1</translation>
    </message>
    <message>
        <source>Reading the Space&apos;s configuration...</source>
        <translation>正在讀取該 Space 的設定…</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>正在等待 GPU…</translation>
    </message>
    <message>
        <source>Collecting the variants...</source>
        <translation>正在收集變體…</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>沒有可續寫的提示素材。</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>正在上傳提示…</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>上傳失敗：%1</translation>
    </message>
    <message>
        <source>Collecting the variants failed - trying again in %1 s...</source>
        <translation>收集變體失敗 — %1 秒後重試…</translation>
    </message>
    <message>
        <source>The Space returned no MIDI files.</source>
        <translation>該 Space 未返回任何 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>已排隊：第 %1 位，共 %2 位…</translation>
    </message>
    <message>
        <source>Generating...</source>
        <translation>正在生成…</translation>
    </message>
    <message>
        <source>Generating... %1 %</source>
        <translation>正在生成… %1 %</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>下載失敗：%1</translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>正在下載 %n 個變體…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%n 個變體中有 %1 個無法下載（%2）— 其餘 %3 個已保留。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiCreatorWidget</name>
    <message>
        <source>Stops the run on this PC at its next step.</source>
        <translation>在本機的下一次步驟時停止這次生成。</translation>
    </message>
    <message>
        <source>Stops waiting. The Space finishes the run anyway and it still counts against the GPU quota.</source>
        <translation>停止等待。Space 仍會完成這次執行，並且仍會計入 GPU 配額。</translation>
    </message>
    <message>
        <source>%1
Model: %2</source>
        <translation>%1
模型：%2</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>Cancelled. The Space may still finish the run on its side.</source>
        <translation>已取消。Space 可能仍會在其端完成這次執行。</translation>
    </message>
    <message>
        <source>Generates MIDI with a music-generation model: continue your music, compose something new, or give a selection new pitches. Every run returns several variants.</source>
        <translation>用音樂生成模型生成 MIDI：續寫你的音樂、創作新內容，或為選中的音符指定新的音高。每次執行都會返回多個變體。</translation>
    </message>
    <message>
        <source>Space: not checked</source>
        <translation>Space：未檢查</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>檢查</translation>
    </message>
    <message>
        <source>Check whether the Space is running and read its models</source>
        <translation>檢查 Space 是否在執行，並讀取它的模型</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>在編輯器內執行的模型：下載、搜尋 Hugging Face、新增自己的資料夾</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>Continue</source>
        <extracomment>a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)</extracomment>
        <translation>續寫</translation>
    </message>
    <message>
        <source>Compose new</source>
        <translation>全新創作</translation>
    </message>
    <message>
        <source>Re-pitch</source>
        <translation>重新音高</translation>
    </message>
    <message>
        <source>New pitches for the selected notes, chosen by Orpheus on this PC from the music around them: rhythm, lengths, velocities and instruments stay (a native Orpheus model).</source>
        <translation>為選中的音符生成新音高，由本機的 Orpheus 根據上下文音樂選擇：節奏、長度、力度和樂器保持不變（本機 Orpheus 模型）。</translation>
    </message>
    <message>
        <source>Re-pitching needs an Orpheus model running on this PC, and this build has no ONNX Runtime to run one.</source>
        <translation>重新音高需要在本機執行的 Orpheus 模型，而此版本沒有 ONNX Runtime，無法執行。</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>選區</translation>
    </message>
    <message>
        <source>Bars before the cursor:</source>
        <translation>游標之前的小節：</translation>
    </message>
    <message>
        <source>Bars before the selection the model hears:</source>
        <translation>模型在選區之前聽到的小節：</translation>
    </message>
    <message>
        <source>Compose</source>
        <extracomment>the settings of the mode &quot;Compose new&quot;, as a verb: write new music from scratch</extracomment>
        <translation>作曲</translation>
    </message>
    <message>
        <source>Filter instruments...</source>
        <translation>篩選樂器…</translation>
    </message>
    <message>
        <source>From document</source>
        <translation>從文件</translation>
    </message>
    <message>
        <source>Check the instruments the open document uses</source>
        <translation>勾選當前文件用到的樂器</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <source> BPM</source>
        <translation> BPM</translation>
    </message>
    <message>
        <source>auto</source>
        <extracomment>the tempo knob all the way down: the model chooses the tempo</extracomment>
        <translation>自動</translation>
    </message>
    <message>
        <source>The tempo the model is asked for; all the way down = it chooses.</source>
        <translation>向模型指定的速度；拉到最底 = 由它自行選擇。</translation>
    </message>
    <message>
        <source>Drums:</source>
        <translation>鼓：</translation>
    </message>
    <message>
        <source>Tempo:</source>
        <translation>速度：</translation>
    </message>
    <message>
        <source>Meter:</source>
        <translation>拍號：</translation>
    </message>
    <message>
        <source>Key:</source>
        <translation>調性：</translation>
    </message>
    <message>
        <source>Generation</source>
        <translation>生成</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>長度</translation>
    </message>
    <message>
        <source>Number of MIDI events to generate (more events = longer result and more GPU time)</source>
        <translation>要生成多少個 MIDI 事件（事件越多，結果越長，GPU 耗時也越多）</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>溫度</translation>
    </message>
    <message>
        <source>How freely the model chooses: lower stays closer to the prompt and the style, higher takes more chances.</source>
        <translation>模型選擇的自由程度：越低越貼近提示和風格，越高越敢於嘗試。</translation>
    </message>
    <message>
        <source>Top-p</source>
        <translation>Top-p</translation>
    </message>
    <message>
        <source>Only the most likely next events that together reach this share are considered.</source>
        <translation>只考慮最可能的、累計佔比達到該比例的後續事件。</translation>
    </message>
    <message>
        <source>Top-k</source>
        <translation>Top-k</translation>
    </message>
    <message>
        <source>Only this many of the most likely next events are considered.</source>
        <translation>只考慮最可能的這麼多個後續事件。</translation>
    </message>
    <message>
        <source>random</source>
        <extracomment>the seed field at its lowest value: each run uses a new random seed</extracomment>
        <translation>隨機</translation>
    </message>
    <message>
        <source>Seed:</source>
        <translation>種子：</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>生成</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Variants</source>
        <translation>變體</translation>
    </message>
    <message>
        <source>The runs that are kept - this tab&apos;s, MidiPilot&apos;s, MCP clients&apos;, the Song Plan&apos;s. The list below shows the selected one.</source>
        <translation>保留的執行結果 — 包括本標籤頁、MidiPilot、MCP 客戶端、歌曲規劃的。下方列表顯示當前選中的那個。</translation>
    </message>
    <message>
        <source>Open as tab</source>
        <translation>作為標籤頁開啟</translation>
    </message>
    <message>
        <source>Open the variant as a new untitled document (double-click)</source>
        <translation>把變體作為新的未命名文件開啟（雙擊）</translation>
    </message>
    <message>
        <source>Insert into source</source>
        <translation>插入到源文件</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels - one undo step</source>
        <translation>把變體的新音符加入源文件，放進播放這些通道的軌道 — 一步復原</translation>
    </message>
    <message>
        <source>As new tracks</source>
        <translation>作為新軌道</translation>
    </message>
    <message>
        <source>Insert the new notes into one new track per channel instead of the tracks that play those channels.</source>
        <translation>把新音符按通道分別插入新軌道，而不是插入播放這些通道的軌道。</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Plays the variant on its own, with its own instruments - a continuation together with the bars it continued from</source>
        <translation>單獨播放該變體，使用它自己的樂器 — 續寫時會連同它續寫自的小節一起播放</translation>
    </message>
    <message>
        <source>Play New Part</source>
        <translation>播放新部分</translation>
    </message>
    <message>
        <source>Plays a continuation from where the source ended: only what is new</source>
        <translation>從源內容結束處開始播放續寫：僅播放新增部分</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may generate, and where the models on this PC run - set in Settings &gt; MIDI Models.
With a Space model the prompt material (the selection or the bars) is sent to that server; with a model on this PC nothing leaves the machine.</source>
        <translation>執行的去向、使用誰的 GPU 配額、MidiPilot 和 MCP 客戶端能否生成，以及本機模型在哪裡執行 — 在「設定 &gt; MIDI 模型」中設定。
使用 Space 模型時，提示素材（選區或小節）會傳送到該伺服器；使用本機模型時，資料不會離開本機。</translation>
    </message>
    <message>
        <source>Servers: %1</source>
        <translation>伺服器：%1</translation>
    </message>
    <message>
        <source>Account: %1</source>
        <translation>賬戶：%1</translation>
    </message>
    <message>
        <source>AI tools: %1</source>
        <translation>AI 工具：%1</translation>
    </message>
    <message>
        <source>on</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>開</translation>
    </message>
    <message>
        <source>off</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>關</translation>
    </message>
    <message>
        <source>Models on this PC: %1</source>
        <translation>本機模型：%1</translation>
    </message>
    <message>
        <source>Settings...</source>
        <translation>設定…</translation>
    </message>
    <message>
        <source>A generation is running - check again when it is done.</source>
        <translation>正在生成 — 完成後再試。</translation>
    </message>
    <message>
        <source>Custom server - reading its configuration...</source>
        <translation>自定義伺服器 — 正在讀取其設定…</translation>
    </message>
    <message>
        <source>Space: checking...</source>
        <translation>Space：檢查中…</translation>
    </message>
    <message>
        <source>Space: status unknown (%1)</source>
        <translation>Space：狀態未知（%1）</translation>
    </message>
    <message>
        <source>Space: %1</source>
        <translation>Space：%1</translation>
    </message>
    <message>
        <source>unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <source>(Space default)</source>
        <translation>（Space 預設）</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer (asigalov61): 10 variants, the strongest continuation; top-k and the seed do not apply.</source>
        <translation>Orpheus Music Transformer（asigalov61）：10 個變體，續寫效果最強；top-k 和種子不適用。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 10 variants, the strongest continuation; no Python, no server, no quota; top-k does not apply.</source>
        <translation>編輯器內的 Orpheus Music Transformer，在本機執行（處理器或顯示卡，取決於「設定 &gt; MIDI 模型」）：10 個變體，續寫效果最強；不需要 Python，不需要伺服器，沒有配額；top-k 不適用。</translation>
    </message>
    <message>
        <source>Runs inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 8 variants, no Python, no server, no quota.</source>
        <translation>在編輯器內、本機執行（處理器或顯示卡，取決於「設定 &gt; MIDI 模型」）：8 個變體，不需要 Python，不需要伺服器，沒有配額。</translation>
    </message>
    <message>
        <source>%1 - not installed</source>
        <translation>%1 — 未安裝</translation>
    </message>
    <message>
        <source>This model is not installed on this PC any more: &quot;Models...&quot; downloads it again, or choose another one.</source>
        <translation>該模型已不在本機：用「模型…」重新下載，或選擇其他模型。</translation>
    </message>
    <message>
        <source>The model chosen last. It is not in the list (yet): Check reads the server&apos;s models.</source>
        <translation>上次選擇的模型。它（還）不在列表中：「檢查」會讀取伺服器的模型。</translation>
    </message>
    <message>
        <source>Orpheus does not use top-k: it chooses by top-p alone.</source>
        <translation>Orpheus 不使用 top-k：它僅按 top-p 選擇。</translation>
    </message>
    <message>
        <source>The same seed with the same settings and prompt repeats a run; random = a new one every time.</source>
        <translation>相同的種子、相同的設定和提示會重複同一次執行；隨機 = 每次都不同。</translation>
    </message>
    <message>
        <source>The Orpheus Space chooses its own seed: a run cannot be repeated with it.</source>
        <translation>Orpheus Space 會自行選擇種子：無法用它重複同一次執行。</translation>
    </message>
    <message>
        <source>Orpheus takes at most 1.0.</source>
        <translation>Orpheus 最多接受 1.0。</translation>
    </message>
    <message>
        <source>Re-pitching needs a native Orpheus model: download one in &quot;Models...&quot;.</source>
        <translation>重新音高需要本機 Orpheus 模型：請在「模型…」中下載。</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: &quot;%1&quot; is the chosen model now.</source>
        <translation>重新音高將使用本機 Orpheus 模型：「%1」是當前選定的模型。</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>沒有開啟的文件。</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches (read when you click Generate).</source>
        <translation>請選中需要新音高的音符（點選「生成」時讀取選區）。</translation>
    </message>
    <message>
        <source>Choose a native Orpheus model above (&quot;Models...&quot; adds one).</source>
        <translation>請在上方選擇本機 Orpheus 模型（「模型…」可新增）。</translation>
    </message>
    <message>
        <source>Select the notes to continue (the selection is read when you click Generate).</source>
        <translation>請選中要續寫的音符（點選「生成」時讀取選區）。</translation>
    </message>
    <message>
        <source>The cursor is at the very start: there is nothing before it to continue. Move it after the music (or right-click the ruler there).</source>
        <translation>游標在最開頭：它之前沒有可續寫的內容。請把游標移到音樂之後（或在標尺上右鍵點選該位置）。</translation>
    </message>
    <message>
        <source>No instruments: the model chooses</source>
        <translation>未選擇樂器：由模型決定</translation>
    </message>
    <message>
        <source>the MidiCreator tab</source>
        <translation>MidiCreator 標籤頁</translation>
    </message>
    <message>
        <source>%1 started a generation (job #%2)...</source>
        <translation>%1 開始了一次生成（任務 #%2）…</translation>
    </message>
    <message>
        <source>Failed: %1</source>
        <translation>失敗：%1</translation>
    </message>
    <message>
        <source>
For your own account&apos;s GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models.</source>
        <translation>
如需使用你自己賬戶的 GPU 配額，請在「設定 &gt; MidiPilot AI」中新增 Hugging Face 設定（基礎 URL https://router.huggingface.co/v1），並在「設定 &gt; MIDI 模型」中選擇它。</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now.</source>
        <translation>
你的 Hugging Face 賬戶的 GPU 配額目前已用完。</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>續寫</translation>
    </message>
    <message>
        <source>re-pitch</source>
        <translation>重新音高</translation>
    </message>
    <message>
        <source>compose</source>
        <translation>作曲</translation>
    </message>
    <message>
        <source>running</source>
        <translation>執行中</translation>
    </message>
    <message>
        <source>failed</source>
        <translation>失敗</translation>
    </message>
    <message>
        <source>#%1 %2 - %3 (%4)</source>
        <translation>#%1 %2 — %3（%4）</translation>
    </message>
    <message>
        <source>No runs yet</source>
        <translation>尚無執行記錄</translation>
    </message>
    <message>
        <source>Opened as &quot;%1&quot;.</source>
        <translation>已作為「%1」開啟。</translation>
    </message>
    <message>
        <source>Insert is for Continue results. Open this variant as a tab and copy what you like.</source>
        <translation>「插入」僅適用於「續寫」的結果。請把該變體作為標籤頁開啟，然後複製你需要的內容。</translation>
    </message>
    <message>
        <source>This run belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself. Open it as a tab to look at it.</source>
        <translation>此次執行屬於歌曲規劃或 MidiPilot 創作器，其變體已由它們自行放置。可作為標籤頁開啟檢視。</translation>
    </message>
    <message>
        <source>The source document was closed - open the variant as a tab instead.</source>
        <translation>源文件已關閉 — 請改為把變體作為標籤頁開啟。</translation>
    </message>
    <message>
        <source>Switch to the source document&apos;s tab first.</source>
        <translation>請先切換到源文件的標籤頁。</translation>
    </message>
    <message>
        <source>into %1</source>
        <translation>到 %1</translation>
    </message>
    <message>
        <source>v%1 plays from its new part.</source>
        <translation>v%1 從新部分開始播放。</translation>
    </message>
    <message>
        <source>v%1 plays.</source>
        <translation>v%1 正在播放。</translation>
    </message>
    <message>
        <source>Apply to source</source>
        <translation>應用到源文件</translation>
    </message>
    <message>
        <source>The Song Plan or MidiPilot&apos;s Creator placed this run&apos;s variants itself - inserting one again would place it twice. Open it as a tab to look at it.</source>
        <translation>歌曲規劃或 MidiPilot 創作器已自行放置此次執行的變體 — 再次插入會導致重複。可作為標籤頁開啟檢視。</translation>
    </message>
    <message>
        <source>Give the selected notes of the source document this variant&apos;s pitches - one undo step</source>
        <translation>把該變體的音高賦給源文件中選中的音符 — 一步復原</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels (or as new tracks) - one undo step</source>
        <translation>把變體的新音符加入源文件，放進播放這些通道的軌道（或作為新軌道）— 一步復原</translation>
    </message>
    <message numerus="yes">
        <source>Configuration read: %n model(s), %1.</source>
        <translation>
            <numerusform>已讀取設定：%n 個模型，%1。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n instrument(s)</source>
        <comment>Configuration read: %n model(s), %1.</comment>
        <translation>
            <numerusform>%n 種樂器</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.</source>
        <translation>
            <numerusform>選中的 %n 個音符將獲得新音高；Orpheus 會聽到它們之前的 %1 以及同時演奏的一切。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Orpheus hears %1 before them</comment>
        <extracomment>inserted as %1 into &quot;The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.&quot;</extracomment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) are the prompt; the model continues after them.</source>
        <translation>
            <numerusform>選中的 %n 個音符是提示；模型會在它們之後續寫。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Cursor in bar %1: the %n bar(s) before it are the prompt (move the cursor or right-click the ruler to choose the position).</source>
        <translation>
            <numerusform>游標位於第 %1 小節：其之前的 %n 小節作為提示（移動游標或右鍵點選標尺以選擇位置）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of max. %n instrument(s)</source>
        <translation>
            <numerusform>最多 %n 種樂器，當前 %1 種</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>At most %n instrument(s).</source>
        <translation>
            <numerusform>最多 %n 種樂器。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt was shortened by %n bar(s) to fit the model.</source>
        <translation>
            <numerusform>為適應模型，提示已縮短 %n 小節。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only %1 of the %n selected note(s) reach the model: the selection is longer than one run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.</source>
        <translation>
            <numerusform>選中的 %n 個音符中只有 %1 個進入模型：選區長度超過單次執行讀取的範圍，因此前 %2 個保留原音高。請選擇更少的小節以便也重新音高它們。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The model hears %n bar(s) less before the selection than asked for: more did not fit into one run.</source>
        <translation>
            <numerusform>模型在選區之前聽到的小節比要求的少 %n 小節：再多就無法裝入單次執行。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.</source>
        <translation>
            <numerusform>任務 #%1（%2）已完成：%n 個變體 — 在任務列表中選擇它即可檢視。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s (seed %3) with %4.</source>
        <translation>
            <numerusform>任務 #%1：%n 個變體，用時 %2 秒（種子 %3），使用 %4。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s with %3.</source>
        <translation>
            <numerusform>任務 #%1：%n 個變體，用時 %2 秒，使用 %3。</numerusform>
        </translation>
    </message>
    <message>
        <source>Started by %1.</source>
        <translation>由 %1 發起。</translation>
    </message>
    <message>
        <source>Insert one into the source (Ctrl+Z removes it again) or open it as a tab.</source>
        <translation>將一個插入源文件（Ctrl+Z 可再次移除），或作為新標籤頁開啟。</translation>
    </message>
    <message>
        <source>Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.</source>
        <translation>將一個應用到源文件（Ctrl+Z 可恢復音高），或作為標籤頁開啟以試聽。</translation>
    </message>
    <message>
        <source>Open one as a tab.</source>
        <translation>將一個作為標籤頁開啟。</translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %2 of %n pitch(es) changed</source>
        <translation>
            <numerusform>v%1 — %n 個音高中的 %2 個已更改</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 — %n 個新音符，第 %2-%3 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s), bars %2-%3</source>
        <translation>
            <numerusform>v%1 — %n 個音符，第 %2-%3 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s)</source>
        <translation>
            <numerusform>v%1 — %n 個新音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s)</source>
        <translation>
            <numerusform>v%1 — %n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n variant(s)</source>
        <translation>
            <numerusform>%n 個變體</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Applied v%1: %n note(s) got new pitches. Ctrl+Z restores them in one step.</source>
        <translation>
            <numerusform>已應用 v%1：%n 個音符獲得了新音高。按一次 Ctrl+Z 即可全部恢復。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were changed or removed since and were left alone.</source>
        <translation>
            <numerusform>此後有 %n 個音符被更改或移除，已保持不動。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>into %1 and %n new track(s)</source>
        <translation>
            <numerusform>寫入 %1 並新建 %n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>in %n new track(s)</source>
        <translation>
            <numerusform>新建 %n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.</source>
        <translation>
            <numerusform>已插入 v%1：%n 個音符 %2，第 %3-%4 小節。按一次 Ctrl+Z 即可全部移除。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on instruments the prompt does not have were left out.</source>
        <translation>
            <numerusform>已略去提示中沒有的樂器上的 %n 個音符。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were left out: a note of the same key starts there already.</source>
        <translation>
            <numerusform>已略去 %n 個音符：相同鍵位處已有音符開始。</numerusform>
        </translation>
    </message>
    <message>
        <source>Space: %1 - the first run wakes it up (can take a minute)</source>
        <translation>Space：%1 — 首次執行會將其喚醒（可能需要一分鐘）</translation>
    </message>
    <message>
        <source>Space: %1 - the owner has paused it, generation is not possible</source>
        <translation>Space：%1 — 所有者已暫停它，無法生成</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation>%1 %2</translation>
    </message>
    <message>
        <source>The new part starts before bar %1, where the prompt ended.</source>
        <translation>新部分從第 %1 小節之前開始，即提示結束的位置。</translation>
    </message>
</context>
<context>
    <name>MidiFile</name>
    <message>
        <source>undefined</source>
        <translation>未定義</translation>
    </message>
    <message>
        <source>File opened</source>
        <translation>已開啟檔案</translation>
    </message>
    <message>
        <source>Acoustic Grand Piano</source>
        <translation>原聲大鋼琴</translation>
    </message>
    <message>
        <source>Bright Acoustic Piano</source>
        <translation>亮音鋼琴</translation>
    </message>
    <message>
        <source>Electric Grand Piano</source>
        <translation>電大鋼琴</translation>
    </message>
    <message>
        <source>Honky-tonk Piano</source>
        <translation>酒吧鋼琴</translation>
    </message>
    <message>
        <source>Electric Piano 1</source>
        <translation>電鋼琴 1</translation>
    </message>
    <message>
        <source>Electric Piano 2</source>
        <translation>電鋼琴 2</translation>
    </message>
    <message>
        <source>Harpsichord</source>
        <translation>羽管鍵琴</translation>
    </message>
    <message>
        <source>Clavinet (Clavi)</source>
        <translation>擊弦古鋼琴（Clavinet）</translation>
    </message>
    <message>
        <source>Celesta</source>
        <translation>鋼片琴</translation>
    </message>
    <message>
        <source>Glockenspiel</source>
        <translation>鐘琴</translation>
    </message>
    <message>
        <source>Music Box</source>
        <translation>音樂盒</translation>
    </message>
    <message>
        <source>Vibraphone</source>
        <translation>顫音琴</translation>
    </message>
    <message>
        <source>Marimba</source>
        <translation>馬林巴</translation>
    </message>
    <message>
        <source>Xylophone</source>
        <translation>木琴</translation>
    </message>
    <message>
        <source>Tubular Bells</source>
        <translation>管鍾</translation>
    </message>
    <message>
        <source>Dulcimer</source>
        <translation>揚琴</translation>
    </message>
    <message>
        <source>Drawbar Organ</source>
        <translation>拉桿風琴</translation>
    </message>
    <message>
        <source>Percussive Organ</source>
        <translation>打擊風琴</translation>
    </message>
    <message>
        <source>Rock Organ</source>
        <translation>搖滾風琴</translation>
    </message>
    <message>
        <source>Church Organ</source>
        <translation>教堂風琴</translation>
    </message>
    <message>
        <source>Reed Organ</source>
        <translation>簧風琴</translation>
    </message>
    <message>
        <source>Accordion</source>
        <translation>手風琴</translation>
    </message>
    <message>
        <source>Harmonica</source>
        <translation>口琴</translation>
    </message>
    <message>
        <source>Tango Accordion</source>
        <translation>探戈手風琴</translation>
    </message>
    <message>
        <source>Acoustic Guitar (nylon)</source>
        <translation>原聲吉他（尼龍弦）</translation>
    </message>
    <message>
        <source>Acoustic Guitar (steel)</source>
        <translation>原聲吉他（鋼弦）</translation>
    </message>
    <message>
        <source>Electric Guitar (jazz)</source>
        <translation>電吉他（爵士）</translation>
    </message>
    <message>
        <source>Electric Guitar (clean)</source>
        <translation>電吉他（清音）</translation>
    </message>
    <message>
        <source>Electric Guitar (muted)</source>
        <translation>電吉他（悶音）</translation>
    </message>
    <message>
        <source>Overdriven Guitar</source>
        <translation>過載吉他</translation>
    </message>
    <message>
        <source>Distortion Guitar</source>
        <translation>失真吉他</translation>
    </message>
    <message>
        <source>Guitar harmonics</source>
        <translation>吉他泛音</translation>
    </message>
    <message>
        <source>Acoustic Bass</source>
        <translation>原聲貝斯</translation>
    </message>
    <message>
        <source>Electric Bass (finger)</source>
        <translation>電貝斯（指彈）</translation>
    </message>
    <message>
        <source>Electric Bass (pick)</source>
        <translation>電貝斯（撥片）</translation>
    </message>
    <message>
        <source>Fretless Bass</source>
        <translation>無品貝斯</translation>
    </message>
    <message>
        <source>Slap Bass 1</source>
        <translation>擊勾貝斯 1</translation>
    </message>
    <message>
        <source>Slap Bass 2</source>
        <translation>擊勾貝斯 2</translation>
    </message>
    <message>
        <source>Synth Bass 1</source>
        <translation>合成貝斯 1</translation>
    </message>
    <message>
        <source>Synth Bass 2</source>
        <translation>合成貝斯 2</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>小提琴</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>中提琴</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>大提琴</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>低音提琴</translation>
    </message>
    <message>
        <source>Tremolo Strings</source>
        <translation>震音絃樂</translation>
    </message>
    <message>
        <source>Pizzicato Strings</source>
        <translation>撥絃絃樂</translation>
    </message>
    <message>
        <source>Orchestral Harp</source>
        <translation>管絃豎琴</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>定音鼓</translation>
    </message>
    <message>
        <source>String Ensemble 1</source>
        <translation>絃樂合奏 1</translation>
    </message>
    <message>
        <source>String Ensemble 2</source>
        <translation>絃樂合奏 2</translation>
    </message>
    <message>
        <source>Synth Strings 1</source>
        <translation>合成絃樂 1</translation>
    </message>
    <message>
        <source>Synth Strings 2</source>
        <translation>合成絃樂 2</translation>
    </message>
    <message>
        <source>Choir Aahs</source>
        <translation>合唱“啊”</translation>
    </message>
    <message>
        <source>Voice Oohs</source>
        <translation>人聲“哦”</translation>
    </message>
    <message>
        <source>Synth Choir</source>
        <translation>合成合唱</translation>
    </message>
    <message>
        <source>Orchestra Hit</source>
        <translation>管絃樂重擊</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>小號</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>長號</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>大號</translation>
    </message>
    <message>
        <source>Muted Trumpet</source>
        <translation>弱音小號</translation>
    </message>
    <message>
        <source>French Horn</source>
        <translation>圓號</translation>
    </message>
    <message>
        <source>Brass Section</source>
        <translation>銅管組</translation>
    </message>
    <message>
        <source>Synth Brass 1</source>
        <translation>合成銅管 1</translation>
    </message>
    <message>
        <source>Synth Brass 2</source>
        <translation>合成銅管 2</translation>
    </message>
    <message>
        <source>Soprano Sax</source>
        <translation>高音薩克斯</translation>
    </message>
    <message>
        <source>Alto Sax</source>
        <translation>中音薩克斯</translation>
    </message>
    <message>
        <source>Tenor Sax</source>
        <translation>次中音薩克斯</translation>
    </message>
    <message>
        <source>Baritone Sax</source>
        <translation>上低音薩克斯</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>雙簧管</translation>
    </message>
    <message>
        <source>English Horn</source>
        <translation>英國管</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>巴松管</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>單簧管</translation>
    </message>
    <message>
        <source>Piccolo</source>
        <translation>短笛</translation>
    </message>
    <message>
        <source>Flute</source>
        <translation>長笛</translation>
    </message>
    <message>
        <source>Recorder</source>
        <translation>豎笛</translation>
    </message>
    <message>
        <source>Pan Flute</source>
        <translation>排簫</translation>
    </message>
    <message>
        <source>Blown Bottle</source>
        <translation>吹瓶</translation>
    </message>
    <message>
        <source>Shakuhachi</source>
        <translation>尺八</translation>
    </message>
    <message>
        <source>Whistle</source>
        <translation>口哨</translation>
    </message>
    <message>
        <source>Ocarina</source>
        <translation>陶笛</translation>
    </message>
    <message>
        <source>Lead 1 (square)</source>
        <translation>主音 1（方波）</translation>
    </message>
    <message>
        <source>Lead 2 (sawtooth)</source>
        <translation>主音 2（鋸齒波）</translation>
    </message>
    <message>
        <source>Lead 3 (calliope)</source>
        <translation>主音 3（汽笛風琴）</translation>
    </message>
    <message>
        <source>Lead 4 (chiff)</source>
        <translation>主音 4（氣聲）</translation>
    </message>
    <message>
        <source>Lead 5 (charang)</source>
        <translation>主音 5（查朗格）</translation>
    </message>
    <message>
        <source>Lead 6 (voice)</source>
        <translation>主音 6（人聲）</translation>
    </message>
    <message>
        <source>Lead 7 (fifths)</source>
        <translation>主音 7（五度）</translation>
    </message>
    <message>
        <source>Lead 8 (bass + lead)</source>
        <translation>主音 8（貝斯+主音）</translation>
    </message>
    <message>
        <source>Pad 1 (new age)</source>
        <translation>鋪底 1（新世紀）</translation>
    </message>
    <message>
        <source>Pad 2 (warm)</source>
        <translation>鋪底 2（溫暖）</translation>
    </message>
    <message>
        <source>Pad 3 (polysynth)</source>
        <translation>鋪底 3（複音合成）</translation>
    </message>
    <message>
        <source>Pad 4 (choir)</source>
        <translation>鋪底 4（合唱）</translation>
    </message>
    <message>
        <source>Pad 5 (bowed)</source>
        <translation>鋪底 5（拉弦）</translation>
    </message>
    <message>
        <source>Pad 6 (metallic)</source>
        <translation>鋪底 6（金屬）</translation>
    </message>
    <message>
        <source>Pad 7 (halo)</source>
        <translation>鋪底 7（光環）</translation>
    </message>
    <message>
        <source>Pad 8 (sweep)</source>
        <translation>鋪底 8（掃弦）</translation>
    </message>
    <message>
        <source>FX 1 (rain)</source>
        <translation>音效 1（雨聲）</translation>
    </message>
    <message>
        <source>FX 2 (soundtrack)</source>
        <translation>音效 2（原聲帶）</translation>
    </message>
    <message>
        <source>FX 3 (crystal)</source>
        <translation>音效 3（水晶）</translation>
    </message>
    <message>
        <source>FX 4 (atmosphere)</source>
        <translation>音效 4（氛圍）</translation>
    </message>
    <message>
        <source>FX 5 (brightness)</source>
        <translation>音效 5（明亮）</translation>
    </message>
    <message>
        <source>FX 6 (goblins)</source>
        <translation>音效 6（妖靈）</translation>
    </message>
    <message>
        <source>FX 7 (echoes)</source>
        <translation>音效 7（回聲）</translation>
    </message>
    <message>
        <source>FX 8 (sci-fi)</source>
        <translation>音效 8（科幻）</translation>
    </message>
    <message>
        <source>Sitar</source>
        <translation>西塔琴</translation>
    </message>
    <message>
        <source>Banjo</source>
        <translation>班卓琴</translation>
    </message>
    <message>
        <source>Shamisen</source>
        <translation>三味線</translation>
    </message>
    <message>
        <source>Koto</source>
        <translation>古箏</translation>
    </message>
    <message>
        <source>Kalimba</source>
        <translation>卡林巴</translation>
    </message>
    <message>
        <source>Bag pipe</source>
        <translation>風笛</translation>
    </message>
    <message>
        <source>Fiddle</source>
        <translation>提琴</translation>
    </message>
    <message>
        <source>Shanai</source>
        <translation>嗩吶</translation>
    </message>
    <message>
        <source>Tinkle Bell</source>
        <translation>鈴鐺</translation>
    </message>
    <message>
        <source>Agogo</source>
        <translation>阿戈戈</translation>
    </message>
    <message>
        <source>Steel Drums</source>
        <translation>鋼鼓</translation>
    </message>
    <message>
        <source>Woodblock</source>
        <translation>木魚</translation>
    </message>
    <message>
        <source>Taiko Drum</source>
        <translation>太鼓</translation>
    </message>
    <message>
        <source>Melodic Tom</source>
        <translation>旋律通鼓</translation>
    </message>
    <message>
        <source>Synth Drum</source>
        <translation>合成鼓</translation>
    </message>
    <message>
        <source>Reverse Cymbal</source>
        <translation>反向鑔</translation>
    </message>
    <message>
        <source>Guitar Fret Noise</source>
        <translation>吉他品絲噪音</translation>
    </message>
    <message>
        <source>Breath Noise</source>
        <translation>呼吸噪音</translation>
    </message>
    <message>
        <source>Seashore</source>
        <translation>海浪</translation>
    </message>
    <message>
        <source>Bird Tweet</source>
        <translation>鳥鳴</translation>
    </message>
    <message>
        <source>Telephone Ring</source>
        <translation>電話鈴</translation>
    </message>
    <message>
        <source>Helicopter</source>
        <translation>直升機</translation>
    </message>
    <message>
        <source>Applause</source>
        <translation>掌聲</translation>
    </message>
    <message>
        <source>Gunshot</source>
        <translation>槍聲</translation>
    </message>
    <message>
        <source>out of range</source>
        <translation>超出範圍</translation>
    </message>
    <message>
        <source>Bank Select (MSB)</source>
        <translation>音色庫選擇（MSB）</translation>
    </message>
    <message>
        <source>Modulation Wheel (MSB)</source>
        <translation>調製輪（MSB）</translation>
    </message>
    <message>
        <source>Breath Controller (MSB)</source>
        <translation>呼吸控制器（MSB）</translation>
    </message>
    <message>
        <source>Foot Controller (MSB)</source>
        <translation>腳踏控制器（MSB）</translation>
    </message>
    <message>
        <source>Portamento Time (MSB)</source>
        <translation>滑音時間（MSB）</translation>
    </message>
    <message>
        <source>Data Entry (MSB)</source>
        <translation>資料輸入（MSB）</translation>
    </message>
    <message>
        <source>Channel Volume (MSB)</source>
        <translation>通道音量（MSB）</translation>
    </message>
    <message>
        <source>Balance (MSB)</source>
        <translation>平衡（MSB）</translation>
    </message>
    <message>
        <source>Pan (MSB)</source>
        <translation>聲像（MSB）</translation>
    </message>
    <message>
        <source>Expression (MSB)</source>
        <translation>表情（MSB）</translation>
    </message>
    <message>
        <source>Effect Control 1 (MSB)</source>
        <translation>效果控制 1（MSB）</translation>
    </message>
    <message>
        <source>Effect Control 2 (MSB)</source>
        <translation>效果控制 2（MSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (MSB)</source>
        <translation>通用控制器 1（MSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (MSB)</source>
        <translation>通用控制器 2（MSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (MSB)</source>
        <translation>通用控制器 3（MSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (MSB)</source>
        <translation>通用控制器 4（MSB）</translation>
    </message>
    <message>
        <source>Bank Select (LSB)</source>
        <translation>音色庫選擇（LSB）</translation>
    </message>
    <message>
        <source>Modulation Wheel (LSB)</source>
        <translation>調製輪（LSB）</translation>
    </message>
    <message>
        <source>Breath Controller (LSB)</source>
        <translation>呼吸控制器（LSB）</translation>
    </message>
    <message>
        <source>Foot Controller (LSB)</source>
        <translation>腳踏控制器（LSB）</translation>
    </message>
    <message>
        <source>Portamento Time (LSB)</source>
        <translation>滑音時間（LSB）</translation>
    </message>
    <message>
        <source>Channel Volume (LSB)</source>
        <translation>通道音量（LSB）</translation>
    </message>
    <message>
        <source>Balance (LSB)</source>
        <translation>平衡（LSB）</translation>
    </message>
    <message>
        <source>Pan (LSB)</source>
        <translation>聲像（LSB）</translation>
    </message>
    <message>
        <source>Expression (LSB)</source>
        <translation>表情（LSB）</translation>
    </message>
    <message>
        <source>Effect Control 1 (LSB)</source>
        <translation>效果控制 1（LSB）</translation>
    </message>
    <message>
        <source>Effect Control 2 (LSB)</source>
        <translation>效果控制 2（LSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (LSB)</source>
        <translation>通用控制器 1（LSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (LSB)</source>
        <translation>通用控制器 2（LSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (LSB)</source>
        <translation>通用控制器 3（LSB）</translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (LSB)</source>
        <translation>通用控制器 4（LSB）</translation>
    </message>
    <message>
        <source>Sustain Pedal</source>
        <translation>延音踏板</translation>
    </message>
    <message>
        <source>Portamento On/Off</source>
        <translation>滑音開/關</translation>
    </message>
    <message>
        <source>Sostenuto</source>
        <translation>持音踏板</translation>
    </message>
    <message>
        <source>Soft Pedal</source>
        <translation>弱音踏板</translation>
    </message>
    <message>
        <source>Legato Footswitch</source>
        <translation>連奏腳踏開關</translation>
    </message>
    <message>
        <source>Hold 2</source>
        <translation>保持 2</translation>
    </message>
    <message>
        <source>Sound Controller 1</source>
        <translation>音色控制器 1</translation>
    </message>
    <message>
        <source>Sound Controller 2</source>
        <translation>音色控制器 2</translation>
    </message>
    <message>
        <source>Sound Controller 3</source>
        <translation>音色控制器 3</translation>
    </message>
    <message>
        <source>Sound Controller 4</source>
        <translation>音色控制器 4</translation>
    </message>
    <message>
        <source>Sound Controller 5</source>
        <translation>音色控制器 5</translation>
    </message>
    <message>
        <source>Sound Controller 6</source>
        <translation>音色控制器 6</translation>
    </message>
    <message>
        <source>Sound Controller 7</source>
        <translation>音色控制器 7</translation>
    </message>
    <message>
        <source>Sound Controller 8</source>
        <translation>音色控制器 8</translation>
    </message>
    <message>
        <source>Sound Controller 9</source>
        <translation>音色控制器 9</translation>
    </message>
    <message>
        <source>Sound Controller 10 (GM2 default: Undefined)</source>
        <translation>音色控制器 10（GM2 預設：未定義）</translation>
    </message>
    <message>
        <source>General Purpose Controller 5</source>
        <translation>通用控制器 5</translation>
    </message>
    <message>
        <source>General Purpose Controller 6</source>
        <translation>通用控制器 6</translation>
    </message>
    <message>
        <source>General Purpose Controller 7</source>
        <translation>通用控制器 7</translation>
    </message>
    <message>
        <source>General Purpose Controller 8</source>
        <translation>通用控制器 8</translation>
    </message>
    <message>
        <source>Portamento Control</source>
        <translation>滑音控制</translation>
    </message>
    <message>
        <source>Effects 1 Depth (default: Reverb Send)</source>
        <translation>效果 1 深度（預設：混響傳送）</translation>
    </message>
    <message>
        <source>Effects 2 Depth (default: Tremolo Depth)</source>
        <translation>效果 2 深度（預設：顫音深度）</translation>
    </message>
    <message>
        <source>Effects 3 Depth (default: Chorus Send)</source>
        <translation>效果 3 深度（預設：合唱傳送）</translation>
    </message>
    <message>
        <source>Effects 4 Depth (default: Celeste [Detune] Depth)</source>
        <translation>效果 4 深度（預設：鋼片琴[失諧]深度）</translation>
    </message>
    <message>
        <source>Effects 5 Depth (default: Phaser Depth)</source>
        <translation>效果 5 深度（預設：移相器深度）</translation>
    </message>
    <message>
        <source>Data Increment</source>
        <translation>資料遞增</translation>
    </message>
    <message>
        <source>Data Decrement</source>
        <translation>資料遞減</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (LSB)</source>
        <translation>非註冊引數編號（LSB）</translation>
    </message>
    <message>
        <source>Registered Parameter Number (LSB)</source>
        <translation>註冊引數編號（LSB）</translation>
    </message>
    <message>
        <source>All Sound Off</source>
        <translation>全部聲音關閉</translation>
    </message>
    <message>
        <source>Reset All Controllers</source>
        <translation>重置所有控制器</translation>
    </message>
    <message>
        <source>Local Control On/Off</source>
        <translation>本地控制開/關</translation>
    </message>
    <message>
        <source>All Notes Off</source>
        <translation>所有音符關閉</translation>
    </message>
    <message>
        <source>Omni Mode Off</source>
        <translation>全向模式關</translation>
    </message>
    <message>
        <source>Omni Mode On</source>
        <translation>全向模式開</translation>
    </message>
    <message>
        <source>Poly Mode Off</source>
        <translation>複音模式關</translation>
    </message>
    <message>
        <source>Poly Mode On</source>
        <translation>複音模式開</translation>
    </message>
    <message>
        <source>Acoustic Bass Drum</source>
        <translation>原聲低音鼓</translation>
    </message>
    <message>
        <source>Bass Drum 1</source>
        <translation>低音鼓 1</translation>
    </message>
    <message>
        <source>Side Stick</source>
        <translation>邊擊</translation>
    </message>
    <message>
        <source>Acoustic Snare</source>
        <translation>原聲軍鼓</translation>
    </message>
    <message>
        <source>Hand Clap</source>
        <translation>拍手</translation>
    </message>
    <message>
        <source>Electric Snare</source>
        <translation>電軍鼓</translation>
    </message>
    <message>
        <source>Low Floor Tom</source>
        <translation>低落地通鼓</translation>
    </message>
    <message>
        <source>Closed Hi-Hat</source>
        <translation>閉鑔</translation>
    </message>
    <message>
        <source>High Floor Tom</source>
        <translation>高落地通鼓</translation>
    </message>
    <message>
        <source>Pedal Hi-Hat</source>
        <translation>踩鑔踏板</translation>
    </message>
    <message>
        <source>Low Tom</source>
        <translation>低通鼓</translation>
    </message>
    <message>
        <source>Open Hi-Hat</source>
        <translation>開鑔</translation>
    </message>
    <message>
        <source>Low-Mid Tom</source>
        <translation>中低通鼓</translation>
    </message>
    <message>
        <source>Hi-Mid Tom</source>
        <translation>中高通鼓</translation>
    </message>
    <message>
        <source>Crash Cymbal 1</source>
        <translation>吊鑔 1</translation>
    </message>
    <message>
        <source>High Tom</source>
        <translation>高通鼓</translation>
    </message>
    <message>
        <source>Ride Cymbal 1</source>
        <translation>打點鑔 1</translation>
    </message>
    <message>
        <source>Chinese Cymbal</source>
        <translation>中國鑔</translation>
    </message>
    <message>
        <source>Ride Bell</source>
        <translation>打點鑔鈴</translation>
    </message>
    <message>
        <source>Tambourine</source>
        <translation>鈴鼓</translation>
    </message>
    <message>
        <source>Splash Cymbal</source>
        <translation>水鑔</translation>
    </message>
    <message>
        <source>Cowbell</source>
        <translation>牛鈴</translation>
    </message>
    <message>
        <source>Crash Cymbal 2</source>
        <translation>吊鑔 2</translation>
    </message>
    <message>
        <source>Vibraslap</source>
        <translation>顫音板</translation>
    </message>
    <message>
        <source>Ride Cymbal 2</source>
        <translation>打點鑔 2</translation>
    </message>
    <message>
        <source>Hi Bongo</source>
        <translation>高音邦戈鼓</translation>
    </message>
    <message>
        <source>Low Bongo</source>
        <translation>低音邦戈鼓</translation>
    </message>
    <message>
        <source>Mute Hi Conga</source>
        <translation>悶音高康加鼓</translation>
    </message>
    <message>
        <source>Open Hi Conga</source>
        <translation>開音高康加鼓</translation>
    </message>
    <message>
        <source>Low Conga</source>
        <translation>低音康加鼓</translation>
    </message>
    <message>
        <source>High Timbale</source>
        <translation>高音天巴鼓</translation>
    </message>
    <message>
        <source>Low Timbale</source>
        <translation>低音天巴鼓</translation>
    </message>
    <message>
        <source>High Agogo</source>
        <translation>高音阿戈戈</translation>
    </message>
    <message>
        <source>Low Agogo</source>
        <translation>低音阿戈戈</translation>
    </message>
    <message>
        <source>Cabasa</source>
        <translation>卡巴薩</translation>
    </message>
    <message>
        <source>Maracas</source>
        <translation>沙錘</translation>
    </message>
    <message>
        <source>Short Whistle</source>
        <translation>短哨</translation>
    </message>
    <message>
        <source>Long Whistle</source>
        <translation>長哨</translation>
    </message>
    <message>
        <source>Short Guiro</source>
        <translation>短刮瓜</translation>
    </message>
    <message>
        <source>Long Guiro</source>
        <translation>長刮瓜</translation>
    </message>
    <message>
        <source>Claves</source>
        <translation>響棒</translation>
    </message>
    <message>
        <source>Hi Wood Block</source>
        <translation>高音木魚</translation>
    </message>
    <message>
        <source>Low Wood Block</source>
        <translation>低音木魚</translation>
    </message>
    <message>
        <source>Mute Cuica</source>
        <translation>悶音庫伊卡</translation>
    </message>
    <message>
        <source>Open Cuica</source>
        <translation>開音庫伊卡</translation>
    </message>
    <message>
        <source>Mute Triangle</source>
        <translation>悶音三角鐵</translation>
    </message>
    <message>
        <source>Open Triangle</source>
        <translation>開音三角鐵</translation>
    </message>
    <message>
        <source>Data Entry (LSB)</source>
        <translation>資料輸入（LSB）</translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (MSB)</source>
        <translation>非註冊引數編號（MSB）</translation>
    </message>
    <message>
        <source>Registered Parameter Number (MSB)</source>
        <translation>註冊引數編號（MSB）</translation>
    </message>
    <message>
        <source>New file</source>
        <translation>新檔案</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettings</name>
    <message>
        <source>processor (the graphics card is not available)</source>
        <translation>處理器（顯示卡不可用）</translation>
    </message>
    <message>
        <source>graphics card (%1)</source>
        <translation>顯示卡（%1）</translation>
    </message>
    <message>
        <source>Settings &gt; MIDI Models chooses between the processor and the graphics card.</source>
        <translation>設定 &gt; MIDI 模型 可在處理器和顯示卡之間選擇。</translation>
    </message>
    <message>
        <source>public Spaces</source>
        <translation>公共 Spaces</translation>
    </message>
    <message>
        <source>public Space</source>
        <translation>公共 Space</translation>
    </message>
    <message>
        <source>%1 (midi-composer), %2 (Orpheus)</source>
        <translation>%1（midi-composer），%2（Orpheus）</translation>
    </message>
    <message>
        <source>anonymous</source>
        <translation>匿名</translation>
    </message>
    <message>
        <source>anonymous (profile &quot;%1&quot; has no usable token)</source>
        <translation>匿名（設定「%1」沒有可用令牌）</translation>
    </message>
    <message>
        <source>profile &quot;%1&quot;</source>
        <translation>設定「%1」</translation>
    </message>
    <message>
        <source>anonymous (%1 has no usable token)</source>
        <translation>匿名（%1 沒有可用的令牌）</translation>
    </message>
</context>
<context>
    <name>MidiModelsSettingsWidget</name>
    <message>
        <source>%1: &quot;%2&quot; is not a server address.</source>
        <translation>%1：「%2」不是伺服器地址。</translation>
    </message>
    <message>
        <source>%1: plain http works only for a server on this PC - a server on another machine needs an https address.</source>
        <translation>%1：純 http 僅適用於本機的伺服器 — 另一臺機器上的伺服器需要 https 地址。</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI 模型</translation>
    </message>
    <message>
        <source>What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every change here counts at once.</source>
        <translation>MidiCreator、歌曲規劃和轉錄標籤頁每次執行時使用的內容：模型在哪裡執行、Space 執行計入誰的 Hugging Face 賬戶，以及 MidiPilot 和 MCP 客戶端能否使用這些模型。執行的模型、模式和引數在各標籤頁中選擇。此處的每次更改都會立即生效。</translation>
    </message>
    <message>
        <source>Hugging Face Spaces</source>
        <translation>Hugging Face Spaces</translation>
    </message>
    <message>
        <source>Models whose name does not end in &quot;(native)&quot; run on these servers: by default the public Hugging Face Spaces, or a local copy of a Space (for example http://127.0.0.1:7861). With such a model the prompt material - the selection or the bars - is sent to that server. A model running on this PC sends nothing anywhere.</source>
        <translation>名稱不以「（本機）」結尾的模型在這些伺服器上執行：預設是公共 Hugging Face Spaces，也可使用 Space 的本地副本（例如 http://127.0.0.1:7861）。使用此類模型時，提示素材（選區或小節）會傳送到該伺服器。在本機執行的模型不會向任何地方傳送資料。</translation>
    </message>
    <message>
        <source>midi-composer server:</source>
        <translation>midi-composer 伺服器：</translation>
    </message>
    <message>
        <source>Where the midi-composer models (skytnt) run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space.</source>
        <translation>midi-composer 模型（skytnt）在哪裡執行：Hugging Face Space，或其本地副本（例如 http://127.0.0.1:7860）。留空：公共 Space。</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>預設</translation>
    </message>
    <message>
        <source>Back to the public Hugging Face Space</source>
        <translation>恢復為公共 Hugging Face Space</translation>
    </message>
    <message>
        <source>Orpheus server:</source>
        <translation>Orpheus 伺服器：</translation>
    </message>
    <message>
        <source>Where the Orpheus models run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7861). Empty: the public Space.</source>
        <translation>Orpheus 模型在哪裡執行：Hugging Face Space，或其本地副本（例如 http://127.0.0.1:7861）。留空：公共 Space。</translation>
    </message>
    <message>
        <source>Hugging Face account</source>
        <translation>Hugging Face 賬戶</translation>
    </message>
    <message>
        <source>Runs on a Space use the GPU quota of a Hugging Face account. Without a token they share a small anonymous quota; with one they count against your own account. The token comes from a provider profile of the MidiPilot AI page with the base URL https://router.huggingface.co/v1 and a token that starts with hf_.</source>
        <translation>在 Space 上的執行會消耗某個 Hugging Face 賬戶的 GPU 配額。沒有令牌時共用一份很小的匿名配額；有令牌時則計入你自己的賬戶。令牌來自 MidiPilot AI 頁面中基礎 URL 為 https://router.huggingface.co/v1、且令牌以 hf_ 開頭的服務商設定。</translation>
    </message>
    <message>
        <source>Use the token of:</source>
        <translation>使用以下設定的令牌：</translation>
    </message>
    <message>
        <source>The provider profile whose Hugging Face token goes with the runs on the Spaces, so they count against your account&apos;s GPU quota. The token is sent over https only, to the Spaces set above and to huggingface.co - never to another server. A Space is another author&apos;s program: a read-only token is enough and the recommended choice.
Nobody: no token is sent and the runs are anonymous.</source>
        <translation>使用其 Hugging Face 令牌的服務商設定，使這些 Space 執行計入你賬戶的 GPU 配額。令牌僅透過 https 傳送給上述 Space 和 huggingface.co — 絕不會傳送給其他伺服器。Space 是其他作者的程式：只讀令牌即可，也是推薦選擇。
無人：不傳送令牌，執行為匿名。</translation>
    </message>
    <message>
        <source>No provider profile with a Hugging Face token yet: save one on the &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; page.</source>
        <translation>還沒有含 Hugging Face 令牌的服務商設定：請在 &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; 頁面中儲存一個。</translation>
    </message>
    <message>
        <source>AI tools</source>
        <translation>AI 工具</translation>
    </message>
    <message>
        <source>Let MidiPilot and MCP clients use the generator and the transcriber</source>
        <translation>允許 MidiPilot 和 MCP 客戶端使用生成器與轉錄器</translation>
    </message>
    <message>
        <source>Adds the tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (they use the Song Plan tab&apos;s language model) and build_song, and for recordings transcribe_audio, compare_with_recording and get_transcription_options, plus a steering guide for MidiPilot&apos;s agent mode and MCP clients.</source>
        <translation>新增工具 generate_midi、get_generated_variant、apply_generated_variant、plan_song、change_song_plan（它們使用歌曲規劃標籤頁的語言模型）和 build_song，以及用於錄音的 transcribe_audio、compare_with_recording 和 get_transcription_options，還為 MidiPilot 的代理模式和 MCP 客戶端提供一份引導指南。</translation>
    </message>
    <message>
        <source>Every generation they start on a Space costs GPU quota; the guide tells them to ask before generating repeatedly. Transcribing and comparing run on this PC only.</source>
        <translation>它們在 Space 上發起的每次生成都會消耗 GPU 配額；指南會提醒它們在反覆生成前先詢問。轉錄和比對僅在本機執行。</translation>
    </message>
    <message>
        <source>Device</source>
        <translation>裝置</translation>
    </message>
    <message>
        <source>Run local models on the graphics card when one can</source>
        <translation>在可能時用顯示卡執行本地模型</translation>
    </message>
    <message>
        <source>The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on an NVIDIA graphics card through CUDA instead of the processor. While the card cannot run them, because something is missing or there is no such card, they run on the processor.</source>
        <translation>本機模型 — 在 MidiCreator、歌曲規劃和轉錄標籤頁中 — 透過 CUDA 在 NVIDIA 顯示卡上執行，而不是處理器。如果顯示卡無法執行它們（缺少元件或沒有此類顯示卡），則改用處理器。</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>重新檢查</translation>
    </message>
    <message>
        <source>Looks for the graphics card and its libraries again - after installing a driver, the CUDA Toolkit or cuDNN.</source>
        <translation>重新查詢顯示卡及其庫 — 在安裝驅動、CUDA Toolkit 或 cuDNN 之後。</translation>
    </message>
    <message>
        <source>Models on this PC</source>
        <translation>本機模型</translation>
    </message>
    <message>
        <source>The models that run inside the editor are stored in this folder. &quot;Models...&quot; downloads them, searches Hugging Face for more, or adds a folder of your own - nothing is downloaded unasked.</source>
        <translation>在編輯器內執行的模型儲存在此資料夾中。「模型…」可下載它們、在 Hugging Face 上搜尋更多，或新增你自己的資料夾 — 不會未經詢問就下載任何內容。</translation>
    </message>
    <message>
        <source>Folder:</source>
        <translation>資料夾：</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>開啟資料夾</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>The model manager: download models and the runtime they run on, search Hugging Face, add your own folder</source>
        <translation>模型管理器：下載模型及其執行時、搜尋 Hugging Face、新增自己的資料夾</translation>
    </message>
    <message>
        <source>Song building</source>
        <translation>歌曲構建</translation>
    </message>
    <message>
        <source>Fill sections to the end</source>
        <translation>將樂段填補到結尾</translation>
    </message>
    <message>
        <source>When one run of the model does not reach a section&apos;s end, a second run continues the missing bars.</source>
        <translation>當模型的一次生成未能到達樂段結尾時，會再生成一次來補寫缺失的小節。</translation>
    </message>
    <message>
        <source>A generation is running and keeps its server - the addresses can be changed when it is done.</source>
        <translation>正在生成，且會保留其伺服器 — 完成後才能更改地址。</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer 伺服器</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus 伺服器</translation>
    </message>
    <message>
        <source>Nobody (anonymous runs)</source>
        <translation>無人（匿名執行）</translation>
    </message>
    <message>
        <source>%1 (no usable Hugging Face token)</source>
        <translation>%1（沒有可用的 Hugging Face 令牌）</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的編輯器無法在本機執行模型。</translation>
    </message>
    <message>
        <source>The graphics card is looked for when this page is shown.</source>
        <translation>顯示此頁面時會查詢顯示卡。</translation>
    </message>
    <message>
        <source>Models on this PC run on the graphics card: %1.</source>
        <translation>本機模型在顯示卡上執行：%1。</translation>
    </message>
    <message>
        <source>Graphics card ready (%1). Models on this PC run on the processor.</source>
        <translation>顯示卡已就緒（%1）。本機模型在處理器上執行。</translation>
    </message>
    <message>
        <source>Models on this PC run on the processor. %1</source>
        <translation>本機模型在處理器上執行。%1</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1 is not installed yet - &quot;Models...&quot; downloads it.</source>
        <translation>執行時：ONNX Runtime %1 尚未安裝 —「模型…」可下載它。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>執行時：ONNX Runtime %1，使用處理器。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>執行時：ONNX Runtime %1，使用處理器和顯示卡。</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>重啟編輯器後生效。</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - &quot;Models...&quot; downloads it again.</source>
        <translation>%1 中的執行時未透過檢查（%2）—「模型…」可重新下載。</translation>
    </message>
    <message>
        <source>The token entered for the provider &quot;Hugging Face&quot; on that page can be used as well. It goes to a Space only after you choose it here.</source>
        <translation>在該頁為服務商“Hugging Face”輸入的令牌也可以使用。只有你在此選擇後，它才會傳送到 Space。</translation>
    </message>
</context>
<context>
    <name>MidiPilotAuth</name>
    <message>
        <source>Using ChatGPT plan - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>正在使用 ChatGPT 套餐 - &lt;a href=&quot;%1&quot;&gt;管理用量&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan limit reached - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>已到達 ChatGPT 套餐上限 - &lt;a href=&quot;%1&quot;&gt;管理用量&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT sign-in needed - &lt;a href=&quot;%1&quot;&gt;Sign in&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>需要登入 ChatGPT - &lt;a href=&quot;%1&quot;&gt;登入&lt;/a&gt;</translation>
    </message>
    <message>
        <source>ChatGPT plan not available - &lt;a href=&quot;%1&quot;&gt;Settings&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation>ChatGPT 套餐不可用 - &lt;a href=&quot;%1&quot;&gt;設定&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Using API key</source>
        <translation>正在使用 API 金鑰</translation>
    </message>
    <message>
        <source>Local endpoint</source>
        <translation>本地端點</translation>
    </message>
    <message>
        <source>Your ChatGPT plan&apos;s usage for MidiEditor AI is used up for now.</source>
        <translation>你的 ChatGPT 套餐為 MidiEditor AI 提供的用量目前已用完。</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin.</source>
        <translation>此 ChatGPT 賬戶或工作區無法在 MidiEditor AI 中使用其套餐。請檢查你的套餐，或詢問工作區管理員。</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again to keep using your plan.</source>
        <translation>你的 ChatGPT 登入已過期。請重新登入以繼續使用你的套餐。</translation>
    </message>
    <message>
        <source>MidiPilot now uses your OpenAI API key - requests are billed to your API account. This applies from your next request; nothing was resent.</source>
        <translation>MidiPilot 現在使用你的 OpenAI API 金鑰 — 請求將計入你的 API 賬戶費用。此更改從下一次請求開始生效；之前的請求沒有被重新傳送。</translation>
    </message>
</context>
<context>
    <name>MidiPilotWidget</name>
    <message>
        <source>The running request was stopped because you signed out of ChatGPT.</source>
        <translation>由於你退出了 ChatGPT 登入，正在執行的請求已停止。</translation>
    </message>
    <message>
        <source>Simple: single-shot edits
Agent: multi-step autonomous editing
Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you listen to the variants and keep one</source>
        <translation>簡單：單次編輯
代理：多步自主編輯
創作器：描述小節 — MidiCreator 標籤頁的 MIDI 模型會寫入它們，你試聽變體並保留一個</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT 套餐</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>API 金鑰</translation>
    </message>
    <message>
        <source>How MidiPilot pays for OpenAI requests: your ChatGPT plan (sign in with ChatGPT in Settings) or your OpenAI API key.
Applies to your next request.</source>
        <translation>MidiPilot 如何為 OpenAI 請求付費：使用你的 ChatGPT 套餐（在設定中透過 ChatGPT 登入）或你的 OpenAI API 金鑰。
適用於下一次請求。</translation>
    </message>
    <message>
        <source>The ChatGPT plan is not available on this system.</source>
        <translation>此係統上無法使用 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>從服務商重新整理模型列表</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>提示詞設定…</translation>
    </message>
    <message>
        <source>Save connection as provider profile…</source>
        <translation>將連線儲存為服務商設定…</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>ChatGPT 登入無法儲存為服務商設定。</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>儲存服務商設定</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model):</source>
        <translation>為此端點命名（服務商、基礎 URL、API 金鑰和模型）：</translation>
    </message>
    <message>
        <source>A provider profile named &quot;%1&quot; already exists. Overwrite it?</source>
        <translation>已存在名為「%1」的服務商設定。要覆蓋它嗎？</translation>
    </message>
    <message>
        <source>Could not store the provider profile.</source>
        <translation>無法儲存該服務商設定。</translation>
    </message>
    <message>
        <source>Provider profile saved: %1</source>
        <translation>服務商設定已儲存：%1</translation>
    </message>
    <message>
        <source>Retry tool support for this model</source>
        <translation>重新檢測此模型的工具支援</translation>
    </message>
    <message>
        <source>Tool support flag cleared</source>
        <translation>工具支援標記已清除</translation>
    </message>
    <message>
        <source>Tool support will be retried for %1</source>
        <translation>將在 %1 後重新檢測工具支援</translation>
    </message>
    <message>
        <source>ChatGPT plan not available on this system</source>
        <translation>此係統不支援 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>The ChatGPT plan can&apos;t be used on this system.
Switch the OpenAI entry to &quot;API key&quot;, or pick another provider.</source>
        <translation>此係統上無法使用 ChatGPT 套餐。
請將 OpenAI 條目切換為「API 金鑰」，或選擇其他服務商。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings</source>
        <translation>在設定中透過 ChatGPT 登入</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings to use your ChatGPT plan.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>在設定中透過 ChatGPT 登入即可使用你的 ChatGPT 套餐。
MidiPilot 可以分析、轉換和生成 MIDI 事件。</translation>
    </message>
    <message>
        <source>Grant plan access in Settings</source>
        <translation>在設定中授予套餐訪問許可權</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in doesn&apos;t allow plan usage yet.
Open Settings and choose Grant access on the account card.</source>
        <translation>你的 ChatGPT 登入尚未獲準使用套餐。
請開啟設定，在賬戶卡片上選擇「授予訪問許可權」。</translation>
    </message>
    <message>
        <source>ChatGPT plan not available for this account</source>
        <translation>此賬戶無法使用 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.
Switch the OpenAI entry to &quot;API key&quot;, or sign in with another account.</source>
        <translation>此 ChatGPT 賬戶或工作區無法在 MidiEditor AI 中使用其套餐。
請將 OpenAI 條目切換為「API 金鑰」，或使用其他賬戶登入。</translation>
    </message>
    <message>
        <source>Load your plan&apos;s models</source>
        <translation>載入你套餐的模型</translation>
    </message>
    <message>
        <source>Click the refresh button next to the model list to load the models of your ChatGPT plan, then pick one.</source>
        <translation>點選模型列表旁的重新整理按鈕，載入你 ChatGPT 套餐的模型，然後選擇一個。</translation>
    </message>
    <message>
        <source>Enter your API key in Settings to get started.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>請在設定中輸入你的 API 金鑰以開始使用。
MidiPilot 可以分析、轉換和生成 MIDI 事件。</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.</source>
        <translation>本次會話中，此模型在簡單和代理模式下流式傳輸均失敗。請開啟 MidiPilot 設定，點選「強制流式傳輸」重試。</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>本次會話中，簡單模式的流式傳輸失敗；代理模式仍可使用。請開啟 MidiPilot 設定，點選「強制流式傳輸」重試。</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>本次會話中，代理模式的流式傳輸失敗；簡單模式仍可使用。請開啟 MidiPilot 設定，點選「強制流式傳輸」重試。</translation>
    </message>
    <message>
        <source>(click ↻ to load installed models)</source>
        <translation>（點選 ↻ 載入已安裝的模型）</translation>
    </message>
    <message>
        <source>(click ↻ to load your plan&apos;s models)</source>
        <translation>（點選 ↻ 載入你套餐的模型）</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>（登入以載入你套餐的模型）</translation>
    </message>
    <message>
        <source>(click ↻ to load this endpoint&apos;s models)</source>
        <translation>（點選 ↻ 載入此端點的模型）</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings first.</source>
        <translation>請先在設定中透過 ChatGPT 登入。</translation>
    </message>
    <message>
        <source>Fetching your plan&apos;s models…</source>
        <translation>正在獲取你套餐的模型…</translation>
    </message>
    <message>
        <source>Set the endpoint&apos;s base URL in MidiPilot Settings first.</source>
        <translation>請先在 MidiPilot 設定中設定該端點的基礎 URL。</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>正在從 %1 獲取模型…</translation>
    </message>
    <message>
        <source>Model refresh failed: %1</source>
        <translation>模型重新整理失敗：%1</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>已停止</translation>
    </message>
    <message>
        <source>MidiPilot request was stopped.</source>
        <translation>MidiPilot 請求已停止。</translation>
    </message>
    <message>
        <source>Show Mode: MidiPilot is locked. Ask the presenter to pass you the hat to drive the AI.</source>
        <translation>演示模式：MidiPilot 已鎖定。請演講者將編輯權交給你來驅動 AI。</translation>
    </message>
    <message>
        <source>Stopped the running request — click New Chat again to clear</source>
        <translation>已停止正在執行的請求 — 再次點選「新建對話」以清除</translation>
    </message>
    <message>
        <source>Attach files</source>
        <translation>附加檔案</translation>
    </message>
    <message>
        <source>Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)</source>
        <translation>圖片、PDF 和文字 (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Rough estimate for the attachments. In Agent mode the whole conversation, attachments included, is sent again with every step.</source>
        <translation>附件的粗略估算。代理模式下，每一步都會重新傳送整個對話（含附件）。</translation>
    </message>
    <message>
        <source>MidiPilot request failed: %1</source>
        <translation>MidiPilot 請求失敗：%1</translation>
    </message>
    <message>
        <source>Connection change applies to your next request.</source>
        <translation>連線更改將應用於下一次請求。</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your ChatGPT plan</source>
        <translation>OpenAI：下一次請求將使用你的 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your API key</source>
        <translation>OpenAI：下一次請求將使用你的 API 金鑰</translation>
    </message>
    <message>
        <source>Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT&apos;s own settings page (Manage usage).</source>
        <translation>請求使用你的 ChatGPT 套餐。OpenAI 僅在 ChatGPT 自己的設定頁面（管理用量）顯示套餐用量。</translation>
    </message>
    <message>
        <source>The usage your ChatGPT plan allows MidiEditor AI is used up for now. MidiPilot does not switch to your API key on its own.</source>
        <translation>你的 ChatGPT 套餐為 MidiEditor AI 提供的用量目前已用完。MidiPilot 不會自行切換到你的 API 金鑰。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings &gt; MidiPilot AI to use your plan.</source>
        <translation>請在 設定 &gt; MidiPilot AI 中透過 ChatGPT 登入以使用你的套餐。</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.</source>
        <translation>此 ChatGPT 賬戶或工作區無法在 MidiEditor AI 中使用其套餐。</translation>
    </message>
    <message>
        <source>Requests are billed to the account of the API key set in Settings.</source>
        <translation>請求將計入設定中所填 API 金鑰的賬戶。</translation>
    </message>
    <message>
        <source>Requests go to a server that needs no API key.</source>
        <translation>請求將傳送到無需 API 金鑰的伺服器。</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>管理用量</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>重新登入</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>改用 API 金鑰</translation>
    </message>
    <message>
        <source>Switch MidiPilot to your OpenAI API key for your next request. Those requests are billed to your API account.</source>
        <translation>將 MidiPilot 的下一次請求切換為你的 OpenAI API 金鑰。這些請求會計入你的 API 賬戶。</translation>
    </message>
    <message>
        <source>Add an API key...</source>
        <translation>新增 API 金鑰…</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>重試套餐</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan again from your next request.</source>
        <translation>從下一次請求起再次使用你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>MidiPilot will try your ChatGPT plan again with your next request.</source>
        <translation>MidiPilot 將在下一次請求時再次嘗試你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>Wait for the current request to finish, then switch.</source>
        <translation>請等待當前請求完成後再切換。</translation>
    </message>
    <message>
        <source>Using your OpenAI API key</source>
        <translation>正在使用你的 OpenAI API 金鑰</translation>
    </message>
    <message>
        <source>Saved endpoint &quot;%1&quot; (provider, base URL, API key and model).
Pick another entry to switch the connection in one step.</source>
        <translation>已儲存端點「%1」（服務商、基礎 URL、API 金鑰和模型）。
選擇其他條目即可一步切換連線。</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider
profile appears as its own entry.</source>
        <translation>請求發往何處。分隔線下方，每個已儲存的服務商
設定都會作為獨立條目出現。</translation>
    </message>
    <message>
        <source>Provider profile: %1 - this endpoint needs an API key</source>
        <translation>服務商設定：%1 — 此端點需要 API 金鑰</translation>
    </message>
    <message>
        <source>Provider profile: %1</source>
        <translation>服務商設定：%1</translation>
    </message>
    <message>
        <source>Agent finished without making any MIDI changes — nothing to review.</source>
        <translation>代理已完成，但未做任何 MIDI 更改 — 沒有可審閱的內容。</translation>
    </message>
    <message>
        <source>Some attachments could not be saved with the conversation</source>
        <translation>部分附件未能隨對話儲存</translation>
    </message>
    <message>
        <source>Conversation history</source>
        <translation>對話歷史</translation>
    </message>
    <message>
        <source>Search…</source>
        <translation>搜尋…</translation>
    </message>
    <message>
        <source>No saved conversations</source>
        <translation>沒有已儲存的對話</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>開啟</translation>
    </message>
    <message>
        <source>Delete conversation</source>
        <translation>刪除對話</translation>
    </message>
    <message>
        <source>Clear all history</source>
        <translation>清除全部歷史</translation>
    </message>
    <message>
        <source>Clear History</source>
        <translation>清除歷史</translation>
    </message>
    <message>
        <source>Delete all saved conversations?</source>
        <translation>刪除所有已儲存的對話？</translation>
    </message>
    <message>
        <source>This cannot be undone.</source>
        <translation>此操作無法復原。</translation>
    </message>
    <message>
        <source>Stopped the running request — open the conversation again to load it</source>
        <translation>已停止正在執行的請求 — 再次開啟該對話即可載入</translation>
    </message>
    <message>
        <source>This file&apos;s preset names another provider - keeping your ChatGPT plan.</source>
        <translation>此檔案的預設指定了其他服務商 — 保留你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>📋 Provider profile &quot;%1&quot; applied from this file&apos;s preset.</source>
        <translation>📋 已按此檔案的預設應用服務商設定「%1」。</translation>
    </message>
    <message>
        <source>📋 This file&apos;s preset asks for provider profile &quot;%1&quot;, which does not exist here - using the preset&apos;s provider and model instead.</source>
        <translation>📋 此檔案的預設要求服務商設定「%1」，但此處不存在 — 已改用預設中的服務商和模型。</translation>
    </message>
    <message>
        <source>Pass either bpm or microsecondsPerQuarter, not both.</source>
        <translation>請只傳 bpm 或 microsecondsPerQuarter 之一，不要同時傳兩者。</translation>
    </message>
    <message>
        <source>Invalid microsecondsPerQuarter (must be an integer 60060-16777215; 500000 = 120 BPM).</source>
        <translation>無效的 microsecondsPerQuarter（必須是 60060-16777215 的整數；500000 = 120 BPM）。</translation>
    </message>
    <message>
        <source>Invalid BPM value (must be 3.58-999).</source>
        <translation>無效的 BPM 值（必須在 3.58-999 之間）。</translation>
    </message>
    <message>
        <source>A tempo below 3.58 BPM cannot be stored in a MIDI file.</source>
        <translation>低於 3.58 BPM 的速度無法存入 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Give the tempo as bpm or as microsecondsPerQuarter.</source>
        <translation>請用 bpm 或 microsecondsPerQuarter 給出速度。</translation>
    </message>
    <message>
        <source>No events found in the specified range.</source>
        <translation>在指定範圍內未找到事件。</translation>
    </message>
    <message>
        <source>No events of the requested types found in the specified range.</source>
        <translation>在指定範圍內未找到所請求型別的事件。</translation>
    </message>
    <message numerus="yes">
        <source>Models updated (%n entry(ies))</source>
        <translation>
            <numerusform>模型已更新（%n 項）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The selected model does not support tool calling and cannot be used in Agent mode.

Pick a different model in Settings → AI (look for tool/function-calling support), or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below - the check is also repeated automatically after %n day(s).</source>
        <translation>
            <numerusform>⚠ 所選模型不支援工具呼叫，無法在代理模式下使用。

請在 設定 → AI 中選擇其他模型（尋找支援工具/函式呼叫的模型），或將此對話切換到簡單模式。

如果你認為此模型可以呼叫工具，請在下方 ⚙ 選單中選擇“重試此模型的工具支援”——該檢查也會在 %n 天后自動重複。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n msg(s)</source>
        <translation>
            <numerusform>%n 條訊息</numerusform>
        </translation>
    </message>
    <message>
        <source>Today</source>
        <translation>今天</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <translation>昨天</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation>⚠ %1（簡單+代理）</translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation>⚠ %1（簡單）</translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation>⚠ %1（代理）</translation>
    </message>
    <message>
        <source>No file loaded</source>
        <translation>未載入檔案</translation>
    </message>
    <message>
        <source>Welcome to MidiPilot</source>
        <translation>歡迎使用 MidiPilot</translation>
    </message>
    <message>
        <source>Open Settings</source>
        <translation>開啟設定</translation>
    </message>
    <message>
        <source>New Chat — clear current conversation</source>
        <translation>新建對話 — 清空當前會話</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>簡單</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>代理</translation>
    </message>
    <message>
        <source>Creator</source>
        <translation>創作器</translation>
    </message>
    <message>
        <source>Agent (PR)</source>
        <translation>代理（PR）</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>傳送</translation>
    </message>
    <message>
        <source>Stop Agent</source>
        <translation>停止代理</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>就緒</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <source>Save AI Preset</source>
        <translation>儲存 AI 預設</translation>
    </message>
    <message>
        <source>No file is currently open.</source>
        <translation>當前未開啟任何檔案。</translation>
    </message>
    <message>
        <source>%1 - waiting for your answer</source>
        <comment>agent step</comment>
        <translation>%1 — 等待你的回答</translation>
    </message>
    <message>
        <source>%1 - retrying</source>
        <comment>agent step</comment>
        <translation>%1 — 正在重試</translation>
    </message>
    <message>
        <source>%1 - failed</source>
        <comment>agent step</comment>
        <translation>%1 — 失敗</translation>
    </message>
    <message>
        <source>Agent Steps</source>
        <translation>代理步驟</translation>
    </message>
    <message>
        <source>Steps (%1/%2)</source>
        <extracomment>header of the Agent Steps pane: %1 steps done of %2</extracomment>
        <translation>步驟（%1/%2）</translation>
    </message>
    <message>
        <source>Agent self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>代理自愈重試 %1/%2：%3</translation>
    </message>
    <message>
        <source>Retrying (%1/%2)...</source>
        <translation>正在重試（%1/%2）…</translation>
    </message>
    <message>
        <source>Ask MidiPilot... (Enter to send, Shift+Enter for newline)</source>
        <translation>詢問 MidiPilot…（Enter 傳送，Shift+Enter 換行）</translation>
    </message>
    <message>
        <source>Attach files - pictures, PDFs, text files and more
(you can also drop them on the panel or paste a screenshot)</source>
        <translation>附加檔案 — 圖片、PDF、文字檔案等
（也可以將它們拖到面板上，或貼上截圖）</translation>
    </message>
    <message>
        <source>Token usage: last request | session total
Scissors icon (✂) = output token limit active</source>
        <translation>Token 用量：上次請求 | 會話總計
剪刀圖示（✂）= 輸出 token 上限已生效</translation>
    </message>
    <message>
        <source>Counting notes...</source>
        <translation>正在數音符…</translation>
    </message>
    <message>
        <source>Analyzing chord progressions...</source>
        <translation>正在分析和絃進行…</translation>
    </message>
    <message>
        <source>Tuning virtual instruments...</source>
        <translation>正在調校虛擬樂器…</translation>
    </message>
    <message>
        <source>Checking harmony...</source>
        <translation>正在檢查和聲…</translation>
    </message>
    <message>
        <source>Crunching MIDI data...</source>
        <translation>正在處理 MIDI 資料…</translation>
    </message>
    <message>
        <source>Polishing melodies...</source>
        <translation>正在打磨旋律…</translation>
    </message>
    <message>
        <source>Transposing stuff...</source>
        <translation>正在移調…</translation>
    </message>
    <message>
        <source>Quantizing to the grid...</source>
        <translation>正在量化到網格…</translation>
    </message>
    <message>
        <source>Calculating optimal velocity...</source>
        <translation>正在計算最佳力度…</translation>
    </message>
    <message>
        <source>Arranging voices...</source>
        <translation>正在編排聲部…</translation>
    </message>
    <message>
        <source>Warming up the synths...</source>
        <translation>正在預熱合成器…</translation>
    </message>
    <message>
        <source>Double-checking the time signature...</source>
        <translation>正在複核拍號…</translation>
    </message>
    <message>
        <source>Choosing the perfect octave...</source>
        <translation>正在挑選最佳八度…</translation>
    </message>
    <message>
        <source>Resolving dissonances...</source>
        <translation>正在解決不協和音…</translation>
    </message>
    <message>
        <source>Fine-tuning dynamics...</source>
        <translation>正在微調力度變化…</translation>
    </message>
    <message>
        <source>Mixing channels...</source>
        <translation>正在混合通道…</translation>
    </message>
    <message>
        <source>Balancing frequencies...</source>
        <translation>正在平衡頻率…</translation>
    </message>
    <message>
        <source>Aligning staccatos...</source>
        <translation>正在對齊跳音…</translation>
    </message>
    <message>
        <source>Calibrating the sustain pedal...</source>
        <translation>正在校準延音踏板…</translation>
    </message>
    <message>
        <source>Stacking harmonics...</source>
        <translation>正在疊加泛音…</translation>
    </message>
    <message>
        <source>Adding musical rizz...</source>
        <translation>正在新增音樂魅力…</translation>
    </message>
    <message>
        <source>Making it slap...</source>
        <translation>正在讓它抓耳…</translation>
    </message>
    <message>
        <source>Adding groove...</source>
        <translation>正在加入律動…</translation>
    </message>
    <message>
        <source>Vibing with the tempo...</source>
        <translation>正在與速度共鳴…</translation>
    </message>
    <message>
        <source>Generating fresh bars...</source>
        <translation>正在生成新鮮小節…</translation>
    </message>
    <message>
        <source>Dropping the beat...</source>
        <translation>正在放下節拍…</translation>
    </message>
    <message>
        <source>Cooking up a masterpiece...</source>
        <translation>正在烹製傑作…</translation>
    </message>
    <message>
        <source>Sprinkling reverb...</source>
        <translation>正在撒入混響…</translation>
    </message>
    <message>
        <source>Rolling out the red carpet for notes...</source>
        <translation>正在為音符鋪紅毯…</translation>
    </message>
    <message>
        <source>Turning it up to eleven...</source>
        <translation>正在把音量開到十一…</translation>
    </message>
    <message>
        <source>Making the bass go brrrr...</source>
        <translation>正在讓貝斯嗡嗡作響…</translation>
    </message>
    <message>
        <source>Yeeting bad notes...</source>
        <translation>正在剔除壞音符…</translation>
    </message>
    <message>
        <source>Adding extra sauce...</source>
        <translation>正在新增獨家醬料…</translation>
    </message>
    <message>
        <source>Putting the lit in polyphonic literature...</source>
        <translation>正在為復調文學注入火花…</translation>
    </message>
    <message>
        <source>Achieving maximum bop...</source>
        <translation>正在達到最佳搖擺…</translation>
    </message>
    <message>
        <source>Composing like it&apos;s 1791...</source>
        <translation>正在像 1791 年那樣作曲…</translation>
    </message>
    <message>
        <source>Channeling inner Mozart...</source>
        <translation>正在召喚內心的莫扎特…</translation>
    </message>
    <message>
        <source>Consulting the music theory gods...</source>
        <translation>正在請教樂理諸神…</translation>
    </message>
    <message>
        <source>Summoning the ghost of Beethoven...</source>
        <translation>正在召喚貝多芬之魂…</translation>
    </message>
    <message>
        <source>Asking Bach for permission...</source>
        <translation>正在請求巴赫允許…</translation>
    </message>
    <message>
        <source>Borrowing Chopin&apos;s left hand...</source>
        <translation>正在借用肖邦的左手…</translation>
    </message>
    <message>
        <source>Debussy would be proud...</source>
        <translation>德彪西會為你驕傲…</translation>
    </message>
    <message>
        <source>Vivaldi called, he wants his tempo back...</source>
        <translation>維瓦爾第來電，想要回他的速度…</translation>
    </message>
    <message>
        <source>Defragmenting the MIDI bus...</source>
        <translation>正在整理 MIDI 匯流排碎片…</translation>
    </message>
    <message>
        <source>Reticulating musical splines...</source>
        <translation>正在生成音樂樣條…</translation>
    </message>
    <message>
        <source>Converting feelings to hex...</source>
        <translation>正在把情感轉換為十六進位制…</translation>
    </message>
    <message>
        <source>Compiling emotions into bytecode...</source>
        <translation>正在把情緒編譯為位元組碼…</translation>
    </message>
    <message>
        <source>Running notes through the algorithm...</source>
        <translation>正在讓音符跑一遍演算法…</translation>
    </message>
    <message>
        <source>Optimizing semibreve throughput...</source>
        <translation>正在最佳化全音符吞吐量…</translation>
    </message>
    <message>
        <source>Garbage-collecting unused rests...</source>
        <translation>正在回收未使用的休止符…</translation>
    </message>
    <message>
        <source>Allocating memory for vibes...</source>
        <translation>正在為氛圍分配記憶體…</translation>
    </message>
    <message>
        <source>Teaching the AI to feel rhythm...</source>
        <translation>正在教 AI 感受節奏…</translation>
    </message>
    <message>
        <source>Bribing the metronome...</source>
        <translation>正在賄賂節拍器…</translation>
    </message>
    <message>
        <source>Negotiating with middle C...</source>
        <translation>正在與中央 C 談判…</translation>
    </message>
    <message>
        <source>Convincing the sharps to be natural...</source>
        <translation>正在說服升號變回本位音…</translation>
    </message>
    <message>
        <source>Apologizing to the neighbors...</source>
        <translation>正在向鄰居道歉…</translation>
    </message>
    <message>
        <source>Hiding the wrong notes...</source>
        <translation>正在藏起錯誤音符…</translation>
    </message>
    <message>
        <source>Pretending to know music theory...</source>
        <translation>正在假裝懂樂理…</translation>
    </message>
    <message>
        <source>Googling what a fermata is...</source>
        <translation>正在搜尋延長記號是什麼…</translation>
    </message>
    <message>
        <source>Telling the rests to be patient...</source>
        <translation>正在告訴休止符要有耐心…</translation>
    </message>
    <message>
        <source>Feeding the MIDI hamster...</source>
        <translation>正在喂 MIDI 倉鼠…</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode — constrains output to game rules
(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)</source>
        <translation>啟用 FFXIV 吟遊詩人演奏模式 — 將輸出限制為遊戲規則
（C3-C6 範圍、單音、最多 8 條軌道、FFXIV 樂器名稱）</translation>
    </message>
    <message>
        <source>off</source>
        <comment>reasoning effort, short</comment>
        <translation>關</translation>
    </message>
    <message>
        <source>low</source>
        <comment>reasoning effort, short</comment>
        <translation>低</translation>
    </message>
    <message>
        <source>med</source>
        <comment>reasoning effort, short for medium</comment>
        <translation>中</translation>
    </message>
    <message>
        <source>high</source>
        <comment>reasoning effort, short</comment>
        <translation>高</translation>
    </message>
    <message>
        <source>xhigh</source>
        <comment>reasoning effort, short for extra high</comment>
        <translation>超高</translation>
    </message>
    <message>
        <source>max</source>
        <comment>reasoning effort, short for maximum</comment>
        <translation>最大</translation>
    </message>
    <message>
        <source>MidiPilot Settings...</source>
        <translation>MidiPilot 設定…</translation>
    </message>
    <message>
        <source>Save AI preset for this file...</source>
        <translation>為此檔案儲存 AI 預設…</translation>
    </message>
    <message>
        <source>Not configured</source>
        <translation>未設定</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>軌道 %1</translation>
    </message>
    <message>
        <source>Ch %1</source>
        <comment>channel, short</comment>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation>第 %1 小節</translation>
    </message>
    <message numerus="yes">
        <source>%n selected</source>
        <extracomment>number of selected events</extracomment>
        <translation>
            <numerusform>已選 %n 個</numerusform>
        </translation>
    </message>
    <message>
        <source>New Chat</source>
        <translation>新建對話</translation>
    </message>
    <message>
        <source>Start a new conversation?</source>
        <translation>要開始新對話嗎？</translation>
    </message>
    <message>
        <source>This will clear the current chat history and token counters.</source>
        <translation>這將清除當前對話歷史和 token 計數器。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is too large to attach.</source>
        <translation>“%1”太大，無法附加。</translation>
    </message>
    <message numerus="yes">
        <source>≈ %Ln token(s)</source>
        <translation>
            <numerusform>≈ %Ln 個 token</numerusform>
        </translation>
    </message>
    <message>
        <source>Processing...</source>
        <translation>處理中…</translation>
    </message>
    <message>
        <source>Agent running...</source>
        <translation>代理執行中…</translation>
    </message>
    <message>
        <source>Model does not support tools</source>
        <translation>模型不支援工具</translation>
    </message>
    <message>
        <source>Not during a live session</source>
        <translation>實時會話期間不可用</translation>
    </message>
    <message>
        <source>Note: Sending %1 surrounding events (~%2 tokens). Consider reducing the context range in Settings if responses are slow.</source>
        <translation>提示：正在傳送 %1 個周圍事件（約 %2 個 token）。如果響應緩慢，請考慮在設定中減小上下文範圍。</translation>
    </message>
    <message>
        <source>Actions applied.</source>
        <translation>操作已應用。</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>錯誤：%1</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>完成。</translation>
    </message>
    <message>
        <source>Response was truncated (output too large for Simple mode). Switch to **Agent** mode for complex compositions — it handles multi-step work like creating 8-track FFXIV songs.</source>
        <translation>響應被截斷（輸出對簡單模式過大）。複雜作曲請切換到 **代理** 模式 — 它可以處理建立 8 軌 FFXIV 歌曲之類的多步工作。</translation>
    </message>
    <message>
        <source>Composing actions…</source>
        <translation>正在組合操作…</translation>
    </message>
    <message>
        <source>Self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation>自愈重試 %1/%2：%3</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation>
            <numerusform>%1（重試 %n 次後）</numerusform>
        </translation>
    </message>
    <message>
        <source>Switched to &apos;%1&apos; — the agent now reads and edits that tab. The view stays here; from now on its edits (and their undo steps) are in &apos;%1&apos;.</source>
        <extracomment>%1 = the title of the tab (twice)</extracomment>
        <translation>已切換到“%1” — 代理現在讀取並編輯該標籤頁。檢視仍留在這裡；從現在起其編輯（及其復原步驟）都在“%1”中。</translation>
    </message>
    <message>
        <source>(closed document)</source>
        <translation>（已關閉的文件）</translation>
    </message>
    <message>
        <source>Agent step %1: %2...</source>
        <translation>代理步驟 %1：%2…</translation>
    </message>
    <message>
        <source>Step %1: %2</source>
        <translation>步驟 %1：%2</translation>
    </message>
    <message>
        <source>waiting for your answer</source>
        <comment>agent step</comment>
        <translation>等待你的回答</translation>
    </message>
    <message>
        <source>OK</source>
        <comment>agent step</comment>
        <translation>正常</translation>
    </message>
    <message>
        <source>retrying</source>
        <comment>agent step</comment>
        <translation>正在重試</translation>
    </message>
    <message>
        <source>failed</source>
        <comment>agent step</comment>
        <translation>失敗</translation>
    </message>
    <message>
        <source>tool</source>
        <comment>a tool call without a name</comment>
        <translation>工具</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3 - retrying with corrected instructions.</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>步驟 %1（%2）：%3 — 正在用修正後的指令重試。</translation>
    </message>
    <message>
        <source>Step %1 (%2): %3</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation>步驟 %1（%2）：%3</translation>
    </message>
    <message>
        <source>Saved %1 — the file was overwritten, as you chose for this tab.</source>
        <translation>已儲存 %1 — 檔案已被覆蓋，這是你為該標籤頁所做的選擇。</translation>
    </message>
    <message>
        <source>Saved %1 — the tab continues on this file, the previous file is unchanged.</source>
        <translation>已儲存 %1 — 標籤頁繼續在此檔案上工作，之前的檔案未改動。</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>%1 = the path of the saved file</extracomment>
        <translation>已儲存 %1</translation>
    </message>
    <message>
        <source>Thinking…</source>
        <translation>思考中…</translation>
    </message>
    <message numerus="yes">
        <source>This run worked on %n document(s): %1. Undo steps live in the document each edit was applied to - switch to that tab to undo its steps.</source>
        <extracomment>%1 = the list of tab titles</extracomment>
        <translation>
            <numerusform>本次執行處理了 %n 個文件：%1。復原步驟儲存在應用各編輯的文件中 — 請切換到相應標籤頁復原其步驟。</numerusform>
        </translation>
    </message>
    <message>
        <source>Agent error: %1</source>
        <translation>代理錯誤：%1</translation>
    </message>
    <message>
        <source>MidiPilot Agent</source>
        <translation>MidiPilot 代理</translation>
    </message>
    <message numerus="yes">
        <source>The agent has reached the step limit (%n step(s)).

The task may not be complete yet. Would you like to continue?</source>
        <translation>
            <numerusform>代理已達到步數上限（%n 步）。

任務可能尚未完成。要繼續嗎？</numerusform>
        </translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>繼續</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message numerus="yes">
        <source>Step limit reached (%n step(s)). Continuing...</source>
        <translation>
            <numerusform>已達到步數上限（%n 步）。正在繼續…</numerusform>
        </translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>複製</translation>
    </message>
    <message>
        <source>Select All</source>
        <translation>全選</translation>
    </message>
    <message>
        <source>Warning: Some events could not be applied.</source>
        <translation>警告：部分事件無法應用。</translation>
    </message>
    <message>
        <source>Invalid track index or name for rename.</source>
        <translation>用於重新命名的軌道索引或名稱無效。</translation>
    </message>
    <message>
        <source>Invalid track index for channel assignment.</source>
        <translation>用於分配通道的軌道索引無效。</translation>
    </message>
    <message>
        <source>Channel must be 0-15.</source>
        <translation>通道必須在 0-15 之間。</translation>
    </message>
    <message>
        <source>Invalid track index for remove.</source>
        <translation>用於移除的軌道索引無效。</translation>
    </message>
    <message>
        <source>Invalid target track index.</source>
        <translation>目標軌道索引無效。</translation>
    </message>
    <message>
        <source>No events found to move.</source>
        <translation>未找到可移動的事件。</translation>
    </message>
    <message>
        <source>Invalid numerator (must be 1-32).</source>
        <translation>無效的分子（必須為 1-32）。</translation>
    </message>
    <message>
        <source>Invalid denominator (must be 1, 2, 4, 8, 16, or 32).</source>
        <translation>無效的分母（必須為 1、2、4、8、16 或 32）。</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_edit.</source>
        <translation>select_and_edit 的軌道索引無效。</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_edit.</source>
        <translation>select_and_edit 的 tick 範圍無效。</translation>
    </message>
    <message>
        <source>No events provided for select_and_edit.</source>
        <translation>select_and_edit 未提供事件。</translation>
    </message>
    <message>
        <source>Invalid track index for select_and_delete.</source>
        <translation>select_and_delete 的軌道索引無效。</translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_delete.</source>
        <translation>select_and_delete 的 tick 範圍無效。</translation>
    </message>
    <message numerus="yes">
        <source>%n attachment(s) left the conversation, so the next message can be sent: %1. Attach them again for a model that reads them.</source>
        <extracomment>%1 = the file names</extracomment>
        <translation>
            <numerusform>有 %n 個附件已移出對話，以便傳送下一條訊息：%1。如果模型能讀取它們，請重新附加。</numerusform>
        </translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step under a reloaded answer, %2 = the title of the tab it worked in</extracomment>
        <translation>%1 [於 %2]</translation>
    </message>
    <message>
        <source>Steps: %1</source>
        <translation>步驟：%1</translation>
    </message>
    <message>
        <source>Loaded AI preset for this file.</source>
        <translation>已載入此檔案的 AI 預設。</translation>
    </message>
    <message>
        <source>Save AI Preset — choose MIDI file</source>
        <translation>儲存 AI 預設 — 選擇 MIDI 檔案</translation>
    </message>
    <message>
        <source>MIDI Files (*.mid *.midi *.kar);;All Files (*)</source>
        <translation>MIDI 檔案 (*.mid *.midi *.kar);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>Custom instructions for this file (optional):</source>
        <translation>此檔案的自定義指令（可選）：</translation>
    </message>
    <message>
        <source>Could not write preset file:
%1</source>
        <translation>無法寫入預設檔案：
%1</translation>
    </message>
    <message>
        <source>AI preset saved for this file.</source>
        <translation>已為此檔案儲存 AI 預設。</translation>
    </message>
    <message>
        <source>%1: Agent insert events - %2 (%3)</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events</extracomment>
        <translation>%1：代理插入事件 — %2（%3）</translation>
    </message>
    <message>
        <source>%1: Agent delete events (%2)</source>
        <translation>%1：代理刪除事件（%2）</translation>
    </message>
    <message>
        <source>%1: Agent create track - %2</source>
        <translation>%1：代理建立軌道 — %2</translation>
    </message>
    <message>
        <source>%1: Agent rename track %2 - %3</source>
        <translation>%1：代理重新命名軌道 %2 — %3</translation>
    </message>
    <message>
        <source>%1: Agent set channel - Track %2 - Ch %3</source>
        <translation>%1：代理設定通道 — 軌道 %2 — 通道 %3</translation>
    </message>
    <message>
        <source>%1: Agent remove track %2</source>
        <translation>%1：代理移除軌道 %2</translation>
    </message>
    <message>
        <source>%1: Agent move events - %2 (%3)</source>
        <translation>%1：代理移動事件 — %2（%3）</translation>
    </message>
    <message>
        <source>%1: Agent set tempo - %2 BPM</source>
        <translation>%1：代理設定速度 — %2 BPM</translation>
    </message>
    <message>
        <source>%1: Agent set time sig - %2/%3</source>
        <translation>%1：代理設定拍號 — %2/%3</translation>
    </message>
    <message>
        <source>%1: Agent edit events - %2 (%3)</source>
        <translation>%1：代理編輯事件 — %2（%3）</translation>
    </message>
    <message>
        <source>%1: Agent delete events - %2</source>
        <translation>%1：代理刪除事件 — %2</translation>
    </message>
    <message>
        <source>image</source>
        <comment>an attached picture without a name</comment>
        <translation>圖片</translation>
    </message>
    <message>
        <source>Task: None</source>
        <translation>任務：無</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>Task: instructions you write once for a recurring job. Choose one, and from then on
a short request is enough - MidiPilot and connected MCP clients know the rest.
Applies from the next message.</source>
        <translation>任務：為反覆出現的任務一次寫好的指令。選擇一個任務後，從此
只需簡短請求即可 — MidiPilot 和已連線的 MCP 客戶端知道其餘細節。
從下一條訊息開始生效。</translation>
    </message>
    <message>
        <source>⚠ The Hugging Face model list reports no inference provider with tool calling for the selected model, so it cannot be used in Agent mode.

Pick a different model, or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below. The check is made again whenever the model list is refreshed.</source>
        <translation>⚠ Hugging Face 模型列表顯示所選模型沒有支援工具呼叫的推理提供商，因此無法在代理模式下使用。

請選擇其他模型，或將此對話切換到簡單模式。

如果你認為此模型可以呼叫工具，請在下方 ⚙ 選單中選擇“重試此模型的工具支援”。每次重新整理模型列表時都會重新檢查。</translation>
    </message>
</context>
<context>
    <name>MidiSettingsWidget</name>
    <message>
        <source>Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data.</source>
        <translation>選擇 MidiEditor 在你機器上用於播放和錄製 MIDI 資料的 MIDI 埠。</translation>
    </message>
    <message>
        <source>Midi output: </source>
        <translation>MIDI 輸出： </translation>
    </message>
    <message>
        <source>Refresh port list</source>
        <translation>重新整理埠列表</translation>
    </message>
    <message>
        <source>Midi input: </source>
        <translation>MIDI 輸入： </translation>
    </message>
    <message>
        <source>FluidSynth Settings</source>
        <translation>FluidSynth 設定</translation>
    </message>
    <message>
        <source>SoundFonts (top = highest priority):</source>
        <translation>音色庫（頂部為最高優先順序）：</translation>
    </message>
    <message>
        <source>Add...</source>
        <translation>新增…</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>上移</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>下移</translation>
    </message>
    <message>
        <source>Download Default...</source>
        <translation>下載預設音色庫…</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>匯出音訊…</translation>
    </message>
    <message>
        <source>Driver:</source>
        <translation>驅動：</translation>
    </message>
    <message>
        <source>Rate:</source>
        <translation>取樣率：</translation>
    </message>
    <message>
        <source>Reverb Engine:</source>
        <translation>混響引擎：</translation>
    </message>
    <message>
        <source>FDN Reverb (Default)</source>
        <translation>FDN 混響（預設）</translation>
    </message>
    <message>
        <source>Freeverb (Pre-2.1.0)</source>
        <translation>Freeverb（2.1.0 之前）</translation>
    </message>
    <message>
        <source>LEXverb</source>
        <translation>LEXverb</translation>
    </message>
    <message>
        <source>Dattorro Reverb</source>
        <translation>Dattorro 混響</translation>
    </message>
    <message>
        <source>Gain:</source>
        <translation>增益：</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>Reset gain to default (0.50)</source>
        <translation>將增益重置為預設值（0.50）</translation>
    </message>
    <message>
        <source>Reverb</source>
        <translation>混響</translation>
    </message>
    <message>
        <source>Chorus</source>
        <translation>合唱</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色庫模式</translation>
    </message>
    <message>
        <source>Treats all 16 channels as melodic (bank 0) and injects
per-note program changes for percussion based on track names.
Enable when using FFXIV SoundFonts.</source>
        <translation>將全部 16 個通道視為旋律通道（音色庫 0），並根據軌道名稱
為打擊樂注入逐音符的音色切換。
使用 FFXIV 音色庫時請啟用。</translation>
    </message>
    <message>
        <source>Open FFXIV SoundFont Equalizer...</source>
        <translation>開啟 FFXIV 音色庫均衡器…</translation>
    </message>
    <message>
        <source>Per-instrument volume mixer for the FFXIV SoundFont.
Let you trim each instrument&apos;s loudness and save presets.</source>
        <translation>FFXIV 音色庫的逐樂器音量混音器。
可調節每個樂器的響度並儲存預設。</translation>
    </message>
    <message>
        <source>FFXIV Voice Limiter:</source>
        <translation>FFXIV 聲部限制器：</translation>
    </message>
    <message>
        <source>Auto (follow FFXIV Mode)</source>
        <translation>自動（跟隨 FFXIV 模式）</translation>
    </message>
    <message>
        <source>Always On</source>
        <translation>始終開啟</translation>
    </message>
    <message>
        <source>Always Off</source>
        <translation>始終關閉</translation>
    </message>
    <message>
        <source>Controls the FFXIV voice-load gauge in the toolbar.
Auto: enabled while FFXIV SoundFont Mode is on.
Always On: always analyse, even with normal SoundFonts.
Always Off: hide the gauge entirely.</source>
        <translation>控制工具欄中的 FFXIV 聲部負載計。
自動：FFXIV 音色庫模式開啟時啟用。
始終開啟：始終分析，即使使用普通音色庫。
始終關閉：完全隱藏該計。</translation>
    </message>
    <message>
        <source>Commodore 64 / SID</source>
        <translation>Commodore 64 / SID</translation>
    </message>
    <message>
        <source>C64 sound (what the C64 toolbar button activates):</source>
        <translation>C64 聲音（C64 工具欄按鈕啟用的方式）：</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with C64 timbres</source>
        <translation>音色庫 — 用 C64 音色播放轉換後的 MIDI</translation>
    </message>
    <message>
        <source>Emulation — play the original SID via libsidplayfp (authentic)</source>
        <translation>模擬 — 透過 libsidplayfp 播放原始 SID（原汁原味）</translation>
    </message>
    <message>
        <source>Authentic playback: the C64 toolbar button plays the original .sid
through the libsidplayfp engine (instead of the converted MIDI).</source>
        <translation>原聲播放：C64 工具欄按鈕會透過 libsidplayfp 引擎播放原始 .sid
（而不是轉換後的 MIDI）。</translation>
    </message>
    <message>
        <source>Emulation needs an imported .sid file. Open a .sid first to play
the original tune; a plain MIDI can only use the SoundFont.</source>
        <translation>模擬需要已匯入的 .sid 檔案。請先開啟 .sid 以播放
原始曲目；普通 MIDI 只能使用音色庫。</translation>
    </message>
    <message>
        <source>Default SID import length when no loop is detected:</source>
        <translation>未檢測到迴圈時的預設 SID 匯入時長：</translation>
    </message>
    <message>
        <source> s</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>SID tunes loop forever; when automatic loop detection fails the
importer captures this many seconds (still overridable per import).</source>
        <translation>SID 曲目會無限迴圈；當自動檢測迴圈失敗時，
匯入器會擷取這麼多秒（每次匯入仍可覆蓋）。</translation>
    </message>
    <message>
        <source>FluidSynth Error</source>
        <translation>FluidSynth 錯誤</translation>
    </message>
    <message>
        <source>Failed to initialize FluidSynth.

None of the available audio drivers could be loaded.
Please check your audio setup.</source>
        <translation>無法初始化 FluidSynth。

未能載入任何可用的音訊驅動。
請檢查你的音訊設定。</translation>
    </message>
    <message>
        <source>Select SoundFont Files</source>
        <translation>選擇音色庫檔案</translation>
    </message>
    <message>
        <source>SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)</source>
        <translation>音色庫檔案 (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>SoundFont Error</source>
        <translation>音色庫錯誤</translation>
    </message>
    <message>
        <source>The following SoundFonts could not be loaded:

%1</source>
        <translation>以下音色庫無法載入：

%1</translation>
    </message>
    <message>
        <source>FluidSynth (Built-in Synthesizer)</source>
        <translation>FluidSynth（內建合成器）</translation>
    </message>
    <message>
        <source>Midi I/O</source>
        <translation>MIDI 輸入/輸出</translation>
    </message>
</context>
<context>
    <name>MidiSnippet</name>
    <message>
        <source>No document is open.</source>
        <translation>沒有開啟的文件。</translation>
    </message>
    <message>
        <source>The prompt range is empty.</source>
        <translation>提示範圍為空。</translation>
    </message>
    <message>
        <source>The selection contains no notes.</source>
        <translation>選區內沒有音符。</translation>
    </message>
    <message>
        <source>There are no audible notes in the prompt range.</source>
        <translation>提示範圍內沒有可聽見的音符。</translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: the last bar alone has more than %n event(s).</source>
        <translation>
            <numerusform>提示過於密集：僅最後一個小節就超過 %n 個事件。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: its bars with notes have more than %n event(s), and the bars after them are empty.</source>
        <translation>
            <numerusform>提示過於密集：其中帶音符的小節合計超過 %n 個事件，且其後的各小節為空。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiTrack</name>
    <message>
        <source>Untitled track</source>
        <translation>未命名軌道</translation>
    </message>
</context>
<context>
    <name>MiscWidget</name>
    <message>
        <source>Velocity</source>
        <translation>力度</translation>
    </message>
    <message>
        <source>Control Change</source>
        <translation>控制器變化</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>彎音</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>鍵壓</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>通道壓力</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Changed selection</source>
        <translation>已更改選區</translation>
    </message>
    <message>
        <source>Cleared selection</source>
        <translation>已清除選區</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>已編輯力度</translation>
    </message>
    <message>
        <source>Edited Control Change Events</source>
        <translation>已編輯控制器變化事件</translation>
    </message>
    <message>
        <source>Edited Pitch Bend Events</source>
        <translation>已編輯彎音事件</translation>
    </message>
    <message>
        <source>Edited Key Pressure Events</source>
        <translation>已編輯鍵壓事件</translation>
    </message>
    <message>
        <source>Edited Channel Pressure Events</source>
        <translation>已編輯通道壓力事件</translation>
    </message>
    <message>
        <source>Edited Tempo Change Events</source>
        <translation>已編輯速度變化事件</translation>
    </message>
    <message>
        <source>Inserted Control Change Event</source>
        <translation>已插入控制器變化事件</translation>
    </message>
    <message>
        <source>Inserted Pitch Bend Event</source>
        <translation>已插入彎音事件</translation>
    </message>
    <message>
        <source>Inserted Key Pressure Event</source>
        <translation>已插入鍵壓事件</translation>
    </message>
    <message>
        <source>Inserted Channel Pressure Event</source>
        <translation>已插入通道壓力事件</translation>
    </message>
    <message>
        <source>Inserted Tempo Change Event</source>
        <translation>已插入速度變化事件</translation>
    </message>
    <message>
        <source>Changed velocity</source>
        <translation>已更改力度</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>選擇不確定的音符</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>與錄音比對…</translation>
    </message>
</context>
<context>
    <name>ModelChoice</name>
    <message>
        <source>&quot;%1&quot; runs on this PC, but new material and bars with drums only are written by a midi-composer model, and none is installed here. Install a midi-composer model for this PC in Models..., or choose a Space model.</source>
        <translation>「%1」在本機執行，但新素材及僅含鼓的小節由 midi-composer 模型寫入，而本機未安裝此類模型。請在「模型…」中為本機安裝一個 midi-composer 模型，或選擇 Space 模型。</translation>
    </message>
</context>
<context>
    <name>ModelFavoritesDialog</name>
    <message>
        <source>Model Favorites</source>
        <translation>模型收藏</translation>
    </message>
    <message>
        <source>Pick the models you actually use per provider. If none are
selected for a provider, every chat-capable model in the cache
is shown. Image, audio, video and embedding models are always
filtered out.</source>
        <translation>為每個服務商挑選你實際使用的模型。
若某服務商未選擇任何模型，
則顯示快取中所有支援對話的模型。
影象、音訊、影片和嵌入模型始終會被過濾掉。</translation>
    </message>
    <message>
        <source>OpenAI</source>
        <translation>OpenAI</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI（ChatGPT 套餐）</translation>
    </message>
    <message>
        <source>The models your ChatGPT plan offers MidiEditor AI.</source>
        <translation>你的 ChatGPT 套餐為 MidiEditor AI 提供的模型。</translation>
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
        <translation>自定義</translation>
    </message>
    <message>
        <source>The Custom provider configured by hand, without a provider profile.</source>
        <translation>手動設定的自定義服務商，不使用服務商設定。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot;
%2</source>
        <translation>服務商設定“%1”
%2</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全選</translation>
    </message>
    <message>
        <source>Clear current tab</source>
        <translation>清除當前標籤頁</translation>
    </message>
    <message>
        <source>Refresh from endpoint</source>
        <translation>從端點重新整理</translation>
    </message>
    <message>
        <source>Fetches the model list from this profile&apos;s own endpoint.
The connection MidiPilot currently uses is not changed.</source>
        <translation>從該設定自身的端點獲取模型列表。
不會更改 MidiPilot 當前使用的連線。</translation>
    </message>
    <message>
        <source>No models loaded from your ChatGPT plan yet.
Sign in under Settings → MidiPilot AI (OpenAI, &quot;ChatGPT plan&quot;),
then click &quot;Refresh from endpoint&quot; here.</source>
        <translation>尚未從你的 ChatGPT 套餐載入任何模型。
請在 設定 → MidiPilot AI（OpenAI，「ChatGPT 套餐」）中登入，
然後在此點選「從端點重新整理」。</translation>
    </message>
    <message>
        <source>No cached models for %1.
Open Settings → AI and click the refresh icon next to the
model dropdown to fetch the live list, then come back here.</source>
        <translation>沒有 %1 的快取模型。
請開啟 設定 → AI，點選模型下拉框旁的
重新整理圖示以獲取實時列表，然後回到這裡。</translation>
    </message>
    <message>
        <source>No cached models for the provider profile &quot;%1&quot;.
Click &quot;Refresh from endpoint&quot; to fetch its model list.</source>
        <translation>服務商設定“%1”沒有快取模型。
點選“從端點重新整理”以獲取其模型列表。</translation>
    </message>
    <message>
        <source>Loads the model list of your ChatGPT plan with the signed-in account.
Uses no plan usage. The connection MidiPilot uses is not changed.</source>
        <translation>使用已登入的賬戶載入你 ChatGPT 套餐的模型列表。
不消耗套餐用量，也不會更改 MidiPilot 使用的連線。</translation>
    </message>
    <message>
        <source>The provider profile &quot;%1&quot; no longer exists.</source>
        <translation>服務商設定“%1”已不存在。</translation>
    </message>
    <message>
        <source>Fetching models for &quot;%1&quot;…</source>
        <translation>正在為“%1”獲取模型…</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>重新整理失敗：%1</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Sign in under Settings → MidiPilot AI first.</source>
        <translation>未透過 ChatGPT 登入。請先在 設定 → MidiPilot AI 中登入。</translation>
    </message>
    <message>
        <source>Loading the models of your ChatGPT plan…</source>
        <translation>正在載入你 ChatGPT 套餐的模型…</translation>
    </message>
    <message>
        <source>your ChatGPT sign-in has expired - sign in again in Settings.</source>
        <translation>你的 ChatGPT 登入已過期 — 請在設定中重新登入。</translation>
    </message>
    <message>
        <source>couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>無法連線 ChatGPT 登入服務。</translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot;: %n chat model(s) cached.</source>
        <translation>
            <numerusform>“%1”：已快取 %n 個對話模型。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1  — %L2 ctx</source>
        <comment>a model and its context window in tokens</comment>
        <translation>%1  — %L2 上下文</translation>
    </message>
</context>
<context>
    <name>ModelListFetcher</name>
    <message>
        <source>Sign in with ChatGPT to load your plan&apos;s models</source>
        <translation>透過 ChatGPT 登入以載入你套餐的模型</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登入已過期。請重新登入。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service</source>
        <translation>無法連線 ChatGPT 登入服務</translation>
    </message>
    <message>
        <source>No base URL configured for Custom provider</source>
        <translation>自定義服務商未設定基礎 URL</translation>
    </message>
    <message>
        <source>Network error: %1</source>
        <translation>網路錯誤：%1</translation>
    </message>
    <message>
        <source>HTTP %1: %2</source>
        <translation>HTTP %1：%2</translation>
    </message>
    <message>
        <source>HTTP %1: unexpected redirect, not followed</source>
        <translation>HTTP %1：意外的重定向，未跟隨</translation>
    </message>
    <message>
        <source>Invalid JSON response</source>
        <translation>JSON 響應無效</translation>
    </message>
    <message>
        <source>No usable chat models in response</source>
        <translation>響應中沒有可用的對話模型</translation>
    </message>
</context>
<context>
    <name>MuScriptorGenerator</name>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>此版本不含 ONNX Runtime — 轉錄不可用。</translation>
    </message>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 必須是正數</translation>
    </message>
    <message>
        <source>%1 leaves no room for the frames and the tokens</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation>%1 沒有為幀和 token 留出空間</translation>
    </message>
    <message>
        <source>No transcription model in &quot;%1&quot; (it needs frontend.onnx, decoder.onnx and muscriptor.json).</source>
        <translation>“%1”中沒有轉錄模型（需要 frontend.onnx、decoder.onnx 和 muscriptor.json）。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor.</source>
        <translation>“%1”不是編輯器用的 MuScriptor 匯出。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor: %2.</source>
        <extracomment>%1 the file muscriptor.json, %2 what is wrong in it (&quot;frames must be a positive number&quot;)</extracomment>
        <translation>“%1”不是編輯器用的 MuScriptor 匯出：%2。</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a MuScriptor export for the editor.</source>
        <translation>“%1”中的模型不是編輯器用的 MuScriptor 匯出。</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>未載入模型。</translation>
    </message>
    <message>
        <source>The recording is empty.</source>
        <translation>錄音為空。</translation>
    </message>
    <message>
        <source>None of the listed instruments is one the model knows.</source>
        <translation>列出的樂器中沒有模型認識的。</translation>
    </message>
    <message>
        <source>Too many instruments for the model&apos;s context.</source>
        <translation>樂器太多，超出模型上下文。</translation>
    </message>
    <message>
        <source>Too many notes sound at once for the model (%1 at %2 s).</source>
        <extracomment>%1 how many notes, %2 where in the recording (seconds)</extracomment>
        <translation>同時發聲的音符太多，超出模型處理能力（%1，位於 %2 秒）。</translation>
    </message>
    <message>
        <source>The model&apos;s front end gave %1 rows where %2 were expected: the export does not match its muscriptor.json.</source>
        <translation>模型前端給出了 %1 行，而預期為 %2 行：該匯出與其 muscriptor.json 不匹配。</translation>
    </message>
</context>
<context>
    <name>MuScriptorTokens</name>
    <message>
        <source>Acoustic piano</source>
        <translation>原聲鋼琴</translation>
    </message>
    <message>
        <source>Electric piano</source>
        <translation>電鋼琴</translation>
    </message>
    <message>
        <source>Chromatic percussion</source>
        <translation>有調打擊樂</translation>
    </message>
    <message>
        <source>Organ</source>
        <translation>風琴</translation>
    </message>
    <message>
        <source>Acoustic guitar</source>
        <translation>原聲吉他</translation>
    </message>
    <message>
        <source>Clean electric guitar</source>
        <translation>清音電吉他</translation>
    </message>
    <message>
        <source>Distorted electric guitar</source>
        <translation>失真電吉他</translation>
    </message>
    <message>
        <source>Acoustic bass</source>
        <translation>原聲貝斯</translation>
    </message>
    <message>
        <source>Electric bass</source>
        <translation>電貝斯</translation>
    </message>
    <message>
        <source>Violin</source>
        <translation>小提琴</translation>
    </message>
    <message>
        <source>Viola</source>
        <translation>中提琴</translation>
    </message>
    <message>
        <source>Cello</source>
        <translation>大提琴</translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation>低音提琴</translation>
    </message>
    <message>
        <source>Orchestral harp</source>
        <translation>管絃豎琴</translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation>定音鼓</translation>
    </message>
    <message>
        <source>String ensemble</source>
        <translation>絃樂合奏</translation>
    </message>
    <message>
        <source>Synth strings</source>
        <translation>合成絃樂</translation>
    </message>
    <message>
        <source>Voice</source>
        <translation>人聲</translation>
    </message>
    <message>
        <source>Orchestra hit</source>
        <translation>管絃樂重擊</translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation>小號</translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation>長號</translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation>大號</translation>
    </message>
    <message>
        <source>French horn</source>
        <translation>圓號</translation>
    </message>
    <message>
        <source>Brass section</source>
        <translation>銅管組</translation>
    </message>
    <message>
        <source>Soprano and alto sax</source>
        <translation>高音與中音薩克斯</translation>
    </message>
    <message>
        <source>Tenor sax</source>
        <translation>次中音薩克斯</translation>
    </message>
    <message>
        <source>Baritone sax</source>
        <translation>上低音薩克斯</translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation>雙簧管</translation>
    </message>
    <message>
        <source>English horn</source>
        <translation>英國管</translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation>巴松管</translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation>單簧管</translation>
    </message>
    <message>
        <source>Flutes</source>
        <translation>長笛組</translation>
    </message>
    <message>
        <source>Synth lead</source>
        <translation>合成主音</translation>
    </message>
    <message>
        <source>Synth pad</source>
        <translation>合成鋪底</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>鼓組</translation>
    </message>
</context>
<context>
    <name>NToleQuantizationDialog</name>
    <message>
        <source>Tuplet Quantization</source>
        <translation>連音量化</translation>
    </message>
    <message>
        <source>tuplet: </source>
        <translation>連音： </translation>
    </message>
    <message>
        <source>instead of: </source>
        <translation>而不是： </translation>
    </message>
    <message>
        <source>Whole note</source>
        <translation>全音符</translation>
    </message>
    <message>
        <source>Half note</source>
        <translation>二分音符</translation>
    </message>
    <message>
        <source>Quarter note</source>
        <translation>四分音符</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation>%1 分音符</translation>
    </message>
</context>
<context>
    <name>NativeBackend</name>
    <message>
        <source>A generation is already running.</source>
        <translation>已有生成正在進行。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本機生成器不可用。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it or add a folder with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>模型「%1」未安裝 — 請下載它，或用 MidiCreator 中的「模型…」新增資料夾。</translation>
    </message>
    <message>
        <source>The prompt is not a MIDI file.</source>
        <translation>提示不是 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>正在載入模型…</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>正在等待上一次執行停止…</translation>
    </message>
    <message>
        <source>The native generator returned no variants.</source>
        <translation>本機生成器未返回任何變體。</translation>
    </message>
    <message numerus="yes">
        <source>Generating on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>正在顯示卡上生成（%n 個變體）…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Generating on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>正在本機生成（%n 個變體）…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%n 個變體中有 %1 個在請求的小節末尾處停止，在最多 %3 中用了 %2。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n 個事件</numerusform>
        </translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; or the key &quot;%2&quot; - it chooses that itself.</source>
        <translation>無法為模型指定拍號“%1”或調性“%2” — 它自行選擇。</translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; - it chooses that itself.</source>
        <translation>無法為模型指定拍號“%1” — 它自行選擇。</translation>
    </message>
    <message>
        <source>The model cannot be given the key &quot;%1&quot; - it chooses that itself.</source>
        <translation>無法為模型指定調性“%1” — 它自行選擇。</translation>
    </message>
</context>
<context>
    <name>NativeDevice</name>
    <message>
        <source>this build of the editor cannot run models on this PC</source>
        <translation>此版本的編輯器無法在本機執行模型</translation>
    </message>
    <message>
        <source>a restart of the editor (the runtime&apos;s graphics card support is installed; the processor runtime stays in use until then)</source>
        <translation>重啟編輯器（執行時的顯示卡支援已安裝；在此之前仍使用處理器執行時）</translation>
    </message>
    <message>
        <source>the runtime&apos;s graphics card support (&quot;Models...&quot; downloads it)</source>
        <translation>執行時的顯示卡支援（「模型…」可下載它）</translation>
    </message>
    <message>
        <source>no NVIDIA graphics card</source>
        <translation>沒有 NVIDIA 顯示卡</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1)</source>
        <translation>用於 CUDA 12 的 cuDNN 9（%1）</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1)</source>
        <translation>CUDA 12 執行時（%1）</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)</source>
        <translation>用於 CUDA 12 的 cuDNN 9（%1 無法載入 — Windows 錯誤 %2）</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1 does not load - Windows error %2)</source>
        <translation>CUDA 12 執行時（%1 無法載入 — Windows 錯誤 %2）</translation>
    </message>
    <message>
        <source>a CUDA device (the driver does not answer - update the NVIDIA driver)</source>
        <translation>CUDA 裝置（驅動無響應 — 請更新 NVIDIA 驅動）</translation>
    </message>
    <message>
        <source>a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)</source>
        <translation>更新的 NVIDIA 驅動（它支援 CUDA %1，需要 CUDA 12）</translation>
    </message>
    <message>
        <source>the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer driver helps</source>
        <translation>驅動支援 CUDA %1，執行時為 %2 — 若顯示卡出問題，更新驅動可能有幫助</translation>
    </message>
    <message>
        <source>CUDA is only checked on Windows</source>
        <translation>僅在 Windows 上檢查 CUDA</translation>
    </message>
    <message>
        <source>graphics card (CUDA)</source>
        <translation>顯示卡（CUDA）</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>處理器</translation>
    </message>
    <message>
        <source>For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 (developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.</source>
        <translation>如需使用顯示卡：支援當前驅動的 NVIDIA 顯示卡、CUDA Toolkit 12.x（developer.nvidia.com/cuda-downloads — 版本 12，不是 13）以及用於 CUDA 12 的 cuDNN 9（developer.nvidia.com/cudnn-downloads）；編輯器會在各自的安裝資料夾中查詢它們。</translation>
    </message>
    <message>
        <source>%1, CUDA %2</source>
        <translation>%1，CUDA %2</translation>
    </message>
    <message>
        <source>GPU not available - missing: %1</source>
        <translation>GPU 不可用 — 缺少：%1</translation>
    </message>
</context>
<context>
    <name>NativeGenerator</name>
    <message>
        <source>No model in &quot;%1&quot; (it needs model_base.onnx and model_token.onnx).</source>
        <translation>“%1”中沒有模型（需要 model_base.onnx 和 model_token.onnx）。</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a midi-composer (v2) export.</source>
        <translation>“%1”中的模型不是 midi-composer (v2) 匯出。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本機生成器不可用。</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>未載入模型。</translation>
    </message>
    <message>
        <source>The prompt is empty.</source>
        <translation>提示為空。</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives hidden states of another size than a midi-composer (v2) export.</source>
        <translation>“%1”中的模型給出的隱藏狀態尺寸與 midi-composer (v2) 匯出不同。</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives logits of another size than a midi-composer (v2) export.</source>
        <translation>“%1”中的模型給出的 logits 尺寸與 midi-composer (v2) 匯出不同。</translation>
    </message>
</context>
<context>
    <name>NativeModels</name>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of the size and clearly faster, a little less accurate. For a PC whose processor or graphics card is too slow for medium. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>將錄音轉換為 MIDI（轉錄標籤頁）— 更輕量的模型：體積為三分之一，明顯更快，準確度略低。適用於處理器或顯示卡對 medium 來說太慢的電腦。作者權重已為編輯器轉換 — 僅限非商業用途。</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the one to start with: more accurate than small, three times the size and slower; fastest on a graphics card. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>將錄音轉換為 MIDI（轉錄標籤頁）— 首選模型：比 small 更準確，體積為其三倍、速度更慢；在顯示卡上最快。作者權重已為編輯器轉換 — 僅限非商業用途。</translation>
    </message>
    <message>
        <source>Finds tempo, bars and time signature for a transcription. The authors&apos; model converted for the editor.</source>
        <translation>為轉錄查詢速度、小節和拍號。作者的模型已為編輯器轉換。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, compose, re-pitch.</source>
        <translation>Orpheus Music Transformer 基礎模型，已為編輯器轉換（4 位）：續寫、作曲、重新音高。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the large quality fine-tune, converted for the editor (4 bit): more detail, slower.</source>
        <translation>Orpheus Music Transformer 大型高質量微調版，已為編輯器轉換（4 位）：細節更多，速度更慢。</translation>
    </message>
    <message>
        <source>The generic model - the Space&apos;s default. A good all-rounder.</source>
        <translation>通用模型 — 該 Space 的預設模型。全能之選。</translation>
    </message>
    <message>
        <source>A generic model of the same size with its own training.</source>
        <translation>同體積的通用模型，訓練資料不同。</translation>
    </message>
    <message>
        <source>The large one (24 layers): more detail, about twice as slow and twice the memory.</source>
        <translation>大型版本（24 層）：細節更多，速度約慢一倍，記憶體約多一倍。</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on J-pop.</source>
        <translation>tv2o-medium 在 J-pop 上的微調版。</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on Touhou game music.</source>
        <translation>tv2o-medium 在東方遊戲音樂上的微調版。</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>未說明</translation>
    </message>
    <message>
        <source>A community model built like tv2o-medium.</source>
        <translation>按 tv2o-medium 架構構建的社群模型。</translation>
    </message>
    <message>
        <source>Found on Hugging Face.</source>
        <translation>在 Hugging Face 上找到。</translation>
    </message>
    <message>
        <source>No folder.</source>
        <translation>無資料夾。</translation>
    </message>
    <message>
        <source>The folder does not exist.</source>
        <translation>資料夾不存在。</translation>
    </message>
    <message>
        <source>It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, beat_model.onnx and beat_this.json (the beat tracker).</source>
        <translation>它需要 model_base.onnx 和 model_token.onnx（midi-composer 的 ONNX 匯出），或 orpheus.onnx（為編輯器匯出的 Orpheus），frontend.onnx、decoder.onnx 和 muscriptor.json（為編輯器匯出的 MuScriptor），或 beat_frontend.onnx、beat_model.onnx 和 beat_this.json（節拍追蹤器）。</translation>
    </message>
    <message>
        <source>Its tokenizer is %1 - only v2 models work (not the older midi-model).</source>
        <translation>其分詞器為 %1 — 僅支援 v2 模型（不支援較舊的 midi-model）。</translation>
    </message>
    <message>
        <source>midi-composer (native, on this PC)</source>
        <translation>midi-composer（本機原生）</translation>
    </message>
    <message>
        <source>%1 (native, own)</source>
        <extracomment>a model folder of the user&apos;s own that runs in the editor; %1 = its name</extracomment>
        <translation>%1（原生，自定義）</translation>
    </message>
    <message>
        <source>%1 (native)</source>
        <extracomment>a model that runs in the editor; %1 = its name</extracomment>
        <translation>%1（原生）</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>缺少 %1</translation>
    </message>
    <message>
        <source>%1 has %2 bytes instead of %3</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 為 %2 位元組，而非 %3</translation>
    </message>
    <message>
        <source>%1 cannot be read</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>無法讀取 %1</translation>
    </message>
    <message>
        <source>the check of %1 was stopped</source>
        <extracomment>a downloaded file&apos;s check, given up by Cancel; %1 is the file name</extracomment>
        <translation>%1 的檢查已中止</translation>
    </message>
    <message>
        <source>%1 is not the published file</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation>%1 不是已釋出的檔案</translation>
    </message>
</context>
<context>
    <name>NativeModelsDialog</name>
    <message>
        <source>Native models</source>
        <translation>原生模型</translation>
    </message>
    <message>
        <source>Downloaded once from Hugging Face into %1. After that everything runs on this PC.</source>
        <translation>從 Hugging Face 下載一次到 %1，之後所有運算都在本機進行。</translation>
    </message>
    <message>
        <source>Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, no quota, nothing leaves the PC. You choose which: they come from their authors&apos; Hugging Face pages into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add a folder of your own.</source>
        <translation>這些模型在編輯器內、在本機（處理器或顯示卡）上執行 — 不需要 Python，不需要伺服器，沒有配額，資料不會離開本機。由你選擇用哪些：它們會從作者的 Hugging Face 頁面下載到 %1，不會未經詢問就下載任何內容。大小、許可證和可用性都實時從 Hugging Face 讀取。任何 midi-composer 的 ONNX 匯出都可使用：可以搜尋更多、輸入倉庫 ID，或新增自己的資料夾。</translation>
    </message>
    <message>
        <source>Where to start</source>
        <translation>從哪裡開始</translation>
    </message>
    <message>
        <source>For the Transcribe tab: &quot;MuScriptor medium&quot; turns a recording into MIDI (small is the lighter one, for a slower PC), and &quot;Beat This!&quot; adds tempo, bars and time signature. The other models compose - they are for MidiCreator and Song Plan.</source>
        <translation>轉錄標籤頁：「MuScriptor medium」把錄音轉換為 MIDI（small 是更輕量的版本，適合較慢的電腦），「Beat This!」則補充速度、小節和拍號。其他模型用於作曲 — 它們服務於 MidiCreator 和歌曲規劃。</translation>
    </message>
    <message>
        <source>For MidiCreator and Song Plan, to start with: &quot;midi-composer tv2o-medium&quot; composes and continues in both, and &quot;Orpheus medium&quot; adds its own continuations and re-pitching (in Song Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the Transcribe tab.</source>
        <translation>MidiCreator 和歌曲規劃的起步選擇：「midi-composer tv2o-medium」在兩者中都能作曲和續寫，「Orpheus medium」提供自己的續寫和重新音高（在歌曲規劃中會與 midi-composer 模型配合使用）。MuScriptor 和 Beat This! 用於轉錄標籤頁。</translation>
    </message>
    <message>
        <source>The column &quot;For&quot; says what a model is used for, and &quot;recommended&quot; marks the ones to start with: &quot;Orpheus medium&quot; and &quot;midi-composer tv2o-medium&quot; for MidiCreator and Song Plan, &quot;MuScriptor medium&quot; and &quot;Beat This!&quot; for the Transcribe tab.</source>
        <translation>「用途」列說明模型的用途，標有「推薦」的是起步之選：MidiCreator 和歌曲規劃用「Orpheus medium」和「midi-composer tv2o-medium」，轉錄標籤頁用「MuScriptor medium」和「Beat This!」。</translation>
    </message>
    <message>
        <source>On the project&apos;s Hugging Face account &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, converted for the editor: %2. The midi-composer models come from their authors&apos; own pages.</source>
        <translation>專案的 Hugging Face 賬號 &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt; 上提供了為編輯器轉換的版本：%2。midi-composer 系列模型來自其作者自己的頁面。</translation>
    </message>
    <message>
        <source>For an NVIDIA graphics card: the runtime&apos;s GPU build with its CUDA provider. The card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings &gt; MIDI Models &gt; Device says what is missing.</source>
        <translation>使用 NVIDIA 顯示卡時：執行時的 GPU 版本及其 CUDA 提供程式。顯示卡還需要最新的驅動、CUDA Toolkit 12.x 和 cuDNN 9 —「設定 &gt; MIDI 模型 &gt; 裝置」會提示缺少什麼。</translation>
    </message>
    <message>
        <source>Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)</source>
        <translation>搜尋 Hugging Face（例如 midi-model），或輸入倉庫 ID（使用者/名稱）</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>搜尋</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>重新整理</translation>
    </message>
    <message>
        <source>Asks Hugging Face again about the models it could not reach</source>
        <translation>重新向 Hugging Face 查詢此前無法訪問的模型</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>模型</translation>
    </message>
    <message>
        <source>For</source>
        <translation>用途</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>作者</translation>
    </message>
    <message>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <source>License</source>
        <translation>許可證</translation>
    </message>
    <message>
        <source>Also as Space</source>
        <translation>也可作為 Space</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>狀態</translation>
    </message>
    <message>
        <source>What the model is used for - the tab that lists it once it is downloaded. &quot;recommended&quot; marks the one to start with.</source>
        <translation>模型的用途 — 下載後會出現在對應的標籤頁中。標有「推薦」的是起步之選。</translation>
    </message>
    <message>
        <source>Every model in this list runs on this PC once it is downloaded. Some also run online on a Hugging Face Space - without a download, but the bars of the prompt are sent there and the Space&apos;s GPU quota applies.</source>
        <translation>此列表中的模型下載後都在本機執行。有些也可在 Hugging Face Space 上線上執行 — 無需下載，但提示詞的小節會被髮送到那裡，並佔用該 Space 的 GPU 配額。</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>更多資訊</translation>
    </message>
    <message>
        <source>All models...</source>
        <translation>所有模型…</translation>
    </message>
    <message>
        <source>Shows the whole model manager - the downloads go on</source>
        <translation>顯示完整的模型管理器 — 下載繼續進行</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下載</translation>
    </message>
    <message>
        <source>Cancel download</source>
        <translation>取消下載</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Hugging Face page</source>
        <translation>Hugging Face 頁面</translation>
    </message>
    <message>
        <source>Add folder...</source>
        <translation>新增資料夾…</translation>
    </message>
    <message>
        <source>A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</source>
        <translation>ONNX 模型匯出的資料夾：midi-composer（model_base.onnx、model_token.onnx、config.json — 例如量化後的小型副本）、Orpheus（orpheus.onnx）、MuScriptor（frontend.onnx、decoder.onnx、muscriptor.json）或節拍追蹤器 Beat This!（beat_frontend.onnx、beat_model.onnx、beat_this.json）</translation>
    </message>
    <message>
        <source>Remove from list</source>
        <translation>從列表中移除</translation>
    </message>
    <message>
        <source>Your own folder or a model you added - files on disk stay (a partial download is offered for deletion)</source>
        <translation>你自己的資料夾或新增的模型 — 磁碟上的檔案會保留（部分下載的內容可選擇刪除）</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>開啟資料夾</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>已取消</translation>
    </message>
    <message>
        <source>Download running</source>
        <translation>正在下載</translation>
    </message>
    <message>
        <source>Stop the download? What has arrived stays - the next Download continues there.</source>
        <translation>停止下載嗎？已下載的部分會保留 — 下次「下載」會從那裡繼續。</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>已安裝</translation>
    </message>
    <message>
        <source>not usable: %1</source>
        <translation>不可用：%1</translation>
    </message>
    <message>
        <source>downloading...</source>
        <translation>正在下載…</translation>
    </message>
    <message>
        <source>being downloaded in another window</source>
        <translation>正在另一個視窗中下載</translation>
    </message>
    <message>
        <source>installed (no longer on Hugging Face)</source>
        <translation>已安裝（Hugging Face 上已不存在）</translation>
    </message>
    <message>
        <source>installed (Hugging Face not reachable)</source>
        <translation>已安裝（無法連線 Hugging Face）</translation>
    </message>
    <message>
        <source>Hugging Face not reachable (%1) - Refresh asks again</source>
        <translation>無法連線 Hugging Face（%1）—「重新整理」會重新查詢</translation>
    </message>
    <message>
        <source>checking...</source>
        <translation>正在檢查…</translation>
    </message>
    <message>
        <source>gated - needs a Hugging Face account, which downloads here do not use</source>
        <translation>受限 — 需要 Hugging Face 賬號，此處的下載不使用賬號</translation>
    </message>
    <message>
        <source>no ONNX export</source>
        <translation>無 ONNX 匯出</translation>
    </message>
    <message>
        <source>not complete on Hugging Face</source>
        <translation>在 Hugging Face 上不完整</translation>
    </message>
    <message>
        <source>Hugging Face names no size for its files</source>
        <translation>Hugging Face 未給出檔案大小</translation>
    </message>
    <message>
        <source>partly downloaded - Download continues</source>
        <translation>已部分下載 —「下載」將繼續</translation>
    </message>
    <message>
        <source>found - Download adds it</source>
        <translation>已找到 —「下載」會將其加入</translation>
    </message>
    <message>
        <source>available</source>
        <translation>可用</translation>
    </message>
    <message>
        <source>your folder</source>
        <translation>你的資料夾</translation>
    </message>
    <message>
        <source>%1 - recommended</source>
        <translation>%1 — 推薦</translation>
    </message>
    <message>
        <source>The one to start with for this use.</source>
        <translation>適合該用途的起步之選。</translation>
    </message>
    <message>
        <source>Downloaded from huggingface.co/%1</source>
        <translation>下載自 huggingface.co/%1</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>未註明</translation>
    </message>
    <message>
        <source>Only on this PC - no Space runs this model.</source>
        <translation>僅在本機執行 — 沒有 Space 提供該模型。</translation>
    </message>
    <message>
        <source>%1 Space</source>
        <translation>%1 Space</translation>
    </message>
    <message>
        <source>Also runs online on the %1 Space as &quot;%2&quot; - choose it in the model list without downloading.</source>
        <translation>也可在 %1 Space 上以「%2」線上執行 — 無需下載，直接在選擇模型列表中選用。</translation>
    </message>
    <message>
        <source>the transcription model (%1, non-commercial use only)</source>
        <translation>轉錄模型（%1，僅限非商業用途）</translation>
    </message>
    <message>
        <source>finds tempo, bars and time signature</source>
        <translation>識別速度、小節和拍號</translation>
    </message>
    <message>
        <source>composes and continues</source>
        <translation>作曲與續寫</translation>
    </message>
    <message>
        <source>%1 - %2 (%3)</source>
        <translation>%1 — %2（%3）</translation>
    </message>
    <message>
        <source>ONNX Runtime %1 - what the models run on (%2)</source>
        <translation>ONNX Runtime %1 — 模型的執行環境（%2）</translation>
    </message>
    <message>
        <source>ONNX Runtime - what the models run on</source>
        <translation>ONNX Runtime — 模型的執行環境</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>%1 could not be downloaded: %2 &quot;Refresh&quot; asks Hugging Face again.</source>
        <translation>無法下載 %1：%2 「重新整理」會重新向 Hugging Face 查詢。</translation>
    </message>
    <message>
        <source>Asking Hugging Face about %1...</source>
        <translation>正在向 Hugging Face 查詢 %1…</translation>
    </message>
    <message>
        <source>Everything is installed.</source>
        <translation>全部已安裝。</translation>
    </message>
    <message>
        <source>not on Hugging Face anymore</source>
        <translation>Hugging Face 上已不存在</translation>
    </message>
    <message>
        <source>no readable answer from Hugging Face</source>
        <translation>Hugging Face 未給出可讀的響應</translation>
    </message>
    <message>
        <source>Checking %1...</source>
        <translation>正在檢查 %1…</translation>
    </message>
    <message>
        <source>Searching Hugging Face for &quot;%1&quot;...</source>
        <translation>正在 Hugging Face 上搜尋「%1」…</translation>
    </message>
    <message>
        <source>Search failed: %1</source>
        <translation>搜尋失敗：%1</translation>
    </message>
    <message numerus="yes">
        <source>No other models for &quot;%1&quot; that can be downloaded (%n gated one(s) left out - they need a Hugging Face account).</source>
        <translation>
            <numerusform>沒有其他可下載的「%1」模型（已略過 %n 個受限模型 — 它們需要 Hugging Face 賬號）。</numerusform>
        </translation>
    </message>
    <message>
        <source>No other models for &quot;%1&quot;.</source>
        <translation>沒有其他「%1」模型。</translation>
    </message>
    <message numerus="yes">
        <source>Checking %n model(s) for an ONNX export...</source>
        <translation>
            <numerusform>正在檢查 %n 個模型是否有 ONNX 匯出…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n compatible model(s) found - select one to download.</source>
        <translation>
            <numerusform>找到 %n 個相容模型 — 選擇一個下載。</numerusform>
        </translation>
    </message>
    <message>
        <source>No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 tokenizer).</source>
        <translation>未找到相容模型（需要 onnx/model_base.onnx、onnx/model_token.onnx 以及 v2 分詞器）。</translation>
    </message>
    <message numerus="yes">
        <source>%n gated one(s) left out - they need a Hugging Face account.</source>
        <translation>
            <numerusform>已略過 %n 個受限模型 — 它們需要 Hugging Face 賬號。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n could not be checked (%1).</source>
        <translation>
            <numerusform>%n 個無法檢查（%1）。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 could not be checked: %2</source>
        <translation>無法檢查 %1：%2</translation>
    </message>
    <message>
        <source>%1 has no ONNX export (onnx/model_base.onnx and onnx/model_token.onnx).</source>
        <translation>%1 沒有 ONNX 匯出（onnx/model_base.onnx 和 onnx/model_token.onnx）。</translation>
    </message>
    <message>
        <source>%1 was not found on Hugging Face.</source>
        <translation>在 Hugging Face 上未找到 %1。</translation>
    </message>
    <message>
        <source>Not usable</source>
        <translation>不可用</translation>
    </message>
    <message>
        <source>%1 is gated: it needs a Hugging Face account with access, which downloads here do not use.</source>
        <translation>%1 受限：需要具有訪問許可權的 Hugging Face 賬號，此處的下載不使用賬號。</translation>
    </message>
    <message>
        <source>%1 is in the list - select it to download.</source>
        <translation>%1 已在列表中 — 選擇它即可下載。</translation>
    </message>
    <message>
        <source>%1 added - Download fetches it.</source>
        <translation>已新增 %1 —「下載」會獲取它。</translation>
    </message>
    <message>
        <source>%1 uses tokenizer %2 - only v2 models run natively.</source>
        <translation>%1 使用分詞器 %2 — 只有 v2 模型可以在本機執行。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的編輯器無法在本機執行模型。</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.</source>
        <translation>本機模型依賴 ONNX Runtime %1。它尚未安裝 — 需要一次性下載 %2。</translation>
    </message>
    <message>
        <source>Models on this PC need ONNX Runtime %1 next to the editor.</source>
        <translation>本機模型需要 ONNX Runtime %1 與編輯器放在一起。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>執行時：ONNX Runtime %1，使用處理器。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>執行時：ONNX Runtime %1，使用處理器和顯示卡。</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>重啟編輯器後生效。</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - download it again.</source>
        <translation>%1 中的執行時未透過檢查（%2）— 請重新下載。</translation>
    </message>
    <message>
        <source>Another editor window is downloading the runtime.</source>
        <translation>另一個編輯器視窗正在下載執行時。</translation>
    </message>
    <message>
        <source>Download runtime again (%1)</source>
        <translation>重新下載執行時（%1）</translation>
    </message>
    <message>
        <source>Download runtime (%1)</source>
        <translation>下載執行時（%1）</translation>
    </message>
    <message>
        <source>Download graphics card support again (%1)</source>
        <translation>重新下載顯示卡支援（%1）</translation>
    </message>
    <message>
        <source>With graphics card support (%1)</source>
        <translation>包含顯示卡支援（%1）</translation>
    </message>
    <message>
        <source>Add graphics card support (%1)</source>
        <translation>新增顯示卡支援（%1）</translation>
    </message>
    <message>
        <source>The runtime is installed already.</source>
        <translation>執行時已安裝。</translation>
    </message>
    <message>
        <source>Could not create %1.</source>
        <translation>無法建立 %1。</translation>
    </message>
    <message>
        <source>ONNX Runtime with graphics card support</source>
        <translation>帶顯示卡支援的 ONNX Runtime</translation>
    </message>
    <message>
        <source>ONNX Runtime</source>
        <translation>ONNX Runtime</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下載 %1…</translation>
    </message>
    <message>
        <source>Another MidiEditor AI window (process %1) is downloading into %2. Wait until it is done - the list shows the result when this window opens again.</source>
        <translation>另一個 MidiEditor AI 視窗（程序 %1）正在下載到 %2。請等待完成 — 本視窗重新開啟時列表會顯示結果。</translation>
    </message>
    <message>
        <source>%1 cannot be locked for the download.</source>
        <translation>無法鎖定 %1 以進行下載。</translation>
    </message>
    <message>
        <source>Not enough disk space: %1 needed, %2 free.</source>
        <translation>磁碟空間不足：需要 %1，可用 %2。</translation>
    </message>
    <message>
        <source>Deletes the partly downloaded files of this model</source>
        <translation>刪除該模型已下載的部分檔案</translation>
    </message>
    <message>
        <source>Your folder: %1</source>
        <translation>你的資料夾：%1</translation>
    </message>
    <message>
        <source>Source: huggingface.co/%1.</source>
        <translation>來源：huggingface.co/%1。</translation>
    </message>
    <message>
        <source>Also on the %1 Space as &quot;%2&quot; (online, no download).</source>
        <translation>也可在 %1 Space 上以「%2」線上使用（無需下載）。</translation>
    </message>
    <message>
        <source>Its authors&apos; conditions of use are shown before the download.</source>
        <translation>下載前會顯示作者的使用條件。</translation>
    </message>
    <message>
        <source>Updated %1.</source>
        <translation>已更新 %1。</translation>
    </message>
    <message>
        <source>Folder: %1</source>
        <translation>資料夾：%1</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it downloads none.</source>
        <translation>此版本的編輯器無法在本機執行模型，因此不會下載任何模型。</translation>
    </message>
    <message>
        <source>%1 was not downloaded.</source>
        <translation>%1 未下載。</translation>
    </message>
    <message>
        <source>Runtime</source>
        <translation>執行時</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the editor&apos;s data folder). Download it now, before %3?</source>
        <translation>本機模型依賴 ONNX Runtime %1，它尚未安裝（%2，會一次性下載到編輯器的資料資料夾）。是否現在下載，然後再繼續 %3？</translation>
    </message>
    <message>
        <source>%1 was not downloaded: Hugging Face does not offer its files right now.</source>
        <translation>%1 未下載：Hugging Face 目前未提供其檔案。</translation>
    </message>
    <message>
        <source>%1 was not downloaded: its folder would lie outside the models folder.</source>
        <translation>%1 未下載：其資料夾會位於模型資料夾之外。</translation>
    </message>
    <message>
        <source>Downloading %1 from huggingface.co/%2...</source>
        <translation>正在從 huggingface.co/%2 下載 %1…</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>轉錄</translation>
    </message>
    <message>
        <source>Transcribe: tempo, bars</source>
        <translation>轉錄：速度、小節</translation>
    </message>
    <message>
        <source>MidiCreator, Song Plan</source>
        <translation>MidiCreator、歌曲規劃</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>在轉錄標籤頁中名為「%1」。</translation>
    </message>
    <message>
        <source>The Transcribe tab uses it to find tempo and bars.</source>
        <translation>轉錄標籤頁用它來識別速度和小節。</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the model lists.</source>
        <translation>在模型列表中名為「%1」。</translation>
    </message>
    <message>
        <source>Conditions of use - %1</source>
        <translation>使用條件 — %1</translation>
    </message>
    <message>
        <source>%1 is the work of %2. Its weights are licensed %3 - &lt;b&gt;non-commercial use only&lt;/b&gt; - and its authors add the conditions below. What you download is a copy converted for the editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); the same license and conditions apply to it. The authors&apos; own page: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</source>
        <translation>%1 是 %2 的作品。其權重以 %3 授權 — &lt;b&gt;僅限非商業用途&lt;/b&gt; — 作者還附加了以下條件。你下載的是為編輯器轉換過的副本（&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;），同樣適用該許可證和條件。作者原頁面：&lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</translation>
    </message>
    <message>
        <source>The license: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</source>
        <translation>許可證：&lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</translation>
    </message>
    <message>
        <source>I have read the license and these conditions and accept them.</source>
        <translation>我已閱讀許可證和上述條件並接受。</translation>
    </message>
    <message>
        <source>Could not write %1: %2</source>
        <translation>無法寫入 %1：%2</translation>
    </message>
    <message>
        <source>Downloading %1: %2 of %3</source>
        <translation>正在下載 %1：%2 / %3</translation>
    </message>
    <message>
        <source>the window was closed</source>
        <translation>視窗已關閉</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>無法寫入磁碟</translation>
    </message>
    <message>
        <source>the server did not send the file</source>
        <translation>伺服器未傳送檔案</translation>
    </message>
    <message>
        <source>The connection broke off (%1) - trying again in %2 s (%3 of %4)...</source>
        <translation>連線中斷（%1）— 將在 %2 秒後重試（%3 / %4）…</translation>
    </message>
    <message>
        <source>%1 was left out: %2</source>
        <translation>已跳過 %1：%2</translation>
    </message>
    <message>
        <source>not the expected file (%1) - it was removed, the checked files stay</source>
        <translation>不是預期的檔案（%1）— 已將其移除，校驗透過的檔案保留</translation>
    </message>
    <message>
        <source>could not rename %1</source>
        <translation>無法重新命名 %1</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2. Download continues where it stopped.</source>
        <translation>%1 的下載已停止：%2。下載會從停止處繼續。</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2</source>
        <translation>%1 的下載已停止：%2</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 已安裝。</translation>
    </message>
    <message>
        <source>Not downloaded (not needed to run): %1.</source>
        <translation>未下載（執行不需要）：%1。</translation>
    </message>
    <message>
        <source>Stopping...</source>
        <translation>正在停止…</translation>
    </message>
    <message>
        <source>A generation or a transcription is running and may be reading the model&apos;s files - try again when it is done.</source>
        <translation>正在進行生成或轉錄，可能正在讀取模型檔案 — 請在其完成後再試。</translation>
    </message>
    <message>
        <source>Delete model</source>
        <translation>刪除模型</translation>
    </message>
    <message>
        <source>Delete %1 (%2) from this PC? You can download it again later.</source>
        <translation>要從本機刪除 %1（%2）嗎？之後可以重新下載。</translation>
    </message>
    <message>
        <source>%1 deleted.</source>
        <translation>%1 已刪除。</translation>
    </message>
    <message>
        <source>Could not delete everything in %1 - is the model still in use (another editor window)?</source>
        <translation>無法刪除 %1 中的全部內容 — 模型是否仍在使用中（另一個編輯器視窗）？</translation>
    </message>
    <message>
        <source>Delete partial download</source>
        <translation>刪除部分下載</translation>
    </message>
    <message>
        <source>Delete the partly downloaded files of %1 (%2)? A later Download starts from the beginning.</source>
        <translation>刪除 %1（%2）已下載的部分檔案嗎？之後的下載將從頭開始。</translation>
    </message>
    <message>
        <source>%1 is being downloaded by another window - nothing was deleted.</source>
        <translation>另一個視窗正在下載 %1 — 未刪除任何內容。</translation>
    </message>
    <message>
        <source>The partial download of %1 was deleted.</source>
        <translation>%1 的部分下載已刪除。</translation>
    </message>
    <message>
        <source>Could not delete everything in %1.</source>
        <translation>無法刪除 %1 中的全部內容。</translation>
    </message>
    <message>
        <source>Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)</source>
        <translation>ONNX 模型資料夾（midi-composer、Orpheus、MuScriptor、Beat This!）</translation>
    </message>
    <message>
        <source>Not a usable model</source>
        <translation>不是可用的模型</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>已新增 — 在轉錄標籤頁中名為「%1」。</translation>
    </message>
    <message>
        <source>Added - the Transcribe tab uses it to find tempo and bars.</source>
        <translation>已新增 — 轉錄標籤頁用它來識別速度和小節。</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the model lists.</source>
        <translation>已新增 — 在模型列表中名為「%1」。</translation>
    </message>
    <message>
        <source>%1 has a partial download (%2). Delete those files as well?</source>
        <translation>%1 有部分下載（%2）。是否一併刪除這些檔案？</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Native models on the graphics card (CUDA) instead of the processor.</source>
        <translation>原生模型改在顯示卡（CUDA）上執行，而不是處理器。</translation>
    </message>
    <message>
        <source>Graphics card</source>
        <translation>顯示卡</translation>
    </message>
    <message>
        <source>Native models on the graphics card: %1.
Off: on the processor.</source>
        <translation>原生模型在顯示卡上執行：%1。
關閉：使用處理器。</translation>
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
        <translation>它不是 ONNX Runtime</translation>
    </message>
    <message>
        <source>it does not answer</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation>它沒有響應</translation>
    </message>
    <message>
        <source>it is version %1, the editor needs %2</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed</extracomment>
        <translation>它是版本 %1，而編輯器需要 %2</translation>
    </message>
    <message>
        <source>no package</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against</extracomment>
        <translation>沒有包</translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>缺少 %1</translation>
    </message>
    <message>
        <source>%1 has the wrong size</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 的大小不正確</translation>
    </message>
    <message>
        <source>%1 is not the expected file</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation>%1 不是預期的檔案</translation>
    </message>
    <message>
        <source>Close other programs, or choose a smaller model.</source>
        <translation>請關閉其他程式，或選擇更小的模型。</translation>
    </message>
    <message>
        <source>Close what else uses the graphics card - a game, a video or stream, another model or another MidiEditor AI window (the %1 tab shows who holds video memory; %2 there releases what a window holds) - or run on the processor (%3 &gt; %4 &gt; %5).</source>
        <extracomment>%1 the resource monitor&apos;s tab, %2 its button that releases the models, %3 &gt; %4 &gt; %5 the settings page and section of the device</extracomment>
        <translation>請關閉其他使用顯示卡的程式 — 遊戲、影片或直播、其他模型或另一個 MidiEditor AI 視窗（%1 標籤頁顯示誰佔用了視訊記憶體；其中的 %2 可釋放視窗占用的視訊記憶體）— 或改用處理器執行（%3 &gt; %4 &gt; %5）。</translation>
    </message>
    <message>
        <source>Generation failed: %1</source>
        <translation>生成失敗：%1</translation>
    </message>
    <message>
        <source>Re-pitching failed: %1</source>
        <translation>重新音高失敗：%1</translation>
    </message>
    <message>
        <source>Transcription failed: %1</source>
        <translation>轉錄失敗：%1</translation>
    </message>
    <message>
        <source>Tempo detection failed: %1</source>
        <translation>速度檢測失敗：%1</translation>
    </message>
    <message>
        <source>Loading the model failed: %1</source>
        <translation>載入模型失敗：%1</translation>
    </message>
    <message>
        <source>Generation stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>生成已停止：顯示卡記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Generation stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>生成已停止：可用記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Re-pitching stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>重新音高已停止：顯示卡記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Re-pitching stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>重新音高已停止：可用記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Transcription stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>轉錄已停止：顯示卡記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Transcription stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>轉錄已停止：可用記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Tempo detection stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>速度檢測已停止：顯示卡記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Tempo detection stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>速度檢測已停止：可用記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Loading the model stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation>載入模型已停止：顯示卡記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>Loading the model stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation>載入模型已停止：可用記憶體不足。%1（ONNX Runtime：%2）</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - models on this PC are not available.</source>
        <translation>此版本沒有 ONNX Runtime — 本機模型不可用。</translation>
    </message>
    <message>
        <source>Another ONNX Runtime is already loaded in the editor (%1): %2. Restart the editor - if this comes back, remove that onnxruntime.dll or the program that puts it into other programs.</source>
        <extracomment>%1 a folder, %2 why that DLL cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>編輯器中已載入了另一個 ONNX Runtime（%1）：%2。請重啟編輯器 — 如果問題再次出現，請移除那個 onnxruntime.dll 或將它注入其他程式的程式。</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: the runtime in %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 a folder, %2 why its files failed the check (&quot;onnxruntime.dll is missing&quot;)</extracomment>
        <translation>無法載入本機模型所需的執行時：%1 中的執行時不可用（%2）。「模型…」可重新下載它。</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 does not load (Windows error %2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 the number of the Windows error</extracomment>
        <translation>無法載入本機模型所需的執行時：%1 無法載入（Windows 錯誤 %2）。「模型…」可重新下載它。</translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 why it cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation>無法載入本機模型所需的執行時：%1 不可用（%2）。「模型…」可重新下載它。</translation>
    </message>
    <message>
        <source>The runtime for models on this PC is not installed - &quot;Models...&quot; downloads it.</source>
        <translation>本機模型所需的執行時尚未安裝 — 「模型…」可下載它。</translation>
    </message>
</context>
<context>
    <name>NewNoteTool</name>
    <message>
        <source>Create note</source>
        <translation>建立音符</translation>
    </message>
    <message>
        <source>Create Program Change Event</source>
        <translation>建立音色切換事件</translation>
    </message>
    <message>
        <source>Create Time Signature Event</source>
        <translation>建立拍號事件</translation>
    </message>
    <message>
        <source>Create Tempo Change Event</source>
        <translation>建立速度變化事件</translation>
    </message>
    <message>
        <source>Create Key Signature Event</source>
        <translation>建立調號事件</translation>
    </message>
    <message>
        <source>Create Control Change Event</source>
        <translation>建立控制器變化事件</translation>
    </message>
    <message>
        <source>Create Key Pressure Event</source>
        <translation>建立鍵壓事件</translation>
    </message>
    <message>
        <source>Create Channel Pressure Event</source>
        <translation>建立通道壓力事件</translation>
    </message>
    <message>
        <source>Create Text Event</source>
        <translation>建立文字事件</translation>
    </message>
    <message>
        <source>Create Unknown Event</source>
        <translation>建立未知事件</translation>
    </message>
    <message>
        <source>Create SysEx Event</source>
        <translation>建立 SysEx 事件</translation>
    </message>
    <message>
        <source>Create Pitch Bend Event</source>
        <translation>建立彎音事件</translation>
    </message>
</context>
<context>
    <name>OrpheusBackend</name>
    <message>
        <source>The Space does not offer the expected handlers (update_state_from_dropdown, generate_music_and_state) - it may have changed.</source>
        <translation>該 Space 未提供預期的處理函式（update_state_from_dropdown、generate_music_and_state）— 它可能已經改變。</translation>
    </message>
    <message>
        <source>generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.</source>
        <translation>generate_music_and_state 接收 %1 個輸入，預期為 %2 個 — 該 Space 已改變。</translation>
    </message>
    <message>
        <source>Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.</source>
        <translation>generate_music_and_state 的第 %1 個輸入是 %2，預期為 %3 — 該 Space 已改變。</translation>
    </message>
    <message>
        <source>generate_music_and_state returns no MIDI files - the Space has changed.</source>
        <translation>generate_music_and_state 未返回任何 MIDI 檔案 — 該 Space 已改變。</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>該 Space 未列出任何模型。</translation>
    </message>
    <message>
        <source>Could not read the Orpheus Space&apos;s configuration: %1</source>
        <translation>無法讀取 Orpheus Space 的設定：%1</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model only (MidiCreator &gt; Models...: download one).</source>
        <translation>重新音高僅能使用本機 Orpheus 模型執行（MidiCreator &gt; 模型…：下載一個）。</translation>
    </message>
    <message>
        <source>Reading the Orpheus Space&apos;s configuration...</source>
        <translation>正在讀取 Orpheus Space 的設定…</translation>
    </message>
    <message>
        <source>Orpheus composes from instruments: choose at least one pitched instrument (drums alone are not enough).</source>
        <translation>Orpheus 基於樂器作曲：請至少選擇一種有音高的樂器（僅鼓是不夠的）。</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>沒有可續寫的提示素材。</translation>
    </message>
    <message>
        <source>Orpheus continues from pitched instruments - the prompt has drums only. Use midi-composer for it, or include an instrument.</source>
        <translation>Orpheus 從有音高的樂器續寫 — 提示中只有鼓。請改用 midi-composer，或加入一種樂器。</translation>
    </message>
    <message>
        <source>Unknown Orpheus model &quot;%1&quot;. Models: %2.</source>
        <translation>未知的 Orpheus 模型「%1」。可用的模型：%2。</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>正在上傳提示…</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>上傳失敗：%1</translation>
    </message>
    <message>
        <source>Choosing the model %1...</source>
        <translation>正在選擇模型 %1…</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>正在等待 GPU…</translation>
    </message>
    <message>
        <source>Waiting for the GPU... %1</source>
        <translation>正在等待 GPU… %1</translation>
    </message>
    <message>
        <source>The Orpheus Space returned no MIDI files.</source>
        <translation>Orpheus Space 未返回任何 MIDI 檔案。</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>已排隊：第 %1 位，共 %2 位…</translation>
    </message>
    <message>
        <source>Orpheus is composing (10 variants)...</source>
        <translation>Orpheus 正在作曲（10 個變體）…</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>下載失敗：%1</translation>
    </message>
    <message>
        <source>A variant has no new notes.</source>
        <translation>某個變體沒有新音符。</translation>
    </message>
    <message>
        <source>No variant could be placed on the song&apos;s grid: %1</source>
        <translation>沒有變體可以放置到歌曲的網格上：%1</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - native models are not available.</source>
        <translation>此版本不含 ONNX Runtime — 本機模型不可用。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it (or add its folder) with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>模型「%1」未安裝 — 請用 MidiCreator 中的「模型…」下載它（或新增其資料夾）。</translation>
    </message>
    <message>
        <source>Loading the Orpheus model...</source>
        <translation>正在載入 Orpheus 模型…</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>正在等待上一次執行停止…</translation>
    </message>
    <message>
        <source>The native Orpheus model returned no variants.</source>
        <translation>本機 Orpheus 模型未返回任何變體。</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on the graphics card...</source>
        <translation>Orpheus 正在顯示卡上選擇新音高…</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on this PC...</source>
        <translation>Orpheus 正在本機選擇新音高…</translation>
    </message>
    <message>
        <source>None of the chosen notes reached the model (muted, or outside the prompt).</source>
        <translation>選中的音符沒有一個到達模型（已靜音，或不在提示範圍內）。</translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %n note(s) at most - %1 were asked for, the rest is left out.</source>
        <translation>
            <numerusform>單次執行最多寫入約 %n 個音符 — 請求了 %1 個，其餘已略去。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation>
            <numerusform>正在下載 %n 個變體…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation>
            <numerusform>%n 個變體中有 %1 個無法下載（%2）— 其餘 %3 個已保留。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on the graphics card (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus 正在顯示卡上作曲（%n 個變體）…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on this PC (%n variant(s))...</source>
        <translation>
            <numerusform>Orpheus 正在本機作曲（%n 個變體）…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation>
            <numerusform>%n 個變體中有 %1 個在請求的小節末尾處停止，在最多 %3 中用了 %2。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation>
            <numerusform>%n 個 token</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>OrpheusConvert</name>
    <message>
        <source>Not a MIDI file.</source>
        <translation>不是 MIDI 檔案。</translation>
    </message>
    <message>
        <source>SMPTE timing is not supported.</source>
        <translation>不支援 SMPTE 時值。</translation>
    </message>
    <message>
        <source>The variant does not repeat the end of the prompt - it cannot be placed.</source>
        <translation>該變體沒有重複提示的結尾 — 無法放置。</translation>
    </message>
    <message>
        <source>The variant does not repeat the seed - it cannot be placed.</source>
        <translation>該變體沒有重複種子 — 無法放置。</translation>
    </message>
</context>
<context>
    <name>OrpheusGenerator</name>
    <message>
        <source>Not enough graphics card memory: the cache of %1 variants takes %2 MB, and the run needs about %3 MB beside it, but only %4 MB are left. A shorter prompt would fit. %5</source>
        <extracomment>%1 the variants, %2-%4 sizes in MB, %5 what to do (a whole sentence)</extracomment>
        <translation>顯示卡記憶體不足：%1 個變體的快取佔用 %2 MB，執行還需約 %3 MB，但僅剩 %4 MB。更短的提示可能放得下。%5</translation>
    </message>
    <message>
        <source>No Orpheus model in &quot;%1&quot; (it needs orpheus.onnx).</source>
        <translation>“%1”中沒有 Orpheus 模型（需要 orpheus.onnx）。</translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not an Orpheus export for the editor (GroupQueryAttention with a cache buffer).</source>
        <translation>“%1”中的模型不是編輯器用的 Orpheus 匯出（帶快取緩衝區的 GroupQueryAttention）。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本機生成器不可用。</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation>未載入模型。</translation>
    </message>
    <message>
        <source>The passage is too long for the model (%1 tokens, at most %2).</source>
        <translation>片段對模型來說太長（%1 個 token，最多 %2 個）。</translation>
    </message>
</context>
<context>
    <name>OrtShared</name>
    <message>
        <source>The graphics card could not be used (%1) - running on the processor.</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>無法使用顯示卡（%1）— 已改用處理器執行。</translation>
    </message>
    <message>
        <source>The graphics card has not enough memory for the model&apos;s cache (%1 MB) - running on the processor.</source>
        <translation>顯示卡記憶體不足以容納模型快取（%1 MB）— 已改用處理器執行。</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>ONNX Runtime does not start: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>ONNX Runtime 無法啟動：%1</translation>
    </message>
    <message>
        <source>The beat tracker could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>無法載入節拍追蹤器：%1</translation>
    </message>
    <message>
        <source>The model could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation>無法載入模型：%1</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>顯示卡記憶體不足以容納模型快取（%1 MB）— 更短的提示可能放得下。%2</translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>顯示卡記憶體不足以容納模型快取（%1 MB）。%2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>主記憶體不足以容納模型快取（%1 MB）— 更短的提示可能放得下。%2</translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation>主記憶體不足以容納模型快取（%1 MB）。%2</translation>
    </message>
</context>
<context>
    <name>PasteSpecialDialog</name>
    <message>
        <source>Paste Special</source>
        <translation>選擇性貼上</translation>
    </message>
    <message>
        <source>Where should the pasted events go?</source>
        <translation>貼上的事件應放到哪裡？</translation>
    </message>
    <message>
        <source>Create new tracks for pasted events  (recommended)</source>
        <translation>為貼上的事件建立新軌道（推薦）</translation>
    </message>
    <message>
        <source>Adds one new track per source track. Channels are preserved. Best for cross-instance pastes — you can audition the pasted material in isolation before merging.</source>
        <translation>每個來源軌道新增一條軌道。通道保持不變。最適合跨例項貼上 — 你可以先單獨試聽貼上的內容，再合併。</translation>
    </message>
    <message>
        <source>Preserve source track + channel mapping (1:1)</source>
        <translation>保留來源軌道與通道對映（1:1）</translation>
    </message>
    <message>
        <source>Reuses an existing target track when its name matches a source track. Otherwise creates a new track with the source&apos;s name. Channels are preserved.</source>
        <translation>當已有目標軌道名稱與來源軌道匹配時複用它。否則以來源名稱新建軌道。通道保持不變。</translation>
    </message>
    <message>
        <source>Paste to current edit track + channel  (legacy)</source>
        <translation>貼上到當前編輯軌道與通道（舊方式）</translation>
    </message>
    <message>
        <source>Collapses every regular event onto the current edit target. Meta events keep their dedicated channels (16/17/18).</source>
        <translation>將所有普通事件摺疊到當前編輯目標。元事件保留其專屬通道（16/17/18）。</translation>
    </message>
    <message>
        <source>Skip notes already present at the target (avoid duplicates)</source>
        <translation>跳過目標處已存在的音符（避免重複）</translation>
    </message>
    <message>
        <source>When checked, note events that would land exactly on an identical existing note (same channel, position and pitch) are not pasted, so a repeated paste doesn&apos;t create invisible stacked duplicates.</source>
        <translation>勾選後，若音符事件會精確落在完全相同的現有音符上（通道、位置和音高均相同），則不貼上，因此重複貼上不會產生看不見的堆疊重複。</translation>
    </message>
    <message>
        <source>Don&apos;t ask again — use this for the rest of the session</source>
        <translation>不再詢問 — 本次會話剩餘時間均使用此設定</translation>
    </message>
    <message>
        <source>Make this the new default (persists across launches)</source>
        <translation>將其設為新的預設值（跨啟動保持）</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>軌道 %1</translation>
    </message>
    <message numerus="yes">
        <source>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</source>
        <translation>
            <numerusform>剪貼簿：%n 個事件，%1（%2），%3（%4），%5 的音樂。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n source track(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n 條源軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation>
            <numerusform>%n 個通道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠  %n of these notes are already present here (they were pasted to this spot before). Paste again anyway?</source>
        <translation>
            <numerusform>⚠  這些音符中有 %n 個已在此處存在（之前已貼上到此處）。仍要再次貼上嗎？</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PerformanceSettingsWidget</name>
    <message>
        <source>System &amp; Performance</source>
        <translation>系統與效能</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>更新</translation>
    </message>
    <message>
        <source>Check for updates at startup</source>
        <translation>啟動時檢查更新</translation>
    </message>
    <message>
        <source>Automatically check for new versions when the application starts.</source>
        <translation>應用程式啟動時自動檢查新版本。</translation>
    </message>
    <message>
        <source>If unchecked, MidiEditor AI will not contact the GitHub release API on startup.</source>
        <translation>取消勾選後，MidiEditor AI 啟動時不會訪問 GitHub 版本釋出 API。</translation>
    </message>
    <message>
        <source>High DPI Scaling</source>
        <translation>高 DPI 縮放</translation>
    </message>
    <message>
        <source>Ignore system UI scaling</source>
        <translation>忽略系統介面縮放</translation>
    </message>
    <message>
        <source>Disable high DPI scaling for UI elements</source>
        <translation>禁用介面元素的高 DPI 縮放</translation>
    </message>
    <message>
        <source>Provides smallest UI but may be hard to read on high DPI displays.
Changes apply on restart.</source>
        <translation>介面最小，但在高 DPI 顯示器上可能不易閱讀。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Ignore system font scaling</source>
        <translation>忽略系統字型縮放</translation>
    </message>
    <message>
        <source>Keep fonts at their original sizes regardless of system DPI.</source>
        <translation>無論系統 DPI 如何，字型都保持原始大小。</translation>
    </message>
    <message>
        <source>Prevents fonts from scaling with system DPI.
Changes apply on restart.</source>
        <translation>防止字型隨系統 DPI 縮放。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Use rounded scaling behavior</source>
        <translation>使用取整縮放</translation>
    </message>
    <message>
        <source>Use integer scaling instead of fractional.</source>
        <translation>使用整數縮放而非分數縮放。</translation>
    </message>
    <message>
        <source>Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.
Changes apply on restart.</source>
        <translation>整數縮放（100%、200%）可能比分數縮放（125%、150%）文字更清晰，但介面會更大。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Unlock widget minimum sizes</source>
        <translation>解除控制元件最小尺寸限制</translation>
    </message>
    <message>
        <source>When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts.</source>
        <translation>啟用後，允許將控制元件標籤頁縮小到極小尺寸而不會自動吸附關閉。適合緊湊佈局。</translation>
    </message>
    <message>
        <source>Allows resizing widgets smaller than their normal minimum size.
Changes apply on restart.</source>
        <translation>允許將控制元件縮小到低於常規最小尺寸。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Rendering Quality</source>
        <translation>渲染質量</translation>
    </message>
    <message>
        <source>Enable software anti-aliasing</source>
        <translation>啟用軟體抗鋸齒</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing. Smoother edges but reduces performance.</source>
        <translation>基於 CPU 的抗鋸齒。邊緣更平滑，但會降低效能。</translation>
    </message>
    <message>
        <source>Enable software smooth pixmap transforms</source>
        <translation>啟用軟體平滑點陣圖變換</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms. Smoother scaling but reduces performance.</source>
        <translation>基於 CPU 的平滑點陣圖變換。縮放更平滑，但會降低效能。</translation>
    </message>
    <message>
        <source>Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application.</source>
        <translation>注意：軟體渲染的撕裂由顯示卡驅動/合成器設定控制，與本應用無關。</translation>
    </message>
    <message>
        <source>Hardware Acceleration</source>
        <translation>硬體加速</translation>
    </message>
    <message>
        <source>Enable GPU acceleration for MIDI events</source>
        <translation>為 MIDI 事件啟用 GPU 加速</translation>
    </message>
    <message>
        <source>Use OpenGL for GPU-accelerated MIDI rendering.</source>
        <translation>使用 OpenGL 進行 GPU 加速的 MIDI 渲染。</translation>
    </message>
    <message>
        <source>GPU acceleration uses direct OpenGL widgets for maximum performance.
Changes apply on restart.</source>
        <translation>GPU 加速使用直接 OpenGL 控制元件以獲得最佳效能。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Hardware anti-aliasing (MSAA):</source>
        <translation>硬體抗鋸齒（MSAA）：</translation>
    </message>
    <message>
        <source>Disabled</source>
        <translation>禁用</translation>
    </message>
    <message>
        <source>2x MSAA</source>
        <translation>2 倍 MSAA</translation>
    </message>
    <message>
        <source>4x MSAA</source>
        <translation>4 倍 MSAA</translation>
    </message>
    <message>
        <source>8x MSAA</source>
        <translation>8 倍 MSAA</translation>
    </message>
    <message>
        <source>GPU-based anti-aliasing. Higher values provide smoother edges but reduces performance.
Changes apply on restart.</source>
        <translation>基於 GPU 的抗鋸齒。數值越高邊緣越平滑，但會降低效能。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Changes apply on restart.</source>
        <translation>更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Enable hardware smooth transforms</source>
        <translation>啟用硬體平滑變換</translation>
    </message>
    <message>
        <source>GPU-based texture filtering for smoother scaling but reduces performance.</source>
        <translation>基於 GPU 的紋理過濾，縮放更平滑，但會降低效能。</translation>
    </message>
    <message>
        <source>Enable VSync</source>
        <translation>啟用垂直同步</translation>
    </message>
    <message>
        <source>Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.
Changes apply on restart.</source>
        <translation>將 OpenGL 渲染與顯示器重新整理率同步。可防止撕裂，但可能降低響應速度。
更改將在重啟後生效。</translation>
    </message>
    <message>
        <source>Auto-Save</source>
        <translation>自動儲存</translation>
    </message>
    <message>
        <source>Enable auto-save</source>
        <translation>啟用自動儲存</translation>
    </message>
    <message>
        <source>Automatically save a backup copy after a period of inactivity.</source>
        <translation>在一段時間無操作後自動儲存備份副本。</translation>
    </message>
    <message>
        <source>Saves a backup copy (.autosave) alongside your file; documents without a file name are backed up in the editor&apos;s data folder.
Your original file is never overwritten. The backup is deleted on normal save/exit.</source>
        <translation>在檔案旁儲存一份備份副本（.autosave）；沒有檔名的文件會備份到編輯器的資料資料夾中。
原檔案絕不會被覆蓋。正常儲存或退出時會刪除該備份。</translation>
    </message>
    <message>
        <source>Save after idle (seconds):</source>
        <translation>空閒後儲存（秒）：</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Auto-save triggers after this many seconds of no editing activity - and after twice that time at the latest while the editing never pauses.</source>
        <translation>在無編輯活動達到這麼多秒後觸發自動儲存 — 若編輯始終未停歇，最遲在此時長的兩倍後觸發。</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Lock side panels during playback</source>
        <translation>播放時鎖定側邊面板</translation>
    </message>
    <message>
        <source>When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live.</source>
        <translation>啟用後，MIDI 檔案播放時軌道、通道、事件和事件記錄面板將被禁用（舊版行為）。禁用則保持可互動，可在播放時實時切換軌道/通道可見性。</translation>
    </message>
    <message>
        <source>Off (default): you can show/hide tracks and channels while the song is playing.
On: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier).</source>
        <translation>關閉（預設）：播放歌曲時可以顯示/隱藏軌道和通道。
開啟：播放期間面板為只讀（與 MidiEditor 1.4.1 及更早版本一致）。</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>恢復預設</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>音符網格的 CPU 抗鋸齒。邊緣更平滑，但會降低效能。無論是否啟用 GPU 加速都會生效。</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>音符網格的 CPU 平滑點陣圖變換。縮放更平滑，但會降低效能。無論是否啟用 GPU 加速都會生效。</translation>
    </message>
    <message>
        <source>Active now: OpenGL (GPU acceleration).</source>
        <translation>當前生效：OpenGL（GPU 加速）。</translation>
    </message>
    <message>
        <source>Software rendering takes effect after a restart.</source>
        <translation>軟體渲染將在重啟後生效。</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration is ignored at %1% display scaling. Enable &apos;Ignore system UI scaling&apos; above to use it (restart required).</source>
        <translation>當前生效：軟體渲染 — 在 %1% 顯示縮放下 GPU 加速被忽略。啟用上方的“忽略系統介面縮放”即可使用（需重啟）。</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration takes effect after a restart.</source>
        <translation>當前生效：軟體渲染 — GPU 加速將在重啟後生效。</translation>
    </message>
    <message>
        <source>Active now: software rendering.</source>
        <translation>當前生效：軟體渲染。</translation>
    </message>
</context>
<context>
    <name>PostUpdateDialog</name>
    <message>
        <source>Update Successful</source>
        <translation>更新成功</translation>
    </message>
    <message>
        <source>&lt;h2&gt;%1 Update Successful&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;%1 更新成功&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>MidiEditor AI has been updated to &lt;b&gt;version %1&lt;/b&gt;.</source>
        <translation>MidiEditor AI 已更新到 &lt;b&gt;版本 %1&lt;/b&gt;。</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading patch notes...&lt;/i&gt;</source>
        <translation>&lt;i&gt;正在載入更新說明…&lt;/i&gt;</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>&lt;i&gt;No patch notes available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;此版本沒有可用的更新說明。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href='%1'&gt;完整更新日誌&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href='%2'&gt;網站&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load patch notes. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;無法載入更新說明。詳情請檢視&lt;a href='%1'&gt;網站&lt;/a&gt;。&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>PrApply</name>
    <message>
        <source>Merge PR: %1</source>
        <translation>合併 PR：%1</translation>
    </message>
    <message>
        <source>Merge PR from %1: %2</source>
        <translation>合併來自 %1 的 PR：%2</translation>
    </message>
    <message>
        <source>Revert: %1</source>
        <translation>還原：%1</translation>
    </message>
    <message>
        <source>Revert from %1: %2</source>
        <translation>還原來自 %1 的更改：%2</translation>
    </message>
</context>
<context>
    <name>PrCreateDialog</name>
    <message>
        <source>Create PR</source>
        <translation>建立 PR</translation>
    </message>
    <message>
        <source>Describe what changed (visible to peers)</source>
        <translation>描述更改內容（協作者可見）</translation>
    </message>
    <message>
        <source>Message:</source>
        <translation>說明：</translation>
    </message>
    <message>
        <source>Copy token</source>
        <translation>複製令牌</translation>
    </message>
    <message>
        <source>Save bundle...</source>
        <translation>儲存包…</translation>
    </message>
    <message>
        <source>Post to Discord</source>
        <translation>釋出到 Discord</translation>
    </message>
    <message>
        <source>POST a Discord embed with the smart-paste token + bundle attachment.</source>
        <translation>向 Discord POST 一條嵌入訊息，包含智慧貼上令牌和包附件。</translation>
    </message>
    <message>
        <source>Configure a webhook URL in Settings → Collaboration first.</source>
        <translation>請先在 設定 → 協作 中設定 webhook 地址。</translation>
    </message>
    <message>
        <source>&lt;i&gt;Nothing to share — no new commits since your last PR. Save some changes first, then come back here.&lt;/i&gt;</source>
        <translation>&lt;i&gt;無可分享的內容 — 自上次 PR 以來沒有新提交。請先儲存一些更改，再回到這裡。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Last-shared anchor not found in history — showing all commits (sidecar may have been restored or edited).&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ 在歷史記錄中未找到上次分享的錨點 — 正在顯示所有提交（sidecar 可能已被恢復或編輯）。&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Token size: %1 — fits in a Discord embed code block. Recipient pastes with Ctrl+V.</source>
        <translation>令牌大小：%1 — 可放入 Discord 嵌入訊息的程式碼塊。接收方用 Ctrl+V 貼上。</translation>
    </message>
    <message>
        <source>Token size: %1 — too large for inline chat. Use Save bundle… and share the file, or Post to Discord (the bundle is uploaded as an attachment).</source>
        <translation>令牌大小：%1 — 對聊天內嵌來說過大。請使用“儲存包…”，然後分享該檔案，或“釋出到 Discord”（包會作為附件上傳）。</translation>
    </message>
    <message>
        <source>Token size: %1 — very large. Discord attachment limit is 25 MB; sharing should still work, but consider splitting the work into multiple smaller PRs.</source>
        <translation>令牌大小：%1 — 非常大。Discord 附件上限為 25 MB；分享仍應可用，但建議把工作拆分成多個較小的 PR。</translation>
    </message>
    <message>
        <source>✓ Token copied to clipboard (%1). Paste it anywhere — Discord, DM, email, …</source>
        <translation>✓ 令牌已複製到剪貼簿（%1）。可貼上到任何地方 — Discord、私信、郵件……</translation>
    </message>
    <message>
        <source>Save PR bundle</source>
        <translation>儲存 PR 包</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json)</source>
        <translation>MidiEditor PR 包 (*.midiedit-pr.json)</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>儲存失敗</translation>
    </message>
    <message>
        <source>Could not write the bundle file. Check directory permissions.</source>
        <translation>無法寫入包檔案。請檢查目錄許可權。</translation>
    </message>
    <message>
        <source>✓ Bundle saved to %1</source>
        <translation>✓ 包已儲存到 %1</translation>
    </message>
    <message>
        <source>Posting to Discord webhook… (size: %1)</source>
        <translation>正在釋出到 Discord webhook…（大小：%1）</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;From session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Author:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit(s) since last share &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 added &amp;nbsp; ⋅%5 removed &amp;nbsp; ~%6 modified</source>
        <translation>
            <numerusform>&lt;b&gt;來自會話&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;作者：&lt;/b&gt;%2&lt;br&gt;&lt;b&gt;自上次分享以來的 %n 個提交 &amp;nbsp;·&amp;nbsp; %3：&lt;/b&gt; +%4 新增 &amp;nbsp; ⋅%5 移除 &amp;nbsp; ~%6 修改</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n hunk(s)</source>
        <comment>%n commit(s) since last share - %3:</comment>
        <translation>
            <numerusform>%n 個差異塊</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrReviewDialog</name>
    <message>
        <source>Review AI changes — %1</source>
        <translation>審閱 AI 更改 — %1</translation>
    </message>
    <message>
        <source>Review PR — %1</source>
        <translation>審閱 PR — %1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>第 %1 小節</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>第 %1–%2 小節</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>（未知）</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your file ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;與你的檔案一致 ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different session ⚠&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;會話不同 ⚠&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: gray;&apos;&gt;(initial commit)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: gray;&apos;&gt;（初始提交）&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your current head ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;與你當前 head 一致 ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different from your current head ⚠ — bundle is from an older or diverged version&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;與你當前 head 不同 ⚠ — 該包來自較舊或已分叉的版本&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;From:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Created:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message:&lt;/b&gt; %8</source>
        <translation>&lt;b&gt;來自：&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;建立於：&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;會話：&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;父提交：&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;說明：&lt;/b&gt; %8</translation>
    </message>
    <message>
        <source>&lt;i&gt;Some hunks may not apply cleanly because the file has changed since this PR was created. Hunks marked &lt;b&gt;⚠ N/M found&lt;/b&gt; reference events that no longer exist; the rest will still apply.&lt;/i&gt;</source>
        <translation>&lt;i&gt;由於該 PR 建立後檔案已發生變化，部分差異塊可能無法乾淨地應用。標記為 &lt;b&gt;⚠ 找到 N/M 個&lt;/b&gt; 的差異塊引用了已不存在的事件；其餘部分仍會應用。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR was created in a different collaboration session than your current file. Applying it will mix events from another session into this file. Proceed only if you know what you&apos;re doing.&lt;/i&gt;</source>
        <translation>&lt;i&gt;該 PR 建立時所處的協作會話與你當前檔案不同。應用它會把另一會話的事件混入此檔案。除非你清楚自己在做什麼，否則請謹慎操作。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR contains no hunks (initial commit or no event-level changes).&lt;/i&gt;</source>
        <translation>&lt;i&gt;該 PR 不包含任何差異塊（初始提交或沒有事件級更改）。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全選</translation>
    </message>
    <message>
        <source>Select none</source>
        <translation>全不選</translation>
    </message>
    <message>
        <source>Invert</source>
        <translation>反選</translation>
    </message>
    <message>
        <source>Keep selected (revert rest)</source>
        <translation>保留所選（還原其餘）</translation>
    </message>
    <message>
        <source>Apply selected hunks</source>
        <translation>應用所選的差異塊</translation>
    </message>
    <message>
        <source>Revert all</source>
        <translation>全部還原</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Nothing selected</source>
        <translation>未選擇任何內容</translation>
    </message>
    <message>
        <source>Select at least one hunk to apply, or click Cancel.</source>
        <translation>請至少選擇一個要應用的差異塊，或點選取消。</translation>
    </message>
    <message>
        <source>Apply failed</source>
        <translation>應用失敗</translation>
    </message>
    <message>
        <source>The PR could not be applied. %1</source>
        <translation>無法應用該 PR。%1</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified</source>
        <translation>已合併：+%1 個新增，⋅%2 個移除，~%3 個修改</translation>
    </message>
    <message>
        <source>PR merged</source>
        <translation>PR 已合併</translation>
    </message>
    <message>
        <source>All changes kept</source>
        <translation>已保留全部更改</translation>
    </message>
    <message>
        <source>Revert failed</source>
        <translation>還原失敗</translation>
    </message>
    <message>
        <source>Some hunks could not be reverted. %1</source>
        <translation>部分差異塊無法還原。%1</translation>
    </message>
    <message>
        <source>AI changes reviewed</source>
        <translation>AI 更改已審閱</translation>
    </message>
    <message>
        <source>revert all AI changes</source>
        <translation>還原所有 AI 更改</translation>
    </message>
    <message numerus="yes">
        <source>Kept all %n hunk(s). The AI&apos;s changes remain in the file.</source>
        <translation>
            <numerusform>已保留全部 %n 個差異塊。AI 的更改仍留在檔案中。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>rejected %1 of %n hunk(s)</source>
        <translation>
            <numerusform>拒絕了 %n 個差異塊中的 %1 個</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Kept %1 of %n hunk(s).</source>
        <translation>
            <numerusform>已保留 %n 個差異塊中的 %1 個。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified (%5 skipped)</source>
        <translation>%1 已還原：-%2 新增，+%3 移除，~%4 修改（跳過 %5）</translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified</source>
        <translation>%1 已還原：-%2 新增，+%3 移除，~%4 修改</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified (%4 skipped — see details below)</source>
        <translation>已合併：+%1 新增，⋅%2 移除，~%3 修改（跳過 %4 — 詳見下方）</translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation>通道 %1  軌道 %2  %3   +%4  ⋅%5  ~%6</translation>
    </message>
    <message>
        <source>⚠ %1/%2 found</source>
        <comment>PR review: of the events the change expects, this many are in the file</comment>
        <translation>⚠ 找到 %1/%2</translation>
    </message>
</context>
<context>
    <name>PromptProfilesDialog</name>
    <message>
        <source>Prompt Profiles</source>
        <translation>提示詞設定</translation>
    </message>
    <message>
        <source>Bind a system prompt override to one or more models. The
&apos;GPT-5.5 Decisive&apos; built-in adds a short &apos;commit-after-one-
paragraph&apos; rule for the GPT-5.5 family without affecting any
other model. Built-in profiles are read-only — duplicate to
edit. Use &quot;name*&quot; patterns to bind to a model family.</source>
        <translation>將系統提示詞覆蓋繫結到一個或多個模型。
內建的“GPT-5.5 Decisive”為 GPT-5.5 系列新增了一條簡短的
“一段後提交”規則，且不影響任何其他模型。
內建設定為只讀 — 請複製後編輯。
使用“名稱*”模式可繫結到某個模型系列。</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>新增</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <translation>複製</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>刪除</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>名稱：</translation>
    </message>
    <message>
        <source>Append to default prompt (instead of replacing)</source>
        <translation>追加到預設提示詞（而非替換）</translation>
    </message>
    <message>
        <source>Checked: the editor&apos;s default system prompt is sent first, then
this profile&apos;s text is appended. Unchecked: this profile fully
replaces the default — use with care.</source>
        <translation>勾選：先傳送編輯器的預設系統提示詞，然後
追加此設定的文字。不勾選：此設定將完全
替換預設提示詞 — 請謹慎使用。</translation>
    </message>
    <message>
        <source>Hide pitch-bend events from this model (schema-level)</source>
        <translation>對此模型隱藏彎音事件（架構層面）</translation>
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
        <translation>在代理模式下，從繫結此設定的模型的工具架構中
移除 pitch_bend 事件型別，這樣那些寫入佔位彎音
而非其計劃音符的模型
就無法再這樣做。
在簡單模式下無效（那裡沒有工具架構），
對 MCP 客戶端也無效
（它們始終收到完整架構）。
如果你希望此模型寫入真實彎音或顫音，請關閉此項。</translation>
    </message>
    <message>
        <source>System prompt body...
Tip: keep it short and rule-based. The AI sees this on every turn.</source>
        <translation>系統提示詞正文……
提示：保持簡短且基於規則。AI 每一輪都會看到它。</translation>
    </message>
    <message>
        <source>Bind to models:</source>
        <translation>繫結到模型：</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>模型</translation>
    </message>
    <message>
        <source>Provider:Model pattern</source>
        <translation>服務商:模型 模式</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>(All models)</source>
        <translation>（所有模型）</translation>
    </message>
    <message>
        <source>New Profile</source>
        <translation>新建設定</translation>
    </message>
    <message numerus="yes">
        <source>%n char(s) / ~%1</source>
        <translation>
            <numerusform>%n 個字元 / ~%1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>%n char(s) / ~%1</comment>
        <translation>
            <numerusform>%n 個 token</numerusform>
        </translation>
    </message>
    <message>
        <source>Built-in profile bindings are read-only. Duplicate the profile to edit them.</source>
        <translation>內建設定繫結為只讀。請複製該設定後再編輯。</translation>
    </message>
    <message>
        <source>%1  (custom)</source>
        <translation>%1（自定義）</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1（副本）</translation>
    </message>
    <message>
        <source>OpenAI (ChatGPT plan)</source>
        <translation>OpenAI（ChatGPT 套餐）</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定義</translation>
    </message>
    <message>
        <source>A profile can also be a task: instructions for a job that comes up again and again. Choose the task in the MidiPilot panel, and from then on a short request is enough. The text may tell the AI to ask you something first.</source>
        <translation>設定檔也可以是一個任務：為反覆出現的工作編寫指令。在 MidiPilot 面板中選擇該任務，從此只需簡短請求即可。文字可以要求 AI 先向你詢問某些事情。</translation>
    </message>
    <message>
        <source>Applies:</source>
        <translation>適用範圍：</translation>
    </message>
    <message>
        <source>For the chosen models</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>用於所選模型</translation>
    </message>
    <message>
        <source>When I choose it as the task</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation>當我將其選作任務時</translation>
    </message>
    <message>
        <source>For the chosen models: added on its own whenever one of them is used.
When I choose it as the task: added while it is the chosen task, whatever
the model - for MidiPilot and for connected MCP clients.</source>
        <translation>用於所選模型：每當使用其中任一模型時自動新增。
當我將其選作任務時：在它作為所選任務期間新增，無論使用
哪個模型 — 對 MidiPilot 和已連線的 MCP 客戶端都生效。</translation>
    </message>
    <message>
        <source>Turn on FFXIV mode when this task is chosen</source>
        <translation>選擇此任務時開啟 FFXIV 模式</translation>
    </message>
    <message>
        <source>Leaving the task does not turn FFXIV mode off again.</source>
        <translation>離開該任務不會再次關閉 FFXIV 模式。</translation>
    </message>
    <message>
        <source>(task)</source>
        <comment>mark behind a prompt profile&apos;s name</comment>
        <translation>（任務）</translation>
    </message>
</context>
<context>
    <name>RecordDialog</name>
    <message>
        <source>Add to track: </source>
        <translation>新增到軌道： </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>新事件與所選事件相同</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>保留通道</translation>
    </message>
    <message>
        <source>Select events to add:</source>
        <translation>選擇要新增的事件：</translation>
    </message>
    <message>
        <source>Note on/off Events</source>
        <translation>音符開/關事件</translation>
    </message>
    <message>
        <source>Control Change Events</source>
        <translation>控制器變化事件</translation>
    </message>
    <message>
        <source>Pitch Bend Events</source>
        <translation>彎音事件</translation>
    </message>
    <message>
        <source>Channel Pressure Events</source>
        <translation>通道壓力事件</translation>
    </message>
    <message>
        <source>Key Pressure Events</source>
        <translation>鍵壓事件</translation>
    </message>
    <message>
        <source>Program Change Events</source>
        <translation>音色切換事件</translation>
    </message>
    <message>
        <source>System Exclusive Events</source>
        <translation>系統獨佔事件</translation>
    </message>
    <message>
        <source>Tempo Change Events</source>
        <translation>速度變化事件</translation>
    </message>
    <message>
        <source>Time Signature Events</source>
        <translation>拍號事件</translation>
    </message>
    <message>
        <source>Key Signature Events</source>
        <translation>調號事件</translation>
    </message>
    <message>
        <source>Text Events</source>
        <translation>文字事件</translation>
    </message>
    <message>
        <source>Unknown Events</source>
        <translation>未知事件</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Ok</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Added recorded events</source>
        <translation>已新增錄製的事件</translation>
    </message>
    <message>
        <source>Cancel?</source>
        <translation>取消？</translation>
    </message>
    <message>
        <source>Do you really want to cancel? The recorded events will be lost.</source>
        <translation>確定要取消嗎？已錄製的事件將丟失。</translation>
    </message>
    <message>
        <source>Yes</source>
        <translation>是</translation>
    </message>
    <message>
        <source>No</source>
        <translation>否</translation>
    </message>
    <message numerus="yes">
        <source>Add %n recorded event(s)</source>
        <translation>
            <numerusform>新增 %n 個錄製的事件</numerusform>
        </translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Add to channel: </source>
        <translation>新增到通道： </translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
</context>
<context>
    <name>ResourceMonitorWidget</name>
    <message>
        <source>A task manager for local models. Light area: the whole machine - strong area: the local models (the servers below, and the editor itself while one of its models is loaded or running).</source>
        <translation>本地模型的工作管理員。淺色區域：整臺機器 — 深色區域：本地模型（下方的伺服器，以及編輯器在載入或執行其模型時所佔用）。</translation>
    </message>
    <message>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
    <message>
        <source>Memory</source>
        <translation>記憶體</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Dedicated GPU memory</source>
        <translation>專用 GPU 記憶體</translation>
    </message>
    <message>
        <source>Shared GPU memory</source>
        <translation>共享 GPU 記憶體</translation>
    </message>
    <message>
        <source>The busiest GPU engine, like the Task Manager counts it. Depending on the driver, CUDA work (the models) shows up as &quot;3D&quot;, &quot;Compute&quot; or &quot;CUDA&quot;.</source>
        <translation>最繁忙的 GPU 引擎，與工作管理員的統計方式一致。取決於驅動，CUDA 工作（模型）可能顯示為「3D」「Compute」或「CUDA」。</translation>
    </message>
    <message>
        <source>Video memory on the graphics card (VRAM). Models that do not fit spill into shared GPU memory, which is much slower.</source>
        <translation>顯示卡上的視訊記憶體（VRAM）。放不下的模型會溢位到共享 GPU 記憶體，速度慢得多。</translation>
    </message>
    <message>
        <source>System memory the GPU borrows when its own memory is full.</source>
        <translation>顯示卡自身視訊記憶體已滿時借用的系統記憶體。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Model servers&lt;/b&gt;</source>
        <translation>&lt;b&gt;模型伺服器&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Free Model Memory</source>
        <translation>釋放模型記憶體</translation>
    </message>
    <message>
        <source>The models that run inside the editor (MidiCreator, Song Plan) keep their memory for the next run. This lets go of it - the graphics card&apos;s too, apart from a small part the driver keeps until the editor is closed. The next run loads the model again. The transcriber gives its memory back after every job by itself.</source>
        <translation>在編輯器內執行的模型（MidiCreator、歌曲規劃）會為下次執行保留記憶體。此操作會釋放它 — 顯示卡上的也會釋放，除了一小部分驅動會保留到編輯器關閉。下次執行時會重新載入模型。轉錄器會在每次任務後自行歸還記憶體。</translation>
    </message>
    <message>
        <source>A generation is running - its model lets go of the memory when it ends.</source>
        <translation>正在生成 — 其模型會在結束後釋放記憶體。</translation>
    </message>
    <message>
        <source>The models let go of their memory. The next run loads them again.</source>
        <translation>模型已釋放記憶體。下次執行時會重新載入。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Video memory by process&lt;/b&gt;</source>
        <translation>&lt;b&gt;按程序的視訊記憶體&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Resource monitoring is only available on Windows for now.</source>
        <translation>資源監視目前僅在 Windows 上可用。</translation>
    </message>
    <message>
        <source>Starts when this tab is shown.</source>
        <translation>顯示此標籤頁時開始。</translation>
    </message>
    <message>
        <source>Paused while this tab is not shown.</source>
        <translation>未顯示此標籤頁時暫停。</translation>
    </message>
    <message>
        <source>Updated every second while this tab is shown - the graphs show the last two minutes.</source>
        <translation>顯示此標籤頁時每秒更新 — 圖表顯示最近兩分鐘。</translation>
    </message>
    <message>
        <source>midi-composer</source>
        <translation>midi-composer</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer 伺服器</translation>
    </message>
    <message>
        <source>Orpheus</source>
        <translation>Orpheus</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus 伺服器</translation>
    </message>
    <message>
        <source>its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC</source>
        <translation>其 Space 模型使用 Hugging Face Space（%1 = %2）— 它們在那裡執行，不在本機</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>預設</translation>
    </message>
    <message>
        <source>its Space models use %1 - a server on another machine</source>
        <translation>其 Space 模型使用 %1 — 另一臺機器上的伺服器</translation>
    </message>
    <message>
        <source>%1 (local, not in use)</source>
        <translation>%1（本地，未使用）</translation>
    </message>
    <message>
        <source>To use it: Settings &gt; MIDI Models &gt; %1 = http://127.0.0.1:%2</source>
        <translation>如需使用：設定 &gt; MIDI 模型 &gt; %1 = http://127.0.0.1:%2</translation>
    </message>
    <message>
        <source>MidiPilot (%1)</source>
        <translation>MidiPilot（%1）</translation>
    </message>
    <message>
        <source>a remote service</source>
        <extracomment>shown after MidiPilot&apos;s name when its AI provider is not on this machine: &quot;MidiPilot (OpenAI) - a remote service&quot;</extracomment>
        <translation>遠端服務</translation>
    </message>
    <message>
        <source>Ollama (profile &quot;%1&quot;)</source>
        <translation>Ollama（設定「%1」）</translation>
    </message>
    <message>
        <source>transcribing</source>
        <translation>正在轉錄</translation>
    </message>
    <message>
        <source>generating with %1</source>
        <translation>正在用 %1 生成</translation>
    </message>
    <message>
        <source>a model stays loaded for the next run (Free Model Memory lets go of it)</source>
        <translation>模型保持載入以供下次執行（「釋放模型記憶體」可釋放它）</translation>
    </message>
    <message>
        <source>no model loaded - the models marked (native) and the transcriber run here while they are used</source>
        <translation>未載入模型 — 標有（本機）的模型和轉錄器在使用時才在此執行</translation>
    </message>
    <message>
        <source>%1 (models %2)</source>
        <translation>%1（模型 %2）</translation>
    </message>
    <message>
        <source>%1%2 (models %3)</source>
        <translation>%1%2（模型 %3）</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory</source>
        <translation>顯示卡：%1，%2 視訊記憶體</translation>
    </message>
    <message>
        <source>No GPU counters on this system (Windows 10 1709 or later reports them).</source>
        <translation>此係統沒有 GPU 計數器（Windows 10 1709 或更高版本會提供）。</translation>
    </message>
    <message>
        <source>%1, PID %2</source>
        <translation>%1，PID %2</translation>
    </message>
    <message>
        <source>process</source>
        <translation>程序</translation>
    </message>
    <message>
        <source>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</source>
        <translation>CPU %1 · 記憶體 %2 · 視訊記憶體 %3 · GPU %4</translation>
    </message>
    <message>
        <source>Inside the editor</source>
        <translation>編輯器內部</translation>
    </message>
    <message>
        <source>this window</source>
        <translation>此視窗</translation>
    </message>
    <message>
        <source>A local copy runs on %1:%2 but is not in use</source>
        <translation>本地副本執行於 %1:%2，但未使用</translation>
    </message>
    <message>
        <source>on this PC</source>
        <extracomment>after a local server&apos;s address: &quot;127.0.0.1:7860 - on this PC&quot;</extracomment>
        <translation>本機</translation>
    </message>
    <message>
        <source>not running - start the local server</source>
        <translation>未執行 — 請啟動本地伺服器</translation>
    </message>
    <message>
        <source>no model loaded</source>
        <translation>未載入模型</translation>
    </message>
    <message>
        <source>%1% on the GPU</source>
        <translation>GPU 佔用 %1%</translation>
    </message>
    <message>
        <source>No process reports video memory.</source>
        <translation>沒有程序報告視訊記憶體佔用。</translation>
    </message>
    <message>
        <source>another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)</source>
        <translation>另一個 MidiEditor AI 視窗（在其監視器標籤頁中點選「釋放模型記憶體」可釋放其模型）</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every card; the graphs show the card that holds most of the models&apos; memory)</source>
        <translation>顯示卡：%1，%2 視訊記憶體（另有：%3 — 按程序統計的視訊記憶體會計入所有顯示卡；圖表顯示持有模型記憶體最多的顯示卡）</translation>
    </message>
    <message numerus="yes">
        <source>%1, PID %2 + %n child process(es)</source>
        <translation>
            <numerusform>%1，PID %2 + %n 個子程序</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ReturningPeerDialog</name>
    <message>
        <source>Returning peer</source>
        <translation>返回的協作者</translation>
    </message>
    <message>
        <source>&lt;i&gt;Latest commit:&lt;/i&gt; %1</source>
        <translation>&lt;i&gt;最新提交：&lt;/i&gt; %1</translation>
    </message>
    <message>
        <source>• &lt;b&gt;Accept all&lt;/b&gt; merges every hunk and broadcasts the result to the peer.&lt;br&gt;• &lt;b&gt;Review…&lt;/b&gt; lets you cherry-pick which hunks to keep (rejected ones are reverted on the peer side).&lt;br&gt;• &lt;b&gt;Reject&lt;/b&gt; disconnects %1 — their changes stay on their machine only.</source>
        <translation>• &lt;b&gt;全部接受&lt;/b&gt; 會合並所有差異塊，並將結果廣播給該協作者。&lt;br&gt;• &lt;b&gt;審閱…&lt;/b&gt; 可讓你挑選要保留的差異塊（被拒絕的會在協作者端還原）。&lt;br&gt;• &lt;b&gt;拒絕&lt;/b&gt; 會斷開 %1 — 其更改只保留在其機器上。</translation>
    </message>
    <message>
        <source>Reject</source>
        <translation>拒絕</translation>
    </message>
    <message>
        <source>Review…</source>
        <translation>審閱…</translation>
    </message>
    <message>
        <source>Accept all</source>
        <translation>全部接受</translation>
    </message>
    <message>
        <source>Reject merge</source>
        <translation>拒絕合併</translation>
    </message>
    <message>
        <source>Reason (optional, shown to %1):</source>
        <translation>原因（可選，將展示給 %1）：</translation>
    </message>
    <message>
        <source>Host dismissed the merge prompt.</source>
        <translation>主持人關閉了合併提示。</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1 wants to merge their changes into your session.&lt;/b&gt;&lt;br&gt;While they were away they made changes that you don&apos;t have:&lt;br&gt;&lt;b&gt;%n hunk(s)&lt;/b&gt; across the file.</source>
        <translation>
            <numerusform>&lt;b&gt;%1 想將他們的更改合併到你的會話中。&lt;/b&gt;&lt;br&gt;他們離開期間做出了你還沒有的更改：&lt;br&gt;整個檔案中共 &lt;b&gt;%n 個差異塊&lt;/b&gt;。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RtcRendezvousClient</name>
    <message>
        <source>Unsupported HTTP method: %1</source>
        <translation>不支援的 HTTP 方法：%1</translation>
    </message>
    <message>
        <source>invalid JSON response from rendezvous</source>
        <translation>rendezvous 返回了無效的 JSON</translation>
    </message>
    <message>
        <source>rendezvous returned no code</source>
        <translation>rendezvous 未返回程式碼</translation>
    </message>
    <message>
        <source>session record expired on rendezvous</source>
        <translation>rendezvous 上的會話記錄已過期</translation>
    </message>
    <message>
        <source>session expired on rendezvous</source>
        <translation>rendezvous 上的會話已過期</translation>
    </message>
    <message>
        <source>code expired or not found</source>
        <translation>程式碼已過期或未找到</translation>
    </message>
    <message>
        <source>code not found / session expired</source>
        <translation>程式碼未找到 / 會話已過期</translation>
    </message>
    <message>
        <source>joinerId collision (retry with a fresh ID)</source>
        <translation>joinerId 衝突（請用新 ID 重試）</translation>
    </message>
    <message>
        <source>session is full — host has reached the peer cap</source>
        <translation>會話已滿 — 主持人已達到協作者上限</translation>
    </message>
    <message>
        <source>timeout waiting for host answer (code %1)</source>
        <translation>等待主持人應答超時（程式碼 %1）</translation>
    </message>
    <message>
        <source>Timed out after %1 ms (no response)</source>
        <translation>超過 %1 毫秒無響應</translation>
    </message>
    <message>
        <source>Timed out after %1 ms — %2</source>
        <translation>超過 %1 毫秒 — %2</translation>
    </message>
    <message>
        <source>Aborted</source>
        <translation>已中止</translation>
    </message>
    <message>
        <source>Rendezvous returned HTTP %1</source>
        <translation>Rendezvous 返回 HTTP %1</translation>
    </message>
</context>
<context>
    <name>ScissorsTool</name>
    <message>
        <source>Split notes</source>
        <translation>拆分音符</translation>
    </message>
</context>
<context>
    <name>SelectTool</name>
    <message>
        <source>Selection changed</source>
        <translation>選區已更改</translation>
    </message>
</context>
<context>
    <name>SelectionNavigator</name>
    <message>
        <source>Tweak selection</source>
        <translation>調整選區</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
</context>
<context>
    <name>SidImporter</name>
    <message>
        <source>SID Import - No Loop Detected</source>
        <translation>SID 匯入 — 未檢測到迴圈</translation>
    </message>
    <message>
        <source>No loop was detected in this tune, so it has no natural end (a SID plays forever).

How many seconds should be imported?
Tip: you can read the length from your SID player.</source>
        <translation>未在此曲目中檢測到迴圈，因此它沒有自然結尾（SID 會無限播放）。

應匯入多少秒？
提示：你可以從 SID 播放器中讀取時長。</translation>
    </message>
</context>
<context>
    <name>SizeChangeTool</name>
    <message>
        <source>Change Event Duration</source>
        <translation>更改事件時值</translation>
    </message>
</context>
<context>
    <name>SongBuilder</name>
    <message>
        <source>a second run</source>
        <extracomment>the run that fills a section&apos;s empty end (after the section&apos;s own run); inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;, as %3 into &quot;%1 - filled %2 with %3&quot;, as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>第二次生成</translation>
    </message>
    <message>
        <source>a third run</source>
        <extracomment>the second run that fills a section&apos;s empty end; inserted as %4 into &quot;Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it ...&quot; and &quot;... - %4 for its last bars failed ...&quot;</extracomment>
        <translation>第三次生成</translation>
    </message>
    <message>
        <source>The run that filled a section&apos;s end was cancelled - the section stays as it is; Resume continues with the next one.</source>
        <translation>為樂段結尾補全的那次生成已取消 — 該樂段保持原樣；「繼續」會接著處理下一個。</translation>
    </message>
    <message>
        <source>The generation was cancelled - Resume builds the section again.</source>
        <translation>生成已取消 —「繼續」會重新構建該樂段。</translation>
    </message>
    <message>
        <source>A song is being built - its next section needs the MIDI model. Wait until it is done, or stop it in the Song Plan tab.</source>
        <translation>正在構建歌曲 — 下一個樂段需要 MIDI 模型。請等待完成，或在歌曲規劃標籤頁中停止。</translation>
    </message>
    <message>
        <source>The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.</source>
        <translation>規劃器正忙於處理來自歌曲規劃標籤頁的請求 — 請等待或在彼處取消。</translation>
    </message>
    <message>
        <source>The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.</source>
        <translation>規劃器正忙於處理來自 %1 的請求 — 請等待，或在歌曲規劃標籤頁中取消。</translation>
    </message>
    <message>
        <source>Describe the style or the song first.</source>
        <translation>請先描述風格或歌曲。</translation>
    </message>
    <message>
        <source>No language model - choose one in the Song Plan tab or set up MidiPilot&apos;s provider in the Settings.</source>
        <translation>沒有語言模型 — 請在歌曲規劃標籤頁中選擇一個，或在設定中設定 MidiPilot 的服務商。</translation>
    </message>
    <message>
        <source>Planning the song with %1...</source>
        <translation>正在用 %1 規劃歌曲…</translation>
    </message>
    <message>
        <source>Say what should change.</source>
        <translation>請說明需要修改什麼。</translation>
    </message>
    <message>
        <source>Changing the plan with %1...</source>
        <translation>正在用 %1 修改規劃…</translation>
    </message>
    <message>
        <source>A song is already being built.</source>
        <translation>已有歌曲正在構建中。</translation>
    </message>
    <message>
        <source>The plan is not valid.</source>
        <translation>規劃無效。</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>主視窗不可用。</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>正在生成 — 請先等待完成。</translation>
    </message>
    <message>
        <source>Song: %1</source>
        <translation>歌曲：%1</translation>
    </message>
    <message>
        <source>you pick the variants, the language model suggests</source>
        <translation>由你挑選變體，語言模型給出建議</translation>
    </message>
    <message>
        <source>you pick the variants</source>
        <translation>由你挑選變體</translation>
    </message>
    <message>
        <source>the language model picks the variants</source>
        <translation>由語言模型挑選變體</translation>
    </message>
    <message>
        <source>the score picks the variants</source>
        <translation>由樂譜挑選變體</translation>
    </message>
    <message>
        <source>the Song Builder</source>
        <translation>歌曲構建器</translation>
    </message>
    <message>
        <source>MIDI model: %1.</source>
        <translation>MIDI 模型：%1。</translation>
    </message>
    <message>
        <source>MIDI model: %1; new material and bars with drums only: %2.</source>
        <translation>MIDI 模型：%1；新素材及僅含鼓的小節：%2。</translation>
    </message>
    <message>
        <source>There is no stopped song to continue.</source>
        <translation>沒有可繼續的已停止歌曲。</translation>
    </message>
    <message>
        <source>Resumed with another MIDI model: %1.</source>
        <translation>已改用另一個 MIDI 模型繼續：%1。</translation>
    </message>
    <message>
        <source>score %1: %2</source>
        <translation>樂譜 %1：%2</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>歌曲的標籤頁已關閉。</translation>
    </message>
    <message>
        <source>A band track of the song was removed - the build cannot continue.</source>
        <translation>歌曲的某個樂隊軌道已被移除 — 無法繼續構建。</translation>
    </message>
    <message>
        <source>Song: %1 (repeat of %2)</source>
        <translation>歌曲：%1（重複 %2）</translation>
    </message>
    <message>
        <source>repeat of %1</source>
        <translation>重複 %1</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 with %5...</source>
        <translation>樂段 %1/%2：%3 — %4，使用 %5…</translation>
    </message>
    <message>
        <source>new material</source>
        <translation>新素材</translation>
    </message>
    <message>
        <source>continued</source>
        <translation>續寫</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - waits until this PC&apos;s processor or graphics card is free (%4)</source>
        <translation>樂段 %1/%2：%3 — 正在等待本機的處理器或顯示卡空閒（%4）</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the run for its last bars could not start (%4).</source>
        <translation>樂段 %1/%2：%3 — 為其最後幾個小節的生成無法啟動（%4）。</translation>
    </message>
    <message>
        <source>no variants</source>
        <translation>沒有變體</translation>
    </message>
    <message>
        <source>score %1 (the only variant that fills the section): %2</source>
        <translation>樂譜 %1（唯一能填滿該樂段的變體）：%2</translation>
    </message>
    <message>
        <source>score %1 (no AI pick - no language model): %2</source>
        <translation>樂譜 %1（無 AI 挑選 — 沒有語言模型）：%2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the language model picks a variant...</source>
        <translation>樂段 %1/%2：%3 — 語言模型正在挑選變體…</translation>
    </message>
    <message>
        <source>The plan could not be read: %1</source>
        <translation>無法讀取規劃：%1</translation>
    </message>
    <message>
        <source>The language model&apos;s answer could not be read - no suggestion.</source>
        <translation>無法讀取語言模型的回答 — 沒有建議。</translation>
    </message>
    <message>
        <source>AI: %1</source>
        <translation>AI：%1</translation>
    </message>
    <message>
        <source>score %1 (AI answer unusable): %2</source>
        <translation>樂譜 %1（AI 回答不可用）：%2</translation>
    </message>
    <message>
        <source>The language model could not suggest a variant: %1</source>
        <translation>語言模型無法給出變體建議：%1</translation>
    </message>
    <message>
        <source>score %1 (AI error: %2)</source>
        <translation>樂譜 %1（AI 錯誤：%2）</translation>
    </message>
    <message>
        <source>score %1 (v%2 had nothing to place): %3</source>
        <translation>樂譜 %1（v%2 沒有可放置的內容）：%3</translation>
    </message>
    <message>
        <source>%1: no variant had notes for the section - Resume generates it again.</source>
        <translation>%1：沒有任何變體含有該樂段的音符 —「繼續」會重新生成。</translation>
    </message>
    <message>
        <source>Song: %1 (start of %2)</source>
        <translation>歌曲：%1（%2 的開始）</translation>
    </message>
    <message>
        <source>Song: %1 (marker)</source>
        <translation>歌曲：%1（標記）</translation>
    </message>
    <message>
        <source>Song: %1 (v%2)</source>
        <translation>歌曲：%1（v%2）</translation>
    </message>
    <message>
        <source>another generation is running</source>
        <translation>另一次生成正在進行</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - no run for its empty end: %4</source>
        <translation>樂段 %1/%2：%3 — 其空白結尾沒有可用生成：%4</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.</source>
        <translation>樂段 %1/%2：%3 — 為其最後幾個小節的 %4 失敗（%5）；該樂段保持原樣。</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 had nothing for its last bars.</source>
        <translation>樂段 %1/%2：%3 — %4 在其最後幾個小節沒有內容。</translation>
    </message>
    <message>
        <source>filled %1 with %2</source>
        <translation>用 %2 填補了 %1</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4</source>
        <translation>樂段 %1/%2：%3 — %4</translation>
    </message>
    <message>
        <source>Song: %1 (end, v%2)</source>
        <translation>歌曲：%1（結尾，v%2）</translation>
    </message>
    <message>
        <source>two more runs</source>
        <extracomment>inserted as %3 into &quot;%1 - filled %2 with %3&quot; and as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>再進行兩次生成</translation>
    </message>
    <message>
        <source>a variation of %1</source>
        <translation>%1 的變奏</translation>
    </message>
    <message>
        <source>continues the song</source>
        <translation>延續歌曲</translation>
    </message>
    <message>
        <source>Keeps the selected variant for this section - the next section is built on it.</source>
        <translation>為本樂段保留選中的變體 — 下一樂段將基於它構建。</translation>
    </message>
    <message>
        <source>Let the Language Model Pick the Rest</source>
        <translation>讓語言模型挑選其餘部分</translation>
    </message>
    <message>
        <source>Let the Score Pick the Rest</source>
        <translation>讓樂譜挑選其餘部分</translation>
    </message>
    <message>
        <source>The language model picks this section and the remaining ones - the build no longer waits.</source>
        <translation>語言模型將挑選本樂段及其餘樂段 — 構建不再等待。</translation>
    </message>
    <message>
        <source>The score picks this section and the remaining ones - the build no longer waits.</source>
        <translation>樂譜將挑選本樂段及其餘樂段 — 構建不再等待。</translation>
    </message>
    <message>
        <source>No section waits for a pick.</source>
        <translation>沒有樂段在等待挑選。</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>沒有變體 %1。</translation>
    </message>
    <message>
        <source>v%1 has nothing for the section&apos;s instruments - pick another one.</source>
        <translation>v%1 沒有該樂段樂器所需的內容 — 請另選一個。</translation>
    </message>
    <message>
        <source>your pick</source>
        <extracomment>why a variant was kept: the user chose it; inserted as the last argument into &quot;compose (%1) v%2 - %3&quot;, &quot;variation of %1 (%2) v%3 - %4&quot; and &quot;continue (%1) v%2 - %3&quot;</extracomment>
        <translation>你的選擇</translation>
    </message>
    <message>
        <source>New variants could not be made (%1); the earlier ones wait for your pick again.</source>
        <translation>無法生成新變體（%1）；之前的變體再次等待你的挑選。</translation>
    </message>
    <message>
        <source>The language model picks the remaining sections.</source>
        <translation>語言模型將挑選其餘樂段。</translation>
    </message>
    <message>
        <source>The score picks the remaining sections.</source>
        <translation>樂譜將挑選其餘樂段。</translation>
    </message>
    <message numerus="yes">
        <source>the last %n bar(s)</source>
        <translation>
            <numerusform>最後 %n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Building &quot;%1&quot; for %2: %n section(s), %3 (weirdness %4%, accuracy %5%, %6).</source>
        <translation>
            <numerusform>正在構建“%1”（%2）：%n 個段落，%3（怪誕度 %4%，貼合度 %5%，%6）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Building &quot;%1&quot; for %2: %n section(s), %3</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 (%n bar(s))...</source>
        <translation>
            <numerusform>段落 %1/%2：%3（%n 小節）…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; more runs continue it to the end.</source>
        <translation>
            <numerusform>段落 %1/%2：%3 — 模型單次執行會為 %5 寫入其 %n 小節中的約 %4；更多執行會將其續寫到結尾。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>one run of the model writes about %4 of its %n bar(s) for %5</comment>
        <translation>
            <numerusform>%n 個聲部</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; the last bars may stay empty (shorter sections or fewer instruments fill them).</source>
        <translation>
            <numerusform>段落 %1/%2：%3 — 模型單次執行會為 %5 寫入其 %n 小節中的約 %4；最後幾小節可能保持空白（更短的段落或更少的樂器可以填滿它們）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it from bar %5 with %6...</source>
        <translation>
            <numerusform>段落 %1/%2：%3 — 其最後 %n 小節保持空白；%4 將從第 %5 小節用 %6 續寫…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 filled %2 of its %n empty bar(s) at the end</source>
        <translation>
            <numerusform>%1 填補了其末尾 %n 個空白小節中的 %2 個</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - %n variant(s) wait for your pick (listen to them in the pick window).</source>
        <translation>
            <numerusform>段落 %1/%2：%3 — %n 個變體等待你挑選（在選擇視窗中試聽）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Section %1/%2: %3&lt;/b&gt; - %n bar(s) from bar %4, %5. Listen to the variants, then use one.</source>
        <translation>
            <numerusform>&lt;b&gt;段落 %1/%2：%3&lt;/b&gt; — 從第 %4 小節起共 %n 小節，%5。請試聽變體，然後採用一個。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1. %2 (bars %3-%4, %n note(s)): %5</source>
        <translation>
            <numerusform>%1。%2（第 %3-%4 小節，%n 個音符）：%5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot; is done: %n section(s), %2, about %3:%4.</source>
        <translation>
            <numerusform>“%1”已完成：%n 個段落，%2，約 %3:%4。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>&quot;%1&quot; is done: %n section(s), %2</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation>從其第 %1 小節開始（跳過預備拍），%2</translation>
    </message>
    <message>
        <source>compose (%1) v%2 - %3</source>
        <translation>作曲（%1）v%2 — %3</translation>
    </message>
    <message>
        <source>variation of %1 (%2) v%3 - %4</source>
        <translation>%1 的變奏（%2）v%3 — %4</translation>
    </message>
    <message>
        <source>continue (%1) v%2 - %3</source>
        <translation>續寫（%1）v%2 — %3</translation>
    </message>
    <message>
        <source>%1 - left out (no track of the band for it): %2</source>
        <translation>%1 — 已略去（樂隊中沒有對應軌道）：%2</translation>
    </message>
    <message>
        <source>%1 (an undo step of its own: the song was edited meanwhile)</source>
        <translation>%1（單獨的復原步驟：期間歌曲被編輯過）</translation>
    </message>
    <message>
        <source>%1 - filled %2 with %3</source>
        <translation>%1 — 用 %3 填補了 %2</translation>
    </message>
    <message numerus="yes">
        <source>%1 - %2 filled %n more bar(s)</source>
        <translation>
            <numerusform>%1 — %2 又填補了 %n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty: one run of the model writes about %3 for this band</source>
        <translation>
            <numerusform>%1 — 其 %n 小節中的最後 %2 小節為空：模型單次執行會為該樂隊寫入約 %3</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>one run of the model writes about %3 for this band</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty</source>
        <translation>
            <numerusform>%1 — 其 %n 小節中的最後 %2 小節為空</numerusform>
        </translation>
    </message>
    <message>
        <source>your pick - the language model&apos;s too: %1</source>
        <translation>你的選擇 — 語言模型的選擇也是：%1</translation>
    </message>
    <message>
        <source>your pick (the language model suggested v%1: %2)</source>
        <translation>你的選擇（語言模型建議 v%1：%2）</translation>
    </message>
    <message>
        <source>your pick (the score&apos;s: v%1)</source>
        <translation>你的選擇（評分為 v%1）</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) were filled to their end by more runs.</source>
        <translation>
            <numerusform>%n 個段落已透過更多執行填滿至結尾。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) end with empty bars - the list says which.</source>
        <translation>
            <numerusform>%n 個段落以空白小節結尾 — 列表中標明瞭是哪些。</numerusform>
        </translation>
    </message>
    <message>
        <source>repeat of %1 (%2)</source>
        <translation>%1 的重複（%2）</translation>
    </message>
</context>
<context>
    <name>SongPlan</name>
    <message>
        <source>no notes</source>
        <translation>沒有音符</translation>
    </message>
    <message>
        <source>no notes for the section&apos;s instruments</source>
        <translation>段落樂器沒有音符</translation>
    </message>
    <message>
        <source>drums no</source>
        <translation>鼓：無</translation>
    </message>
    <message>
        <source>no kick</source>
        <extracomment>one thing the drums of a variant lack; these items form the list in &quot;drums %1&quot;</extracomment>
        <translation>無底鼓</translation>
    </message>
    <message>
        <source>no snare</source>
        <translation>無軍鼓</translation>
    </message>
    <message>
        <source>no hats/cymbals</source>
        <translation>無踩鑔/鑔片</translation>
    </message>
    <message>
        <source>drums yes</source>
        <translation>鼓：有</translation>
    </message>
    <message>
        <source>drums %1</source>
        <comment>what the drums of a variant lack: a list</comment>
        <translation>鼓 %1</translation>
    </message>
    <message>
        <source>channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>%1 doubles %2 %3%</source>
        <translation>%1 重複 %2 %3%</translation>
    </message>
    <message>
        <source>lead missing</source>
        <extracomment>the requested lead instrument plays nothing; one item of a variant&apos;s score summary (the list that starts with &quot;covers %1/%2 bars, %3/%4 instruments&quot;)</extracomment>
        <translation>缺少主奏</translation>
    </message>
    <message>
        <source>no lead</source>
        <translation>無主奏</translation>
    </message>
    <message>
        <source>lead plays chords, in %1/%2 bars</source>
        <translation>主奏演奏和絃，位於 %1/%2 小節</translation>
    </message>
    <message>
        <source>lead plays chords</source>
        <translation>主奏演奏和絃</translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure, in %3/%4 bars)</source>
        <translation>
            <numerusform>主奏旋律 %1%（%n 個音高，迴圈 %2 個音符的樂句，位於 %3/%4 小節）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure)</source>
        <translation>
            <numerusform>主奏旋律 %1%（%n 個音高，迴圈 %2 個音符的樂句）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), in %2/%3 bars)</source>
        <translation>
            <numerusform>主奏旋律 %1%（%n 個音高，位於 %2/%3 小節）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es))</source>
        <translation>
            <numerusform>主奏旋律 %1%（%n 個音高）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive, loops a %1-note figure</source>
        <translation>
            <numerusform>主奏 %n 個音高，重複，迴圈 %1 個音符的樂句</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive</source>
        <translation>
            <numerusform>主奏 %n 個音高，重複</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), loops a %1-note figure</source>
        <translation>
            <numerusform>主奏 %n 個音高，迴圈 %1 個音符的樂句</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es)</source>
        <translation>
            <numerusform>主奏 %n 個音高</numerusform>
        </translation>
    </message>
    <message>
        <source>first section: the lead is missing</source>
        <translation>第一段：缺少主奏</translation>
    </message>
    <message>
        <source>first section: the lead plays chords</source>
        <translation>第一段：主奏演奏和絃</translation>
    </message>
    <message numerus="yes">
        <source>first section: the lead has only %n pitch(es)</source>
        <translation>
            <numerusform>第一段：主奏只有 %n 個音高</numerusform>
        </translation>
    </message>
    <message>
        <source>covers %1/%2 bars, %3/%4 instruments</source>
        <translation>覆蓋 %1/%2 小節，%3/%4 種樂器</translation>
    </message>
    <message>
        <source>%1% in key</source>
        <translation>%1% 符合調性</translation>
    </message>
    <message>
        <source>fits the song %1%</source>
        <translation>與歌曲契合度 %1%</translation>
    </message>
    <message>
        <source>%1% off the grid</source>
        <translation>%1% 偏離網格</translation>
    </message>
    <message>
        <source>a list</source>
        <extracomment>a value of the plan that was a list (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>列表</translation>
    </message>
    <message>
        <source>an object</source>
        <extracomment>a value of the plan that was an object (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation>物件</translation>
    </message>
    <message>
        <source>%1 %2 is not a number - %3</source>
        <translation>%1 %2 不是數字 — %3</translation>
    </message>
    <message>
        <source>%1 %2 read as %3</source>
        <translation>%1 %2 被讀取為 %3</translation>
    </message>
    <message>
        <source>%1 %2 is not true or false - %3</source>
        <translation>%1 %2 不是 true 或 false — %3</translation>
    </message>
    <message>
        <source>%1 %2 clamped to %3</source>
        <translation>%1 %2 被限制為 %3</translation>
    </message>
    <message>
        <source>No JSON object found in the plan.</source>
        <translation>計劃中未找到 JSON 物件。</translation>
    </message>
    <message>
        <source>The plan is not valid JSON: %1</source>
        <translation>計劃不是有效的 JSON：%1</translation>
    </message>
    <message>
        <source>time signature &quot;%1&quot; not available - 4/4</source>
        <translation>拍號“%1”不可用 — 使用 4/4</translation>
    </message>
    <message>
        <source>key &quot;%1&quot; not understood - auto</source>
        <translation>無法識別的調性“%1” — 自動</translation>
    </message>
    <message>
        <source>band entry %1 is not a GM program 0-127 - dropped</source>
        <translation>樂隊條目 %1 不是 0-127 的 GM 音色 — 已丟棄</translation>
    </message>
    <message>
        <source>instrument %1 listed twice - once is kept</source>
        <translation>樂器 %1 重複列出 — 只保留一個</translation>
    </message>
    <message>
        <source>more than %1 band instruments - the rest dropped</source>
        <translation>樂隊樂器超過 %1 種 — 其餘已丟棄</translation>
    </message>
    <message>
        <source>The plan needs a band: &quot;band&quot;: [GM program numbers].</source>
        <translation>計劃需要一個樂隊：&quot;band&quot;: [GM 音色編號]。</translation>
    </message>
    <message>
        <source>lead %1 is not a GM program 0-127 - no lead</source>
        <translation>主奏 %1 不是 0-127 的 GM 音色 — 無主奏</translation>
    </message>
    <message>
        <source>lead %1 was not in the band - added</source>
        <translation>主奏 %1 不在樂隊中 — 已新增</translation>
    </message>
    <message>
        <source>lead %1 is not in the full band - no lead</source>
        <translation>主奏 %1 不在完整樂隊中 — 無主奏</translation>
    </message>
    <message>
        <source>drum kit &quot;%1&quot; not available - Standard</source>
        <translation>鼓組“%1”不可用 — 使用標準鼓組</translation>
    </message>
    <message>
        <source>The plan has no sections.</source>
        <translation>計劃沒有段落。</translation>
    </message>
    <message>
        <source>more than %1 sections - the rest dropped</source>
        <translation>段落超過 %1 個 — 其餘已丟棄</translation>
    </message>
    <message>
        <source>%1: source &quot;%2&quot; unknown - compose</source>
        <translation>%1：來源“%2”未知 — 使用作曲</translation>
    </message>
    <message>
        <source>%1: instrument %2 is not in the band - dropped</source>
        <translation>%1：樂器 %2 不在樂隊中 — 已丟棄</translation>
    </message>
    <message>
        <source>%1 repeats &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 重複“%2”，但它不是更早的段落 — 使用續寫</translation>
    </message>
    <message>
        <source>%1 varies &quot;%2&quot;, which is no earlier section - continue</source>
        <translation>%1 變奏“%2”，但它不是更早的段落 — 使用續寫</translation>
    </message>
    <message>
        <source>%1 is the first section - compose (nothing to continue yet)</source>
        <translation>%1 是第一段 — 使用作曲（還沒有可續寫的內容）</translation>
    </message>
    <message numerus="yes">
        <source>the plan has %1 bars - at most %2: the last %n section(s) dropped</source>
        <translation>
            <numerusform>計劃有 %1 小節 — 最多 %2：已丟棄最後 %n 個段落</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SongPlanWidget</name>
    <message>
        <source>The fields show what %1 asked for. &lt;a href=&quot;restore&quot;&gt;Restore your description&lt;/a&gt;</source>
        <translation>欄位顯示 %1 所要求的內容。&lt;a href=&quot;restore&quot;&gt;恢復你的描述&lt;/a&gt;</translation>
    </message>
    <message>
        <source>A song is being built from the plan on screen - the new plan waits in &lt;b&gt;Recent plans&lt;/b&gt;; load it from there after the build.</source>
        <translation>正在根據螢幕上的規劃構建歌曲 — 新規劃在&lt;b&gt;最近的規劃&lt;/b&gt;中等待；構建完成後可從那裡載入。</translation>
    </message>
    <message>
        <source>Plan ready. Check it, change it in the chat line or the JSON, then build.</source>
        <translation>規劃已就緒。請檢查，可在對話欄或 JSON 中修改，然後構建。</translation>
    </message>
    <message>
        <source>Planner failed: %1</source>
        <translation>規劃器失敗：%1</translation>
    </message>
    <message>
        <source>Planner: the plan request was cancelled.</source>
        <translation>規劃器：規劃請求已取消。</translation>
    </message>
    <message>
        <source>The plan request was cancelled - the plan on screen is unchanged.</source>
        <translation>規劃請求已取消 — 螢幕上的規劃未變。</translation>
    </message>
    <message>
        <source>the Song Plan tab</source>
        <translation>歌曲規劃標籤頁</translation>
    </message>
    <message>
        <source>Stopped: %1</source>
        <translation>已停止：%1</translation>
    </message>
    <message>
        <source>Build stopped: %1</source>
        <translation>構建已停止：%1</translation>
    </message>
    <message>
        <source>
For your own GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models, then Resume - or choose a model on this PC as MIDI model and Resume.</source>
        <translation>
如需使用你自己的 GPU 配額，請在「設定 &gt; MidiPilot AI」中新增 Hugging Face 設定（基礎 URL https://router.huggingface.co/v1），並在「設定 &gt; MIDI 模型」中選擇它，然後點選「繼續」— 或者選擇一個本機模型作為 MIDI 模型並點選「繼續」。</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now. Resume goes on once it is back, or at once with a model on this PC chosen as MIDI model - while the song&apos;s tab stays open (a build cannot be resumed after the editor restarts).</source>
        <translation>
你的 Hugging Face 賬戶的 GPU 配額目前已用完。配額恢復後「繼續」會接著進行，或者當下選擇本機模型作為 MIDI 模型即可立即繼續 — 期間請保持歌曲標籤頁開啟（編輯器重啟後無法繼續構建）。</translation>
    </message>
    <message>
        <source>Stopped by you.</source>
        <translation>已由你停止。</translation>
    </message>
    <message>
        <source>Stopped. Resume goes on from there: a section that was being generated is generated again, a waiting pick offers the same variants again.</source>
        <translation>已停止。繼續會從那裡接著進行：正在生成的樂段會重新生成，等待選擇的變體會再次提供相同的選項。</translation>
    </message>
    <message>
        <source>Describe a song: a language model plans it, the MIDI model composes it section by section.</source>
        <translation>描述一首歌：語言模型負責規劃，MIDI 模型逐樂段作曲。</translation>
    </message>
    <message>
        <source>Song</source>
        <translation>歌曲</translation>
    </message>
    <message>
        <source>The language model that plans the song, changes the plan and picks the variants - independent of MidiPilot&apos;s. The list shows the provider profiles of Settings &gt; MidiPilot AI with their model and favourites; the keys stay there.</source>
        <translation>負責規劃歌曲、修改規劃和挑選變體的語言模型 — 獨立於 MidiPilot 的連線。列表顯示「設定 &gt; MidiPilot AI」中的服務商設定及其模型和收藏；金鑰仍儲存在那裡。</translation>
    </message>
    <message>
        <source>Language model:</source>
        <translation>語言模型：</translation>
    </message>
    <message>
        <source>pirate metal, accordion and fiddle, fast shanty feel</source>
        <translation>海盜金屬，手風琴與小提琴，快速船歌感</translation>
    </message>
    <message>
        <source>Style:</source>
        <translation>風格：</translation>
    </message>
    <message>
        <source>An upbeat anthem about a storm at sea: a lonely accordion intro, a big singalong chorus, a heavy breakdown before the last chorus.</source>
        <translation>一首關於海上風暴的昂揚頌歌：孤獨的手風琴前奏、氣勢磅礴的合唱、最後一段副歌前的沉重間奏。</translation>
    </message>
    <message>
        <source>Song:</source>
        <translation>歌曲：</translation>
    </message>
    <message>
        <source>no synths, no slow ballad parts</source>
        <translation>不要合成器，不要緩慢的抒情段落</translation>
    </message>
    <message>
        <source>The planner leaves these out, and the variant picker avoids them. The MIDI model itself reads no text.</source>
        <translation>規劃器會排除這些內容，變體選擇也會避開它們。MIDI 模型本身不讀取任何文字。</translation>
    </message>
    <message>
        <source>Exclude:</source>
        <translation>排除：</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>時長</translation>
    </message>
    <message>
        <source> min</source>
        <translation> 分鐘</translation>
    </message>
    <message>
        <source>About how long the song should be.</source>
        <translation>歌曲大致應有的時長。</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>Weirdness</source>
        <translation>冒險度</translation>
    </message>
    <message>
        <source>How adventurous the generator is: its temperature, top-p and top-k per section (and how unusual the planner may get).</source>
        <translation>生成器的冒險程度：各樂段的溫度、top-p 和 top-k（以及規劃器可以多不尋常）。</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>準確度</translation>
    </message>
    <message>
        <source>How strictly each section must have the wanted instruments, stay in key and fit the style when one of its variants is picked.</source>
        <translation>挑選變體時，每個樂段必須在多大程度上具備所需樂器、保持調性並符合風格。</translation>
    </message>
    <message>
        <source>Create plan</source>
        <translation>建立規劃</translation>
    </message>
    <message>
        <source>Planner</source>
        <translation>規劃器</translation>
    </message>
    <message>
        <source>What the language model is asked and what it answers: your request, its thinking (when the provider sends a summary) and every section as soon as it is written</source>
        <translation>向語言模型提出的請求及其回答：你的請求、它的思考（當服務商傳送摘要時），以及每個樂段一經寫出就顯示。</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <source>Empties the planner&apos;s conversation (the plan stays) - not while the planner writes</source>
        <translation>清空規劃器的對話（規劃保持不變）— 規劃器寫作時不可用</translation>
    </message>
    <message>
        <source>Plan</source>
        <translation>規劃</translation>
    </message>
    <message>
        <source>#</source>
        <translation>#</translation>
    </message>
    <message>
        <source>Section</source>
        <translation>樂段</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>小節</translation>
    </message>
    <message>
        <source>Result</source>
        <extracomment>column header: what a built section came out as (its bars and notes)</extracomment>
        <translation>結果</translation>
    </message>
    <message>
        <source>How</source>
        <extracomment>column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)</extracomment>
        <translation>方式</translation>
    </message>
    <message>
        <source>Change the plan, e.g. &quot;longer chorus, add a breakdown after chorus 2&quot;</source>
        <translation>修改規劃，例如“加長副歌，在第 2 段副歌后加一段間奏”</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>傳送</translation>
    </message>
    <message>
        <source>Plan as JSON (editable)</source>
        <translation>以 JSON 檢視規劃（可編輯）</translation>
    </message>
    <message>
        <source>The last plans - created, changed, built here or by MidiPilot or an MCP client. Picking one loads it; the plan on screen is kept in the list, also an edit that is not finished.</source>
        <translation>最近的規劃 — 在此處、MidiPilot 或 MCP 客戶端中建立、修改、構建的。選擇一個即可載入；螢幕上的規劃也會保留在列表中，包括尚未完成的編輯。</translation>
    </message>
    <message>
        <source>Loaded the plan &quot;%1&quot; from the recent plans.</source>
        <translation>已從最近的規劃中載入「%1」。</translation>
    </message>
    <message>
        <source>Loaded an unfinished edit from the recent plans.</source>
        <translation>已從最近的規劃中載入未完成的編輯。</translation>
    </message>
    <message>
        <source>Build</source>
        <translation>構建</translation>
    </message>
    <message>
        <source>Variant pick:</source>
        <translation>變體選擇：</translation>
    </message>
    <message>
        <source>The score picks</source>
        <translation>由樂譜挑選</translation>
    </message>
    <message>
        <source>The language model picks</source>
        <translation>由語言模型挑選</translation>
    </message>
    <message>
        <source>You pick - listen first</source>
        <translation>由你挑選 — 先試聽</translation>
    </message>
    <message>
        <source>You pick - the language model suggests</source>
        <translation>由你挑選 — 語言模型給出建議</translation>
    </message>
    <message>
        <source>Who picks each section&apos;s variant from the ones the MIDI model wrote:
- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - fast, no language-model calls;
- the language model: from the variants&apos; summaries and the section&apos;s intent;
- you: the build waits after every section and a window lists the variants - each one goes into the song for listening, on its own or with the song before it. The next section is built on the one you use. With &quot;the language model suggests&quot; its pick is marked.</source>
        <translation>誰從 MIDI 模型寫出的變體中為每個樂段挑選：
- 樂譜：啟發式規則（覆蓋的小節、樂器、鼓、旋律主奏、調性）— 快速，不呼叫語言模型；
- 語言模型：依據變體摘要和樂段意圖；
- 你：每個樂段之後構建會等待，視窗會列出變體 — 每個都能放入歌曲試聽，單獨或連同前面的歌曲。下一樂段會基於你採用的那個構建。選擇「語言模型給出建議」時，它的選擇會被標記。</translation>
    </message>
    <message>
        <source>Pick Variant...</source>
        <translation>選擇變體…</translation>
    </message>
    <message>
        <source>Opens the pick window again - a section waits for your pick.</source>
        <translation>再次開啟選擇視窗 — 有樂段在等待你的選擇。</translation>
    </message>
    <message>
        <source>MIDI model:</source>
        <translation>MIDI 模型：</translation>
    </message>
    <message>
        <source>The model that writes the notes. With Orpheus (asigalov61) every continue and variation comes from Orpheus (10 variants, the strongest continuation) while new material (compose) comes from midi-composer (skytnt), which takes tempo, meter, key and instruments natively. &quot;As in the plan&quot; uses the plan&apos;s &quot;model&quot; field. Models marked &quot;(native)&quot; run inside the editor - choose them with &quot;Models...&quot;. An Orpheus model on this PC composes with a midi-composer model on this PC: install one too. The build&apos;s first line names the models and where they run.</source>
        <translation>寫出音符的模型。使用 Orpheus（asigalov61）時，每次續寫和變奏都來自 Orpheus（10 個變體，續寫效果最強），而新素材（作曲）來自 midi-composer（skytnt），它原生支援速度、拍號、調性和樂器。「與規劃一致」使用規劃中的「model」欄位。標有「（本機）」的模型在編輯器內執行 — 用「模型…」選擇它們。本機 Orpheus 模型需要配合本機 midi-composer 模型作曲：請也安裝一個。構建的第一行會說明所用模型及其執行位置。</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>在編輯器內執行的模型：下載、搜尋 Hugging Face、新增自己的資料夾</translation>
    </message>
    <message>
        <source>Build song</source>
        <translation>構建歌曲</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Ends the build at once: the section being generated is dropped (a run on a Space still counts against its GPU quota). A section whose end is being filled keeps what it has. With no build running it ends a plan request that is being written.</source>
        <translation>立即結束構建：正在生成的樂段會被丟棄（在 Space 上的執行仍會計入其 GPU 配額）。正在填充結尾的樂段會保留已有內容。沒有構建進行時，會結束正在寫作的規劃請求。</translation>
    </message>
    <message>
        <source>Resume</source>
        <translation>繼續</translation>
    </message>
    <message>
        <source>Goes on where the build stopped, with the build&apos;s own plan and the MIDI model, variant pick, weirdness and accuracy shown now: the section that was being generated is generated again; a waiting pick offers the same variants again. Works while the song&apos;s tab stays open - a build cannot be resumed after the editor restarts.</source>
        <translation>從構建停止處接著進行，使用構建自己的規劃，以及當前顯示的 MIDI 模型、變體選擇、冒險度和準確度：正在生成的樂段會重新生成；等待選擇的變體會再次提供相同選項。僅在歌曲標籤頁保持開啟時有效 — 編輯器重啟後無法繼續構建。</translation>
    </message>
    <message>
        <source>Unfinished edit (not a valid plan): %1</source>
        <translation>未完成的編輯（不是有效的規劃）：%1</translation>
    </message>
    <message>
        <source>Recent plans (%1)</source>
        <translation>最近的規劃（%1）</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>As in the plan (midi-composer by default)</source>
        <translation>與規劃一致（預設 midi-composer）</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s connection (%1)</source>
        <translation>MidiPilot 的連線（%1）</translation>
    </message>
    <message>
        <source>Your description is back in the fields.</source>
        <translation>你的描述已恢復回欄位中。</translation>
    </message>
    <message>
        <source>Restored your description.</source>
        <translation>已恢復你的描述。</translation>
    </message>
    <message>
        <source>Planner (%1): planning &quot;%2&quot;...</source>
        <translation>規劃器（%1）：正在規劃「%2」…</translation>
    </message>
    <message>
        <source>You: %1</source>
        <translation>你：%1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Not sent:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;未傳送：&lt;/b&gt;%1</translation>
    </message>
    <message>
        <source>Planner: %1</source>
        <translation>規劃器：%1</translation>
    </message>
    <message>
        <source>No plan yet - describe the song and click Create plan (or write the JSON).</source>
        <translation>尚無規劃 — 請描述歌曲並點選「建立規劃」（或直接編寫 JSON）。</translation>
    </message>
    <message>
        <source>&lt;b&gt;The plan has an error:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;規劃有錯誤：&lt;/b&gt;%1</translation>
    </message>
    <message>
        <source>Corrected: %1</source>
        <translation>已更正：%1</translation>
    </message>
    <message>
        <source>repeat %1</source>
        <translation>重複 %1</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>續寫</translation>
    </message>
    <message>
        <source>Create plan sends your description to the language model - its answer shows here while it is written.</source>
        <translation>建立規劃會把你的描述傳送給語言模型 — 它的回答會在寫作過程中顯示在這裡。</translation>
    </message>
    <message>
        <source>You</source>
        <translation>你</translation>
    </message>
    <message>
        <source>%1 %2 %3</source>
        <translation>%1 %2 %3</translation>
    </message>
    <message>
        <source>Thinking</source>
        <translation>思考中</translation>
    </message>
    <message>
        <source>Nothing changed.</source>
        <translation>沒有任何改動。</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) changed or new.</source>
        <translation>
            <numerusform>有 %n 個樂段被修改或新增。</numerusform>
        </translation>
    </message>
    <message>
        <source>Removed: %1.</source>
        <translation>已移除：%1。</translation>
    </message>
    <message>
        <source>Writing the plan... %1 s</source>
        <translation>正在編寫規劃… %1 秒</translation>
    </message>
    <message>
        <source>Thinking... %1 s</source>
        <translation>思考中… %1 秒</translation>
    </message>
    <message>
        <source>Waiting for the language model... %1 s (it may think a while before it writes)</source>
        <translation>正在等待語言模型… %1 秒（它可能先思考一會兒再寫作）</translation>
    </message>
    <message>
        <source>The plan is not valid: %1</source>
        <translation>規劃無效：%1</translation>
    </message>
    <message>
        <source>Pick a Variant - Song Plan</source>
        <translation>選擇變體 — 歌曲規劃</translation>
    </message>
    <message>
        <source>Resume continues the plan the build started with - the plan that was on screen is kept in Recent plans.</source>
        <translation>「繼續」會沿用構建開始時的那份規劃 — 之前螢幕上的規劃已保留在「最近的規劃」中。</translation>
    </message>
    <message>
        <source>Resumed.</source>
        <translation>已繼續。</translation>
    </message>
    <message>
        <source>Cancel plan</source>
        <translation>取消規劃</translation>
    </message>
    <message>
        <source>Ends the plan request that is being written - the plan on screen stays.</source>
        <translation>結束正在寫作的規劃請求 — 螢幕上的規劃保留。</translation>
    </message>
    <message>
        <source>Sends the description to the language model.</source>
        <translation>把描述傳送給語言模型。</translation>
    </message>
    <message>
        <source>Models on this PC run on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>本機模型執行在 %1 上。&lt;a href=&quot;settings&quot;&gt;設定…&lt;/a&gt;</translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.</source>
        <translation>
            <numerusform>規劃器：計劃就緒 — %n 個段落，%1；構建期間保留在最近計劃中。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Planner: plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1.</source>
        <translation>
            <numerusform>規劃器：計劃就緒 — %n 個段落，%1。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MIDI model: %n variant(s) in %1 s (seed %2).</source>
        <translation>
            <numerusform>MIDI 模型：%n 個變體，用時 %1 秒（種子 %2）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - %n section(s), %2</source>
        <translation>
            <numerusform>%1 — %n 個段落，%2</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>%1 - %n section(s), %2</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>bars %1-%2, %n note(s)</source>
        <translation>
            <numerusform>第 %1-%2 小節，%n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n generator run(s) (one per compose, continue and vary section) - repeats are copied.</source>
        <translation>
            <numerusform>%n 次生成器執行（每個作曲、續寫和變奏段落各一次）— 重複段落直接複製。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s))</source>
        <translation>
            <numerusform>變奏 %1（前 %n 小節）</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Writing the plan...&lt;/b&gt; %1 - %2 BPM, %3, key %4, %n section(s) so far&lt;br&gt;Band: %5</source>
        <translation>
            <numerusform>&lt;b&gt;正在編寫計劃…&lt;/b&gt; %1 — %2 BPM，%3，調性 %4，目前 %n 個段落&lt;br&gt;樂隊：%5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4, %n bar(s), about %5:%6&lt;br&gt;Band: %7</source>
        <translation>
            <numerusform>&lt;b&gt;%1&lt;/b&gt; — %2 BPM，%3，調性 %4，%n 小節，約 %5:%6&lt;br&gt;樂隊：%7</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Plan ready - %n section(s), %1</comment>
        <translation>
            <numerusform>%n 小節</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the changed plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>正在編寫修改後的計劃 — 目前 %n 個段落… %1 秒</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the plan - %n section(s) so far... %1 s</source>
        <translation>
            <numerusform>正在編寫計劃 — 目前 %n 個段落… %1 秒</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 + drums (%2) - lead: %3</source>
        <translation>%1 + 鼓（%2）— 主奏：%3</translation>
    </message>
    <message>
        <source>%1 + drums (%2)</source>
        <translation>%1 + 鼓（%2）</translation>
    </message>
    <message>
        <source>%1 - lead: %2</source>
        <translation>%1 — 主奏：%2</translation>
    </message>
    <message>
        <source>%1 Play it - every section is one undo step.</source>
        <comment>%1: what was built</comment>
        <translation>%1 播放它 — 每個段落是一個復原步驟。</translation>
    </message>
    <message>
        <source>repeat %1 (%2)</source>
        <translation>重複 %1（%2）</translation>
    </message>
    <message>
        <source>continue: %1 + drums</source>
        <translation>續寫：%1 + 鼓</translation>
    </message>
    <message>
        <source>continue: %1</source>
        <translation>續寫：%1</translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2 + drums</source>
        <translation>
            <numerusform>變奏 %1（前 %n 小節）：%2 + 鼓</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2</source>
        <translation>
            <numerusform>變奏 %1（前 %n 小節）：%2</numerusform>
        </translation>
    </message>
    <message>
        <source>compose: %1 + drums</source>
        <translation>作曲：%1 + 鼓</translation>
    </message>
    <message>
        <source>compose: %1</source>
        <translation>作曲：%1</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4&lt;br&gt;Band: %5</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — %2 BPM，%3，調性 %4&lt;br&gt;樂隊：%5</translation>
    </message>
    <message numerus="yes">
        <source>%1. &lt;b&gt;%2&lt;/b&gt; - %n bar(s), %3</source>
        <translation>
            <numerusform>%1。&lt;b&gt;%2&lt;/b&gt; — %n 小節，%3</numerusform>
        </translation>
    </message>
    <message>
        <source>changed: %1</source>
        <comment>a section of the plan</comment>
        <translation>已更改：%1</translation>
    </message>
    <message>
        <source>new: %1</source>
        <comment>a section of the plan</comment>
        <translation>新建：%1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt; (%1 s)</source>
        <translation>&lt;b&gt;已取消&lt;/b&gt;（%1 秒）</translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt;</source>
        <translation>&lt;b&gt;已取消&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1 (%2 s)</source>
        <translation>&lt;b&gt;失敗：&lt;/b&gt;%1（%2 秒）</translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;失敗：&lt;/b&gt;%1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3 (%4 s).</source>
        <translation>
            <numerusform>&lt;b&gt;計劃就緒&lt;/b&gt; — %n 個段落，%1，約 %2:%3（%4 秒）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3.</source>
        <translation>
            <numerusform>&lt;b&gt;計劃就緒&lt;/b&gt; — %n 個段落，%1，約 %2:%3。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SplitChannelsDialog</name>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>將通道拆分為軌道</translation>
    </message>
    <message>
        <source>This will create a separate track for each MIDI channel.
Track names are derived from GM Program Change events.</source>
        <translation>將為每個 MIDI 通道建立一條獨立軌道。
軌道名稱來自 GM 音色切換事件。</translation>
    </message>
    <message>
        <source>Channels found</source>
        <translation>找到的通道</translation>
    </message>
    <message>
        <source>Channel</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>音色</translation>
    </message>
    <message>
        <source>Track Name</source>
        <translation>軌道名稱</translation>
    </message>
    <message>
        <source>Notes</source>
        <extracomment>column header: the number of notes in the channel</extracomment>
        <translation>音符數</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>鼓</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>選項</translation>
    </message>
    <message>
        <source>Keep Channel 9 (Drums) on original track</source>
        <translation>在原始軌道上保留通道 9（鼓）</translation>
    </message>
    <message>
        <source>When checked, drum events stay on the source track instead of getting their own track</source>
        <translation>勾選後，鼓事件保留在來源軌道上，而不是單獨成軌</translation>
    </message>
    <message>
        <source>Remove empty source track after split</source>
        <translation>拆分後移除空的來源軌道</translation>
    </message>
    <message>
        <source>Deletes the original track if no events remain on it</source>
        <translation>若原始軌道不再有任何事件則將其刪除</translation>
    </message>
    <message>
        <source>New track position</source>
        <translation>新軌道位置</translation>
    </message>
    <message>
        <source>Insert after source track</source>
        <translation>插入到來源軌道之後</translation>
    </message>
    <message>
        <source>Insert at end of track list</source>
        <translation>插入到軌道列表末尾</translation>
    </message>
    <message>
        <source>None (single drum track)</source>
        <translation>無（單一鼓軌道）</translation>
    </message>
    <message>
        <source>Drum Kit Preset</source>
        <translation>鼓組預設</translation>
    </message>
    <message>
        <source>Split Channel 9 (Drums) into separate tracks by instrument group:</source>
        <translation>按樂器分組將通道 9（鼓）拆分為多條軌道：</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>拆分</translation>
    </message>
</context>
<context>
    <name>StandardTool</name>
    <message>
        <source>Selection changed</source>
        <translation>選區已更改</translation>
    </message>
</context>
<context>
    <name>StrummerDialog</name>
    <message>
        <source>Strummer</source>
        <translation>掃弦</translation>
    </message>
    <message>
        <source>Start (Timing)</source>
        <translation>起始（時序）</translation>
    </message>
    <message>
        <source>Strength (ms):</source>
        <translation>強度（毫秒）：</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the start of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>應用於音符起始的毫秒偏移。
正值從低音向高音掃弦。
負值從高音向低音掃弦。</translation>
    </message>
    <message>
        <source>Tension (-1.0 to 1.0):</source>
        <translation>張力（-1.0 到 1.0）：</translation>
    </message>
    <message>
        <source>Controls the acceleration of the strum.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>控制掃弦的加速度。
0 為線性。
正值加速（先慢後快）。
負值減速（先快後慢）。</translation>
    </message>
    <message>
        <source>End (Timing)</source>
        <translation>結束（時序）</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the end of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>應用於音符結束的毫秒偏移。
正值從低音向高音掃弦。
負值從高音向低音掃弦。</translation>
    </message>
    <message>
        <source>Controls the acceleration of the end offset.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>控制結束偏移的加速度。
0 為線性。
正值加速（先慢後快）。
負值減速（先快後慢）。</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>力度</translation>
    </message>
    <message>
        <source>Strength:</source>
        <translation>強度：</translation>
    </message>
    <message>
        <source>Velocity change applied across the strum.
Positive: increases velocity (crescendo).
Negative: decreases velocity (diminuendo).</source>
        <translation>在掃弦過程中應用的力度變化。
正值：增強力度（漸強）。
負值：減弱力度（漸弱）。</translation>
    </message>
    <message>
        <source>Tension:</source>
        <translation>張力：</translation>
    </message>
    <message>
        <source>Controls the curve of velocity change.</source>
        <translation>控制力度變化的曲線。</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>選項</translation>
    </message>
    <message>
        <source>Preserve end</source>
        <translation>保持結束</translation>
    </message>
    <message>
        <source>If checked, note endings are fixed, so changing start time changes note duration.
If unchecked, note duration is preserved (end moves with start).</source>
        <translation>勾選後，音符結束時間固定，因此更改起始時間會改變時值。
不勾選時，時值保持不變（結束時間隨起始時間移動）。</translation>
    </message>
    <message>
        <source>Alternate direction</source>
        <translation>交替方向</translation>
    </message>
    <message>
        <source>If checked, strum direction alternates (Up, Down, Up...) for consecutive chords.</source>
        <translation>勾選後，連續和絃的掃弦方向交替（上、下、上…）。</translation>
    </message>
    <message>
        <source>Relative strength (per note)</source>
        <translation>相對強度（按音符）</translation>
    </message>
    <message>
        <source>If checked, the strength value is applied per note step (e.g. 0, 1s, 2s...).
If unchecked, strength is the total range (e.g. 0, 0.33s, 0.66s, 1s).</source>
        <translation>勾選後，強度按每個音符步進應用（如 0、1s、2s…）。
不勾選時，強度是總範圍（如 0、0.33s、0.66s、1s）。</translation>
    </message>
    <message>
        <source>Strum across tracks</source>
        <translation>跨軌道掃弦</translation>
    </message>
    <message>
        <source>If checked, selected notes from different tracks are treated as a single chord.
Notes keep their original track assignment.</source>
        <translation>勾選後，來自不同軌道的所選音符會被視為一個和絃。
音符仍保留其原有的軌道歸屬。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>確定</translation>
    </message>
</context>
<context>
    <name>StrummerTool</name>
    <message>
        <source>Strum notes</source>
        <translation>掃絃音符</translation>
    </message>
</context>
<context>
    <name>SystemPromptDialog</name>
    <message>
        <source>Load Default</source>
        <translation>載入預設</translation>
    </message>
    <message>
        <source>Restore the hardcoded default for the current tab</source>
        <translation>恢復當前標籤頁的內建預設內容</translation>
    </message>
    <message>
        <source>Export to JSON</source>
        <translation>匯出為 JSON</translation>
    </message>
    <message>
        <source>Save all prompts to a JSON file</source>
        <translation>將所有提示詞儲存到 JSON 檔案</translation>
    </message>
    <message>
        <source>Import from JSON</source>
        <translation>從 JSON 匯入</translation>
    </message>
    <message>
        <source>Load prompts from a JSON file</source>
        <translation>從 JSON 檔案載入提示詞</translation>
    </message>
    <message>
        <source>Reset All to Defaults</source>
        <translation>全部恢復預設</translation>
    </message>
    <message>
        <source>Restore all prompts to hardcoded defaults and delete the JSON file</source>
        <translation>將所有提示詞恢復為內建預設並刪除 JSON 檔案</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>儲存</translation>
    </message>
    <message>
        <source>Reset to Defaults</source>
        <translation>恢復預設</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>匯出失敗</translation>
    </message>
    <message>
        <source>Import Failed</source>
        <translation>匯入失敗</translation>
    </message>
    <message>
        <source>Validation Error</source>
        <translation>校驗錯誤</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>儲存失敗</translation>
    </message>
    <message>
        <source>System Prompt Editor</source>
        <translation>系統提示詞編輯器</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>簡單</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>代理</translation>
    </message>
    <message>
        <source>FFXIV Compact</source>
        <translation>FFXIV 精簡</translation>
    </message>
    <message>
        <source>Custom prompts active from: %1</source>
        <translation>自定義提示詞生效自：%1</translation>
    </message>
    <message>
        <source>Using hardcoded default prompts. Edit and save to create a custom system_prompts.json.</source>
        <translation>正在使用硬編碼的預設提示詞。編輯並儲存即可建立自定義的 system_prompts.json。</translation>
    </message>
    <message>
        <source>This will restore all prompts to hardcoded defaults and delete the custom JSON file.

Continue?</source>
        <translation>這將把所有提示詞恢復為硬編碼預設值，並刪除自定義 JSON 檔案。

要繼續嗎？</translation>
    </message>
    <message>
        <source>Reset to defaults. Custom prompts file removed.</source>
        <translation>已重置為預設值。自定義提示詞檔案已移除。</translation>
    </message>
    <message>
        <source>Export System Prompts</source>
        <translation>匯出系統提示詞</translation>
    </message>
    <message>
        <source>JSON Files (*.json)</source>
        <translation>JSON 檔案 (*.json)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>無法寫入：
%1</translation>
    </message>
    <message>
        <source>Exported to: %1</source>
        <translation>已匯出到：%1</translation>
    </message>
    <message>
        <source>Import System Prompts</source>
        <translation>匯入系統提示詞</translation>
    </message>
    <message>
        <source>Imported from: %1</source>
        <translation>已從以下位置匯入：%1</translation>
    </message>
    <message>
        <source>Could not load the JSON file. Make sure it has:
- Valid JSON syntax
- &quot;version&quot;: 1
- &quot;prompts&quot; object with prompt keys</source>
        <translation>無法載入該 JSON 檔案。請確保它包含：
- 有效的 JSON 語法
- &quot;version&quot;: 1
- 帶有提示詞鍵的 &quot;prompts&quot; 物件</translation>
    </message>
    <message>
        <source>All prompts must be non-empty. Use &apos;Load Default&apos; to restore a default prompt.</source>
        <extracomment>&apos;Load Default&apos; is the button of this dialog</extracomment>
        <translation>所有提示詞都不能為空。請使用「載入預設」恢復預設提示詞。</translation>
    </message>
    <message>
        <source>Could not write to:
%1

Check file permissions.</source>
        <translation>無法寫入：
%1

請檢查檔案許可權。</translation>
    </message>
</context>
<context>
    <name>TempoConversionDialog</name>
    <message>
        <source>Convert Tempo (Preserve Duration)</source>
        <translation>轉換速度（保持時長）</translation>
    </message>
    <message>
        <source>Source BPM (detected):</source>
        <translation>源 BPM（已檢測）：</translation>
    </message>
    <message>
        <source>Target BPM:</source>
        <translation>目標 BPM：</translation>
    </message>
    <message>
        <source>Whole project</source>
        <translation>整個專案</translation>
    </message>
    <message>
        <source>Selected tracks</source>
        <translation>所選的軌道</translation>
    </message>
    <message>
        <source>Selected channels</source>
        <translation>所選的通道</translation>
    </message>
    <message>
        <source>Selected events</source>
        <translation>所選的事件</translation>
    </message>
    <message>
        <source>Open this dialog from a track, channel or selection context menu to use this scope.</source>
        <translation>請從軌道、通道或所選內容的右鍵選單開啟此對話方塊以使用該範圍。</translation>
    </message>
    <message>
        <source>Apply to:</source>
        <translation>應用於：</translation>
    </message>
    <message>
        <source>Pre-filled tracks: %1</source>
        <translation>已預填軌道：%1</translation>
    </message>
    <message>
        <source>Pre-filled channels: %1</source>
        <translation>已預填通道：%1</translation>
    </message>
    <message>
        <source>Tempo map handling</source>
        <translation>速度對映處理</translation>
    </message>
    <message>
        <source>Replace with single fixed tempo at tick 0</source>
        <translation>在 tick 0 替換為單一固定速度</translation>
    </message>
    <message>
        <source>Scale existing tempo map (preserve curves)</source>
        <translation>縮放現有速度對映（保留曲線）</translation>
    </message>
    <message>
        <source>Scale events only (leave tempo map untouched)</source>
        <translation>僅縮放事件（不改動速度對映）</translation>
    </message>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope.</source>
        <translation>速度對映是共享的，因此從部分範圍修改它會導致範圍外的內容也重新計時。</translation>
    </message>
    <message>
        <source>(preview)</source>
        <translation>（預覽）</translation>
    </message>
    <message>
        <source>Convert</source>
        <translation>轉換</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>錯誤：%1</translation>
    </message>
    <message>
        <source>
Tempo events: −%1 / +%2</source>
        <translation>
速度事件：−%1 / +%2</translation>
    </message>
    <message numerus="yes">
        <source>Pre-filled with %n selected event(s).</source>
        <translation>
            <numerusform>已預填 %n 個選中的事件。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Scale: %1× — %n event(s) affected
Duration: %2 → %3</source>
        <translation>
            <numerusform>縮放：%1× — 影響 %n 個事件
時值：%2 → %3</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoConversionService</name>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope. Use &quot;%1&quot; for partial scopes.</source>
        <translation>速度對映是共享的，因此從部分範圍更改它會重新調整範圍之外的所有內容的時間。部分範圍請使用“%1”。</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>Source and target BPM must be &gt; 0.</source>
        <translation>源 BPM 和目標 BPM 必須 &gt; 0。</translation>
    </message>
    <message>
        <source>Source and target BPM must be between 1 and 999.</source>
        <translation>源 BPM 和目標 BPM 必須在 1 到 999 之間。</translation>
    </message>
    <message>
        <source>Source and target BPM are identical — nothing to convert.</source>
        <translation>源 BPM 與目標 BPM 相同 — 無需轉換。</translation>
    </message>
    <message>
        <source>The scaled tick positions would leave the representable range. Use a smaller target BPM.</source>
        <translation>縮放後的 tick 位置將超出可表示範圍。請使用更小的目標 BPM。</translation>
    </message>
    <message>
        <source>The tempo map stores whole BPM values: converting to %1 BPM instead of %2.</source>
        <translation>速度對映只儲存整數 BPM 值：改為轉換到 %1 BPM，而不是 %2。</translation>
    </message>
    <message>
        <source>Convert tempo (preserve duration): %1 → %2 BPM</source>
        <translation>轉換速度（保持時值）：%1 → %2 BPM</translation>
    </message>
    <message numerus="yes">
        <source>%n tempo event(s) would scale beyond the 1-999 BPM range and are clamped, so those passages do NOT keep their duration.</source>
        <translation>
            <numerusform>有 %n 個速度事件縮放後會超出 1-999 BPM 範圍並被鉗制，因此這些段落不會保持原時值。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoDialog</name>
    <message>
        <source>Edit Tempo</source>
        <translation>編輯速度</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Tempo&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;編輯速度&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Smooth Transition</source>
        <translation>平滑過渡</translation>
    </message>
    <message>
        <source>Beats (Quarters) per Minute:</source>
        <translation>每分鐘拍數（四分音符）：</translation>
    </message>
    <message>
        <source>Starting From:</source>
        <translation>起始於：</translation>
    </message>
    <message>
        <source>New Tempo:</source>
        <translation>新速度：</translation>
    </message>
    <message>
        <source>Curve:</source>
        <translation>曲線：</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>線性</translation>
    </message>
    <message>
        <source>Ease-in (gentle start)</source>
        <translation>緩入（起步平緩）</translation>
    </message>
    <message>
        <source>Ease-out (gentle end)</source>
        <translation>緩出（收尾平緩）</translation>
    </message>
    <message>
        <source>S-curve (gentle start and end)</source>
        <translation>S 曲線（首尾平緩）</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
</context>
<context>
    <name>TempoMapThinner</name>
    <message>
        <source>No file loaded.</source>
        <translation>未載入檔案。</translation>
    </message>
    <message>
        <source>This file has no tempo channel.</source>
        <translation>此檔案沒有速度通道。</translation>
    </message>
    <message numerus="yes">
        <source>Thin tempo map: %1 -&gt; %2 event(s)</source>
        <translation>
            <numerusform>精簡速度對映：%1 -&gt; %2 個事件</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TentativePlacement</name>
    <message>
        <source>%1 - taken back</source>
        <translation>%1 — 已撤回</translation>
    </message>
</context>
<context>
    <name>Terminal</name>
    <message>
        <source>Started process</source>
        <translation>已啟動程序</translation>
    </message>
    <message>
        <source>Trying to set Input Port to %1</source>
        <translation>正在嘗試將輸入埠設為 %1</translation>
    </message>
    <message>
        <source>Found port %1</source>
        <translation>找到埠 %1</translation>
    </message>
    <message>
        <source>Trying to set Output Port to %1</source>
        <translation>正在嘗試將輸出埠設為 %1</translation>
    </message>
    <message>
        <source>Giving up: MIDI port not found</source>
        <translation>放棄：未找到 MIDI 埠</translation>
    </message>
</context>
<context>
    <name>TextEvent</name>
    <message>
        <source>General text</source>
        <translation>普通文字</translation>
    </message>
    <message>
        <source>Copyright</source>
        <translation>版權</translation>
    </message>
    <message>
        <source>Trackname</source>
        <translation>軌道名稱</translation>
    </message>
    <message>
        <source>Instrument name</source>
        <translation>樂器名稱</translation>
    </message>
    <message>
        <source>Lyric</source>
        <translation>歌詞</translation>
    </message>
    <message>
        <source>Marker</source>
        <translation>標記</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>註釋</translation>
    </message>
</context>
<context>
    <name>TimeDisplay</name>
    <message>
        <source>POS</source>
        <extracomment>time display tag, at most 3-4 letters: the playback position</extracomment>
        <translation>位置</translation>
    </message>
    <message>
        <source>LEN</source>
        <extracomment>time display tag, at most 3-4 letters: the length of the song</extracomment>
        <translation>長度</translation>
    </message>
    <message>
        <source>REM</source>
        <extracomment>time display tag, at most 3-4 letters: the time remaining</extracomment>
        <translation>剩餘</translation>
    </message>
    <message>
        <source>BPM</source>
        <extracomment>time display tag, at most 3-4 letters: beats per minute</extracomment>
        <translation>BPM</translation>
    </message>
    <message>
        <source>BAR</source>
        <extracomment>time display tag, at most 3-4 letters: the bar (measure) and beat</extracomment>
        <translation>小節</translation>
    </message>
</context>
<context>
    <name>TimeDisplayWidget</name>
    <message>
        <source>Cursor / playback time.
Left-click: cycle readout (position, length, remaining, BPM, bar).
Right-click: cycle colour theme.</source>
        <translation>游標/播放時間。
左鍵點選：切換讀數（位置、長度、剩餘、BPM、小節）。
右鍵點選：切換配色主題。</translation>
    </message>
</context>
<context>
    <name>TimeSignatureDialog</name>
    <message>
        <source>Change Meter</source>
        <translation>更改拍號</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Time Signature&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;編輯拍號&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Number of Beats:</source>
        <translation>每小節拍數：</translation>
    </message>
    <message>
        <source>Beat Type:</source>
        <translation>拍號型別：</translation>
    </message>
    <message>
        <source>Use new Time Signature...</source>
        <translation>使用新拍號…</translation>
    </message>
    <message>
        <source>... Until End of Song</source>
        <translation>…直到樂曲結束</translation>
    </message>
    <message>
        <source>... Until Next Time Signature</source>
        <translation>…直到下一個拍號</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
    <message>
        <source>Cannot read input field for number of beats.</source>
        <translation>無法讀取拍數輸入框。</translation>
    </message>
    <message>
        <source>The next Time Signature Event would not be on Downbeat.</source>
        <translation>下一個拍號事件不在強拍上。</translation>
    </message>
    <message>
        <source>Change Time Signature</source>
        <translation>更改拍號</translation>
    </message>
</context>
<context>
    <name>ToolDefinitions</name>
    <message>
        <source>%1: Delete colliding notes</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client)</extracomment>
        <translation>%1：刪除衝突音符</translation>
    </message>
    <message>
        <source>%1: Agent setup channel pattern</source>
        <translation>%1：代理設定通道模式</translation>
    </message>
    <message>
        <source>%1: Agent transpose notes - %2 semitones</source>
        <translation>%1：代理移調音符 — %2 個半音</translation>
    </message>
    <message>
        <source>%1: Agent split chords to tracks - Track %2</source>
        <translation>%1：代理拆分和絃到軌道 — 軌道 %2</translation>
    </message>
    <message>
        <source>%1: Agent copy notes to track - Track %2 to Track %3</source>
        <translation>%1：代理複製音符到軌道 — 軌道 %2 到軌道 %3</translation>
    </message>
</context>
<context>
    <name>ToolNames</name>
    <message>
        <source>Standard Tool</source>
        <translation>標準工具</translation>
    </message>
    <message>
        <source>Create new Events</source>
        <translation>建立新事件</translation>
    </message>
    <message>
        <source>Eraser (remove Events)</source>
        <translation>橡皮擦（移除事件）</translation>
    </message>
    <message>
        <source>Select single Events</source>
        <translation>選擇單個事件</translation>
    </message>
    <message>
        <source>Select Events (Box)</source>
        <translation>選擇事件（框選）</translation>
    </message>
    <message>
        <source>Select all Events on the left side</source>
        <translation>選擇左側所有事件</translation>
    </message>
    <message>
        <source>Select all Events on the right side</source>
        <translation>選擇右側所有事件</translation>
    </message>
    <message>
        <source>Move Events (all directions)</source>
        <translation>移動事件（所有方向）</translation>
    </message>
    <message>
        <source>Move Events (up and down)</source>
        <translation>移動事件（上下）</translation>
    </message>
    <message>
        <source>Move Events (left and right)</source>
        <translation>移動事件（左右）</translation>
    </message>
    <message>
        <source>Change the duration of the selected event</source>
        <translation>更改所選事件的時值</translation>
    </message>
    <message>
        <source>Insert or delete measures</source>
        <translation>插入或刪除小節</translation>
    </message>
    <message>
        <source>Edit time signatures</source>
        <translation>編輯拍號</translation>
    </message>
    <message>
        <source>Edit tempo</source>
        <translation>編輯速度</translation>
    </message>
    <message>
        <source>Glue notes</source>
        <translation>粘連音符</translation>
    </message>
    <message>
        <source>Split notes</source>
        <translation>拆分音符</translation>
    </message>
    <message>
        <source>Delete overlapping notes</source>
        <translation>刪除重疊音符</translation>
    </message>
    <message>
        <source>Strummer</source>
        <extracomment>the tool that spreads the notes of a chord like a strum on a guitar</extracomment>
        <translation>掃弦</translation>
    </message>
</context>
<context>
    <name>TrackListItem</name>
    <message>
        <source>New Track</source>
        <translation>新建軌道</translation>
    </message>
    <message>
        <source>Track visible</source>
        <translation>軌道可見</translation>
    </message>
    <message>
        <source>Track audible</source>
        <translation>軌道可發聲</translation>
    </message>
    <message>
        <source>Rename track</source>
        <translation>重新命名軌道</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>移除軌道</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>隱藏軌道</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>顯示軌道</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>靜音軌道</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>軌道 %1</translation>
    </message>
</context>
<context>
    <name>TrackListWidget</name>
    <message>
        <source>Reorder tracks</source>
        <translation>重新排序軌道</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>克隆軌道</translation>
    </message>
    <message>
        <source>Merge Track Into</source>
        <translation>合併軌道到</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>軌道 %1：%2</translation>
    </message>
    <message>
        <source>Move Track</source>
        <translation>移動軌道</translation>
    </message>
    <message>
        <source>Up</source>
        <translation>上移</translation>
    </message>
    <message>
        <source>Down</source>
        <translation>下移</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>量化軌道</translation>
    </message>
    <message>
        <source>Transpose Track</source>
        <translation>移調軌道</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>移調…</translation>
    </message>
    <message>
        <source>Octave Up</source>
        <translation>升高八度</translation>
    </message>
    <message>
        <source>Octave Down</source>
        <translation>降低八度</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>將和絃拆分為軌道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>將通道拆分為軌道</translation>
    </message>
    <message>
        <source>Select All Events</source>
        <translation>選擇所有事件</translation>
    </message>
    <message>
        <source>Move Events to Channel</source>
        <translation>將事件移動到通道</translation>
    </message>
    <message>
        <source>Channel %1 (Drums)</source>
        <translation>通道 %1（鼓）</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>移除事件</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>轉換速度並保持時長…</translation>
    </message>
</context>
<context>
    <name>TranscribeCheck</name>
    <message>
        <source>No document is open.</source>
        <translation>沒有開啟的文件。</translation>
    </message>
    <message>
        <source>There is no reading of the recording to compare with.</source>
        <translation>沒有可與之一比較的錄音識別結果。</translation>
    </message>
    <message>
        <source>The document has no notes.</source>
        <translation>文件中沒有音符。</translation>
    </message>
    <message>
        <source>%1: Check against the recording - %2 removed, %3 added</source>
        <translation>%1：對照錄音檢查 — 移除 %2 個，新增 %3 個</translation>
    </message>
    <message>
        <source>Nothing was changed: the document has no marker of its shift against the recording, and the shift that fits best (%1 s) fits hardly better than another one - music that repeats every beat or bar does that.</source>
        <translation>未做任何更改：文件沒有記錄它與錄音之間偏移量的標記，而最佳擬合偏移（%1 秒）並不比其他偏移好多少 — 每隔一拍或一小節就重複的音樂會出現這種情況。</translation>
    </message>
    <message>
        <source>Nothing was changed: none of the document&apos;s notes is of an instrument every reading could write, so nothing tells whether it lines up with the recording.</source>
        <translation>未做任何更改：文件中沒有任何音符屬於所有識別結果都能寫出的樂器，因此無法判斷它是否與錄音對齊。</translation>
    </message>
    <message numerus="yes">
        <source>Nothing was changed: %1 of this document&apos;s %n note(s) are in no reading, so it is not a transcription of this recording as it stands (the wrong document, or it does not line up).</source>
        <translation>
            <numerusform>未做任何更改：此文件的 %n 個音符中有 %1 個不在任何識別結果中，因此它目前不是這段錄音的轉錄（文件不對，或未對齊）。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeCheckDialog</name>
    <message>
        <source>Check Against the Recording</source>
        <translation>與錄音比對</translation>
    </message>
    <message>
        <source>The recording the document is checked against. Empty: the one transcribed or checked last.</source>
        <translation>用於比對文件的錄音。留空：使用上次轉錄或檢查的錄音。</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>瀏覽…</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>錄音：</translation>
    </message>
    <message>
        <source>How often the model reads the recording, cut at other places each time. Readings that exist from this session are used again; each new one takes as long as a transcription. One reading misses about half of the notes.</source>
        <translation>模型讀取錄音的次數，每次在不同位置切分。本次會話已有的讀取會被複用；每次新讀取的耗時相當於一次轉錄。一次讀取大約會漏掉一半音符。</translation>
    </message>
    <message>
        <source>Readings:</source>
        <translation>讀取次數：</translation>
    </message>
    <message>
        <source>start</source>
        <extracomment>the &quot;from&quot; measure field at its lowest value: from the start of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>起點</translation>
    </message>
    <message>
        <source>end</source>
        <extracomment>the &quot;to&quot; measure field at its lowest value: up to the end of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>終點</translation>
    </message>
    <message>
        <source>Measures</source>
        <translation>小節</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>between the two measure fields: &quot;Measures 3 to 8&quot;</extracomment>
        <translation>至</translation>
    </message>
    <message>
        <source>Scope:</source>
        <translation>範圍：</translation>
    </message>
    <message>
        <source>Track:</source>
        <translation>軌道：</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> 毫秒</translation>
    </message>
    <message>
        <source>How far a note&apos;s start may be from where a reading heard it. A transcription snapped to the grid here gets the extra room by itself.</source>
        <translation>音符起點與某次讀取聽到的位置之間允許的偏差。已吸附到網格的轉錄會自動獲得額外餘量。</translation>
    </message>
    <message>
        <source>Tolerance:</source>
        <translation>容差：</translation>
    </message>
    <message>
        <source>A note counts in any octave (for arrangements that moved parts)</source>
        <translation>音符在任何八度都計入（適用於移調過聲部的編曲）</translation>
    </message>
    <message>
        <source>The document is later than the recording by</source>
        <translation>文件比錄音晚</translation>
    </message>
    <message>
        <source>Off: the shift a transcription made here notes in its file, or else the one that fits the notes best.</source>
        <translation>關閉：使用此處轉錄時生成的偏移；若沒有，則使用最貼合音符的偏移。</translation>
    </message>
    <message>
        <source> s</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Clean up (one undo step)</source>
        <translation>清理（一步復原）</translation>
    </message>
    <message>
        <source>Remove the notes in scope that fewer readings have than</source>
        <translation>刪除範圍內的音符，當其被讀取到的次數少於</translation>
    </message>
    <message>
        <source>1 = the notes no reading has</source>
        <translation>1 = 沒有任何讀取聽到的音符</translation>
    </message>
    <message>
        <source>Add the missing notes in scope that at least this many readings heard:</source>
        <translation>補上範圍內缺失的音符，至少被這麼多次讀取聽到：</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>檢查</translation>
    </message>
    <message>
        <source>Cancel Listening</source>
        <translation>取消監聽</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>已取消監聽錄音。</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>文件已關閉。</translation>
    </message>
    <message>
        <source>Every track</source>
        <translation>所有軌道</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <source>Recording to Check Against</source>
        <translation>用於比對的錄音</translation>
    </message>
    <message>
        <source>Document: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>文件：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;The document was closed.&lt;/b&gt;</source>
        <translation>&lt;b&gt;文件已關閉。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Check and Clean Up</source>
        <translation>檢查並清理</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>檔案「%1」不存在。</translation>
    </message>
    <message>
        <source>The scope ends before it starts.</source>
        <translation>範圍的終點在起點之前。</translation>
    </message>
    <message>
        <source>Checking...</source>
        <translation>正在檢查…</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>轉錄</translation>
    </message>
    <message>
        <source>Done - the clean-up is one undo step (Edit &gt; Undo). The numbers describe the document before it.</source>
        <translation>完成 — 清理是一步復原（編輯 &gt; 復原）。數字描述的是清理前的文件。</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>完成。</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) removed</source>
        <translation>
            <numerusform>已刪除 %n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) added</source>
        <translation>
            <numerusform>已新增 %n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: no track plays their instrument.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 個缺失音符未新增：沒有軌道演奏其樂器。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: a note of that pitch already starts there.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 個缺失音符未新增：該音高處已有音符開始。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n held note(s) now end where an added note of the same pitch starts.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 個保持音現已結束於同音高新增音符的起點。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>Notes in scope: %1 - heard by every reading: %2 - by none: %3</source>
        <translation>範圍內的音符：%1 — 每次讀取都聽到的：%2 — 沒有任何讀取聽到的：%3</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) not judged: some readings were limited to %1 and could not write their instrument.</source>
        <translation>
            <numerusform>%n 個音符未作判斷：部分讀取被限制在 %1 內，無法寫出其樂器。</numerusform>
        </translation>
    </message>
    <message>
        <source>Missing (heard, not written): %1</source>
        <translation>缺失（聽到但未寫入）：%1</translation>
    </message>
    <message>
        <source>The document&apos;s shift against the recording is unclear: no shift was used. Give it above if you know it.</source>
        <translation>文件相對錄音的偏移不明確：未使用偏移。如果你知道，請在上方指定。</translation>
    </message>
    <message>
        <source>The document is %1 s later than the recording (%2).</source>
        <translation>文件比錄音晚 %1 秒（%2）。</translation>
    </message>
    <message>
        <source>A snapped transcription: notes on the grid are compared with extra room.</source>
        <translation>已吸附的轉錄：對網格上的音符比對時使用額外餘量。</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Per track&lt;/b&gt; (notes / heard by none / heard by all)&lt;br&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;按軌道&lt;/b&gt;（音符 / 無人聽到 / 全部聽到）&lt;br&gt;</translation>
    </message>
    <message>
        <source>%1 %2: %3 / %4 / %5</source>
        <translation>%1 %2：%3 / %4 / %5</translation>
    </message>
    <message>
        <source>%1 (%2 unheard, %3 missing)</source>
        <translation>%1（%2 個未聽到，%3 個缺失）</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Measures that fit worst:&lt;/b&gt; %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;吻合最差的小節：&lt;/b&gt;%1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>drum %1</source>
        <translation>鼓 %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;One reading only misses about half of what is played: &quot;no reading has it&quot; means little.&lt;/p&gt;</source>
        <translation>&lt;p&gt;僅一次讀取大約會漏掉演奏內容的一半：「沒有讀取聽到」意義不大。&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;A note no reading has is probably not in the recording - but a reading misses notes too: keep one that the harmony, the rhythm or a repeat of the passage asks for.&lt;/p&gt;</source>
        <translation>&lt;p&gt;沒有任何讀取聽到的音符很可能不在錄音中 — 但讀取也會漏掉音符：請保留和聲、節奏或段落重複所要求的那個。&lt;/p&gt;</translation>
    </message>
    <message>
        <source>argument</source>
        <extracomment>where the shift of the document came from: given in the dialog (or by the AI)</extracomment>
        <translation>引數</translation>
    </message>
    <message>
        <source>the file&apos;s marker</source>
        <extracomment>where the shift of the document came from: a marker stored in the MIDI file</extracomment>
        <translation>檔案的標記</translation>
    </message>
    <message>
        <source>estimated from the notes</source>
        <extracomment>where the shift of the document came from</extracomment>
        <translation>根據音符估算</translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>音色 %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s), used again.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; 已對照 &lt;b&gt;%2&lt;/b&gt; 檢查 — %n 個識別結果，沿用上次。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s).&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; 已對照 &lt;b&gt;%2&lt;/b&gt; 檢查 — %n 個識別結果。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>%1; %2</source>
        <comment>notes in a list: the ones so far, the next one</comment>
        <translation>%1；%2</translation>
    </message>
    <message>
        <source>measure %1, %2 (track %3)</source>
        <translation>第 %1 小節，%2（軌道 %3）</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;沒有任何識別結果包含的音符&lt;/b&gt;（前幾個）：%1 — 以及另外 %n 個&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;沒有任何識別結果包含的音符&lt;/b&gt;（前幾個）：%1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>measure %1, %2 (%3, heard by %4)</source>
        <translation>第 %1 小節，%2（%3，%4 聽到）</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1 - and %n more&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;&lt;b&gt;缺少的音符&lt;/b&gt;（按識別結果數量最多在前）：%1 — 以及另外 %n 個&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;缺少的音符&lt;/b&gt;（按識別結果數量最多在前）：%1&lt;/p&gt;</translation>
    </message>
</context>
<context>
    <name>TranscribeService</name>
    <message>
        <source>Audio files (%1);;All files (*)</source>
        <translation>音訊檔案 (%1);;所有檔案 (*)</translation>
    </message>
    <message>
        <source>The file&apos;s name does not say which audio format it is - this installation reads %1.</source>
        <translation>檔名未標明音訊格式 — 此安裝可讀取 %1。</translation>
    </message>
    <message>
        <source>.%1 is not an audio format this installation reads - it reads %2.</source>
        <translation>.%1 不是此安裝可讀取的音訊格式 — 可讀取 %2。</translation>
    </message>
    <message>
        <source>A transcription is already running.</source>
        <translation>已有轉錄正在進行。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>此版本不含 ONNX Runtime — 轉錄不可用。</translation>
    </message>
    <message>
        <source>No transcription model is installed - add a folder with a MuScriptor export with &quot;Models...&quot;.</source>
        <translation>未安裝轉錄模型 — 請用「模型…」新增一個含 MuScriptor 匯出的資料夾。</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>檔案「%1」不存在。</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>已取消的轉錄仍在完成最後一步 — 請稍後再試。</translation>
    </message>
    <message>
        <source>Qt Multimedia has no audio decoder in this installation.</source>
        <translation>此安裝中的 Qt Multimedia 沒有音訊解碼器。</translation>
    </message>
    <message>
        <source>The audio file could not be read: %1</source>
        <translation>無法讀取音訊檔案：%1</translation>
    </message>
    <message>
        <source>A cover picture inside the file can be the reason: save the recording without it, or convert it to WAV.</source>
        <translation>檔案內的封面圖片可能是原因：請儲存不含封面的錄音，或轉換為 WAV。</translation>
    </message>
    <message>
        <source>Reading %1...</source>
        <translation>正在讀取 %1…</translation>
    </message>
    <message>
        <source>The recording&apos;s sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the file may be damaged.</source>
        <translation>錄音的取樣率 %1 Hz 不在正常範圍（%2 至 %3 Hz）— 檔案可能已損壞。</translation>
    </message>
    <message>
        <source>Not enough memory for this recording.</source>
        <translation>記憶體不足以處理此錄音。</translation>
    </message>
    <message>
        <source>Reading %1... %2 %</source>
        <translation>正在讀取 %1… %2 %</translation>
    </message>
    <message>
        <source>bar %1 (at %2:%3) in %4/4</source>
        <translation>第 %1 小節（%2:%3），%4/4 拍</translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the bar lines follow them: %1.</source>
        <translation>
            <numerusform>有 %n 個小節改用其他長度，因為強拍移到了該處小節中的另一拍，而小節線會跟隨它們：%1。</numerusform>
        </translation>
    </message>
    <message>
        <source>The file holds no audio that could be read.</source>
        <translation>檔案中沒有可讀取的音訊。</translation>
    </message>
    <message>
        <source>%1:%2 min</source>
        <translation>%1:%2 分鐘</translation>
    </message>
    <message>
        <source>Preparing %1 of audio...</source>
        <translation>正在準備 %1 的音訊…</translation>
    </message>
    <message>
        <source>Preparing %1 of audio... %2 %</source>
        <translation>正在準備 %1 的音訊… %2 %</translation>
    </message>
    <message>
        <source>No beat tracker is installed (download it with &quot;Models...&quot;) - written at %1 BPM in the recording&apos;s own time.</source>
        <translation>未安裝節拍追蹤器（請用「模型…」下載）— 按錄音自身時序以 %1 BPM 寫入。</translation>
    </message>
    <message>
        <source>Finding the beat...</source>
        <translation>正在查詢節拍…</translation>
    </message>
    <message>
        <source>%1 Written at %2 BPM in the recording&apos;s own time.</source>
        <translation>%1 已按錄音自身時序以 %2 BPM 寫入。</translation>
    </message>
    <message>
        <source>No beat was found.</source>
        <translation>未找到節拍。</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>正在載入模型…</translation>
    </message>
    <message>
        <source>on the graphics card</source>
        <translation>在顯示卡上</translation>
    </message>
    <message>
        <source>on the processor</source>
        <translation>在處理器上</translation>
    </message>
    <message>
        <source>The model found no notes in this recording.</source>
        <translation>模型在此錄音中未找到任何音符。</translation>
    </message>
    <message>
        <source>The transcription failed: %1</source>
        <translation>轉錄失敗：%1</translation>
    </message>
    <message>
        <source>The transcription failed.</source>
        <translation>轉錄失敗。</translation>
    </message>
    <message numerus="yes">
        <source>The recording is longer than %n minute(s).</source>
        <translation>
            <numerusform>錄音超過 %n 分鐘。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Transcribing %1: %2 of %3 s, %n note(s)</source>
        <translation>
            <numerusform>正在轉錄 %1：%3 秒中的 %2，%n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)</source>
        <translation>
            <numerusform>讀取 %1/%2 — 正在轉錄 %3：%5 秒中的 %4，%n 個音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 and %n more</source>
        <comment>bars in a list: the listed ones, how many are not listed</comment>
        <translation>
            <numerusform>%1 以及另外 %n 個</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeTools</name>
    <message>
        <source>No recording was transcribed or compared in this session yet: choose the recording to compare with.</source>
        <translation>本次會話尚未轉錄或比較任何錄音：請選擇要比較的錄音。</translation>
    </message>
    <message>
        <source>The document was closed meanwhile.</source>
        <translation>文件在此期間已關閉。</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>已取消監聽錄音。</translation>
    </message>
</context>
<context>
    <name>TranscribeWidget</name>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with the MuScriptor model, on this PC. The result opens as a new tab, one track per instrument.</source>
        <translation>用本機的 MuScriptor 模型將錄音轉換為 MIDI。結果會作為新標籤頁開啟，每種樂器一條軌道。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC (it was built without ONNX Runtime): transcription is not available.</source>
        <translation>此版本的編輯器無法在本機執行模型（構建時未包含 ONNX Runtime）：無法使用轉錄功能。</translation>
    </message>
    <message>
        <source>An audio file - or drop one here</source>
        <translation>音訊檔案 — 或將檔案拖到此處</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>瀏覽…</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>錄音：</translation>
    </message>
    <message>
        <source>None installed yet - see &quot;Models...&quot;</source>
        <translation>尚未安裝 — 見「模型…」</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download MuScriptor and the beat tracker, or add the folder of an export of your own</source>
        <translation>在編輯器內執行的模型：下載 MuScriptor 和節拍追蹤器，或新增你自己的匯出資料夾</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>No transcription model is installed yet. &lt;a href=&quot;setup&quot;&gt;Set it up for me&lt;/a&gt; downloads what a transcription needs: &quot;MuScriptor medium&quot; (about 600 MB; or the lighter &quot;MuScriptor small&quot;) and, for tempo and bars, &quot;Beat This!&quot; (80 MB). &quot;Models...&quot; shows every model, or adds the folder of an export of your own.</source>
        <translation>尚未安裝轉錄模型。&lt;a href=&quot;setup&quot;&gt;幫我設定&lt;/a&gt; 會下載轉錄所需的內容：「MuScriptor medium」（約 600 MB；或更輕量的「MuScriptor small」），以及用於速度和小節的「Beat This!」（80 MB）。「模型…」可檢視所有模型，或新增自己的匯出資料夾。</translation>
    </message>
    <message>
        <source>Tempo and bars</source>
        <translation>速度與小節</translation>
    </message>
    <message>
        <source>Detect tempo, bars and time signature</source>
        <translation>檢測速度、小節和拍號</translation>
    </message>
    <message>
        <source>A beat tracker listens for the beats: the file gets the song&apos;s tempo (a tempo map when the band speeds up or slows down), a time signature, and bar lines on the downbeats. For that the music is delayed by a part of a bar, and the notes are moved onto the beats by the few milliseconds they lag. Where the downbeats move to another beat of the bar later in the song, one bar gets another length so that the bar lines stay on them - the summary names these bars.</source>
        <translation>節拍追蹤器會監聽節拍：檔案會獲得歌曲的速度（樂隊加速或減速時生成速度對映）、拍號，以及落在強拍上的小節線。為此音樂會延遲約一個小節的一部分，音符會按滯後的幾毫秒移到節拍上。若歌曲後段強拍移到小節中的另一拍，某個小節會改用其他長度，使小節線仍落在強拍上 — 摘要會列出這些小節。</translation>
    </message>
    <message>
        <source>Tempo changes: automatic</source>
        <translation>速度變化：自動</translation>
    </message>
    <message>
        <source>Follow the performance</source>
        <translation>跟隨演奏</translation>
    </message>
    <message>
        <source>One tempo for the song</source>
        <translation>整首歌曲使用單一速度</translation>
    </message>
    <message>
        <source>Automatic writes one tempo for a steady song and a tempo map for one that drifts.</source>
        <translation>自動：穩定歌曲寫入單一速度，速度漂移的歌曲則生成速度對映。</translation>
    </message>
    <message>
        <source>Time signature: detect</source>
        <translation>拍號：檢測</translation>
    </message>
    <message>
        <source>%1/4</source>
        <translation>%1/4</translation>
    </message>
    <message>
        <source>Detected from where the downbeats fall. When the bars come out with the wrong length, give the number of quarter beats in a bar here and transcribe again.</source>
        <translation>根據強拍位置檢測得出。若小節長度不正確，請在此指定每小節的四分音符數，然後重新轉錄。</translation>
    </message>
    <message>
        <source>Beat: as tracked</source>
        <translation>拍：按追蹤結果</translation>
    </message>
    <message>
        <source>Beat: half as fast</source>
        <translation>拍：減速一半</translation>
    </message>
    <message>
        <source>Beat: twice as fast</source>
        <translation>拍：加速一倍</translation>
    </message>
    <message>
        <source>A beat tracker can count a song at twice or at half the tempo it is felt in. &quot;Half as fast&quot; takes every other tracked beat as the beat, &quot;twice as fast&quot; puts a beat between every two. The notes stay where they are: the tempo, the beat lines and the bars change. Set it when the tempo in the summary is twice or half the song&apos;s, and transcribe again.</source>
        <translation>節拍追蹤器可能以歌曲實際感受速度的兩倍或一半來計數。「減速一半」把每隔一個追蹤拍當作一拍，「加速一倍」則在每兩拍之間插入一拍。音符位置不變：速度、拍線和小節會改變。若摘要中的速度是歌曲的兩倍或一半，請設定它並重新轉錄。</translation>
    </message>
    <message>
        <source>Bar lines: on the downbeats</source>
        <translation>小節線：位於強拍</translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) later</source>
        <translation>
            <numerusform>小節線：延後 %n 拍</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) earlier</source>
        <translation>
            <numerusform>小節線：提前 %n 拍</numerusform>
        </translation>
    </message>
    <message>
        <source>The bar lines go where the beat tracker hears the downbeats, through the whole song. When every bar starts on the wrong beat, move the bar lines by whole beats here and transcribe again.</source>
        <translation>小節線會按節拍追蹤器聽到的強拍位置放置，貫穿整首歌曲。若每個小節都從小節中錯誤的拍開始，請在此按整拍移動小節線並重新轉錄。</translation>
    </message>
    <message>
        <source>No beat tracker is installed: &quot;Models...&quot; downloads &quot;Beat This!&quot; (80 MB), or adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, beat_this.json).</source>
        <translation>尚未安裝節拍追蹤器：「模型…」可下載「Beat This!」（80 MB），或新增你自己的匯出資料夾（beat_frontend.onnx、beat_model.onnx、beat_this.json）。</translation>
    </message>
    <message>
        <source>The recording&apos;s own time at one tempo</source>
        <translation>錄音自身的時序，單一速度</translation>
    </message>
    <message>
        <source>Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the file. The tempo only decides where the bar lines fall.</source>
        <translation>不做任何移動：錄音中第 12.34 秒的音符在檔案中仍在第 12.34 秒。速度只決定小節線的位置。</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source> BPM</source>
        <translation> BPM</translation>
    </message>
    <message>
        <source>Snap to grid</source>
        <translation>吸附到網格</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>off</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Moves note starts and ends towards the subdivision of the beat they sit on (eighths, sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy for editing and notation, less of the performance&apos;s feel.</source>
        <translation>將音符的起止點移向它們所在的節拍細分（八分、十六分、三連音 — 按音符測量）：100% 完全對齊，50% 對齊一半。便於編輯和記譜，但會損失一些演奏感。</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>準確度</translation>
    </message>
    <message>
        <source>Readings</source>
        <translation>讀取次數</translation>
    </message>
    <message>
        <source>How often the model reads the recording. Every reading cuts the music into its 5 s pieces at other places, so the readings miss and make up different notes - and a note most of them have is far more often right. On the test songs two readings (the first finding the instruments) found clearly more of the notes and far more of the drum hits; three and four free readings gave fewer wrong notes. Each reading takes as long as one transcription.</source>
        <translation>模型讀取錄音的次數。每次讀取會把音樂在其 5 秒片段的其他位置切開，因此各次讀取會漏掉或補出不同的音符 — 而大多數讀取都有的音符往往更可靠。在測試歌曲上，兩次讀取（第一次識別樂器）明顯找到了更多音符和更多鼓點；三四次自由讀取則減少了錯誤音符。每次讀取的耗時相當於一次轉錄。</translation>
    </message>
    <message>
        <source>Keep: automatic</source>
        <translation>保留：自動</translation>
    </message>
    <message>
        <source>Keep what any reading heard</source>
        <translation>保留任一次讀取聽到的音符</translation>
    </message>
    <message>
        <source>Keep what two readings heard</source>
        <translation>保留兩次讀取聽到的音符</translation>
    </message>
    <message>
        <source>Keep what three readings heard</source>
        <translation>保留三次讀取聽到的音符</translation>
    </message>
    <message>
        <source>Keep what all four heard</source>
        <translation>保留四次讀取都聽到的音符</translation>
    </message>
    <message>
        <source>Automatic keeps a note that two of three or four readings have (with two readings: that either has) and every drum hit any reading heard - drums are rarely made up and often missed. Fewer readings asked for = more notes, more wrong ones among them; more = fewer notes, nearly all of them right.</source>
        <translation>自動：保留三次或四次讀取中有兩次聽到的音符（兩次讀取時：任一讀到即可），以及任一次讀取聽到的所有鼓點 — 鼓點很少被憑空補出，卻常被漏掉。要求讀取次數越少 = 音符越多，其中錯誤也越多；越多 = 音符越少，但幾乎都正確。</translation>
    </message>
    <message>
        <source>Unsure notes quieter</source>
        <translation>不確定的音符降低力度</translation>
    </message>
    <message>
        <source>A note that not every reading had gets a lower velocity: the unsure ones show in the velocity lane and can be picked out there.</source>
        <translation>並非每次讀取都有的音符會獲得更低的力度：不確定的音符會顯示在力度軌中，可在那裡挑出。</translation>
    </message>
    <message>
        <source>First find the instruments</source>
        <translation>先識別樂器</translation>
    </message>
    <message>
        <source>With two readings or more and &quot;Let the model decide&quot;: the first reading finds out which instruments play (those with at least 2 % of the notes), the others are limited to them. Without it the model spreads notes over instruments that are not there. On the test songs this was the strongest single lever - above all for the drums. Naming the instruments under &quot;Only these&quot; is more accurate still: an instrument the first reading missed cannot come back.</source>
        <translation>兩次或更多讀取且選擇「讓模型決定」時：第一次讀取會識別出演奏了哪些樂器（佔音符至少 2% 的），其餘讀取則限制在這些樂器內。否則模型會把音符分配到並不存在的樂器上。在測試歌曲上，這是最有效的單項設定 — 尤其是對鼓。在「僅限這些」下指定樂器會更準確：第一次讀取漏掉的樂器將無法再出現。</translation>
    </message>
    <message>
        <source>Instruments</source>
        <translation>樂器</translation>
    </message>
    <message>
        <source>Let the model decide</source>
        <translation>讓模型決定</translation>
    </message>
    <message>
        <source>Only these:</source>
        <translation>僅限這些：</translation>
    </message>
    <message>
        <source>A hard limit: no other instrument can come out. Naming the instruments that really play helps a lot when the model hears everything as piano.</source>
        <translation>硬性限制：不會出現其他樂器。當模型把所有聲音都聽成鋼琴時，指定實際演奏的樂器幫助很大。</translation>
    </message>
    <message>
        <source>Use Found Instruments</source>
        <translation>使用已識別的樂器</translation>
    </message>
    <message>
        <source>After a run in which the model chose the instruments: checks the ones it found under &quot;Only these&quot;. Add what it missed - it often hears wind and string melodies as organ - and transcribe again: a list that names what plays gives the most accurate result.</source>
        <translation>在一次由模型選擇樂器的執行之後：勾選它在「僅限這些」下識別出的樂器。補上它漏掉的 — 它常把管樂和絃樂旋律聽成管風琴 — 然後重新轉錄：列出實際演奏樂器的清單能帶來最準確的結果。</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>轉錄</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Open Again</source>
        <translation>再次開啟</translation>
    </message>
    <message>
        <source>Opens the last transcription as a new tab once more</source>
        <translation>再次把上次轉錄作為新標籤頁開啟</translation>
    </message>
    <message>
        <source>Select Unsure</source>
        <translation>選擇不確定的音符</translation>
    </message>
    <message>
        <source>Selects the notes of the transcription that not every reading heard (the quieter ones) - to listen to them, check them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;. Needs several readings and &quot;Unsure notes quieter&quot;.</source>
        <translation>選中轉錄中並非每次讀取都有的音符（力度較低的那些）— 以便試聽、在力度軌中檢視，或向 MidiPilot 詢問「選中的音符」。需要多次讀取並啟用「不確定的音符降低力度」。</translation>
    </message>
    <message>
        <source>Check...</source>
        <translation>檢查…</translation>
    </message>
    <message>
        <source>Checks the transcription (or, when its tab is closed, the document in front) against the recording: the notes no reading has and the notes several readings heard that are missing - and removes or adds them on request, one undo step. Needs no AI provider.</source>
        <translation>將轉錄結果（若其標籤頁已關閉，則用當前文件）與錄音比對：找出沒有任何讀取得到的音符，以及多次讀取聽到但缺失的音符 — 並按請求刪除或補上它們，一步復原。無需 AI 服務商。</translation>
    </message>
    <message>
        <source>MuScriptor&apos;s weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and Kyutai). Transcribe only recordings you have the rights to. The model hears no dynamics: the velocities say nothing about how loud a note was played.</source>
        <translation>MuScriptor 的權重可免費用於非商業用途（CC BY-NC 4.0，Mirelo 與 Kyutai）。請僅轉錄你擁有權利的錄音。模型聽不到力度變化：力度值並不表示音符實際演奏得多響。</translation>
    </message>
    <message>
        <source>Checked under &quot;Only these&quot;: %1. Add the instruments that play but are missing - the model often hears wind and string melodies as organ - and transcribe again.</source>
        <translation>已在「僅限這些」下勾選：%1。請補上演奏了但缺失的樂器 — 模型常把管樂和絃樂旋律聽成管風琴 — 然後重新轉錄。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的編輯器無法在本機執行模型。</translation>
    </message>
    <message>
        <source>Used only when no beat can be found.</source>
        <translation>僅在找不到節拍時使用。</translation>
    </message>
    <message>
        <source>The tempo the notes are written at: with the song&apos;s real tempo they sit near the grid.</source>
        <translation>音符寫入時採用的速度：使用歌曲的真實速度時，音符會靠近網格。</translation>
    </message>
    <message>
        <source>Check at least one instrument, or let the model decide</source>
        <translation>請至少勾選一種樂器，或讓模型決定</translation>
    </message>
    <message>
        <source>Choose a Recording</source>
        <translation>選擇錄音</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>graphics card</source>
        <translation>顯示卡</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>處理器</translation>
    </message>
    <message>
        <source>no clear time signature (give one under &quot;Time signature&quot; if the bars matter)</source>
        <translation>沒有明確的拍號（若小節很重要，請在「拍號」下指定）</translation>
    </message>
    <message>
        <source>%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)</source>
        <translation>%1/4（可能：%2% 的小節吻合 — 若不對請手動設定）</translation>
    </message>
    <message>
        <source>%1 BPM, %2.</source>
        <translation>%1 BPM，%2。</translation>
    </message>
    <message>
        <source>Every other tracked beat is counted as a beat (half as fast).</source>
        <translation>每隔一個追蹤拍計為一拍（減速一半）。</translation>
    </message>
    <message>
        <source>A beat is counted between every two tracked beats (twice as fast).</source>
        <translation>每兩個追蹤拍之間計一拍（加速一倍）。</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so bar lines fall on the downbeats.</source>
        <translation>音樂比錄音中晚 %1 秒開始，使小節線落在強拍上。</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so beat lines fall on the beats.</source>
        <translation>音樂比錄音中晚 %1 秒開始，使拍線落在節拍上。</translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) later than the tracked downbeats.</source>
        <translation>
            <numerusform>小節線比追蹤到的強拍延後 %n 拍。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) earlier than the tracked downbeats.</source>
        <translation>
            <numerusform>小節線比追蹤到的強拍提前 %n 拍。</numerusform>
        </translation>
    </message>
    <message>
        <source>Snapped %1 % of the way to 1/%2 of a beat.</source>
        <translation>已向 1/%2 拍的位置吸附 %1%。</translation>
    </message>
    <message>
        <source>Not snapped: the notes sit on no clear subdivision.</source>
        <translation>未吸附：音符不在任何明確的細分位置上。</translation>
    </message>
    <message numerus="yes">
        <source>Snapping put %n note(s) onto the next one of the same key: they are one note in the file.</source>
        <translation>
            <numerusform>吸附使 %n 個音符落到同鍵位的下一個音符上：它們在檔案中是一個音符。</numerusform>
        </translation>
    </message>
    <message>
        <source>The bars are %1/4, as asked.</source>
        <translation>小節為 %1/4，符合要求。</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>音色 %1</translation>
    </message>
    <message>
        <source>More instruments than MIDI channels: %1 share the track &quot;%2&quot;, which plays them all with one sound.</source>
        <translation>樂器數量多於 MIDI 通道：%1 種樂器共用軌道「%2」，該軌道用一種音色演奏它們全部。</translation>
    </message>
    <message numerus="yes">
        <source>The first reading found %1; the other %n reading(s) were limited to them.</source>
        <translation>
            <numerusform>第一次讀取識別出 %1；其餘 %n 次讀取被限制在這些樂器內。</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;Use Found Instruments&quot; checks them under &quot;Only these&quot; - add what is missing and transcribe again for a more accurate result.</source>
        <translation>「使用已識別的樂器」會在「僅限這些」下勾選它們 — 請補上缺失的並重新轉錄，以獲得更準確的結果。</translation>
    </message>
    <message>
        <source>%1 in all %2</source>
        <translation>共 %2 箇中有 %1 個</translation>
    </message>
    <message>
        <source>%1 in %2</source>
        <translation>%2 箇中有 %1 個</translation>
    </message>
    <message numerus="yes">
        <source>The %n note(s) not every reading had are quieter - &quot;Select Unsure&quot; picks them out.</source>
        <translation>
            <numerusform>%n 個並非每次讀取都有的音符力度較低 —「選擇不確定的音符」可將其挑出。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) were too dense for the model to finish.</source>
        <translation>
            <numerusform>有 %n 個片段過於密集，模型無法完成。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) gave the model no usable numbers and have no notes - the audio file may be damaged there.</source>
        <translation>
            <numerusform>有 %n 個片段沒有給模型可用資料，因而沒有音符 — 音訊檔案在該處可能已損壞。</numerusform>
        </translation>
    </message>
    <message>
        <source>Everything came out as piano. If other instruments play, check them under &quot;Only these&quot; and transcribe again.</source>
        <translation>所有內容都被識別成了鋼琴。若有其他樂器演奏，請在「僅限這些」下勾選它們並重新轉錄。</translation>
    </message>
    <message>
        <source>The transcription is kept: &quot;Open Again&quot; opens it after the session.</source>
        <translation>轉錄已保留：「再次開啟」會在會話結束後開啟它。</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab was closed - &quot;Open Again&quot; opens it once more.</source>
        <translation>轉錄的標籤頁已關閉 —「再次開啟」會再次開啟它。</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab could not be brought to the front.</source>
        <translation>無法將轉錄的標籤頁置於前臺。</translation>
    </message>
    <message numerus="yes">
        <source>The %n unsure note(s) are on hidden channels or tracks - show them to select them.</source>
        <translation>
            <numerusform>%n 個不確定的音符位於隱藏的通道或軌道中 — 請顯示它們以便選中。</numerusform>
        </translation>
    </message>
    <message>
        <source>No note of the transcription is below full velocity (%1) any more.</source>
        <translation>轉錄中已沒有力度低於滿值（%1）的音符。</translation>
    </message>
    <message>
        <source>Select unsure notes</source>
        <translation>選擇不確定的音符</translation>
    </message>
    <message numerus="yes">
        <source>%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;.</source>
        <translation>
            <numerusform>已選中 %n 個不確定的音符（力度低於 %1）— 可播放它們、在力度軌中檢視，或向 MidiPilot 詢問「選中的音符」。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n more on hidden channels or tracks were left out.</source>
        <translation>
            <numerusform>另有 %n 個位於隱藏通道或軌道中的音符被略過。</numerusform>
        </translation>
    </message>
    <message>
        <source>Set up Transcribe</source>
        <translation>設定轉錄功能</translation>
    </message>
    <message>
        <source>&lt;b&gt;Transcribe turns a recording into MIDI - with a model that runs on this PC.&lt;/b&gt;</source>
        <translation>&lt;b&gt;轉錄可使用本機執行的模型，將錄音轉換為 MIDI。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Take the smaller model instead (MuScriptor small) - for an older PC</source>
        <translation>改用更小的模型（MuScriptor small）— 適合較舊的電腦</translation>
    </message>
    <message>
        <source>A third of the size and clearly faster, a little less accurate. The larger one can be added later with &quot;Models...&quot;.</source>
        <translation>體積只有三分之一，速度明顯更快，準確度略低。之後可用「模型…」新增較大的那個。</translation>
    </message>
    <message>
        <source>The editor can set it up for you now:&lt;ul&gt;%1&lt;/ul&gt;About %2 MB, downloaded once from Hugging Face. After that, transcribing needs no connection and no recording leaves this PC. Other models can be added or removed at any time with &quot;Models...&quot;.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;More information&lt;/a&gt;</source>
        <translation>編輯器現在可以為你設定：&lt;ul&gt;%1&lt;/ul&gt;約 %2 MB，從 Hugging Face 一次性下載。之後轉錄無需聯網，錄音也不會離開本機。隨時可用「模型…」新增或移除其他模型。&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;更多資訊&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下載</translation>
    </message>
    <message>
        <source>Not now</source>
        <translation>暫不</translation>
    </message>
    <message>
        <source>Setting up Transcribe</source>
        <translation>正在設定轉錄功能</translation>
    </message>
    <message>
        <source>Transcribe is ready: choose a recording - or drop one here - and press Transcribe.</source>
        <translation>轉錄已就緒：選擇一段錄音 — 或拖到此處 — 然後點選「轉錄」。</translation>
    </message>
    <message>
        <source>Runs on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>執行於 %1。&lt;a href=&quot;settings&quot;&gt;設定…&lt;/a&gt;</translation>
    </message>
    <message>
        <source>%1 is not a recording - Transcribe takes audio files (%2).</source>
        <translation>%1 不是錄音 — 轉錄僅支援音訊檔案（%2）。</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>無法讀取此錄音</translation>
    </message>
    <message>
        <source>Not a recording</source>
        <translation>不是錄音</translation>
    </message>
    <message>
        <source>A transcription is running - this recording is set for the next one.</source>
        <translation>正在轉錄 — 此錄音已設為下一次轉錄的物件。</translation>
    </message>
    <message>
        <source>Release to set it as the recording, then click Transcribe.</source>
        <translation>鬆開以將其設為錄音，然後點選「轉錄」。</translation>
    </message>
    <message>
        <source>Drop the recording here</source>
        <translation>將錄音拖到此處</translation>
    </message>
    <message numerus="yes">
        <source>Listened to %1 (%n reading(s)) for a comparison.</source>
        <translation>
            <numerusform>已監聽 %1（%n 個識別結果）以進行比較。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on %1 in %2 s (%3 s of audio, %4): %5</source>
        <translation>
            <numerusform>%n 個音符，位於 %1，用時 %2 秒（音訊 %3 秒，%4）：%5</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n note(s) on %1 in %2 s</comment>
        <translation>
            <numerusform>%n 條軌道</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 BPM on average, %2; the tempo follows the performance (%n change(s)).</source>
        <translation>
            <numerusform>平均 %1 BPM，%2；速度跟隨演奏變化（%n 次變化）。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard: %2.</source>
        <translation>
            <numerusform>已合併 %n 個識別結果，保留至少 %1 個識別結果聽到的內容：%2。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.</source>
        <translation>
            <numerusform>已合併 %n 個識別結果，保留至少 %1 個識別結果聽到的內容（鼓擊：%2）：%3。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - up to %n minute(s)</source>
        <translation>
            <numerusform>%1 — 最長 %n 分鐘</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TransposeDialog</name>
    <message>
        <source>Transpose Selection</source>
        <translation>移調所選</translation>
    </message>
    <message>
        <source>Number of semitones: </source>
        <translation>半音數： </translation>
    </message>
    <message>
        <source>up</source>
        <translation>向上</translation>
    </message>
    <message>
        <source>down</source>
        <translation>向下</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>確定</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>移調所選</translation>
    </message>
</context>
<context>
    <name>TweakTarget</name>
    <message>
        <source>Tweak</source>
        <comment>undo step: a value changed by the tweak keys</comment>
        <translation>調整</translation>
    </message>
</context>
<context>
    <name>UiTextJoin</name>
    <message>
        <source>%1, %2</source>
        <comment>a list: the parts so far, the next part</comment>
        <translation>%1，%2</translation>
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
        <translation>有可用更新</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Update Available&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;有可用更新&lt;/h2&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;Version %1&lt;/b&gt; is available &amp;nbsp; (current: %2)</source>
        <translation>&lt;b&gt;版本 %1&lt;/b&gt; 已釋出 &amp;nbsp;（當前：%2）</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading changelog...&lt;/i&gt;</source>
        <translation>&lt;i&gt;正在載入更新日誌…&lt;/i&gt;</translation>
    </message>
    <message>
        <source>The app will save your work and restart automatically.</source>
        <translation>程式將儲存你的工作並自動重啟。</translation>
    </message>
    <message>
        <source>Update Now</source>
        <translation>立即更新</translation>
    </message>
    <message>
        <source>After Exit</source>
        <translation>退出後</translation>
    </message>
    <message>
        <source>Download Manual</source>
        <translation>手動下載</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>跳過</translation>
    </message>
    <message>
        <source>&lt;i&gt;No changelog details available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;此版本沒有可用的更新日誌詳情。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation>&lt;a href='%1'&gt;完整更新日誌&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href='%2'&gt;網站&lt;/a&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load changelog. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation>&lt;i&gt;無法載入更新日誌。詳情請檢視&lt;a href='%1'&gt;網站&lt;/a&gt;。&lt;/i&gt;</translation>
    </message>
</context>
<context>
    <name>UsageGraph</name>
    <message>
        <source>not available</source>
        <translation>不可用</translation>
    </message>
</context>
<context>
    <name>VariantPickDialog</name>
    <message>
        <source>Pick a Variant</source>
        <translation>選擇變體</translation>
    </message>
    <message>
        <source>Variant</source>
        <translation>變體</translation>
    </message>
    <message>
        <source>Score</source>
        <extracomment>column header: the rating the editor gave a variant (a number, not sheet music)</extracomment>
        <translation>評分</translation>
    </message>
    <message>
        <source>Notes</source>
        <translation>音符</translation>
    </message>
    <message>
        <source>Pick</source>
        <extracomment>column header (a noun): who recommends the variant - the score, the language model or both</extracomment>
        <translation>選擇</translation>
    </message>
    <message>
        <source>What the score says</source>
        <translation>評分給出的評價</translation>
    </message>
    <message>
        <source>The variants in the score&apos;s order (the ones that fill the range first). The selected one is in the document for listening, exactly as it would be used. Double-click plays it.</source>
        <translation>按評分排序的變體（優先列出填滿範圍的）。選中的變體會放入文件供試聽，與實際使用完全一致。雙擊可播放。</translation>
    </message>
    <message>
        <source>Play Alone</source>
        <translation>單獨播放</translation>
    </message>
    <message>
        <source>Plays only the range with the selected variant. Space plays again (as the last Play) or stops.</source>
        <translation>僅播放該範圍及選中的變體。空格鍵會再次播放（與上次播放相同）或停止。</translation>
    </message>
    <message>
        <source>Play in Context</source>
        <translation>在上下文中播放</translation>
    </message>
    <message>
        <source>Plays bars of the piece before the range, the range, and - where the piece goes on - bars after it: to hear whether the transitions fit.</source>
        <translation>播放該範圍之前的幾個小節、範圍本身，以及後續部分存在時其後的幾個小節：以判斷銜接是否自然。</translation>
    </message>
    <message>
        <source>1 bar</source>
        <translation>1 小節</translation>
    </message>
    <message>
        <source>2 bars</source>
        <translation>2 小節</translation>
    </message>
    <message>
        <source>4 bars</source>
        <translation>4 小節</translation>
    </message>
    <message>
        <source>8 bars</source>
        <translation>8 小節</translation>
    </message>
    <message>
        <source>From the start</source>
        <translation>從開頭</translation>
    </message>
    <message>
        <source>How much of the piece around the range &quot;Play in Context&quot; plays</source>
        <translation>「在上下文中播放」會播放範圍前後多少內容</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Play a variant when it is selected (compare them with the arrow keys)</source>
        <translation>選中變體時自動播放（可用方向鍵比較）</translation>
    </message>
    <message>
        <source>Use This Variant</source>
        <translation>使用此變體</translation>
    </message>
    <message>
        <source>Generate Again</source>
        <translation>再次生成</translation>
    </message>
    <message>
        <source>New variants for the same range</source>
        <translation>為同一範圍生成新變體</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>關閉</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting; the panel that asked opens it again.</source>
        <translation>隱藏此視窗 — 變體繼續等待；發起請求的面板會再次開啟它。</translation>
    </message>
    <message>
        <source>No variant is in the document right now - one that is only there for listening is not saved with it. Select or play a variant to put it in again.</source>
        <translation>當前文件中沒有變體 — 僅供試聽的變體不會隨文件儲存。請選擇一個變體或播放它，以重新放入。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Waiting for the next variants...&lt;/b&gt;</source>
        <translation>&lt;b&gt;正在等待下一批變體…&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;No variants wait for a pick.&lt;/b&gt;</source>
        <translation>&lt;b&gt;沒有變體在等待挑選。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>The language model suggests v%1: %2</source>
        <translation>語言模型建議 v%1：%2</translation>
    </message>
    <message>
        <source>score</source>
        <translation>評分</translation>
    </message>
    <message>
        <source>language model</source>
        <translation>語言模型</translation>
    </message>
    <message>
        <source>Keeps the selected variant.</source>
        <translation>保留選中的變體。</translation>
    </message>
    <message>
        <source>none</source>
        <translation>無</translation>
    </message>
    <message>
        <source>Known once it was put into the document</source>
        <translation>放入文件後即可得知</translation>
    </message>
    <message>
        <source>Nothing of it fits the range</source>
        <translation>沒有任何內容適合該範圍</translation>
    </message>
    <message>
        <source>Notes it places in the range</source>
        <translation>它在範圍內放置的音符</translation>
    </message>
    <message>
        <source>v%1 has nothing that fits the range - pick another one.</source>
        <translation>v%1 沒有適合該範圍的內容 — 請另選一個。</translation>
    </message>
    <message>
        <source>v%1 plays in context - Space or Stop ends it.</source>
        <translation>v%1 正在上下文中播放 — 按空格或「停止」結束。</translation>
    </message>
    <message>
        <source>v%1 plays - Space or Stop ends it.</source>
        <translation>v%1 正在播放 — 按空格或「停止」結束。</translation>
    </message>
    <message>
        <source>New variants are being generated...</source>
        <translation>正在生成新變體…</translation>
    </message>
    <message numerus="yes">
        <source>v%1 is in the document for listening: %n note(s). &quot;Use This Variant&quot; keeps it.</source>
        <translation>
            <numerusform>v%1 已在文件中供試聽：%n 個音符。點選「使用此變體」即可保留它。</numerusform>
        </translation>
    </message>
    <message>
        <source>score + language model</source>
        <translation>評分 + 語言模型</translation>
    </message>
</context>
<context>
    <name>VariantPicker</name>
    <message>
        <source>Not available here.</source>
        <translation>此處不可用。</translation>
    </message>
</context>
<context>
    <name>VariantPreview</name>
    <message>
        <source>Nothing to play.</source>
        <translation>沒有可播放的內容。</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>歌曲的標籤頁已關閉。</translation>
    </message>
    <message>
        <source>No MIDI output - choose one in the Settings (MIDI I/O).</source>
        <translation>沒有 MIDI 輸出 — 請在設定（MIDI 輸入/輸出）中選擇。</translation>
    </message>
    <message>
        <source>The song&apos;s tab could not be brought to the front.</source>
        <translation>無法將歌曲的標籤頁置於前臺。</translation>
    </message>
    <message>
        <source>The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen to the variants.</source>
        <translation>SID 模擬已啟用（C64 按鈕）：播放會播放原曲。請關閉它以試聽變體。</translation>
    </message>
    <message>
        <source>The comparison&apos;s sync lock plays the left document: unlock it, or show the song on the left.</source>
        <translation>比對的同步鎖定會播放左側文件：請解除鎖定，或將歌曲顯示在左側。</translation>
    </message>
    <message>
        <source>Playback did not start - is a MIDI output chosen (Settings &gt; MIDI I/O)?</source>
        <translation>播放未開始 — 是否已選擇 MIDI 輸出（設定 &gt; MIDI 輸入/輸出）？</translation>
    </message>
    <message>
        <source>The variant could not be read.</source>
        <translation>無法讀取該變體。</translation>
    </message>
</context>
<context>
    <name>WanConnectionTest</name>
    <message>
        <source>Test exceeded the overall %1 s budget.</source>
        <translation>測試超出總時長上限 %1 秒。</translation>
    </message>
    <message>
        <source>Probing rendezvous /health…</source>
        <translation>正在探測 rendezvous /health…</translation>
    </message>
    <message>
        <source>Rendezvous /health failed: %1</source>
        <translation>Rendezvous /health 失敗：%1</translation>
    </message>
    <message>
        <source>Posting session to rendezvous…</source>
        <translation>正在向 rendezvous 提交會話…</translation>
    </message>
    <message>
        <source>Code %1 received — peer verifying…</source>
        <translation>已收到程式碼 %1 — 協作者正在驗證…</translation>
    </message>
    <message>
        <source>Generating answer for joiner…</source>
        <translation>正在為加入方生成應答…</translation>
    </message>
    <message>
        <source>ICE + DTLS handshake in progress…</source>
        <translation>正在建立 ICE + DTLS 握手…</translation>
    </message>
    <message>
        <source>Peer generating offer…</source>
        <translation>協作者正在生成 offer…</translation>
    </message>
    <message>
        <source>Connection up — measuring latency…</source>
        <translation>連線已建立 — 正在測量延遲…</translation>
    </message>
    <message>
        <source>Starting host transport…</source>
        <translation>正在啟動主持端傳輸…</translation>
    </message>
    <message>
        <source>Test cancelled.</source>
        <translation>測試已取消。</translation>
    </message>
    <message>
        <source>timeout</source>
        <translation>超時</translation>
    </message>
    <message>
        <source>rendezvous (health)</source>
        <translation>集合（健康檢查）</translation>
    </message>
    <message>
        <source>rendezvous (host %1)</source>
        <translation>集合（主機 %1）</translation>
    </message>
    <message>
        <source>rendezvous (peer %1)</source>
        <translation>集合（對端 %1）</translation>
    </message>
    <message>
        <source>transport (host)</source>
        <translation>傳輸（主機）</translation>
    </message>
    <message>
        <source>transport (peer)</source>
        <translation>傳輸（對端）</translation>
    </message>
    <message>
        <source>aborted</source>
        <translation>已中止</translation>
    </message>
</context>
<context>
    <name>WebRtcJoinDialog</name>
    <message>
        <source>Join WAN Live Session</source>
        <translation>加入網際網路實時會話</translation>
    </message>
    <message>
        <source>Enter the 4-character code your peer shared with you. The connection runs directly between your machines once the rendezvous matches you up — your edits don&apos;t pass through any server.</source>
        <translation>輸入協作者分享給你的 4 位程式碼。一旦 rendezvous 完成匹配，連線將直接在你的機器之間建立 — 你的編輯不會經過任何伺服器。</translation>
    </message>
    <message>
        <source>Session code:</source>
        <translation>會話程式碼：</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>連線</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>程式碼必須恰好為 4 個字元。</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>正在查詢程式碼 %1…</translation>
    </message>
    <message>
        <source>remote peer</source>
        <translation>遠端協作者</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ 已連線到 %1。</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message numerus="yes">
        <source>⚠ Could not connect within %n second(s). Double-check the code, or have your peer click Start again to mint a fresh one.</source>
        <translation>
            <numerusform>⚠ 在 %n 秒內無法連線。請核對程式碼，或讓你的對端再次點選“開始”生成新的程式碼。</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>WebRtcStartDialog</name>
    <message>
        <source>WAN Live Session</source>
        <translation>網際網路實時會話</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a WAN Live Session.&lt;/b&gt;&lt;br&gt;Send the code to one peer over chat or voice. They paste it into &lt;i&gt;Join WAN Live Session…&lt;/i&gt; and you&apos;re connected — edits flow directly between your machines, no server in the middle.</source>
        <translation>&lt;b&gt;你正在主持一個網際網路實時會話。&lt;/b&gt;&lt;br&gt;透過聊天或語音把程式碼發給一位協作者。對方將其貼上到 &lt;i&gt;加入網際網路實時會話…&lt;/i&gt; 即可連線 — 編輯會直接在你的機器之間傳輸，中間沒有伺服器。</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>複製程式碼</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>僅將 4 位程式碼複製到剪貼簿。</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>複製邀請</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>複製一段友好的邀請文字，可貼上到 Discord / 聊天 / 郵件中。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peer&lt;/b&gt;</source>
        <translation>&lt;b&gt;已連線的協作者&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>結束會話</translation>
    </message>
    <message>
        <source>Contacting rendezvous…</source>
        <translation>正在聯絡 rendezvous…</translation>
    </message>
    <message>
        <source>Share this code with your peer — waiting for them to join…</source>
        <translation>將程式碼分享給協作者 — 等待對方加入…</translation>
    </message>
    <message>
        <source>(waiting for peer…)</source>
        <translation>（等待協作者…）</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ 程式碼 %1 已複製到剪貼簿。</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI live session.

In MidiEditor: Collab → Join WAN Live Session…
Code: %1

(Code expires in 5 minutes.)</source>
        <translation>加入我的 MidiEditor AI 實時會話。

在 MidiEditor 中：協作 → 加入網際網路實時會話…
程式碼：%1

（程式碼 5 分鐘後過期。）</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ 邀請已複製 — 可貼上到 Discord、聊天或郵件中。</translation>
    </message>
</context>
<context>
    <name>WebhookClient</name>
    <message>
        <source>Webhook URL is not a valid http(s) URL.</source>
        <translation>Webhook 地址不是有效的 http(s) URL。</translation>
    </message>
    <message>
        <source>Posted to Discord webhook (HTTP %1).</source>
        <translation>已釋出到 Discord webhook（HTTP %1）。</translation>
    </message>
    <message>
        <source>Discord webhook returned HTTP %1.</source>
        <translation>Discord webhook 返回 HTTP %1。</translation>
    </message>
    <message>
        <source>Webhook error: %1 returned HTTP %2.</source>
        <translation>Webhook 錯誤：%1 返回 HTTP %2。</translation>
    </message>
    <message>
        <source>Webhook error: could not reach %1 (network error %2).</source>
        <translation>Webhook 錯誤：無法訪問 %1（網路錯誤 %2）。</translation>
    </message>
</context>
<context>
    <name>WelcomeBackDialog</name>
    <message>
        <source>Welcome back</source>
        <translation>歡迎回來</translation>
    </message>
    <message>
        <source>&lt;b&gt;Welcome back to the session hosted by %1.&lt;/b&gt;</source>
        <translation>&lt;b&gt;歡迎回到由 %1 主持的會話。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No host-side changes to apply.</source>
        <translation>沒有需要應用的主持人端更改。</translation>
    </message>
    <message>
        <source>OK, got it</source>
        <translation>好的，知道了</translation>
    </message>
    <message numerus="yes">
        <source>Applied &lt;b&gt;%n change(s)&lt;/b&gt; from the host into your file.</source>
        <translation>
            <numerusform>已將主機的 &lt;b&gt;%n 項更改&lt;/b&gt;應用到你的檔案。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;span style=&apos;color:#c66;&apos;&gt;The host turned down %n of your commit(s).&lt;/span&gt; Your pre-merge state has been saved to the same folder so you can recover any rejected work manually:</source>
        <translation>
            <numerusform>&lt;span style='color:#c66;'&gt;主機拒絕了你的 %n 個提交。&lt;/span&gt; 合併前的狀態已儲存到同一資料夾，以便你手動恢復任何被拒絕的工作：</numerusform>
        </translation>
    </message>
</context>
</TS>
