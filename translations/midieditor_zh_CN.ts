<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN" sourcelanguage="en">
<context>
    <name>AboutDialog</name>
    <message>
        <source>About</source>
        <translation>关于</translation>
    </message>
    <message>
        <source>Version: %1 (%2-Bit)</source>
        <extracomment>%1 = version number, %2 = 32 or 64</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>MIT License - runs the models on this PC, downloaded on demand with its LICENSE.txt and ThirdPartyNotices.txt</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Models</source>
        <comment>About dialog: heading</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The models for MidiCreator, Song Plan and Transcribe are downloaded on demand and are licensed by their authors. The Native models window (Models...) shows each model&apos;s license; its Hugging Face page button opens the model&apos;s page.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>AI-powered fork by %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the models converted for the editor and its ONNX Runtime</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Based on MidiEditor by %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Original MidiEditor by</source>
        <comment>About dialog heading: the author&apos;s name follows</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Website: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fork Heritage</source>
        <comment>About dialog heading: the projects this one comes from</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Contributors</source>
        <comment>About dialog: heading</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Credits</source>
        <comment>About dialog: heading</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>3D icons by %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Flat icons designed by %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Metronome sound by %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Third party Libraries</source>
        <comment>About dialog: heading</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>AdditionalMidiSettingsWidget</name>
    <message>
        <source>Additional Midi Settings</source>
        <translation>附加 MIDI 设置</translation>
    </message>
    <message>
        <source>Default ticks per quarter note:</source>
        <translation>每四分音符默认 tick 数：</translation>
    </message>
    <message>
        <source>Note: There aren&apos;t many reasons to change this. MIDI files have a resolution for how many ticks can fit in a quarter note. Higher values = more detail. Lower values may be required for compatibility. Only affects new files.</source>
        <translation>注意：没有太多理由修改此项。MIDI 文件有一个分辨率，表示一个四分音符能容纳多少 tick。数值越高 = 细节越多。为兼容性可能需要较低的数值。仅影响新文件。</translation>
    </message>
    <message>
        <source>Manually stop notes</source>
        <translation>手动停止音符</translation>
    </message>
    <message>
        <source>Note: the above option should not be enabled in general. It is only required if the stop button does not stop playback as expected (e.g. when some notes are not stopped correctly).</source>
        <translation>注意：通常不应启用上述选项。仅当停止按钮无法按预期停止播放（例如某些音符未被正确停止）时才需要。</translation>
    </message>
    <message>
        <source>Smooth playback scrolling</source>
        <translation>平滑播放滚动</translation>
    </message>
    <message>
        <source>Modern grid snap (snap to the nearest grid line)</source>
        <translation>现代网格吸附（吸附到最近的网格线）</translation>
    </message>
    <message>
        <source>With Magnet on: Modern snaps notes hard to the nearest grid line (like a DAW) — including when drawing new notes. Turn off for Legacy behaviour (magnetic pull only near a grid line).</source>
        <translation>启用磁吸时：现代模式会将音符硬吸附到最近的网格线（类似 DAW）— 包括绘制新音符时。关闭则使用传统行为（仅在网格线附近产生磁吸）。</translation>
    </message>
    <message>
        <source>Metronome loudness:</source>
        <translation>节拍器音量：</translation>
    </message>
    <message>
        <source>Start command:</source>
        <translation>启动命令：</translation>
    </message>
    <message>
        <source>The start command can be used to start additional software components (e.g. Midi synthesizers) each time, MidiEditor is started. You can see the output of the started software / script in the field below.</source>
        <translation>启动命令可用于在每次启动 MidiEditor 时启动其他软件组件（例如 MIDI 合成器）。可在下方字段中查看所启动软件/脚本的输出。</translation>
    </message>
</context>
<context>
    <name>AgentRunner</name>
    <message>
        <source>Model does not support tool calling — pick a different model in Settings → AI, or switch to Simple mode for this request. (Provider response: %1)</source>
        <translation>模型不支持工具调用 — 请在 设置 → AI 中选择其他模型，或为此请求切换到简单模式。（服务商响应：%1）</translation>
    </message>
    <message>
        <source>Agent stopped because the model repeated the same write tool call without making progress. Try again with a shorter request or a different model.</source>
        <translation>代理已停止，因为模型重复发起相同的写入工具调用而没有进展。请尝试更短的请求或其他模型。</translation>
    </message>
    <message>
        <source>Agent stopped: setup steps were applied but the model did not produce musical notes after repeated attempts. Try a different model (Claude, Gemini, GPT-5.4) or refine the prompt.</source>
        <translation>代理已停止：设置步骤已应用，但模型在多次尝试后仍未产生音符。请尝试其他模型（Claude、Gemini、GPT-5.4）或优化提示词。</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Agent is already running.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agent cancelled by user.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step of the Agent Steps pane, %2 = the title of the tab the step works in</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (dry run)</source>
        <extracomment>a step label of a tool call that only reports what it would change</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>New track</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>New track — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write — bars %1-%2 (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write: %1 — bars %2-%3 (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write — from bar %1 (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write: %1 — from bar %2 (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Write: %1 (pick a variant in the window)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Create track</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Create track — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Insert events — Track %1 (%n event(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Replace events — Track %1 (%n event(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Delete events — Track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Delete selected events — %n by index</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Rename track — Track %1 → %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set channel — Track %1 → Ch %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove track — Track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read selection</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set tempo — %1 µs/quarter</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set tempo — %1 BPM</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set tempo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read timing map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set time signature — %1/%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Set time signature</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Move events — Track %1 → Track %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Search manual</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Search manual — &quot;%1&quot;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read manual — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read MidiCreator guide — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transpose %1 st + fold to C3-C6</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transpose %1 st</source>
        <extracomment>%1 = semitones with sign (+3, -2); st = semitones</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Split chords — Track %1 → voice tracks</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Copy notes — Track %1 → Track %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convert tempo — %1 → %2 BPM</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convert tempo — to %1 BPM</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convert tempo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thin tempo map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Query events — Track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Get track info</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Get editor state</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>List open documents</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Read document overview — #%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Import %n track(s) — from document #%1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Import tracks — from document #%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save document</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save as new file</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save as — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>New document</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open document</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open document — %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close document — #%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⇄ SWITCH DOCUMENT → #%1</source>
        <extracomment>written in capitals on purpose - it stands out among the other steps</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Validate FFXIV constraints</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Delete colliding notes (FFXIV)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Setup channel pattern &amp; guitar switches</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convert GM drums — Track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clone document</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Agent stopped at step limit (%n step(s)).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiClient</name>
    <message>
        <source>No API key configured. Please set your API key in Settings.</source>
        <translation>未配置 API 密钥。请在设置中设置你的 API 密钥。</translation>
    </message>
    <message>
        <source>A request is already in progress.</source>
        <translation>已有请求正在进行中。</translation>
    </message>
    <message>
        <source>No API key configured.</source>
        <translation>未配置 API 密钥。</translation>
    </message>
    <message>
        <source>Connection test timed out. The server did not answer in time - with a local model this can simply mean it is still loading.</source>
        <translation>连接测试超时。服务器未及时响应 — 对于本地模型，这可能只是它仍在加载。</translation>
    </message>
    <message>
        <source>Request timed out. The prompt may be too complex for this model, or the provider is slow. Try a simpler prompt or a different model.</source>
        <translation>请求超时。提示词对该模型可能过于复杂，或服务商响应缓慢。请尝试更简单的提示词或其他模型。</translation>
    </message>
    <message>
        <source>Invalid API key. Please check your key in Settings.</source>
        <translation>API 密钥无效。请在设置中检查你的密钥。</translation>
    </message>
    <message>
        <source>You exceeded your current quota, please check your plan and billing details.</source>
        <translation>已超出当前配额，请检查你的套餐和账单信息。</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Please wait a moment and try again - if it keeps happening, check your provider quota or switch model.</source>
        <translation>已达到 %1 的速率限制。请稍候再试 — 若持续出现，请检查服务商配额或切换模型。</translation>
    </message>
    <message>
        <source>The model produced a tool call that %1 could not parse - usually because one call tried to write too much and ran out of context. Ask for a smaller step (one track, a few bars at a time), or give the model a larger context window. Server said: %2</source>
        <translation>模型产生的工具调用无法被 %1 解析 — 通常是因为某次调用试图写入过多内容而导致上下文耗尽。请要求更小的步骤（一次一条轨道、每次几小节），或为模型提供更大的上下文窗口。服务器返回：%2</translation>
    </message>
    <message>
        <source>%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.</source>
        <translation>%1 正忙或暂时不可用（HTTP %2）。请稍后重试。</translation>
    </message>
    <message>
        <source>Can&apos;t reach the Ollama server at %1. Is Ollama installed and running? Start it (run &quot;ollama serve&quot; or launch the Ollama app), then try again. See the manual for local-AI setup.</source>
        <translation>无法连接到 %1 上的 Ollama 服务器。Ollama 是否已安装并运行？请启动它（运行 &quot;ollama serve&quot; 或打开 Ollama 应用），然后重试。本地 AI 配置见使用手册。</translation>
    </message>
    <message>
        <source>Unable to connect to the API. Please check your internet connection.</source>
        <translation>无法连接到 API。请检查网络连接。</translation>
    </message>
    <message>
        <source>Network hiccup talking to %1. Please try again.</source>
        <translation>与 %1 通信时网络出现波动。请重试。</translation>
    </message>
    <message>
        <source>API error (HTTP %1): %2</source>
        <translation>API 错误（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Rate limited - retrying in %1 s (%2/%3)...</source>
        <translation>触发速率限制 — 将在 %1 秒后重试（%2/%3）…</translation>
    </message>
    <message>
        <source>Service busy - retrying in %1 s (%2/%3)...</source>
        <translation>服务繁忙 — 将在 %1 秒后重试（%2/%3）…</translation>
    </message>
    <message>
        <source>Rate limit reached for %1. Try again in about %2 s - this is your provider account&apos;s limit, not a bug. Check your quota or switch model if it persists.</source>
        <translation>已达到 %1 的速率限制。请在约 %2 秒后重试 — 这是你服务商账户的限制，不是程序缺陷。若持续出现，请检查配额或切换模型。</translation>
    </message>
    <message>
        <source>Invalid response from API.</source>
        <translation>API 返回了无效响应。</translation>
    </message>
    <message>
        <source>Connection successful! Model: %1</source>
        <translation>连接成功！模型：%1</translation>
    </message>
    <message>
        <source>Claude ended without output (stop_reason=%1) - the model returned no text and no tool call.</source>
        <translation>Claude 在无输出情况下结束（stop_reason=%1）— 模型既未返回文本也未返回工具调用。</translation>
    </message>
    <message>
        <source>Empty response from API.</source>
        <translation>API 返回了空响应。</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). Try a simpler request, reduce the number of tracks/measures, or increase the token limit in Settings.</source>
        <translation>响应被截断（达到输出 token 上限）。请尝试更简单的请求、减少轨道/小节数量，或在设置中提高 token 上限。</translation>
    </message>
    <message>
        <source>Response was truncated (output token limit reached). This request may be too complex for Simple mode. Switch to Agent mode for large compositions.</source>
        <translation>响应被截断（达到输出 token 上限）。该请求对简单模式可能过于复杂。大型作品请切换到代理模式。</translation>
    </message>
    <message>
        <source>Request timed out - no more data arrived from the server. With a local model the answer may simply need longer than the current limit; with a remote provider the connection dropped.</source>
        <translation>请求超时 — 服务器不再返回数据。对于本地模型，答案可能只是需要超过当前时限；对于远程服务商，则是连接中断了。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection changed to the ChatGPT plan meanwhile. Please send the request again.</source>
        <translation>流式传输失败（%1），且期间 AI 连接已切换为 ChatGPT 套餐。请重新发送请求。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) and the AI connection settings changed meanwhile. Please send the request again.</source>
        <translation>流式传输失败（%1），且期间 AI 连接设置已更改。请重新发送请求。</translation>
    </message>
    <message>
        <source>Streaming failed (%1) — retrying without streaming…</source>
        <translation>流式传输失败（%1）— 正在改为非流式重试…</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2 %3</source>
        <translation>流式传输错误（HTTP %1）：%2 %3</translation>
    </message>
    <message>
        <source>Streaming error (HTTP %1): %2</source>
        <translation>流式传输错误（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Gemini streaming error (HTTP %1): %2
%3</source>
        <translation>Gemini 流式传输错误（HTTP %1）：%2
%3</translation>
    </message>
    <message>
        <source>The answer reached the output token limit before it was complete. Ask for less at once, raise or switch off the token limit in Settings, or use Agent mode for large compositions.</source>
        <translation>回答在完成前达到了输出 token 上限。请一次少要一些，或在设置中提高/关闭 token 上限，或对大型作品使用代理模式。</translation>
    </message>
    <message>
        <source>Streaming error: %1</source>
        <translation>流式传输错误：%1</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.</source>
        <translation>Claude 在回答中途停止（%1，HTTP %2）：%3 请重试。</translation>
    </message>
    <message>
        <source>Claude stopped mid-answer (%1): %2</source>
        <translation>Claude 在回答中途停止（%1）：%2</translation>
    </message>
    <message>
        <source>No model selected for the ChatGPT plan. Pick one of your plan&apos;s models in Settings &gt; MidiPilot AI.</source>
        <translation>未为 ChatGPT 套餐选择模型。请在 设置 &gt; MidiPilot AI 中选择你套餐中的一个模型。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Please check your internet connection.</source>
        <translation>无法连接 ChatGPT 登录服务。请检查你的网络连接。</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1). The request was not sent on.</source>
        <translation>ChatGPT 套餐 API 返回了意外的重定向（HTTP %1）。请求未继续发送。</translation>
    </message>
    <message>
        <source>Unable to connect to the ChatGPT plan API. Please check your internet connection.</source>
        <translation>无法连接 ChatGPT 套餐 API。请检查你的网络连接。</translation>
    </message>
    <message>
        <source>Network error talking to the ChatGPT plan API: %1</source>
        <translation>与 ChatGPT 套餐 API 通信时发生网络错误：%1</translation>
    </message>
    <message>
        <source>The model stopped its answer (content filter).</source>
        <translation>模型中止了回答（内容过滤）。</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended incomplete (%1).</source>
        <translation>ChatGPT 套餐的回答不完整（%1）。</translation>
    </message>
    <message>
        <source>no reason given</source>
        <translation>未说明原因</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer ended without output - the model returned no text and no tool call.</source>
        <translation>ChatGPT 套餐的回答没有输出 — 模型未返回文本，也未返回工具调用。</translation>
    </message>
    <message>
        <source>ChatGPT plan busy - retrying in %1 s (%2/%3)...</source>
        <translation>ChatGPT 套餐繁忙 — %1 秒后重试（%2/%3）…</translation>
    </message>
    <message>
        <source>Signed out of ChatGPT - the test was stopped.</source>
        <translation>已退出 ChatGPT 登录 — 测试已停止。</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Use &quot;Continue with ChatGPT&quot; first.</source>
        <translation>未通过 ChatGPT 登录。请先使用「使用 ChatGPT 继续」。</translation>
    </message>
    <message>
        <source>Signed in, but plan usage was not granted for MidiEditor AI. Grant access in the account card.</source>
        <translation>已登录，但未授予 MidiEditor AI 套餐用量权限。请在账户卡片中授予访问权限。</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登录已过期。请重新登录。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>无法连接 ChatGPT 登录服务。</translation>
    </message>
    <message>
        <source>Connection test timed out.</source>
        <translation>连接测试超时。</translation>
    </message>
    <message>
        <source>The ChatGPT plan API answered with an unexpected redirect (HTTP %1).</source>
        <translation>ChatGPT 套餐 API 返回了意外的重定向（HTTP %1）。</translation>
    </message>
    <message>
        <source>Unable to reach the ChatGPT plan API: %1</source>
        <translation>无法访问 ChatGPT 套餐 API：%1</translation>
    </message>
    <message>
        <source>Signed in, but your plan lists no models for MidiEditor AI.</source>
        <translation>已登录，但你的套餐没有为 MidiEditor AI 列出任何模型。</translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 未登录。请在 设置 &gt; MidiPilot AI 中通过 ChatGPT 登录。</translation>
    </message>
    <message>
        <source>ChatGPT plan - plan usage was not granted for this sign-in. Grant access in Settings &gt; MidiPilot AI.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 你的登录已过期。请在 设置 &gt; MidiPilot AI 中重新登录。</translation>
    </message>
    <message>
        <source>ChatGPT plan - the request was stopped because you signed out of ChatGPT.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (Gemini produced an invalid function call — try a different model or simpler prompt)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (response cut off — increase max tokens or reduce request size)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (model spent its budget on hidden thinking — try disabling thinking or lowering reasoning effort)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gemini ended without output (finishReason=%1) (the model returned no text and no tool call — try rephrasing the prompt)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Your Hugging Face credits are used up (HTTP 402). Wait until the next month&apos;s free credits arrive, or add credits at %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hugging Face refused the access token (HTTP 403). It needs the permission &quot;Make calls to Inference Providers&quot;. Edit the token at %1 and try again.</source>
        <translation type="unfinished"></translation>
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
        <translation>已命名的端点配置：服务商、基础 URL、API 密钥和模型。
选择一项会填充下方字段 — 在你按“确定”之前不会保存任何内容。
之后编辑任一字段会切回（无配置）。
不要与提示词配置混淆，
后者是将系统提示词绑定到模型。</translation>
    </message>
    <message>
        <source>Save as…</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <source>Store the current provider, base URL, API key and model under a name.
This is also how a profile is edited: the name of the profile on
screen is pre-filled - keep it to update that profile (you are
asked first), or type a new one to save a copy or rename it.</source>
        <translation>将当前的服务商、基础 URL、API 密钥和模型以名称保存。
这也是编辑配置的方式：屏幕上显示的配置名称会预填 —
保持不变即更新该配置（会先询问），
或输入新名称以保存副本或重命名。</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Delete the selected provider profile. The fields keep their values.</source>
        <translation>删除所选的服务商配置。字段会保留其值。</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider profile
appears as its own entry - picking one fills base URL, API key and
model from that profile, exactly like picking it in the row above.
The plain &quot;Custom&quot; entry is the unsaved, ad-hoc endpoint.</source>
        <translation>请求发往的地址。
分隔线下方，每个已保存的服务商配置都作为独立条目出现 —
选择一项会从该配置填充基础 URL、API 密钥和模型，与在上方行中选择完全一样。
普通的“自定义”条目是未保存的临时端点。</translation>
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
        <translation>API 密钥</translation>
    </message>
    <message>
        <source>Sign in with your ChatGPT account. Eligible usage counts toward your
ChatGPT plan instead of being billed to an API key.</source>
        <translation>使用你的 ChatGPT 账户登录。符合条件的用量会计入你的
ChatGPT 套餐，而不是通过 API 密钥计费。</translation>
    </message>
    <message>
        <source>Use your OpenAI API key. Requests are billed to your OpenAI API account.</source>
        <translation>使用你的 OpenAI API 密钥。请求会计入你的 OpenAI API 账户。</translation>
    </message>
    <message>
        <source>Not available on this system: signing in with ChatGPT needs a
system signature check that this platform does not provide.</source>
        <translation>此系统不可用：通过 ChatGPT 登录需要
系统签名校验，而此平台不提供。</translation>
    </message>
    <message>
        <source>Account:</source>
        <translation>账户：</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>从服务商刷新模型列表</translation>
    </message>
    <message>
        <source>Streaming OK</source>
        <translation>流式传输正常</translation>
    </message>
    <message>
        <source>Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request.</source>
        <translation>清除所选模型的临时流式回退封锁，并在下次请求时再次尝试实时流式传输。</translation>
    </message>
    <message>
        <source>Manage favourites…</source>
        <translation>管理收藏…</translation>
    </message>
    <message>
        <source>Pick the models that should appear in the dropdowns.
Image / audio / video / embedding models are filtered out automatically.</source>
        <translation>选择应出现在下拉列表中的模型。
图像/音频/视频/嵌入模型会被自动过滤。</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>提示词配置…</translation>
    </message>
    <message>
        <source>Bind a custom system prompt to specific models.
Useful when one model needs different rules than others
(e.g. the shipped &apos;GPT-5.5 Decisive&apos; built-in).</source>
        <translation>将自定义系统提示词绑定到指定模型。
当一个模型需要与其他模型不同的规则时很有用
（例如内置的“GPT-5.5 Decisive”）。</translation>
    </message>
    <message>
        <source>Automatic (the model&apos;s maximum)</source>
        <translation>自动（模型的最大值）</translation>
    </message>
    <message>
        <source>The most tokens one answer may use - thinking counts toward it.
Automatic lets the model use its full output capacity (recommended).
A step caps the cost of a single answer; a step above what the selected
model can write is lowered to the model&apos;s maximum.
Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic.</source>
        <translation>单次回答最多可用的 token 数 — 思考也计入其中。
自动会使用模型的完整输出容量（推荐）。
设定上限可限制单次回答的成本；
若设置超过所选模型可写入的上限，会自动降到模型最大值。
Agent 模式下使用 OpenAI GPT-5 和 GPT-6 模型时始终为自动。</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>刷新失败：%1</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>ChatGPT 登录无法保存为服务商配置。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT first (Continue with ChatGPT above).</source>
        <translation>请先通过 ChatGPT 登录（在上方点击「使用 ChatGPT 继续」）。</translation>
    </message>
    <message>
        <source>Already loading your plan&apos;s models...</source>
        <translation>正在加载你套餐的模型…</translation>
    </message>
    <message>
        <source>Checking your ChatGPT sign-in (loads the model list, uses no plan usage)...</source>
        <translation>正在检查你的 ChatGPT 登录（会加载模型列表，不消耗套餐用量）…</translation>
    </message>
    <message>
        <source>Loading your plan&apos;s models…</source>
        <translation>正在加载你套餐的模型…</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登录已过期，请重新登录。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>无法连接 ChatGPT 登录服务。</translation>
    </message>
    <message>
        <source>ChatGPT plan: %1</source>
        <translation>ChatGPT 套餐：%1</translation>
    </message>
    <message>
        <source>ChatGPT plan check failed: %1</source>
        <translation>ChatGPT 套餐检查失败：%1</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.</source>
        <translation>本次会话中，该模型在简单和代理两种模式下实时流式传输均失败。选中它并点击“强制流式传输”重试。</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.</source>
        <translation>本次会话中简单模式的实时流式传输失败。代理模式仍可流式传输。选中它并点击“强制流式传输”以重试简单模式。</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.</source>
        <translation>本次会话中代理模式的实时流式传输失败。简单模式仍可流式传输。选中它并点击“强制流式传输”以重试代理模式。</translation>
    </message>
    <message>
        <source>(click refresh to load your plan&apos;s models)</source>
        <translation>（点击刷新以加载你套餐的模型）</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>（登录以加载你套餐的模型）</translation>
    </message>
    <message>
        <source>Force Streaming (Simple + Agent blocked)</source>
        <translation>强制流式传输（简单+代理均被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for this model in both Simple and Agent mode this session.</source>
        <translation>本次会话中该模型在简单和代理模式下流式传输均已被禁用。</translation>
    </message>
    <message>
        <source>Force Streaming (Simple Mode blocked)</source>
        <translation>强制流式传输（简单模式被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for Simple Mode this session. Agent Mode still streams.</source>
        <translation>本次会话中简单模式的流式传输已被禁用。代理模式仍可流式传输。</translation>
    </message>
    <message>
        <source>Force Streaming (Agent Mode blocked)</source>
        <translation>强制流式传输（代理模式被阻止）</translation>
    </message>
    <message>
        <source>Streaming was disabled for Agent Mode this session. Simple Mode still streams.</source>
        <translation>本次会话中代理模式的流式传输已被禁用。简单模式仍可流式传输。</translation>
    </message>
    <message>
        <source>Not used with the ChatGPT plan</source>
        <translation>不适用于 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>This model: up to %1 - used instead</source>
        <translation>此模型：最多 %1 — 已改用该值</translation>
    </message>
    <message>
        <source>This model: up to %1</source>
        <translation>此模型：最多 %1</translation>
    </message>
    <message>
        <source>Models: enter a base URL, then click 🔄 to fetch them</source>
        <translation>模型：输入基础 URL，然后点击 🔄 获取</translation>
    </message>
    <message>
        <source>Models: sign in, then click 🔄 to load your plan&apos;s models</source>
        <translation>模型：登录后点击 🔄 加载你套餐的模型</translation>
    </message>
    <message>
        <source>Models: built-in list (click 🔄 to fetch from provider)</source>
        <translation>模型：内置列表（点击 🔄 从服务商获取）</translation>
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
        <translation>请先输入端点的基础 URL。</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>正在从 %1 获取模型…</translation>
    </message>
    <message>
        <source>(not used with the ChatGPT plan)</source>
        <translation>（不适用于 ChatGPT 套餐）</translation>
    </message>
    <message>
        <source>(not required for Ollama)</source>
        <translation>（Ollama 不需要）</translation>
    </message>
    <message>
        <source>(not required for a local endpoint)</source>
        <translation>（本地端点不需要）</translation>
    </message>
    <message>
        <source>(No profile)</source>
        <translation>（无配置）</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI 模型</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile&apos;s token - chosen on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲规划）使用此配置的令牌在 Space 上运行 — 在 %1 页面中选择。</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this profile&apos;s token: choose it on the %1 page.</source>
        <translation>MIDI 模型（MidiCreator、歌曲规划）可以使用此配置的令牌在 Space 上运行：在 %1 页面中选择它。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; loaded into the fields.</source>
        <translation>已将服务商配置“%1”载入字段。</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>保存服务商配置</translation>
    </message>
    <message>
        <source>Save or update provider profile</source>
        <translation>保存或更新服务商配置</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model).
Keep the name to update that profile, or type a new one to save a copy:</source>
        <translation>此端点的名称（服务商、基础 URL、API 密钥和模型）。
保持不变以更新该配置，或输入新名称以保存副本：</translation>
    </message>
    <message>
        <source>Please enter a name for the profile.</source>
        <translation>请输入配置名称。</translation>
    </message>
    <message>
        <source>Update provider profile</source>
        <translation>更新服务商配置</translation>
    </message>
    <message>
        <source>Update the provider profile &quot;%1&quot;?

Its provider, base URL, API key and model are replaced by what the fields show now.</source>
        <translation>更新服务商配置“%1”？

其服务商、基础 URL、API 密钥和模型将被当前字段中的内容替换。</translation>
    </message>
    <message>
        <source>Could not store the profile.</source>
        <translation>无法保存该配置。</translation>
    </message>
    <message>
        <source>Rename provider profile</source>
        <translation>重命名服务商配置</translation>
    </message>
    <message>
        <source>&quot;%1&quot; was saved, and the profile &quot;%2&quot; still describes the same endpoint.

Delete &quot;%2&quot; as well, so &quot;%1&quot; simply replaces it? Answer No to keep both.</source>
        <translation>“%1”已保存，而配置“%2”仍描述同一端点。

是否同时删除“%2”，让“%1”直接取代它？选择“否”则两者都保留。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; saved.</source>
        <translation>服务商配置“%1”已保存。</translation>
    </message>
    <message>
        <source>Delete provider profile</source>
        <translation>删除服务商配置</translation>
    </message>
    <message>
        <source>Delete the provider profile &quot;%1&quot;? The fields keep their current values.</source>
        <translation>删除服务商配置“%1”？字段会保留当前值。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot; deleted.</source>
        <translation>服务商配置“%1”已删除。</translation>
    </message>
    <message numerus="yes">
        <source>%Ln token(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Signed in - %n model(s) available on your plan.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1 — refresh recommended</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Models from your ChatGPT plan, updated %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Models updated %1 — refresh recommended</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Models updated %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Plan usage is not granted yet - use &quot;Grant access&quot; above.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The selected model &quot;%1&quot; is not on your plan&apos;s list.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1 (Simple+Agent)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ollama (local)</source>
        <translation>Ollama（本地）</translation>
    </message>
    <message>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <source>Provider profile:</source>
        <translation>服务商配置：</translation>
    </message>
    <message>
        <source>Provider:</source>
        <translation>服务商：</translation>
    </message>
    <message>
        <source>Base URL:</source>
        <translation>基础 URL：</translation>
    </message>
    <message>
        <source>API Key:</source>
        <translation>API 密钥：</translation>
    </message>
    <message>
        <source>Show</source>
        <extracomment>button: show the API key in plain text</extracomment>
        <translation>显示</translation>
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
        <translation>启用推理（适用于 o 系列与 GPT-5.x 模型）</translation>
    </message>
    <message>
        <source>Reasoning Effort:</source>
        <translation>推理强度：</translation>
    </message>
    <message>
        <source>None (no reasoning, fastest)</source>
        <translation>无（不推理，最快）</translation>
    </message>
    <message>
        <source>Low (fast, less thorough)</source>
        <translation>低（快，较不深入）</translation>
    </message>
    <message>
        <source>Medium (balanced)</source>
        <translation>中（均衡）</translation>
    </message>
    <message>
        <source>High (thorough, slower)</source>
        <translation>高（深入，较慢）</translation>
    </message>
    <message>
        <source>Extra High (most thorough)</source>
        <translation>极高（最深入）</translation>
    </message>
    <message>
        <source>Max (GPT-6 Astra, Claude; other models use Extra High)</source>
        <translation>最高（GPT-6 Astra、Claude；其他模型使用「极高」）</translation>
    </message>
    <message>
        <source>Live Streaming:</source>
        <translation>实时流式传输：</translation>
    </message>
    <message>
        <source>Context Range:</source>
        <translation>上下文范围：</translation>
    </message>
    <message>
        <source>FFXIV Mode:</source>
        <translation>FFXIV 模式：</translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode</source>
        <translation>启用 FFXIV 诗人演奏模式</translation>
    </message>
    <message>
        <source>System Prompts:</source>
        <translation>系统提示词：</translation>
    </message>
    <message>
        <source>Edit System Prompts...</source>
        <translation>编辑系统提示词…</translation>
    </message>
    <message>
        <source>Open the system prompt editor to customize AI behavior</source>
        <translation>打开系统提示词编辑器以自定义 AI 行为</translation>
    </message>
    <message>
        <source>Agent Max Steps:</source>
        <translation>代理最大步数：</translation>
    </message>
    <message>
        <source>Limit steps per request</source>
        <translation>限制每次请求的步数</translation>
    </message>
    <message>
        <source>AI saves your file:</source>
        <translation>AI 保存你的文件时：</translation>
    </message>
    <message>
        <source>Ask each time</source>
        <translation>每次询问</translation>
    </message>
    <message>
        <source>Always save a copy</source>
        <translation>总是保存副本</translation>
    </message>
    <message>
        <source>Always overwrite</source>
        <translation>总是覆盖</translation>
    </message>
    <message>
        <source>No extra context</source>
        <translation>无额外上下文</translation>
    </message>
    <message>
        <source>&lt;b&gt;MCP Server&lt;/b&gt;</source>
        <translation>&lt;b&gt;MCP 服务器&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Enable:</source>
        <translation>启用：</translation>
    </message>
    <message>
        <source>Start MCP server on launch</source>
        <translation>启动时开启 MCP 服务器</translation>
    </message>
    <message>
        <source>Port:</source>
        <translation>端口：</translation>
    </message>
    <message>
        <source>TCP port for the MCP server (localhost only).</source>
        <translation>MCP 服务器的 TCP 端口（仅本机）。</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>已停止</translation>
    </message>
    <message>
        <source>Auth Token:</source>
        <translation>认证令牌：</translation>
    </message>
    <message>
        <source>Generate</source>
        <translation>生成</translation>
    </message>
    <message>
        <source>Client Config:</source>
        <translation>客户端配置：</translation>
    </message>
    <message>
        <source>Copy MCP Config to Clipboard</source>
        <translation>复制 MCP 配置到剪贴板</translation>
    </message>
    <message>
        <source>Copied!</source>
        <translation>已复制！</translation>
    </message>
    <message>
        <source>Test Connection</source>
        <translation>测试连接</translation>
    </message>
    <message>
        <source>Please enter an API key first.</source>
        <translation>请先输入 API 密钥。</translation>
    </message>
    <message>
        <source>Testing connection...</source>
        <translation>正在测试连接…</translation>
    </message>
    <message>
        <source>Hide</source>
        <extracomment>button: hide the API key again</extracomment>
        <translation>隐藏</translation>
    </message>
    <message>
        <source>MidiPilot AI</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Configure the AI API connection for MidiPilot. Select your provider, enter an API key (if required), and choose a model.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stream agent responses live (text + tool-call arguments)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>When enabled, MidiPilot streams the AI&apos;s response token-by-token instead of waiting for the full reply. Recommended; turn off only if your network is flaky or your provider&apos;s SSE implementation is buggy.
The ChatGPT plan always streams - OpenAI requires it for plan requests - whatever this setting says.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source> measure(s)</source>
        <comment>spin box suffix</comment>
        <extracomment>spin box suffix after the number of measures (with its leading space)</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Off (no surrounding context)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Number of measures before and after the cursor to include as context.
Higher values give the AI more musical context but cost more tokens.
Set to 0 to disable surrounding context.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:
- All notes in C3-C6 (MIDI 48-84), player auto-transposes
- Monophonic per track (one note at a time)
- Track names must match valid instrument names
- Drums are separate tonal tracks (no GM drum kit)
- Each track needs its own channel with program_change at tick 0</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>system prompts: customised</comment>
        <translation type="unfinished">自定义</translation>
    </message>
    <message>
        <source>Default</source>
        <comment>system prompts: the built-in ones</comment>
        <translation type="unfinished">默认</translation>
    </message>
    <message>
        <source>Off: the Agent keeps working until the task is done - Stop in the panel
ends a run at any time. On: at the number set, the Agent asks whether
to continue.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steps (rounds of tool calls) per request before the Agent asks whether
to continue (1-999).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>When MidiPilot or an MCP client saves a document you opened from a MIDI file:
- Ask each time: the AI asks you whether to overwrite the file or save a copy
  (&lt;name&gt;.midipilot.mid / &lt;name&gt;.mcp.mid); your answer counts for that tab.
- Always save a copy: the file stays untouched, the tab continues on the copy.
- Always overwrite: the file itself is saved, like Ctrl+S.
Other files are never overwritten by the AI.</source>
        <extracomment>the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>±%n measure(s) around cursor</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>When enabled, MidiEditor exposes its MIDI editing tools via the
Model Context Protocol (MCP). Any MCP-compatible AI client
(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect
and use the tools to edit MIDI files.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(optional - leave empty for no auth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Optional Bearer token for authentication.
If set, MCP clients must include it in the Authorization header.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Copies the JSON config snippet that MCP clients need.
Paste it into your client&apos;s MCP configuration file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Running on port %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(enter model name)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Enter a Hugging Face access token. Create one at %1 and give it the permission &quot;Make calls to Inference Providers&quot;.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Task:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Instructions you write once for a recurring job. Choose a task, and from then on a
short request is enough - MidiPilot and connected MCP clients know the rest.
Tasks are written in the prompt profiles.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None</source>
        <comment>task</comment>
        <extracomment>no task chosen</extracomment>
        <translation type="unfinished">无</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation type="unfinished">（未命名）</translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered below - chosen on the %1 page.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token entered below: choose it on the %1 page.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>AnthropicMessages</name>
    <message>
        <source>Claude: %1 With the API credits of a Max or Team plan, the key must belong to the Console organization linked to the plan (platform.claude.com, Settings &gt; Billing).</source>
        <translation>Claude：%1 若使用 Max 或 Team 套餐的 API 额度，密钥必须属于与该套餐关联的 Console 组织（platform.claude.com，设置 &gt; 账单）。</translation>
    </message>
    <message>
        <source>Claude API error (HTTP 404): %1 - check the model name.</source>
        <translation>Claude API 错误（HTTP 404）：%1 - 请检查模型名称。</translation>
    </message>
    <message>
        <source>Claude API error (HTTP %1): %2</source>
        <translation>Claude API 错误（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>Claude declined this request (refusal, category: %1). Rephrase the request or pick another model.</source>
        <translation>Claude 拒绝了此请求（拒绝，类别：%1）。请改写请求或选择其他模型。</translation>
    </message>
    <message>
        <source>The connection closed before the answer was complete.</source>
        <translation>连接在回答完成前已关闭。</translation>
    </message>
    <message>
        <source>Claude produced a tool call with invalid JSON arguments (%1) - usually because one call tried to write too much at once.</source>
        <translation>Claude 返回了参数 JSON 无效的工具调用（%1）— 通常是因为某次调用试图一次写入过多内容。</translation>
    </message>
</context>
<context>
    <name>Appearance</name>
    <message>
        <source>Default</source>
        <comment>colour preset</comment>
        <translation type="unfinished">默认</translation>
    </message>
    <message>
        <source>Rainbow</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Neon</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fire</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ocean</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pastel</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sakura</source>
        <comment>colour preset</comment>
        <translation type="unfinished">樱花</translation>
    </message>
    <message>
        <source>AMOLED</source>
        <comment>colour preset</comment>
        <translation type="unfinished">AMOLED</translation>
    </message>
    <message>
        <source>Emerald</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Punk</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Unknown</source>
        <comment>colour preset</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsWidget</name>
    <message>
        <source>Theme Change</source>
        <translation>主题更改</translation>
    </message>
    <message>
        <source>Changing the theme requires restarting the application.
Your current file will be saved and reopened automatically.</source>
        <translation>更改主题需要重启程序。
当前文件将被保存并自动重新打开。</translation>
    </message>
    <message>
        <source>Restart</source>
        <translation>重启</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Language</source>
        <translation>界面语言</translation>
    </message>
    <message>
        <source>The language changes at the next start.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Languages...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Download or remove interface languages</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The interface changes to %1 when the editor restarts.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is installed and chosen as the interface language. It is used when the editor restarts.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The interface returns to English when the editor restarts.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Restart now</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Later</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>外观</translation>
    </message>
    <message>
        <source>Theme</source>
        <translation>主题</translation>
    </message>
    <message>
        <source>System (Auto)</source>
        <translation>跟随系统（自动）</translation>
    </message>
    <message>
        <source>Dark</source>
        <translation>深色</translation>
    </message>
    <message>
        <source>Light</source>
        <translation>浅色</translation>
    </message>
    <message>
        <source>Classic</source>
        <translation>经典</translation>
    </message>
    <message>
        <source>Sakura</source>
        <translation>樱花</translation>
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
        <translation>MidiEditor AI（默认）</translation>
    </message>
    <message>
        <source>Application Style</source>
        <translation>应用样式</translation>
    </message>
    <message>
        <source>Color Preset</source>
        <translation>配色预设</translation>
    </message>
    <message>
        <source>Strip Style</source>
        <translation>条带样式</translation>
    </message>
    <message>
        <source>Highlight between octaves</source>
        <translation>按八度分组高亮</translation>
    </message>
    <message>
        <source>Highlight notes by keys</source>
        <translation>按调性高亮音符</translation>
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
        <translation>显示 C3/C6 音域线</translation>
    </message>
    <message>
        <source>Smooth Playback Scrolling</source>
        <translation>平滑播放滚动</translation>
    </message>
    <message>
        <source>Show Program Change Markers</source>
        <translation>显示音色切换标记</translation>
    </message>
    <message>
        <source>Show Control Change Markers</source>
        <translation>显示控制器变化标记</translation>
    </message>
    <message>
        <source>Show Text/Marker Events</source>
        <translation>显示文本/标记事件</translation>
    </message>
    <message>
        <source>Auto-show Lyric Timeline</source>
        <translation>自动显示歌词时间轴</translation>
    </message>
    <message>
        <source>Lyric Color Mode</source>
        <translation>歌词颜色模式</translation>
    </message>
    <message>
        <source>Fixed Color</source>
        <translation>固定颜色</translation>
    </message>
    <message>
        <source>Track Color</source>
        <translation>轨道颜色</translation>
    </message>
    <message>
        <source>Lyric Block Color</source>
        <translation>歌词块颜色</translation>
    </message>
    <message>
        <source>Marker Color Mode</source>
        <translation>标记颜色模式</translation>
    </message>
    <message>
        <source>By Track</source>
        <translation>按轨道</translation>
    </message>
    <message>
        <source>By Channel</source>
        <translation>按通道</translation>
    </message>
    <message>
        <source>Channel Colors</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track Colors</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reset Colors</source>
        <translation>重置颜色</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>General Events (affecting all channels)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>轨道 %1</translation>
    </message>
    <message>
        <source>%1 (cannot be loaded)</source>
        <extracomment>A language in the interface language list whose file is damaged; %1 = the language&apos;s name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The language file for %1 is damaged and cannot be loaded. Download it again under Languages...</source>
        <extracomment>%1 = the language&apos;s name; &quot;Languages...&quot; is the button next to the language list</extracomment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadDialog</name>
    <message>
        <source>Auto-Fit Voice Load</source>
        <translation>自动适配声部负载</translation>
    </message>
    <message>
        <source>Thin the selected range so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>稀释所选范围，使其符合 FFXIV 混音器限制。声部按真正同时发声的音符计算。</translation>
    </message>
    <message>
        <source>Thin the selected range where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>稀释所选范围中同时发声过多或段落过于密集的部分。声部按真正同时发声的音符计算。</translation>
    </message>
    <message>
        <source>Thin the song so it fits the FFXIV mixer limits. Voices count notes that really sound at the same time.</source>
        <translation>稀释整首歌曲，使其符合 FFXIV 混音器限制。声部按真正同时发声的音符计算。</translation>
    </message>
    <message>
        <source>Thin the song where too many notes sound at once or passages get too dense. Voices count notes that really sound at the same time.</source>
        <translation>稀释整首歌曲中同时发声过多或段落过于密集的部分。声部按真正同时发声的音符计算。</translation>
    </message>
    <message>
        <source>Density desaturation (per track)</source>
        <translation>密度稀释（按轨道）</translation>
    </message>
    <message>
        <source>Thin passages that are too dense for one FFXIV performer</source>
        <translation>稀释对单个 FFXIV 演奏者来说过于密集的段落</translation>
    </message>
    <message>
        <source>Thin passages where the note rate is too dense</source>
        <translation>稀释音符密度过高的段落</translation>
    </message>
    <message>
        <source>mild</source>
        <translation>温和</translation>
    </message>
    <message>
        <source>aggressive</source>
        <translation>激进</translation>
    </message>
    <message>
        <source>In dense runs skip:</source>
        <translation>在密集段落中跳过：</translation>
    </message>
    <message>
        <source>The higher voice of each group survives (in two-voice passages the upper voice carries the melody).</source>
        <translation>每组的较高声部保留（在双声部段落中，高声部承载旋律）。</translation>
    </message>
    <message>
        <source>Advanced</source>
        <translation>高级</translation>
    </message>
    <message>
        <source>Voice ceiling:</source>
        <translation>声部上限：</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes. 16 is the documented in-game limit.</source>
        <translation>最大同时发声音符数。16 是游戏内文档记载的上限。</translation>
    </message>
    <message>
        <source>Maximum simultaneously sounding notes.</source>
        <translation>最大同时发声音符数。</translation>
    </message>
    <message>
        <source>simultaneous voices</source>
        <translation>个同时发声</translation>
    </message>
    <message>
        <source>Limit chords to</source>
        <translation>将和弦限制为</translation>
    </message>
    <message>
        <source>voices per channel (only in overflows)</source>
        <translation>个声部/通道（仅限溢出时）</translation>
    </message>
    <message>
        <source>Prefer louder notes (accents) - for files WITHOUT normalized velocity</source>
        <translation>优先保留较响的音符（重音）— 适用于力度未归一化的文件</translation>
    </message>
    <message>
        <source>After Fix X|V Channels all velocities are 100, so loudness carries no information and the higher voice wins. Enable this only for raw files where accents should survive the thinning.</source>
        <translation>执行“修复 X|V 通道”后所有力度都是 100，响度不再携带信息，较高的声部会胜出。仅在处理希望保留重音的原始文件时启用。</translation>
    </message>
    <message>
        <source>Live preview: highlight affected notes in the editor</source>
        <translation>实时预览：在编辑器中高亮受影响的音符</translation>
    </message>
    <message>
        <source>Preview as selection</source>
        <translation>以选区形式预览</translation>
    </message>
    <message>
        <source>Highlights the notes that would be removed. Only needed while &quot;Live preview&quot; is off - with it on the highlight already follows every change.</source>
        <translation>高亮将被移除的音符。仅在“实时预览”关闭时需要 — 开启时高亮已随每次更改更新。</translation>
    </message>
    <message>
        <source>Select in editor</source>
        <translation>在编辑器中选择</translation>
    </message>
    <message>
        <source>Closes the dialog and leaves these notes selected instead of removing them - then use any editor operation on them (transpose, move to another track, change velocity).</source>
        <translation>关闭对话框并保留这些音符为选中状态，而不是移除它们 — 然后可对它们执行任意编辑操作（移调、移到其他轨道、更改力度）。</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <source>Apply to tracks</source>
        <translation>应用于轨道</translation>
    </message>
    <message>
        <source>All</source>
        <translation>全部</translation>
    </message>
    <message>
        <source>Visible</source>
        <translation>可见</translation>
    </message>
    <message>
        <source>None</source>
        <translation>无</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Show/hide this track in the editor (undoable)</source>
        <translation>在编辑器中显示/隐藏此轨道（可撤销）</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>显示轨道</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>隐藏轨道</translation>
    </message>
    <message>
        <source>Analysis failed: %1</source>
        <translation>分析失败：%1</translation>
    </message>
    <message>
        <source>Target: thin about %1% of each selected track (densest passages first) - overall removes %2% of the notes</source>
        <translation>目标：稀释每条所选轨道约 %1%（从最密集的段落开始）— 整体移除 %2% 的音符</translation>
    </message>
    <message>
        <source>Nothing to remove - the range already fits.</source>
        <translation>没有可移除的内容 — 该范围已符合要求。</translation>
    </message>
    <message>
        <source>Peak afterwards: %1. One Ctrl+Z restores everything.</source>
        <translation>之后的峰值：%1。一次 Ctrl+Z 即可全部恢复。</translation>
    </message>
    <message>
        <source>not applied</source>
        <translation>未应用</translation>
    </message>
    <message>
        <source>no notes in range</source>
        <translation>范围内没有音符</translation>
    </message>
    <message>
        <source>Apply failed: %1</source>
        <translation>应用失败：%1</translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) so they fit the FFXIV mixer limits - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Thin ONLY the %n selected note(s) - everything outside the selection stays untouched. Voices count notes that really sound at the same time.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Skips %1 of every %n note(s) in a dense run (about %2% of the run)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Peak %1/%2 sounding voices, %n overflow range(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n duplicate(s)</source>
        <comment>Will remove %1 of %n note(s) ...</comment>
        <extracomment>inserted as %3 into &quot;Will remove %1 of %n note(s) (%2%): %3, %4 chord limit, %5 voice ceiling, %6 note rate.&quot;</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>not applied (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>no removals (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>target %1% - -%2 of %n note(s) (%3%)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: %n note(s) selected - unchanged</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-fit voice load: removed %n note(s), peak %1 -&gt; %2 voices</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AutoFitVoiceLoadService</name>
    <message>
        <source>No MIDI file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Empty tick range.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto-fit voice load</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>AutoUpdater</name>
    <message>
        <source>In-place updates are available on Windows only - the releases page has been opened in your browser.</source>
        <translation>原地更新仅在 Windows 上可用 — 已在浏览器中打开发布页面。</translation>
    </message>
    <message>
        <source>No download URL available for this release.</source>
        <translation>此版本没有可用的下载地址。</translation>
    </message>
    <message>
        <source>Could not create temporary file for download:
%1</source>
        <translation>无法创建用于下载的临时文件：
%1</translation>
    </message>
    <message>
        <source>Downloading update...</source>
        <translation>正在下载更新…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>自动更新</translation>
    </message>
    <message>
        <source>Downloading update (%1 MB)...</source>
        <translation>正在下载更新（%1 MB）…</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>下载失败：%1</translation>
    </message>
    <message>
        <source>Update Error</source>
        <translation>更新错误</translation>
    </message>
    <message>
        <source>Update file not found. Please try again.</source>
        <translation>未找到更新文件。请重试。</translation>
    </message>
    <message>
        <source>Could not rename the running application.

Make sure you have write permissions to:
%1</source>
        <translation>无法重命名正在运行的程序。

请确认你对以下目录有写入权限：
%1</translation>
    </message>
    <message>
        <source>Failed to extract the update ZIP.

%1</source>
        <translation>无法解压更新 ZIP。

%1</translation>
    </message>
    <message>
        <source>Could not start the extractor (PowerShell).</source>
        <translation>无法启动解压程序（PowerShell）。</translation>
    </message>
    <message>
        <source>The extractor timed out.</source>
        <translation>解压程序超时。</translation>
    </message>
    <message>
        <source>The update package did not contain %1.

The previous version was restored.</source>
        <translation>更新包中不包含 %1。

已恢复上一版本。</translation>
    </message>
    <message>
        <source>Update extracted successfully but failed to restart.

Please start %1 manually.</source>
        <translation>更新已成功解压，但重启失败。

请手动启动 %1。</translation>
    </message>
    <message numerus="yes">
        <source>Downloaded file is too small (%n byte(s)). The download may have failed.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatGrid</name>
    <message numerus="yes">
        <source>Only %n beat(s) were found - too few to tell a tempo.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>BeatTracker</name>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 must be at least the hop</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 must not be negative</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 must be longer than its two borders</source>
        <extracomment>why a beat tracker&apos;s beat_this.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No beat tracker in &quot;%1&quot; (it needs beat_frontend.onnx, beat_model.onnx and beat_this.json).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a beat-this export for the editor: %2.</source>
        <extracomment>%1 the file beat_this.json, %2 what is wrong in it (&quot;hop must be a positive number&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - tempo detection is not available.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The graphics card failed during tempo detection - it ran on the processor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No beat tracker loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The recording is too short to tell a tempo.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The beat tracker&apos;s front end returned an unexpected shape.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The beat tracker&apos;s model returned an unexpected shape.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>C64Mode</name>
    <message>
        <source>Commodore 64 Sound</source>
        <translation>Commodore 64 声音</translation>
    </message>
    <message>
        <source>How should Commodore 64 tunes play?</source>
        <translation>Commodore 64 曲目应如何播放？</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with authentic C64 timbres.
Emulation — play the original .sid through the cycle-accurate engine.

You can switch anytime. The C64 SoundFont (~11 MB) is downloaded in the background so either choice works instantly later.</source>
        <translation>音色库 — 用原汁原味的 C64 音色播放转换后的 MIDI。
模拟 — 通过周期精确引擎播放原始 .sid。

可随时切换。C64 音色库（约 11 MB）会在后台下载，因此之后任选一种都能立即使用。</translation>
    </message>
    <message>
        <source>C64 SoundFont</source>
        <translation>C64 音色库</translation>
    </message>
    <message>
        <source>Emulation</source>
        <translation>模拟</translation>
    </message>
</context>
<context>
    <name>C64ModeSwitchWidget</name>
    <message>
        <source>Emulation needs an imported .sid file — C64 stays on SoundFont (chiptune).</source>
        <translation>模拟需要已导入的 .sid 文件 — C64 将保持音色库（芯片音乐）模式。</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Emulation is locked — it needs an imported .sid file.
Open a .sid to switch to authentic libsidplayfp playback.</source>
        <translation>C64 引擎：音色库（用 C64 音色播放转换后的 MIDI）。
模拟已锁定 — 它需要已导入的 .sid 文件。
请打开 .sid 以切换到原汁原味的 libsidplayfp 播放。</translation>
    </message>
    <message>
        <source>C64 engine: Emulation (plays the original .sid).
Click to switch to SoundFont (converted MIDI with C64 timbres).
The C64 toolbar button still activates playback.</source>
        <translation>C64 引擎：模拟（播放原始 .sid）。
点击切换到音色库（用 C64 音色播放转换后的 MIDI）。
C64 工具栏按钮仍会激活播放。</translation>
    </message>
    <message>
        <source>C64 engine: SoundFont (converted MIDI with C64 timbres).
Click to switch to Emulation (plays the original .sid).
The C64 toolbar button still activates playback.</source>
        <translation>C64 引擎：音色库（用 C64 音色播放转换后的 MIDI）。
点击切换到模拟（播放原始 .sid）。
C64 工具栏按钮仍会激活播放。</translation>
    </message>
</context>
<context>
    <name>C64SoundFontHelper</name>
    <message>
        <source>Download C64 SoundFont</source>
        <translation>下载 C64 音色库</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode needs a Commodore 64 SoundFont (Commodore_64.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>C64 音色库模式需要 Commodore 64 音色库（Commodore_64.sf2），目前尚未安装。

现在打开音色库下载对话框吗？</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色库模式</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the C64 SoundFont can be used.</source>
        <translation>已将 MIDI 输出切换为“%1”，以便使用 C64 音色库。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot;.</source>
        <translation>未加载任何音色库。已将 MIDI 输出切换为“%1”。</translation>
    </message>
</context>
<context>
    <name>C64ToggleWidget</name>
    <message>
        <source>Authentic SID mode: ARMED — click to disarm.
Use Play/Stop to play the original .sid (libsidplayfp) from
the cursor, instead of the converted MIDI.</source>
        <translation>原声 SID 模式：已就绪 — 点击取消。
使用播放/停止从光标位置播放原始 .sid（libsidplayfp），
而不是转换后的 MIDI。</translation>
    </message>
    <message>
        <source>Authentic SID mode: OFF — click to arm.
Then Play plays the original .sid via libsidplayfp.
(Mode set in Settings → MIDI I/O → Commodore 64 / SID.)</source>
        <translation>原声 SID 模式：关闭 — 点击启用。
之后按播放将通过 libsidplayfp 播放原始 .sid。
（模式在 设置 → MIDI 输入/输出 → Commodore 64 / SID 中设置。）</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: ON — click to disable.
Remaps to the C64 SoundFont&apos;s waveform presets. Load a C64 .sf2 in the SoundFont manager first.</source>
        <translation>C64 音色库模式：开启 — 点击禁用。
重新映射为 C64 音色库的波形预设。请先在音色库管理器中加载 C64 .sf2。</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode: OFF — click to enable.
Plays imported SID tunes with real C64 timbres (needs a C64 .sf2 loaded).</source>
        <translation>C64 音色库模式：关闭 — 点击启用。
用真实的 C64 音色播放导入的 SID 曲目（需要加载 C64 .sf2）。</translation>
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
        <translation>打击乐</translation>
    </message>
    <message>
        <source>none</source>
        <translation>无</translation>
    </message>
    <message>
        <source>Channel visible</source>
        <translation>通道可见</translation>
    </message>
    <message>
        <source>Channel audible</source>
        <translation>通道可发声</translation>
    </message>
    <message>
        <source>Solo mode</source>
        <translation>独奏模式</translation>
    </message>
    <message>
        <source>Select instrument</source>
        <translation>选择乐器</translation>
    </message>
    <message>
        <source>Hide channel</source>
        <translation>隐藏通道</translation>
    </message>
    <message>
        <source>Show channel</source>
        <translation>显示通道</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>静音通道</translation>
    </message>
    <message>
        <source>Events affecting all channels</source>
        <translation>影响所有通道的事件</translation>
    </message>
    <message>
        <source>Drums and percussion events</source>
        <translation>鼓与打击乐事件</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>Enter solo mode</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Exited solo mode</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ChannelListWidget</name>
    <message>
        <source>Select All Events</source>
        <translation>选择所有事件</translation>
    </message>
    <message>
        <source>Remove Events</source>
        <translation>移除事件</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>转换速度并保持时长…</translation>
    </message>
</context>
<context>
    <name>ChatGptAccountCard</name>
    <message>
        <source>&lt;b&gt;ChatGPT account&lt;/b&gt;</source>
        <translation>&lt;b&gt;ChatGPT 账户&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Counted by MidiEditor AI on this computer only - not your plan&apos;s limit or what is left of it. On ChatGPT Plus, a five-hour limit is shared across all apps that use your plan.</source>
        <translation>由 MidiEditor AI 仅在本机统计 — 不是你的套餐上限，也不是剩余量。在 ChatGPT Plus 上，五小时限额会在所有使用你套餐的应用间共享。</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>管理用量</translation>
    </message>
    <message>
        <source>Opens your ChatGPT usage settings in the browser.</source>
        <translation>在浏览器中打开你的 ChatGPT 用量设置。</translation>
    </message>
    <message>
        <source>Open the sign-in page again</source>
        <translation>重新打开登录页面</translation>
    </message>
    <message>
        <source>Continue with ChatGPT</source>
        <translation>使用 ChatGPT 继续</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>重新登录</translation>
    </message>
    <message>
        <source>Grant access</source>
        <translation>授予访问权限</translation>
    </message>
    <message>
        <source>Sign in once more and allow MidiEditor AI to use your plan.</source>
        <translation>再次登录并允许 MidiEditor AI 使用你的套餐。</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>重试套餐</translation>
    </message>
    <message>
        <source>MidiPilot paused plan requests when the usage limit was reached.
Resume them now - the next request tells whether usage is available again.</source>
        <translation>达到用量上限时，MidiPilot 暂停了套餐请求。
现在恢复它们 — 下一次请求会说明用量是否已恢复。</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>改用 API 密钥</translation>
    </message>
    <message>
        <source>Switch the OpenAI entry to your API key. Requests are then billed to your
OpenAI API account. Takes effect when you press OK.</source>
        <translation>将 OpenAI 条目切换为你的 API 密钥。请求随后计入你的
OpenAI API 账户。按下「确定」后生效。</translation>
    </message>
    <message>
        <source>Use another account</source>
        <translation>使用其他账户</translation>
    </message>
    <message>
        <source>Sign out</source>
        <translation>退出登录</translation>
    </message>
    <message>
        <source>On this system the sign-in is kept only in memory: you&apos;ll sign in again after restarting MidiEditor AI.</source>
        <translation>在此系统上，登录信息仅保存在内存中：重启 MidiEditor AI 后需要重新登录。</translation>
    </message>
    <message>
        <source>Sign-in cancelled.</source>
        <translation>登录已取消。</translation>
    </message>
    <message>
        <source>Plan requests resumed.</source>
        <translation>套餐请求已恢复。</translation>
    </message>
    <message>
        <source>Sign-in did not complete.</source>
        <translation>登录未完成。</translation>
    </message>
    <message>
        <source>Signed out.</source>
        <translation>已退出登录。</translation>
    </message>
    <message>
        <source>Signed out on this computer. To be sure, disconnect MidiEditor AI in your ChatGPT settings.</source>
        <translation>已在本机退出登录。若要确保彻底断开，请在 ChatGPT 设置中断开 MidiEditor AI。</translation>
    </message>
    <message>
        <source>%1, %2</source>
        <translation>%1，%2</translation>
    </message>
    <message>
        <source>Sign out of ChatGPT</source>
        <translation>退出 ChatGPT 登录</translation>
    </message>
    <message>
        <source>Sign out of your ChatGPT account?

MidiPilot stops using your ChatGPT plan, the sign-in is revoked and removed from this computer. Your OpenAI API key is not affected.</source>
        <translation>要退出你的 ChatGPT 账户吗？

MidiPilot 将停止使用你的 ChatGPT 套餐，登录授权会被撤销并从本机移除。你的 OpenAI API 密钥不受影响。</translation>
    </message>
    <message>
        <source>Signing out...</source>
        <translation>正在退出登录…</translation>
    </message>
    <message>
        <source>Signing in with ChatGPT is not available on this system: it needs the system&apos;s signature check for OpenAI&apos;s sign-in, which this platform does not provide. Use an OpenAI API key instead.</source>
        <translation>此系统不支持使用 ChatGPT 登录：它需要系统对 OpenAI 登录进行签名校验，而此平台不提供。请改用 OpenAI API 密钥。</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan instead of an API key. Eligible usage counts toward your plan.</source>
        <translation>使用你的 ChatGPT 套餐，而不是 API 密钥。符合条件的用量会计入你的套餐。</translation>
    </message>
    <message>
        <source>Waiting for your browser... Finish signing in on the ChatGPT page, then return here.</source>
        <translation>正在等待你的浏览器… 请在 ChatGPT 页面完成登录，然后回到这里。</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired or was disconnected. Sign in again to keep using your plan, or use your OpenAI API key.</source>
        <translation>你的 ChatGPT 登录已过期或已断开。请重新登录以继续使用套餐，或使用 OpenAI API 密钥。</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin - or use your OpenAI API key instead.</source>
        <translation>此 ChatGPT 账户或工作区无法在 MidiEditor AI 中使用其套餐。请检查套餐，或询问工作区管理员 — 也可以改用 OpenAI API 密钥。</translation>
    </message>
    <message>
        <source>Signed in with ChatGPT. MidiPilot uses your ChatGPT plan.</source>
        <translation>已使用 ChatGPT 登录。MidiPilot 将使用你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>Signed-in ChatGPT account</source>
        <translation>已登录的 ChatGPT 账户</translation>
    </message>
    <message>
        <source>Plan usage: granted</source>
        <translation>套餐用量：已授权</translation>
    </message>
    <message>
        <source>Plan usage: not granted - MidiPilot can&apos;t use your plan until you allow it.</source>
        <translation>套餐用量：未授权 — 在你允许之前，MidiPilot 无法使用你的套餐。</translation>
    </message>
    <message>
        <source>The usage available to MidiEditor AI on your plan is used up for now. Manage usage in your ChatGPT settings, try the plan again later, or use your OpenAI API key.</source>
        <translation>MidiEditor AI 在你的套餐上可用的用量目前已用完。请在 ChatGPT 设置中管理用量、稍后重试套餐，或使用 OpenAI API 密钥。</translation>
    </message>
    <message>
        <source>Models: not loaded yet - &lt;a href=&quot;refresh&quot;&gt;Load from your plan&lt;/a&gt;</source>
        <translation>模型：尚未加载 — &lt;a href=&quot;refresh&quot;&gt;从你的套餐加载&lt;/a&gt;</translation>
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
        <translation>模型：来自你的 ChatGPT 套餐的 %1 个，更新于 %2 — &lt;a href=&quot;refresh&quot;&gt;刷新&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Used by MidiEditor AI today: %1. This week: %2.</source>
        <translation>MidiEditor AI 今日已用：%1。本周：%2。</translation>
    </message>
    <message numerus="yes">
        <source>%1 request(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 token(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <translation type="unfinished">
            <numerusform></numerusform>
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
        <translation>此应用中的合规用量会使用你的 ChatGPT 套餐。请在 ChatGPT 设置中管理用量。</translation>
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
        <translation>ChatGPT 套餐 — 你的登录已过期。请在 设置 &gt; MidiPilot AI 中重新登录。</translation>
    </message>
    <message>
        <source>ChatGPT plan - not signed in. Sign in with ChatGPT in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 未登录。请在 设置 &gt; MidiPilot AI 中通过 ChatGPT 登录。</translation>
    </message>
    <message>
        <source>Sign-in was cancelled.</source>
        <translation>登录已取消。</translation>
    </message>
    <message>
        <source>Couldn&apos;t save your ChatGPT sign-in on this computer. You may need to sign in again after restarting MidiEditor AI.</source>
        <translation>无法在本机保存你的 ChatGPT 登录。重启 MidiEditor AI 后可能需要重新登录。</translation>
    </message>
    <message>
        <source>The ChatGPT sign-in service couldn&apos;t renew your session right now (HTTP %1). Your sign-in is kept; please try again in a moment.</source>
        <translation>ChatGPT 登录服务目前无法续期你的会话（HTTP %1）。你的登录已保留；请稍后再试。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT is not available on this system.</source>
        <translation>此系统不支持通过 ChatGPT 登录。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service. Check your connection and try again.</source>
        <translation>无法连接 ChatGPT 登录服务。请检查网络连接后重试。</translation>
    </message>
    <message>
        <source>Sign-in timed out. Please try again.</source>
        <translation>登录超时。请重试。</translation>
    </message>
    <message>
        <source>Couldn&apos;t open your web browser for the sign-in.</source>
        <translation>无法打开浏览器进行登录。</translation>
    </message>
    <message>
        <source>Sign-in did not complete (%1). Please try again.</source>
        <translation>登录未完成（%1）。请重试。</translation>
    </message>
    <message>
        <source>Sign-in could not be completed safely. Please try again.</source>
        <translation>登录无法安全完成。请重试。</translation>
    </message>
    <message>
        <source>Sign-in could not be completed. Please try again.</source>
        <translation>登录未能完成。请重试。</translation>
    </message>
    <message>
        <source>Sign-in did not return a lasting session. Please try again.</source>
        <translation>登录未返回持久会话。请重试。</translation>
    </message>
    <message>
        <source>Sign-in could not be verified. Please try again.</source>
        <translation>无法验证登录。请重试。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service (network error). Please try again.</source>
        <translation>无法连接 ChatGPT 登录服务（网络错误）。请重试。</translation>
    </message>
</context>
<context>
    <name>ChatGptResponses</name>
    <message>
        <source>ChatGPT plan usage is temporarily unavailable. Please try again in a moment.</source>
        <translation>ChatGPT 套餐用量暂时不可用。请稍后再试。</translation>
    </message>
    <message>
        <source>unknown capability</source>
        <translation>未知能力</translation>
    </message>
    <message>
        <source>Rate limit reached for the ChatGPT plan. Please wait a moment and try again.</source>
        <translation>已达到 ChatGPT 套餐的速率限制。请稍候再试。</translation>
    </message>
    <message>
        <source>The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). Please try again in a moment.</source>
        <translation>ChatGPT 套餐服务繁忙或暂时不可用（HTTP %1）。请稍后重试。</translation>
    </message>
    <message>
        <source>The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.</source>
        <translation>ChatGPT 套餐服务在回答中途失败（%1，HTTP 500）。请重试。</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1).</source>
        <translation>ChatGPT 套餐请求失败（HTTP %1）。</translation>
    </message>
    <message>
        <source>ChatGPT plan request failed (HTTP %1): %2</source>
        <translation>ChatGPT 套餐请求失败（HTTP %1）：%2</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed.</source>
        <translation>ChatGPT 套餐回答失败。</translation>
    </message>
    <message>
        <source>The ChatGPT plan answer failed: %1</source>
        <translation>ChatGPT 套餐回答失败：%1</translation>
    </message>
    <message>
        <source>The ChatGPT plan stream was interrupted before it completed (connection closed).</source>
        <translation>ChatGPT 套餐数据流在完成前被中断（连接已关闭）。</translation>
    </message>
    <message>
        <source>ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in your ChatGPT settings, or switch MidiPilot to your OpenAI API key.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - this account or workspace can&apos;t use its plan in MidiEditor AI (check your plan, or ask your workspace admin). You can switch to an OpenAI API key.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Remove the attachment and try again.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1. Pick another model.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - not supported for this request: %1.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan - your sign-in has expired. Sign in again in Settings &gt; MidiPilot AI.</source>
        <translation>ChatGPT 套餐 — 你的登录已过期。请在 设置 &gt; MidiPilot AI 中重新登录。</translation>
    </message>
</context>
<context>
    <name>CollabChatWidget</name>
    <message>
        <source>No chat yet. Type a message to start the conversation.</source>
        <translation>暂无聊天。输入消息以开始对话。</translation>
    </message>
    <message>
        <source>Type a message — Enter to send</source>
        <translation>输入消息 — 回车发送</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>发送</translation>
    </message>
    <message>
        <source>No live session. Start or join one to chat.</source>
        <translation>没有实时会话。请启动或加入一个会话以聊天。</translation>
    </message>
</context>
<context>
    <name>CollabHistoryWidget</name>
    <message>
        <source>just now</source>
        <translation>刚刚</translation>
    </message>
    <message>
        <source>Show only my commits</source>
        <translation>仅显示我的提交</translation>
    </message>
    <message>
        <source>Hide commits from other authors. Useful in busy sessions to focus on your own contributions.</source>
        <translation>隐藏其他作者的提交。在繁忙会话中有助于专注于自己的贡献。</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>作者</translation>
    </message>
    <message>
        <source>When</source>
        <extracomment>column header: when the entry was made (date and time)</extracomment>
        <translation>时间</translation>
    </message>
    <message>
        <source>Message</source>
        <translation>说明</translation>
    </message>
    <message>
        <source>Hash</source>
        <translation>哈希</translation>
    </message>
    <message>
        <source>Collaboration features are disabled.
Enable them in Settings → Collaboration.</source>
        <translation>协作功能已禁用。
请在 设置 → 协作 中启用。</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>This file is not initialized for collaboration yet.

Use File → Collaboration → Initialize for this file…
to start tracking changes here.</source>
        <translation>此文件尚未初始化为协作模式。

请使用 文件 → 协作 → 为此文件初始化…
在此开始跟踪更改。</translation>
    </message>
    <message>
        <source>No commits yet.</source>
        <translation>尚无提交。</translation>
    </message>
    <message>
        <source>Machine ID: %1</source>
        <translation>机器 ID：%1</translation>
    </message>
    <message>
        <source>Click to copy full hash:
%1</source>
        <translation>点击复制完整哈希：
%1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>第 %1 小节</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>第 %1–%2 小节</translation>
    </message>
    <message>
        <source>Tick range: %1–%2
Added: %3   Removed: %4   Modified: %5

Click to select these events on the piano roll.</source>
        <translation>tick 范围：%1–%2
新增：%3   移除：%4   修改：%5

点击可在钢琴卷帘中选择这些事件。</translation>
    </message>
    <message>
        <source>No commits by %1 in this file&apos;s history.

Uncheck &quot;Show only my commits&quot; to see contributions from other peers.</source>
        <translation>此文件历史中没有 %1 的提交。

取消勾选“仅显示我的提交”即可查看其他协作者的贡献。</translation>
    </message>
    <message numerus="yes">
        <source>%n min ago</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n h ago</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n d ago</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>CollabSettingsWidget</name>
    <message>
        <source>Collaboration</source>
        <translation>协作</translation>
    </message>
    <message>
        <source>Collaboration features let you exchange named change-sets (&quot;PRs&quot;) with other MidiEditor users — GitHub-style. Phase 1 ships as file-bundle exchange (no network required); transport over P2P is planned for a later phase.&lt;br&gt;&lt;br&gt;&lt;b&gt;This feature is fully opt-in.&lt;/b&gt; Enabling it here unlocks the menu entries; nothing is written next to your MIDI files until you explicitly click &quot;Initialize for collaboration&quot; on a specific file.</source>
        <translation>协作功能让你与其他 MidiEditor 用户交换命名的变更集（“PR”）— 类似 GitHub。第一阶段以文件包形式交换（无需网络）；基于 P2P 的传输计划在后续阶段实现。&lt;br&gt;&lt;br&gt;&lt;b&gt;此功能完全可选。&lt;/b&gt;在此启用后会解锁菜单项；在你对某个文件明确点击“为协作初始化”之前，不会在 MIDI 文件旁写入任何内容。</translation>
    </message>
    <message>
        <source>Enable collaboration features</source>
        <translation>启用协作功能</translation>
    </message>
    <message>
        <source>When off, no collaboration menu items appear, no signals are connected, and no sidecar files are written.</source>
        <translation>关闭时，不显示任何协作菜单项，不连接任何信号，也不会写入任何附属文件。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Your identity&lt;/b&gt;</source>
        <translation>&lt;b&gt;你的身份&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Your display name and a per-machine ID are attached to every PR you create. No keys, no certificates, no pairing phrase — same trust model as a Git patch.</source>
        <translation>你创建的每个 PR 都会附带显示名称和机器 ID。无需密钥、证书或配对短语 — 与 Git 补丁相同的信任模型。</translation>
    </message>
    <message>
        <source>Display name:</source>
        <translation>显示名称：</translation>
    </message>
    <message>
        <source>Your display name</source>
        <translation>你的显示名称</translation>
    </message>
    <message>
        <source>Machine ID:</source>
        <translation>机器 ID：</translation>
    </message>
    <message>
        <source>Regenerate</source>
        <translation>重新生成</translation>
    </message>
    <message>
        <source>Generate a new machine ID. Existing PRs you already created keep their old ID; new PRs use the new one. Use only if you cloned a VM or want a fresh identity.</source>
        <translation>生成新的机器 ID。你已创建的现有 PR 会保留旧 ID；新 PR 使用新 ID。仅在克隆了虚拟机或需要全新身份时使用。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Discord webhook (optional)&lt;/b&gt;</source>
        <translation>&lt;b&gt;Discord webhook（可选）&lt;/b&gt;</translation>
    </message>
    <message>
        <source>If set, every save will POST a Discord embed with the smart-paste token + bundle attachment to this URL. Peers in the channel can copy the token and paste it directly into MidiEditor (Ctrl+V).&lt;br&gt;Get one via Discord: &lt;i&gt;Server settings → Integrations → Webhooks&lt;/i&gt;.</source>
        <translation>设置后，每次保存都会向该 URL POST 一条包含智能粘贴令牌和 bundle 附件的 Discord embed。频道内的协作者可复制令牌并直接粘贴到 MidiEditor（Ctrl+V）。&lt;br&gt;获取方式：Discord &lt;i&gt;服务器设置 → 集成 → Webhook&lt;/i&gt;。</translation>
    </message>
    <message>
        <source>Webhook URL:</source>
        <translation>Webhook URL：</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>显示</translation>
    </message>
    <message>
        <source>Hide</source>
        <translation>隐藏</translation>
    </message>
    <message>
        <source>&lt;b&gt;Hosting&lt;/b&gt;</source>
        <translation>&lt;b&gt;托管&lt;/b&gt;</translation>
    </message>
    <message>
        <source>When you start a Live Session as host, save your file as a copy under &lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;name&amp;gt;_shared.mid&lt;/code&gt; first and edit the copy — your original stays untouched. Joining peers always work on a copy; this option gives the host the same safety net.</source>
        <translation>以主持人身份启动实时会话时，请先将文件保存为副本（&lt;code&gt;Documents/MidiEditor_AI/shared/&amp;lt;名称&amp;gt;_shared.mid&lt;/code&gt;）并编辑副本 — 你的原始文件保持不变。加入的协作者始终在副本上工作；此选项为主持人提供同样的保护。</translation>
    </message>
    <message>
        <source>Work on a copy when hosting (keeps the original safe)</source>
        <translation>托管时在副本上工作（保护原始文件）</translation>
    </message>
    <message>
        <source>On by default. Turn off if you want hosting to edit your original file directly (matches the pre-2026-05-07 behaviour).</source>
        <translation>默认开启。若希望托管时直接编辑原始文件（与 2026-05-07 之前的行为一致），请关闭。</translation>
    </message>
    <message>
        <source>&lt;b&gt;WAN Live Session — rendezvous&lt;/b&gt;</source>
        <translation>&lt;b&gt;互联网实时会话 — 会合服务&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Tiny stateless service that swaps a 4-character code for the WebRTC offer/answer. After the data channel opens it is no longer touched — your edits flow directly peer-to-peer over DTLS-encrypted WebRTC.&lt;br&gt;&lt;br&gt;&lt;b&gt;The bundled default URL is a shared Cloudflare Worker&lt;/b&gt; with the free-tier limit of ~250 sessions / day across all users of this build combined. Fine for casual use; for guilds / classrooms / heavy daily use deploy your own and paste its URL below. Setup walkthrough is in &lt;code&gt;cloudflare/README.md&lt;/code&gt; next to the source — Cloudflare&apos;s web UI deploy is ~5 minutes, no Node.js needed.</source>
        <translation>一种极简无状态服务，用 4 位代码换取 WebRTC 的 offer/answer。数据通道建立后即不再使用 — 你的编辑通过 DTLS 加密的 WebRTC 直接在点对点之间传输。&lt;br&gt;&lt;br&gt;&lt;b&gt;内置默认 URL 是共享的 Cloudflare Worker&lt;/b&gt;，免费额度约为本构建所有用户合计每天 250 个会话。日常轻度使用足够；公会/课堂/高频日常使用请自行部署并将 URL 粘贴到下方。部署步骤见源码旁的 &lt;code&gt;cloudflare/README.md&lt;/code&gt; — Cloudflare 网页部署约 5 分钟，无需 Node.js。</translation>
    </message>
    <message>
        <source>Rendezvous URL:</source>
        <translation>会合 URL：</translation>
    </message>
    <message>
        <source>ICE timeout (ms):</source>
        <translation>ICE 超时（毫秒）：</translation>
    </message>
    <message>
        <source>How long to wait for ICE candidate gathering before publishing the offer/answer. Default 8000 ms. Lower for faster connect on healthy networks; raise on slow / firewalled networks where STUN takes longer.</source>
        <translation>发布 offer/answer 前等待 ICE 候选收集的时间。默认 8000 毫秒。网络良好时可调低以加快连接；网络缓慢/受限、STUN 较慢时调高。</translation>
    </message>
    <message>
        <source>Auto-reconnect on transport failure</source>
        <translation>传输失败时自动重连</translation>
    </message>
    <message>
        <source>If enabled, the WAN session will automatically retry up to N times when the data channel fails (e.g. transient network blip). Host gets a NEW rendezvous code on each retry; peer reuses the old code (may need a fresh one).</source>
        <translation>启用后，当数据通道失败（例如网络瞬时抖动）时，互联网会话会自动重试最多 N 次。主持人每次重试都会得到新的会合码；协作者沿用旧码（可能需要新码）。</translation>
    </message>
    <message>
        <source>Max retry attempts:</source>
        <translation>最大重试次数：</translation>
    </message>
    <message>
        <source>Test connection</source>
        <translation>测试连接</translation>
    </message>
    <message>
        <source>Pairs two WebRTC transports in this process via the configured rendezvous, then connects them through local-network host candidates (no STUN required). Verifies rendezvous reachability and that the local WebRTC + DTLS stack is functional. It does NOT test STUN servers or your NAT — only an actual two-machine session can do that.</source>
        <translation>在本进程内通过所配置的会合服务配对两个 WebRTC 传输，然后通过本地网络主机候选连接它们（无需 STUN）。可验证会合服务可达性以及本地 WebRTC + DTLS 栈是否正常。它不会测试 STUN 服务器或你的 NAT — 只有真实的两台机器会话才能做到。</translation>
    </message>
    <message>
        <source>End your live session before running the connection test — the test would close the active data channel.</source>
        <translation>运行连接测试前请先结束实时会话 — 测试会关闭当前数据通道。</translation>
    </message>
    <message>
        <source>Exercises the rendezvous + WebRTC stack with two transports paired in this process. Rendezvous reachability is meaningful here, but the in-process loopback can fail on routers without NAT hairpinning while real two-PC sessions still work — the test surfaces that as an Inconclusive result rather than Failed.</source>
        <translation>在本进程内配对两个传输，以检验会合服务 + WebRTC 栈。会合可达性在此有意义，但在没有 NAT 回环的路由器上，进程内环回可能失败，而真实两台电脑的会话仍可工作 — 测试会将此标记为“无定论”而非“失败”。</translation>
    </message>
    <message>
        <source>Not run yet.</source>
        <translation>尚未运行。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Collaboration logging&lt;/b&gt;</source>
        <translation>&lt;b&gt;协作日志&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Turn this on while reproducing a session issue (sync gap, disconnect, rendezvous error). Logs go to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. The general log level (Qt internals, MIDI engine, AI runner) is configured separately under &lt;i&gt;Settings → Logging&lt;/i&gt;.</source>
        <translation>复现会话问题（同步中断、断连、会合错误）时请开启此项。日志写入可执行文件旁的 &lt;i&gt;midieditor_ai.log&lt;/i&gt;。常规日志级别（Qt 内部、MIDI 引擎、AI 运行器）在 &lt;i&gt;设置 → 日志&lt;/i&gt; 中单独配置。</translation>
    </message>
    <message>
        <source>Enable verbose collaboration logging</source>
        <translation>启用详细协作日志</translation>
    </message>
    <message>
        <source>Adds the `midieditor.collab.*=true` rule on top of your global logging level — every collab category logs at every severity, everything else stays at the level you picked in Settings → Logging.</source>
        <translation>在全局日志级别之上添加 `midieditor.collab.*=true` 规则 — 所有协作类别按全部严重级别记录，其余内容保持你在 设置 → 日志 中选择的级别。</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>打开日志文件</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor or file viewer.</source>
        <translation>用默认文本编辑器或文件查看器打开 midieditor_ai.log。</translation>
    </message>
    <message>
        <source>Regenerate machine ID?</source>
        <translation>重新生成机器 ID？</translation>
    </message>
    <message>
        <source>This generates a new machine ID for any future PRs you create.

Existing PR bundles you&apos;ve already exported will keep their original ID. Other peers who recognize you by your old ID will see new PRs as coming from a new (untrusted) machine.

Continue?</source>
        <translation>这将为你今后创建的所有 PR 生成新的机器 ID。

你已导出的现有 PR bundle 会保留原始 ID。通过旧 ID 认识你的其他协作者会将新 PR 视为来自一台新的（不受信任的）机器。

继续？</translation>
    </message>
    <message>
        <source>Testing…</source>
        <translation>正在测试…</translation>
    </message>
    <message>
        <source>Starting…</source>
        <translation>正在启动…</translation>
    </message>
    <message>
        <source>Connection works.</source>
        <translation>连接正常。</translation>
    </message>
    <message>
        <source>Connection works, slower than expected.</source>
        <translation>连接正常，但比预期慢。</translation>
    </message>
    <message>
        <source>Test inconclusive — real two-PC sessions may still work.</source>
        <translation>测试无定论 — 真实的两台电脑会话可能仍然可用。</translation>
    </message>
    <message>
        <source>Connection failed: %1</source>
        <translation>连接失败：%1</translation>
    </message>
    <message>
        <source>code:        %1</source>
        <translation>代码：       %1</translation>
    </message>
    <message>
        <source>rendezvous:  %1 ms</source>
        <translation>会合：       %1 毫秒</translation>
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
        <translation>总计：       %1 毫秒</translation>
    </message>
    <message>
        <source>failed at:   %1</source>
        <translation>失败于：     %1</translation>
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
会合服务正常，但进程内 WebRTC 环回
未完成。测试在同一台机器上运行两个传输，
通过本地网络主机候选连接它们 —
Windows 防火墙、杀毒软件或其他
端点防护产品阻止本应用的进程间 UDP 是最常见的原因。
→ 真实互联网会话使用不同的网络路径，
  因此可能仍然可用 —
  可在一台电脑上托管、在另一台上加入来验证。
  若想让进程内测试通过，
  请在防火墙中允许本应用的 UDP 流量。</translation>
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
会合 URL 在浏览器中可访问，但本应用
无法访问 — 这是典型的“静默防火墙拦截”
特征：出站 HTTPS 被丢弃且没有“允许此应用”提示。
可尝试两件事：
  1) Windows 安全中心 → 防火墙和网络保护 →
     “允许应用通过防火墙” → 添加 MidiEditorAI.exe
     （专用 + 公用都勾选）。
  2) 若安装了第三方杀毒软件（Bitdefender、Norton、
     Kaspersky 等），请为该 .exe 添加例外。
浏览器小技巧：在浏览器中打开上面的 URL。若
浏览器显示 JSON 而此测试失败，几乎可以
确定是专门针对该 .exe 的出站拦截。</translation>
    </message>
    <message>
        <source>
Rendezvous service unreachable. Check the URL in
Settings → Collaboration → WAN Live Session — rendezvous,
or your firewall / proxy if the URL is correct.</source>
        <translation>
会合服务不可达。请检查
设置 → 协作 → 互联网实时会话 — 会合 中的 URL，
若 URL 正确，请检查防火墙/代理。</translation>
    </message>
    <message>
        <source>
Test exceeded its overall budget. If your network is
slow, raise ICE timeout in the WAN Live Session section
above and try again.</source>
        <translation>
测试超出总时限。如果网络较慢，
请调高上方互联网实时会话部分的
ICE 超时后重试。</translation>
    </message>
</context>
<context>
    <name>CompleteMidiSetupDialog</name>
    <message>
        <source>No Sound?</source>
        <translation>没有声音？</translation>
    </message>
    <message>
        <source>&lt;h1&gt;Complete MIDI Setup&lt;/h1&gt;</source>
        <translation>&lt;h1&gt;完成 MIDI 设置&lt;/h1&gt;</translation>
    </message>
    <message>
        <source>It appears that you did not complete your midi setup!</source>
        <translation>看起来你还没有完成 MIDI 设置！</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Output is not connected&lt;/h3&gt;&lt;p&gt;In order to play your music, you have to connect MidiEditor to a midi device (on your computer or externally) which can play your sounds.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;输出未连接&lt;/h3&gt;&lt;p&gt;要播放音乐，你需要将 MidiEditor 连接到一个能够播放声音的 MIDI 设备（本机或外接）。&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Input is not connected&lt;/h3&gt;&lt;p&gt;In order to record music, MidiEditor must be connected to a midi device that you will record music on.&lt;/br&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;输入未连接&lt;/h3&gt;&lt;p&gt;要录制音乐，MidiEditor 必须连接到你要用于录制音乐的 MIDI 设备。&lt;/br&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;Please refer to the manual for further instructions.&lt;p/&gt;</source>
        <translation>&lt;p&gt;请参阅使用手册获取进一步说明。&lt;p/&gt;</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
</context>
<context>
    <name>ComposeFrame</name>
    <message>
        <source>None</source>
        <comment>drum kit</comment>
        <translation type="unfinished">无</translation>
    </message>
    <message>
        <source>Standard</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Room</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Power</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Jazz</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orchestra</source>
        <comment>drum kit</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>auto</source>
        <comment>meter or key: the model chooses</comment>
        <translation type="unfinished">自动</translation>
    </message>
    <message>
        <source>Brush</source>
        <comment>drum kit</comment>
        <extracomment>the drum kit played with brushes (General MIDI&apos;s &quot;Brush&quot; kit)</extracomment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ControlChangeSettingsWidget</name>
    <message>
        <source>Control Changes</source>
        <translation>控制器变化</translation>
    </message>
    <message>
        <source>Edit the names of Control Change (CC) messages.</source>
        <translation>编辑控制器变化（CC）消息的名称。</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>清除配置</translation>
    </message>
    <message>
        <source>Reset to default names</source>
        <translation>重置为默认名称</translation>
    </message>
    <message>
        <source>CC #</source>
        <translation>CC #</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名称</translation>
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
        <translation>MidiPilot 创作器已在小节上工作（生成或挑选）— 请先完成它。</translation>
    </message>
    <message>
        <source>No document or no bars to write.</source>
        <translation>没有文档或没有可写入的小节。</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>正在生成 — 请先等待完成。</translation>
    </message>
    <message>
        <source>The meter changes inside these bars (at bar %1) - write the bars before and after the change separately.</source>
        <translation>这些小节内部拍号有变化（第 %1 小节）— 请分别写入变化前后的小节。</translation>
    </message>
    <message>
        <source>The bars before bar %1 cannot be the model&apos;s prompt: %2</source>
        <translation>第 %1 小节之前的小节不能作为模型的提示：%2</translation>
    </message>
    <message>
        <source>Nothing plays before or in bar %1 - name the channels to write (a new track: add_instrument_track first), or compose something new in the MidiCreator tab or the Song Plan.</source>
        <translation>在第 %1 小节之前及该小节内没有任何演奏 — 请指定要写入的通道（新轨道：请先使用 add_instrument_track），或在 MidiCreator 标签页或歌曲规划中创作新内容。</translation>
    </message>
    <message numerus="yes">
        <source>No track of the document plays the channel(s) %1 - nothing could be written there.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The MIDI model writes bars %1-%2 (%3) - %4...</source>
        <translation>MIDI 模型正在写入第 %1-%2 小节（%3）— %4…</translation>
    </message>
    <message>
        <source>MidiPilot (Creator)</source>
        <translation>MidiPilot（创作器）</translation>
    </message>
    <message>
        <source>The model returned no variants.</source>
        <translation>模型未返回任何变体。</translation>
    </message>
    <message>
        <source>New variants could not be made (%1) - the earlier ones are on offer again.</source>
        <translation>无法生成新变体（%1）— 之前的变体会再次提供。</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>文档已关闭。</translation>
    </message>
    <message>
        <source>new bars</source>
        <translation>新小节</translation>
    </message>
    <message>
        <source>&lt;b&gt;MidiPilot Creator: %1&lt;/b&gt; - bars %2-%3 (%4)%5. Listen to the variants, then use one or keep none.</source>
        <translation>&lt;b&gt;MidiPilot 创作器：%1&lt;/b&gt; — 第 %2-%3 小节（%4）%5。请试听变体，然后采用一个或不保留。</translation>
    </message>
    <message>
        <source>, composed new (nothing plays before)</source>
        <translation>，全新创作（之前没有演奏）</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document - MidiPilot hears which one.</source>
        <translation>将选中的变体保留在文档中 — MidiPilot 会得知是哪一个。</translation>
    </message>
    <message>
        <source>Keeps the selected variant in the document; more runs then write the bars it leaves empty at the end - MidiPilot hears which one.</source>
        <translation>将选中的变体保留在文档中；随后更多生成会补写它结尾留下的空白小节 — MidiPilot 会得知是哪一个。</translation>
    </message>
    <message>
        <source>Keep None</source>
        <translation>不保留</translation>
    </message>
    <message>
        <source>Takes the variant back out: the bars are as they were. MidiPilot hears that none was kept.</source>
        <translation>将变体撤回：小节恢复原样。MidiPilot 会得知未保留任何变体。</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting and the selected one stays in the bars for listening. &quot;Show Pick Window&quot; (right-click the piano roll&apos;s ruler) opens it again; Keep None or MidiPilot&apos;s Stop ends the pick.</source>
        <translation>隐藏此窗口 — 变体继续等待，选中的变体留在小节中供试听。右键点击钢琴卷帘的标尺并选择「显示选择窗口」可再次打开；「不保留」或 MidiPilot 的「停止」会结束选择。</translation>
    </message>
    <message>
        <source>Pick a Variant - MidiPilot Creator</source>
        <translation>选择变体 — MidiPilot 创作器</translation>
    </message>
    <message>
        <source>The variants keep waiting for your pick - right-click the piano roll&apos;s ruler: Show Pick Window. Keep None there, or Stop in MidiPilot, ends the pick.</source>
        <translation>变体仍在等待你的挑选 — 右键点击钢琴卷帘的标尺：显示选择窗口。在那里选择「不保留」，或在 MidiPilot 中点击「停止」，即可结束选择。</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (v%4)</source>
        <translation>%1 创作器：第 %2-%3 小节（v%4）</translation>
    </message>
    <message>
        <source>No variants wait for a pick.</source>
        <translation>没有变体在等待挑选。</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>没有变体 %1。</translation>
    </message>
    <message>
        <source>The document&apos;s meter changed since the variants were made - they no longer fit bars %1-%2. Keep None, then ask again for the bars as they are now.</source>
        <translation>自变体生成以来文档的拍号已改变 — 它们不再适合第 %1-%2 小节。请选择「不保留」，然后按当前状态重新请求这些小节。</translation>
    </message>
    <message>
        <source>v%1 has nothing for the written channels - pick another one.</source>
        <translation>v%1 没有已写入通道所需的内容 — 请另选一个。</translation>
    </message>
    <message>
        <source>v%1 is kept; it stops before bar %2. The MIDI model continues it from there and writes bars %2-%3 (%4)...</source>
        <translation>已保留 v%1；它停在第 %2 小节之前。MIDI 模型会从那里续写，并写入第 %2-%3 小节（%4）…</translation>
    </message>
    <message>
        <source>%1 Creator: bars %2-%3 (end, v%4)</source>
        <translation>%1 创作器：第 %2-%3 小节（结尾，v%4）</translation>
    </message>
    <message>
        <source>%1 Creator: remove empty track</source>
        <translation>%1 创作器：移除空轨道</translation>
    </message>
    <message>
        <source>The MIDI model writes new variants for bars %1-%2...</source>
        <translation>MIDI 模型正在为第 %1-%2 小节写入新变体…</translation>
    </message>
    <message numerus="yes">
        <source>MidiPilot&apos;s Creator stopped: the empty track(s) %1 made for this part were removed again (Undo brings them back).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>the voices the model writes for</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model writes about %n bar(s) per run for %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>the model continues every instrument that plays before the bars (%1), not only the written channels, and writes about %n bar(s) of that per run</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many: %1, and a range is written in at most %2. Ask for %3, then for the next bars from there.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) are too many for one run: %1. Ask for %2, then for the next bars from there.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %1 of these %n bar(s): after you use a variant, more runs continue it to bar %2.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>CreatorTools</name>
    <message>
        <source>%1 Creator: new track - %2</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsDialog</name>
    <message>
        <source>Delete Overlaps</source>
        <translation>删除重叠</translation>
    </message>
    <message>
        <source>Delete Mode</source>
        <translation>删除模式</translation>
    </message>
    <message>
        <source>Delete Overlaps (Mono)</source>
        <translation>删除重叠（单音）</translation>
    </message>
    <message>
        <source>Delete Overlaps (Poly)</source>
        <translation>删除重叠（复音）</translation>
    </message>
    <message>
        <source>Delete Doubles</source>
        <translation>删除重复</translation>
    </message>
    <message>
        <source>Boundary Options</source>
        <translation>边界选项</translation>
    </message>
    <message>
        <source>Respect track boundaries</source>
        <translation>遵循轨道边界</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same track.
When unchecked: Process overlaps across all selected tracks.</source>
        <translation>勾选：仅处理同一轨道内的重叠。
不勾选：处理所有所选轨道之间的重叠。</translation>
    </message>
    <message>
        <source>Respect channel boundaries</source>
        <translation>遵循通道边界</translation>
    </message>
    <message>
        <source>When checked: Only process overlaps within the same MIDI channel.
When unchecked: Process overlaps across all channels.</source>
        <translation>勾选：仅处理同一 MIDI 通道内的重叠。
不勾选：处理所有通道之间的重叠。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>Removes overlapping notes of the same pitch. When notes of the same pitch overlap, longer notes are preserved and shorter overlapping notes are removed or shortened. This is useful for cleaning up duplicate notes or notes hidden under long sustains.</source>
        <translation>移除同音高的重叠音符。当同音高音符重叠时，保留较长的音符，移除或缩短较短的重叠音符。适用于清理重复音符或被长音掩盖的音符。</translation>
    </message>
    <message>
        <source>Makes the part monophonic by shortening all overlapping notes regardless of pitch. No two notes will overlap after this operation. This is useful for preparing parts for monophonic synthesizers or removing unwanted overlaps in solo lines.</source>
        <translation>通过缩短所有重叠音符（不论音高）使该声部变为单音。此操作后不会有两个音符重叠。适用于为单音合成器准备声部，或移除独奏线条中不需要的重叠。</translation>
    </message>
    <message>
        <source>Removes notes that are exact duplicates (same pitch, start time, end time, and duration). This is useful for cleaning up accidentally duplicated notes or MIDI recording artifacts.</source>
        <translation>移除完全重复的音符（音高、起始时间、结束时间和时值均相同）。适用于清理意外重复的音符或 MIDI 录制残留。</translation>
    </message>
</context>
<context>
    <name>DeleteOverlapsTool</name>
    <message>
        <source>Delete overlaps (mono)</source>
        <translation>删除重叠（单音）</translation>
    </message>
    <message>
        <source>Delete overlaps (poly)</source>
        <translation>删除重叠（复音）</translation>
    </message>
    <message>
        <source>Delete doubles</source>
        <translation>删除重复</translation>
    </message>
</context>
<context>
    <name>DownloadSoundFontDialog</name>
    <message>
        <source>FFXIV Bard SoundFont (C3-C6 Fixed)</source>
        <translation>FFXIV 诗人音色库（C3-C6 修正版）</translation>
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
        <translation>FFXIV 诗人音色库（标准版）</translation>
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
        <translation>MS Basic v2.0（未压缩）</translation>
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
        <translation>MS Basic（未压缩）</translation>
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
        <translation>MuseScore_General（未压缩）</translation>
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
        <translation>下载音色库</translation>
    </message>
    <message>
        <source>Select a SoundFont to download and install automatically.
Files will be saved to the soundfonts folder.</source>
        <translation>选择要自动下载并安装的音色库。
文件将保存到 soundfonts 文件夹。</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名称</translation>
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
        <translation>显示旧版音色库</translation>
    </message>
    <message>
        <source>Find More Online...</source>
        <translation>在线查找更多…</translation>
    </message>
    <message>
        <source>Download Selected</source>
        <translation>下载所选</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Already Downloaded</source>
        <translation>已下载</translation>
    </message>
    <message>
        <source>This SoundFont is already downloaded.</source>
        <translation>此音色库已经下载。</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>Could not create file for writing:
%1</source>
        <translation>无法创建用于写入的文件：
%1</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下载 %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下载</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>下载失败</translation>
    </message>
    <message>
        <source>Could not write to file:
%1

%2</source>
        <translation>无法写入文件：
%1

%2</translation>
    </message>
    <message>
        <source>Failed to download SoundFont: %1</source>
        <translation>下载音色库失败：%1</translation>
    </message>
    <message>
        <source>Extraction Complete</source>
        <translation>解压完成</translation>
    </message>
    <message>
        <source>ZIP file extracted successfully. Proceeding to add SoundFont.</source>
        <translation>ZIP 文件解压成功。正在继续添加音色库。</translation>
    </message>
    <message>
        <source>Extraction Failed</source>
        <translation>解压失败</translation>
    </message>
    <message>
        <source>Downloaded the ZIP, but could not extract the SF2 file automatically. You may need to unzip it manually.</source>
        <translation>已下载 ZIP，但无法自动解压出 SF2 文件。你可能需要手动解压。</translation>
    </message>
    <message>
        <source>Download Complete</source>
        <translation>下载完成</translation>
    </message>
    <message>
        <source>SoundFont saved successfully and added to your configuration.</source>
        <translation>音色库已成功保存并添加到你的配置。</translation>
    </message>
    <message>
        <source>%1 (Downloaded)</source>
        <translation type="unfinished"></translation>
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
        <translation>移动事件</translation>
    </message>
</context>
<context>
    <name>EventTool</name>
    <message numerus="yes">
        <source>Paste %n event(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Paste %n event(s) from shared clipboard</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto another channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 个音色切换事件未粘贴到其他通道 — 通道会保留其音色</numerusform>
        </translation>
    </message>
    <message>
        <source>All pasted notes are already present here - nothing pasted</source>
        <translation>所有粘贴的音符在此已存在 — 未粘贴任何内容</translation>
    </message>
    <message numerus="yes">
        <source>Pasted %n event(s) (%1 skipped)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n already-present note(s)</source>
        <comment>Pasted %n event(s) (%1 skipped)</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not pasted onto the edit channel - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 个音色切换事件未粘贴到编辑通道 — 通道会保留其音色</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to track %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Copy %n event(s) to channel %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>EventWidget</name>
    <message>
        <source>Property</source>
        <translation>属性</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>值</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Midi Event</source>
        <translation>MIDI 事件</translation>
    </message>
    <message>
        <source>Channel Pressure Event</source>
        <translation>通道压力事件</translation>
    </message>
    <message>
        <source>Control Change Event</source>
        <translation>控制器变化事件</translation>
    </message>
    <message>
        <source>Key Pressure Event</source>
        <translation>键压事件</translation>
    </message>
    <message>
        <source>Key Signature Event</source>
        <translation>调号事件</translation>
    </message>
    <message>
        <source>Note On/Off Event</source>
        <translation>音符开/关事件</translation>
    </message>
    <message>
        <source>Pitch Bend Event</source>
        <translation>弯音事件</translation>
    </message>
    <message>
        <source>Program Change Event</source>
        <translation>音色切换事件</translation>
    </message>
    <message>
        <source>Sysex Event</source>
        <translation>SysEx 事件</translation>
    </message>
    <message>
        <source>Text Event</source>
        <translation>文本事件</translation>
    </message>
    <message>
        <source>Time Signature Event</source>
        <translation>拍号事件</translation>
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
        <translation>键</translation>
    </message>
    <message>
        <source>Off Tick</source>
        <translation>结束 tick</translation>
    </message>
    <message>
        <source>Duration</source>
        <translation>时值</translation>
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
        <translation>数据</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>文本</translation>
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
        <translation>轨道</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Tempo Change Event</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited on tick</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited off tick</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited duration</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited channel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited control</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited note</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>已编辑力度</translation>
    </message>
    <message>
        <source>Edited program</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited data</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited tempo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited type</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited text</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited numerator</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited denominator</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited track</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edited event</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>EventWidgetDelegate</name>
    <message>
        <source>The data must not contain byte 0xF7 (End of SysEx)</source>
        <translation>数据不能包含字节 0xF7（SysEx 结束）</translation>
    </message>
    <message>
        <source>The entered type refers to known Meta Event (%1)</source>
        <extracomment>%1 is the event type&apos;s name as the MIDI file names it (English, e.g. &quot;Text Event&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
</context>
<context>
    <name>ExplodeChordsDialog</name>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>将和弦拆分为轨道</translation>
    </message>
    <message>
        <source>Chord Detection Strategy</source>
        <translation>和弦识别策略</translation>
    </message>
    <message>
        <source>Same start tick</source>
        <translation>相同起始 tick</translation>
    </message>
    <message>
        <source>Same start tick &amp; note length</source>
        <translation>相同起始 tick 和音符长度</translation>
    </message>
    <message>
        <source>How to identify which notes belong to the same chord</source>
        <translation>如何判断哪些音符属于同一个和弦</translation>
    </message>
    <message>
        <source>Grouping Mode</source>
        <translation>分组方式</translation>
    </message>
    <message>
        <source>Group equal parts (voices) into tracks</source>
        <translation>将等量声部归为一组并分配到轨道</translation>
    </message>
    <message>
        <source>Each chord into separate track</source>
        <translation>每个和弦单独一轨</translation>
    </message>
    <message>
        <source>All chords into single track</source>
        <translation>所有和弦放入单一轨道</translation>
    </message>
    <message>
        <source>How to organize the separated chord notes into new tracks</source>
        <translation>如何将拆分出的和弦音符组织到新轨道</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <source>Minimum simultaneous notes:</source>
        <translation>最少同时音符数：</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>选项</translation>
    </message>
    <message>
        <source>Insert new tracks at end of track list</source>
        <translation>在轨道列表末尾插入新轨道</translation>
    </message>
    <message>
        <source>When unchecked, new tracks are inserted directly below the source track</source>
        <translation>不勾选时，新轨道会直接插入到来源轨道下方</translation>
    </message>
    <message>
        <source>Keep original notes on source track</source>
        <translation>在来源轨道上保留原始音符</translation>
    </message>
    <message>
        <source>When checked, chord notes are copied instead of moved</source>
        <translation>勾选后，和弦音符会被复制而非移动</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>预览</translation>
    </message>
    <message>
        <source>Analysis: ...</source>
        <translation>正在分析……</translation>
    </message>
    <message>
        <source>No chords found matching the criteria.</source>
        <translation>未找到符合条件的和弦。</translation>
    </message>
    <message numerus="yes">
        <source>Found %n chord group(s) with up to %1.
Will create %2.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>Found %n chord group(s) with up to %1.</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n new track(s)</source>
        <comment>Will create %2.</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ExportDialog</name>
    <message>
        <source>Export Audio</source>
        <translation>导出音频</translation>
    </message>
    <message>
        <source>(no file)</source>
        <translation>（无文件）</translation>
    </message>
    <message>
        <source>Source: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>来源：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Duration: %1:%2</source>
        <translation>时长：%1:%2</translation>
    </message>
    <message>
        <source>Exporting: &lt;b&gt;Original SID&lt;/b&gt; (authentic Commodore 64 emulation)</source>
        <translation>正在导出：&lt;b&gt;原始 SID&lt;/b&gt;（原汁原味的 Commodore 64 模拟）</translation>
    </message>
    <message>
        <source>Range</source>
        <translation>范围</translation>
    </message>
    <message>
        <source>Full song</source>
        <translation>整首歌曲</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>所选范围</translation>
    </message>
    <message>
        <source>Custom range (measures):</source>
        <translation>自定义范围（小节）：</translation>
    </message>
    <message>
        <source>From: </source>
        <translation>起始： </translation>
    </message>
    <message>
        <source>To: </source>
        <translation>结束： </translation>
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
        <translation>质量：</translation>
    </message>
    <message>
        <source>OGG Quality:</source>
        <translation>OGG 质量：</translation>
    </message>
    <message>
        <source>Bitrate:</source>
        <translation>比特率：</translation>
    </message>
    <message>
        <source>128 kbps (small file)</source>
        <translation>128 kbps（文件较小）</translation>
    </message>
    <message>
        <source>192 kbps (recommended)</source>
        <translation>192 kbps（推荐）</translation>
    </message>
    <message>
        <source>256 kbps (high quality)</source>
        <translation>256 kbps（高质量）</translation>
    </message>
    <message>
        <source>320 kbps (maximum)</source>
        <translation>320 kbps（最高）</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>选项</translation>
    </message>
    <message>
        <source>Include reverb tail (2s after last note)</source>
        <translation>包含混响尾音（最后一个音符后 2 秒）</translation>
    </message>
    <message>
        <source>&lt;i&gt;No SoundFont set - add one in Settings &amp;gt; Midi I/O&lt;/i&gt;</source>
        <translation>&lt;i&gt;未设置音色库 — 请在 设置 &amp;gt; MIDI 输入/输出 中添加&lt;/i&gt;</translation>
    </message>
    <message>
        <source>SoundFont: %1</source>
        <translation>音色库：%1</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;i&gt;Rendered with the built-in FluidSynth and these SoundFonts - the selected MIDI output only plays live.&lt;/i&gt;</source>
        <translation>&lt;br&gt;&lt;i&gt;使用内置 FluidSynth 和这些音色库渲染 — 所选的 MIDI 输出仅用于实时播放。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Authentic SID render - no SoundFont needed&lt;/i&gt;</source>
        <translation>&lt;i&gt;原汁原味的 SID 渲染 — 无需音色库&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Export...</source>
        <translation>导出…</translation>
    </message>
    <message>
        <source>WAV — Uncompressed PCM (.wav)</source>
        <translation>WAV — 未压缩 PCM (.wav)</translation>
    </message>
    <message>
        <source>FLAC — Lossless Compressed (.flac)</source>
        <translation>FLAC — 无损压缩 (.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis — Lossy Compressed (.ogg)</source>
        <translation>OGG Vorbis — 有损压缩 (.ogg)</translation>
    </message>
    <message>
        <source>MP3 — Lossy Compressed (.mp3)</source>
        <translation>MP3 — 有损压缩 (.mp3)</translation>
    </message>
    <message>
        <source>Draft (16-bit, 22050 Hz)</source>
        <translation>草稿（16 位，22050 Hz）</translation>
    </message>
    <message>
        <source>CD Quality (16-bit, 44100 Hz)</source>
        <translation>CD 质量（16 位，44100 Hz）</translation>
    </message>
    <message>
        <source>Studio (24-bit, 48000 Hz)</source>
        <translation>录音室（24 位，48000 Hz）</translation>
    </message>
    <message>
        <source>Hi-Res (24-bit, 96000 Hz)</source>
        <translation>高解析（24 位，96000 Hz）</translation>
    </message>
    <message>
        <source>Estimated file size: ~%1</source>
        <translation>预计文件大小：约 %1</translation>
    </message>
    <message>
        <source>Invalid Range</source>
        <translation>范围无效</translation>
    </message>
    <message>
        <source>The first measure of the export range must not be after the last measure.</source>
        <translation>导出范围的起始小节不能晚于结束小节。</translation>
    </message>
    <message>
        <source>Add a SoundFont in Settings &gt; Midi I/O first</source>
        <translation>请先在 设置 &gt; MIDI 输入/输出 中添加音色库</translation>
    </message>
    <message>
        <source>Selection (Measure %1–%2, %3:%4–%5:%6)</source>
        <translation>所选范围（第 %1–%2 小节，%3:%4–%5:%6）</translation>
    </message>
    <message>
        <source>WAV Audio (*.wav)</source>
        <translation>WAV 音频 (*.wav)</translation>
    </message>
    <message>
        <source>FLAC Audio (*.flac)</source>
        <translation>FLAC 音频 (*.flac)</translation>
    </message>
    <message>
        <source>OGG Vorbis Audio (*.ogg)</source>
        <translation>OGG Vorbis 音频 (*.ogg)</translation>
    </message>
    <message>
        <source>MP3 Audio (*.mp3)</source>
        <translation>MP3 音频 (*.mp3)</translation>
    </message>
    <message>
        <source>All Files (*)</source>
        <translation>所有文件 (*)</translation>
    </message>
    <message numerus="yes">
        <source>SoundFont: %1 (+%n more)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVChannelFixer</name>
    <message>
        <source>No FFXIV instrument names detected. Track names must match FFXIV instruments (e.g. Piano, Flute, ElectricGuitarOverdriven, Snare Drum, etc.).</source>
        <translation>未检测到 FFXIV 乐器名称。轨道名称必须与 FFXIV 乐器匹配（例如 Piano、Flute、ElectricGuitarOverdriven、Snare Drum 等）。</translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation>（未命名）</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>No tracks in file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 and %2 more</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track %1 is not an FFXIV instrument - rename it first.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tracks %1 are not FFXIV instruments - rename them first.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>This file has melodic tracks with notes beyond track 16 (MIDI has only 16 channels) - %1 would merge them onto channel 15. Use %2 instead, or merge tracks first. (%n track(s) with notes)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>a track in a list: its number, its name</comment>
        <translation type="unfinished"></translation>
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
        <translation>将鼓组（通道 10）拆分为独立的 FFXIV 打击乐轨道。</translation>
    </message>
    <message>
        <source>Pitch mapping</source>
        <translation>音高映射</translation>
    </message>
    <message>
        <source>Keep GM drum notes (tracks stay on channel 10)</source>
        <translation>保留 GM 鼓音符（轨道保持在通道 10）</translation>
    </message>
    <message>
        <source>Edit kits...</source>
        <translation>编辑鼓组…</translation>
    </message>
    <message>
        <source>Duplicate a kit and change its note mappings</source>
        <translation>复制鼓组并更改其音符映射</translation>
    </message>
    <message>
        <source>Percussion groups</source>
        <translation>打击乐分组</translation>
    </message>
    <message>
        <source>Overlapping notes</source>
        <translation>重叠音符</translation>
    </message>
    <message>
        <source>Remove overlapping notes (recommended for FFXIV)</source>
        <translation>移除重叠音符（FFXIV 推荐）</translation>
    </message>
    <message>
        <source>Move overlapping notes to a separate track</source>
        <translation>将重叠音符移到单独轨道</translation>
    </message>
    <message>
        <source>Keep overlapping notes</source>
        <translation>保留重叠音符</translation>
    </message>
    <message>
        <source>Drum lines often stack same-pitch notes to reinforce a hit. FFXIV plays those sequentially instead of together, which changes the beat, so redundant overlaps are removed by default.</source>
        <translation>鼓轨中常会叠放同音高音符以加强击打感。FFXIV 会按顺序而非同时播放它们，从而改变节奏，因此默认会移除冗余的重叠音符。</translation>
    </message>
    <message>
        <source>Remove the original drum track if it becomes empty</source>
        <translation>若原始鼓轨道变空则将其移除</translation>
    </message>
    <message>
        <source>Split</source>
        <translation>拆分</translation>
    </message>
    <message>
        <source>Drums are transposed onto the kit&apos;s pitches. All tracks stay on the drum channel; the FFXIV instrument follows the track name. Drums the kit does not map (e.g. hi-hats) go to &quot;Other Percussion&quot; unchanged.</source>
        <translation>鼓被移调到鼓组的音高上。所有轨道都保留在鼓通道；FFXIV 乐器跟随轨道名称。鼓组未映射的鼓（如踩镲）保持不变并归入“其他打击乐”。</translation>
    </message>
    <message>
        <source>Notes keep their GM pitches and stay on the drum channel - only the track layout changes.</source>
        <translation>音符保留其 GM 音高并留在鼓通道 — 仅轨道布局发生变化。</translation>
    </message>
    <message numerus="yes">
        <source>%1  (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Other Percussion  (%n note(s), keeps channel 10)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FFXIVFixerDialog</name>
    <message>
        <source>FFXIV Channel Fixer</source>
        <translation>FFXIV 通道修复</translation>
    </message>
    <message>
        <source>File Analysis</source>
        <translation>文件分析</translation>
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
        <translation>选择操作</translation>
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
• 保留所有现有通道分配
• 保留非吉他通道的音色切换
• 刷新吉他音色切换（tick 0 + 切换点）
• 移除控制器、弯音、触后和 SysEx（FFXIV 会忽略它们）
• 若首个音符与轨道名称不同，自动重命名吉他轨道
• 将所有音符力度统一为 127（最大）
最适合：已配置但需要微调吉他的文件。</translation>
    </message>
    <message>
        <source>Re-sync non-guitar channel instruments from track names</source>
        <translation>根据轨道名称重新同步非吉他通道的乐器</translation>
    </message>
    <message>
        <source>Rewrites a channel&apos;s program change at tick 0 when it no longer matches
the track name (e.g. after renaming Trumpet to Trombone). Only channels
with a mismatch are touched; program changes later in the song are kept,
and running the fixer again changes nothing.
A non-guitar track on a guitar channel (a guitar track renamed to Cello)
gets a free channel of its own and its notes move there; the guitar
tracks and their channels stay as they are.</source>
        <translation>当通道的音色切换与轨道名称不再匹配时，在 tick 0 重写它
（例如把 Trumpet 重命名为 Trombone 之后）。只处理不匹配的通道；
歌曲后段的音色切换会保留，
再次运行修复器不会有任何变化。
位于吉他通道上的非吉他轨道（例如被重命名为 Cello 的吉他轨道）
会获得一个独立的空闲通道，
其音符也会移过去；吉他轨道及其通道保持原样。</translation>
    </message>
    <message>
        <source>Abort</source>
        <translation>中止</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>继续</translation>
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
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Tracks detected: &lt;b&gt;%1&lt;/b&gt;, FFXIV instruments recognized: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tracks with notes: &lt;b&gt;%1&lt;/b&gt;, of them not FFXIV instruments: &lt;b&gt;%2&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Existing program changes: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not FFXIV: &lt;b&gt;%1&lt;/b&gt;</source>
        <extracomment>%1 = track names</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>controller/pitch bend/aftertouch: %1</source>
        <comment>FFXIV fixer: a number of events</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>SysEx: %1 (GM/GS/XG resets: %2)</source>
        <comment>FFXIV fixer: numbers of messages</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>SysEx: %1</source>
        <comment>FFXIV fixer: a number of messages</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Events FFXIV ignores: &lt;b&gt;%1&lt;/b&gt; - both modes remove them</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar variants: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 (CH%3)</source>
        <comment>FFXIV fixer: track number, track name, channel</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar tracks without a guitar program: &lt;b&gt;%1&lt;/b&gt; - the program is taken from the track name</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 (CH%3, %4)</source>
        <comment>FFXIV fixer: track number, track name, channel, the other instrument</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar tracks on another instrument&apos;s channel: &lt;b&gt;%1&lt;/b&gt; - Preserve leaves these channels to that instrument; move the guitar notes onto a guitar channel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Percussion: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Auto-detected: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitEditorDialog</name>
    <message>
        <source>Edit FFXIV Drum Kits</source>
        <translation>编辑 FFXIV 鼓组</translation>
    </message>
    <message>
        <source>A kit maps each GM drum onto a pitch of an FFXIV percussion instrument. The shipped kits cannot be changed - pick one and press Duplicate to start your own from it.</source>
        <translation>一个鼓组将每个 GM 鼓映射到 FFXIV 打击乐器的某个音高。内置鼓组不可更改 — 选择其中一个并按“复制”以它为基础创建你自己的鼓组。</translation>
    </message>
    <message>
        <source>Kits</source>
        <translation>鼓组</translation>
    </message>
    <message>
        <source>Duplicate...</source>
        <translation>复制…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Add mapping</source>
        <translation>添加映射</translation>
    </message>
    <message>
        <source>Remove selected</source>
        <translation>移除所选</translation>
    </message>
    <message>
        <source>Preview group</source>
        <translation>预览整组</translation>
    </message>
    <message>
        <source>Plays this instrument&apos;s mapped FFXIV pitches in drum order - hear whether the mapping makes musical sense as a run.</source>
        <translation>按鼓的顺序播放此乐器映射到的 FFXIV 音高 — 听听该映射作为一段连续演奏是否合理。</translation>
    </message>
    <message>
        <source>Save kit</source>
        <translation>保存鼓组</translation>
    </message>
    <message>
        <source>GM drum (source)</source>
        <translation>GM 鼓（来源）</translation>
    </message>
    <message>
        <source>FFXIV pitch (target)</source>
        <translation>FFXIV 音高（目标）</translation>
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
        <translation>预览就绪（仅 FFXIV 侧）：未加载 General MIDI 鼓组，因此 A/B 的 GM 部分保持静音。请与 FFXIV 音色库一起启用一个 GM 音色库（例如通过 设置 &gt; MIDI 输入/输出 &gt; 下载默认音色库… 获取 GeneralUser GS），即可听到两侧。</translation>
    </message>
    <message>
        <source>Speaker button: plays the GM drum, then the FFXIV target. &quot;Preview group&quot; plays a tab&apos;s mapped pitches as a run.</source>
        <translation>扬声器按钮：先播放 GM 鼓，再播放 FFXIV 目标。“预览整组”会以连续演奏的方式播放某个标签页映射的音高。</translation>
    </message>
    <message>
        <source>%1 (shipped)</source>
        <translation>%1（内置）</translation>
    </message>
    <message>
        <source>No kit selected</source>
        <translation>未选择鼓组</translation>
    </message>
    <message>
        <source>Editing: %1</source>
        <translation>正在编辑：%1</translation>
    </message>
    <message>
        <source>%1 - shipped kit, read-only</source>
        <translation>%1 — 内置鼓组，只读</translation>
    </message>
    <message>
        <source>Play the GM drum, then the FFXIV target</source>
        <translation>播放 GM 鼓，然后播放 FFXIV 目标</translation>
    </message>
    <message>
        <source>Editing: %1 *</source>
        <translation>正在编辑：%1 *</translation>
    </message>
    <message>
        <source>Select a mapping row first.</source>
        <translation>请先选择一行映射。</translation>
    </message>
    <message>
        <source>Duplicate kit</source>
        <translation>复制鼓组</translation>
    </message>
    <message>
        <source>Name for the copy:</source>
        <translation>副本名称：</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1（副本）</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists. Replace it with a copy of &quot;%2&quot;?</source>
        <translation>已存在名为“%1”的鼓组。是否用“%2”的副本替换它？</translation>
    </message>
    <message>
        <source>Created &quot;%1&quot; - edit its mappings and press Save kit.</source>
        <translation>已创建“%1” — 编辑其映射后按“保存鼓组”。</translation>
    </message>
    <message>
        <source>Replaced &quot;%1&quot; with a copy of &quot;%2&quot;.</source>
        <translation>已用“%2”的副本替换“%1”。</translation>
    </message>
    <message>
        <source>Delete kit</source>
        <translation>删除鼓组</translation>
    </message>
    <message>
        <source>Delete the kit &quot;%1&quot;?</source>
        <translation>删除鼓组“%1”？</translation>
    </message>
    <message>
        <source>Deleted &quot;%1&quot;.</source>
        <translation>已删除“%1”。</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>未保存的更改</translation>
    </message>
    <message>
        <source>Save the changes to &quot;%1&quot; first?</source>
        <translation>是否先保存对“%1”的更改？</translation>
    </message>
    <message>
        <source>Stop playback to hear previews.</source>
        <translation>请停止播放以收听预览。</translation>
    </message>
    <message>
        <source>This instrument is muted in the FFXIV SoundFont Equalizer - unmute it to hear the preview.</source>
        <translation>此乐器在 FFXIV 音色库均衡器中已被静音 — 请取消静音以收听预览。</translation>
    </message>
    <message>
        <source>FFXIV</source>
        <translation>FFXIV</translation>
    </message>
    <message>
        <source>FFXIV target only - no General MIDI drum kit is loaded, so the GM half of the comparison stays silent. Enable a GM SoundFont (e.g. GeneralUser GS via Settings &gt; Midi I/O &gt; Download Default...) alongside the FFXIV font to hear both.</source>
        <translation>仅 FFXIV 目标 — 未加载 General MIDI 鼓组，因此对比的 GM 部分保持静音。请与 FFXIV 音色库一起启用一个 GM 音色库（例如通过 设置 &gt; MIDI 输入/输出 &gt; 下载默认音色库… 获取 GeneralUser GS），即可听到两侧。</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4 - note: no FFXIV SoundFont is loaded, the target may not use the in-game sound.</source>
        <translation>正在播放 GM %1（%2），然后在 %4 播放 %3 — 注意：未加载 FFXIV 音色库，目标可能不会使用游戏内音色。</translation>
    </message>
    <message>
        <source>Playing GM %1 (%2), then %3 at %4.</source>
        <translation>正在播放 GM %1（%2），然后在 %4 播放 %3。</translation>
    </message>
    <message>
        <source>This instrument has no mappings to play.</source>
        <translation>此乐器没有可播放的映射。</translation>
    </message>
    <message numerus="yes">
        <source>Saved &quot;%1&quot; with %n mapping(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Playing %n mapped %1 pitch(es) in drum order.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The built-in synthesizer is not running - select &quot;%1&quot; as the MIDI output to hear previews.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>FfxivDrumKitStore</name>
    <message>
        <source>The kit needs a name.</source>
        <translation>鼓组需要一个名称。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be overwritten - save it under a different name.</source>
        <translation>“%1”是内置鼓组，无法覆盖 — 请换一个名称保存。</translation>
    </message>
    <message>
        <source>The kit name cannot contain slashes.</source>
        <translation>鼓组名称不能包含斜杠。</translation>
    </message>
    <message>
        <source>Group %1 must stay &quot;%2&quot; with program %3.</source>
        <translation>分组 %1 必须保持为“%2”，音色为 %3。</translation>
    </message>
    <message>
        <source>%1: source note %2 is outside the GM drum range %3-%4.</source>
        <translation>%1：源音符 %2 超出 GM 鼓范围 %3-%4。</translation>
    </message>
    <message>
        <source>%1: target pitch %2 is outside the playable range %3-%4.</source>
        <translation>%1：目标音高 %2 超出可演奏范围 %3-%4。</translation>
    </message>
    <message>
        <source>Source note %1 is mapped more than once - every drum can only go to one place.</source>
        <translation>源音符 %1 被映射了多次 — 每个鼓只能映射到一个位置。</translation>
    </message>
    <message>
        <source>The kit has no mappings at all.</source>
        <translation>该鼓组没有任何映射。</translation>
    </message>
    <message>
        <source>A kit named &quot;%1&quot; already exists - kit names only differing in upper/lower case would share the same storage. Use that exact name to overwrite it, or pick a different one.</source>
        <translation>已存在名为“%1”的鼓组 — 仅大小写不同的鼓组名称会共用同一存储。请使用完全相同的名称进行覆盖，或选择其他名称。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is a shipped kit and cannot be deleted.</source>
        <translation>“%1”是内置鼓组，无法删除。</translation>
    </message>
    <message numerus="yes">
        <source>A kit must carry exactly the %n FFXIV percussion group(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivEqualizerDialog</name>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV 音色库均衡器</translation>
    </message>
    <message>
        <source>Preset</source>
        <translation>预设</translation>
    </message>
    <message>
        <source>Active:</source>
        <translation>当前：</translation>
    </message>
    <message>
        <source>Save As...</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Reset to Built-in</source>
        <translation>重置为内置</translation>
    </message>
    <message>
        <source>Master:</source>
        <translation>主音量：</translation>
    </message>
    <message>
        <source>Filter:</source>
        <translation>筛选：</translation>
    </message>
    <message>
        <source>Type to filter instruments...</source>
        <translation>输入要筛选的乐器…</translation>
    </message>
    <message>
        <source>Mute</source>
        <translation>静音</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>▶ Preview</source>
        <translation>▶ 试听</translation>
    </message>
    <message>
        <source>Plays C-D-E-G with this instrument so you can audition the gain change live.</source>
        <translation>用该乐器演奏 C-D-E-G，以便实时试听增益变化。</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <source>Save Equalizer Preset</source>
        <translation>保存均衡器预设</translation>
    </message>
    <message>
        <source>Preset name:</source>
        <translation>预设名称：</translation>
    </message>
    <message>
        <source>Reserved Name</source>
        <translation>保留名称</translation>
    </message>
    <message>
        <source>&apos;%1&apos; is reserved for the built-in preset.</source>
        <translation>“%1”为内置预设保留。</translation>
    </message>
    <message>
        <source>Preset Saved</source>
        <translation>预设已保存</translation>
    </message>
    <message>
        <source>Preset &apos;%1&apos; has been saved.</source>
        <translation>预设“%1”已保存。</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>Could not save preset &apos;%1&apos;. Please try a different name.</source>
        <translation>无法保存预设“%1”。请换一个名称。</translation>
    </message>
    <message>
        <source>Delete Preset</source>
        <translation>删除预设</translation>
    </message>
    <message>
        <source>Delete preset &apos;%1&apos;?</source>
        <translation>删除预设“%1”？</translation>
    </message>
    <message>
        <source>Reset all instruments to the built-in FFXIV Default values?</source>
        <translation>将所有乐器重置为内置的 FFXIV 默认值？</translation>
    </message>
    <message>
        <source>FFXIV Default</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityDialog</name>
    <message>
        <source>Simultaneous notes (%1)</source>
        <translation>同时音符（%1）</translation>
    </message>
    <message>
        <source>Stacked duplicates (%1)</source>
        <translation>堆叠重复音符（%1）</translation>
    </message>
    <message>
        <source>Notes outside C3-C6 (%1)</source>
        <translation>超出 C3-C6 的音符（%1）</translation>
    </message>
    <message>
        <source>Voice limit (%1)</source>
        <translation>声部上限（%1）</translation>
    </message>
    <message>
        <source>Note-rate hotspots (%1)</source>
        <translation>音符密度热点（%1）</translation>
    </message>
    <message>
        <source>Channel spread - editor playback only (%1)</source>
        <translation>通道分散 — 仅影响编辑器播放（%1）</translation>
    </message>
    <message>
        <source>Track names (%1)</source>
        <translation>轨道名称（%1）</translation>
    </message>
    <message>
        <source>Empty instrument tracks (%1)</source>
        <translation>空乐器轨道（%1）</translation>
    </message>
    <message>
        <source>Tempo map (%1)</source>
        <translation>速度映射（%1）</translation>
    </message>
    <message>
        <source>Events FFXIV ignores - editor playback only (%1)</source>
        <translation>FFXIV 忽略的事件 — 仅影响编辑器播放（%1）</translation>
    </message>
    <message>
        <source>Mid-song program changes - editor playback only (%1)</source>
        <translation>曲中音色切换 — 仅影响编辑器播放（%1）</translation>
    </message>
    <message>
        <source>FFXIV Playability Check</source>
        <translation>FFXIV 可演奏性检查</translation>
    </message>
    <message>
        <source>Chords</source>
        <translation>和弦</translation>
    </message>
    <message>
        <source>Several different pitches starting on the same tick on one performer. In game a performer plays one note at a time, so these play as a fast arpeggio. Often intentional - switch this off to hide them and look for real defects.</source>
        <translation>同一演奏者的同一 tick 上起始多个不同音高。游戏中演奏者一次只能演奏一个音，因此它们会作为快速琶音播放。这通常是刻意的 — 关闭此项可隐藏它们，专注于真正的缺陷。</translation>
    </message>
    <message>
        <source>Stacked notes</source>
        <translation>堆叠音符</translation>
    </message>
    <message>
        <source>The same pitch starting twice on the same tick on one performer. Almost always a MIDI defect (a doubled note) - the game plays it once and the duplicate is wasted.</source>
        <translation>同一演奏者的同一 tick 上同一音高起始两次。几乎总是 MIDI 缺陷（重复音符）— 游戏只会演奏一次，重复的那个被浪费。</translation>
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
        <translation>轨道名称</translation>
    </message>
    <message>
        <source>Names matching no FFXIV instrument (in game the track name selects the instrument)</source>
        <translation>不匹配任何 FFXIV 乐器的名称（游戏中轨道名称决定乐器）</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Non-guitar tracks with notes spread over several channels - affects editor playback only</source>
        <translation>非吉他轨道的音符分散在多个通道 — 仅影响编辑器播放</translation>
    </message>
    <message>
        <source>Empty tracks</source>
        <translation>空轨道</translation>
    </message>
    <message>
        <source>Instrument-named tracks without any notes</source>
        <translation>以乐器命名但没有任何音符的轨道</translation>
    </message>
    <message>
        <source>Tempo map</source>
        <translation>速度映射</translation>
    </message>
    <message>
        <source>Tempo maps dense enough to weigh the file down - a tempo ramp exported by a DAW can carry one event every few ticks, and both the editor and the game pay for every one of them.</source>
        <translation>速度映射过于密集，拖累文件 — DAW 导出的速度渐变可能每隔几个 tick 就有一个事件，编辑器和游戏都要为每一个付出代价。</translation>
    </message>
    <message>
        <source>Voice limit</source>
        <translation>声部上限</translation>
    </message>
    <message>
        <source>Raw voice peak vs the 16-voice ceiling and notes/sec hotspots</source>
        <translation>原始声部峰值与 16 声部上限的对比，以及每秒音符密度热点</translation>
    </message>
    <message>
        <source>Editor-only events</source>
        <translation>仅编辑器事件</translation>
    </message>
    <message>
        <source>Controllers, pitch bend, aftertouch and SysEx - FFXIV ignores them, the editor plays them (a GM/GS/XG reset turns every channel into a piano) - and program changes in the middle of the song on non-guitar channels. Affects editor playback only.</source>
        <translation>控制器、弯音、触后和 SysEx — FFXIV 会忽略它们，编辑器会演奏它们（GM/GS/XG 重置会把所有通道变成钢琴）— 以及非吉他通道在曲中的音色切换。仅影响编辑器播放。</translation>
    </message>
    <message>
        <source>Run checks</source>
        <translation>运行检查</translation>
    </message>
    <message>
        <source>Click a finding to select its notes; Ctrl/Shift for several; click a group to take all of it. Right-click for actions.</source>
        <translation>单击一条结果可选择其音符；按住 Ctrl/Shift 可选择多条；单击分组可全选。右键可执行操作。</translation>
    </message>
    <message>
        <source>Click an issue to select its notes and move the cursor there; double-click to jump to the spot with only the affected track shown (the previous visibility returns when this window closes). The buttons below offer the matching repair for what was found. Selecting findings - Ctrl/Shift for several, or a whole group row - limits the delete button and the right-click menu to exactly those.</source>
        <translation>单击一个问题可选择其音符并将光标移到那里；双击可跳转到该位置，并只显示受影响的轨道（关闭此窗口后恢复之前的可见性）。下方按钮会针对发现的问题提供相应的修复。选择结果 — 按住 Ctrl/Shift 选择多条，或选择整组 — 会将删除按钮和右键菜单限定为这些结果。</translation>
    </message>
    <message>
        <source>Select all offending notes</source>
        <translation>选择所有问题音符</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>删除冲突音符</translation>
    </message>
    <message>
        <source>Channel Fixer</source>
        <translation>通道修复器</translation>
    </message>
    <message>
        <source>Runs Fix X|V Channels: re-syncs the channels and programs of the tracks it recognises as FFXIV instruments. A rejected track name is not renamed for you - rename the track to an FFXIV instrument name instead.</source>
        <translation>执行“修复 X|V 通道”：重新同步被识别为 FFXIV 乐器的轨道的通道和音色。被拒绝的轨道名称不会自动改名 — 请将轨道重命名为 FFXIV 乐器名称。</translation>
    </message>
    <message>
        <source>Auto-Fit...</source>
        <translation>自动适配…</translation>
    </message>
    <message>
        <source>Opens Auto-Fit Voice Load to thin the overloaded passages</source>
        <translation>打开自动适配声部负载以稀释过载段落</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精简速度映射…</translation>
    </message>
    <message>
        <source>Reduces the tempo map to the events that carry the timing, leaving the music where it is</source>
        <translation>将速度映射精简为承载时值的事件，音乐位置保持不变</translation>
    </message>
    <message>
        <source>Analyze with MidiPilot</source>
        <translation>用 MidiPilot 分析</translation>
    </message>
    <message>
        <source>Sends the findings to MidiPilot and shows its assessment here</source>
        <translation>将检查结果发送给 MidiPilot，并在此显示其评估</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of every collision in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>一步撤销删除每处冲突的多余音符：重复音符保留一份，同时和弦保留最高音</translation>
    </message>
    <message>
        <source>Delete selected (nothing to delete)</source>
        <translation>删除所选（无可删除项）</translation>
    </message>
    <message>
        <source>The selected findings are not collisions, so there are no surplus notes to remove</source>
        <translation>所选结果不是冲突，没有多余音符可移除</translation>
    </message>
    <message>
        <source>Deletes the surplus notes of the selected findings only, in one undo step: duplicates keep one copy, simultaneous chords keep the highest note</source>
        <translation>仅删除所选结果的多余音符，一步撤销：重复音符保留一份，同时和弦保留最高音</translation>
    </message>
    <message>
        <source>Select these notes in editor</source>
        <translation>在编辑器中选择这些音符</translation>
    </message>
    <message>
        <source>Delete surplus notes of selected (%1)</source>
        <translation>删除所选的多余音符（%1）</translation>
    </message>
    <message>
        <source>Expand all</source>
        <translation>全部展开</translation>
    </message>
    <message>
        <source>Collapse all</source>
        <translation>全部折叠</translation>
    </message>
    <message>
        <source>Waiting for MidiPilot...</source>
        <translation>正在等待 MidiPilot…</translation>
    </message>
    <message>
        <source>*Asking MidiPilot...*</source>
        <translation>*正在询问 MidiPilot…*</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;File is FFXIV-playable.&lt;/b&gt; %n note(s) on %1 checked with the selected checks - nothing found.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>File is FFXIV-playable. %n note(s) on %1 checked</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%n finding(s)&lt;/b&gt; in %1 on %2. A performer plays one note at a time: chords are rolled as a fast arpeggio, stacked notes waste the duplicate.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n finding(s) in %1 on %2</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Delete selected (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivPlayabilityValidator</name>
    <message>
        <source>one tempo, repeated over and over</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>continuous ramp up</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>continuous ramp down</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>dense automation</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1, %2 distinct tempos</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>Track name &apos;%1&apos; doesn&apos;t match any FFXIV instrument</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track &apos;%1&apos; is named like an instrument but has no notes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Note %1 (%2) outside C3-C6 (MIDI 48-84) at tick %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Duplicate %1 stacked on tick %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 x%2 stacked on tick %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - FFXIV ignores them, the editor plays them; Fix X|V Channels removes them</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Program change to %1 (%2) at tick %3 on CH%4 - the editor plays it from here, in game the track name stays the instrument</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Track &apos;%1&apos; has notes on %n channel(s) - editor playback will use different sounds for them (in game the track name decides; run the channel fixer to tidy up)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n simultaneous note(s) at tick %1 (%2)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Tempo map: %1 event(s) (%2), about %3 per bar - every one of them costs time in the editor and in game; Thin Tempo Map reduces the map while keeping the timing</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx (%1 - played from the start, every channel becomes a piano)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n GM/GS/XG reset(s)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n SysEx</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s) (%1)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bank select(s)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n controller(s)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n pitch bend(s)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n aftertouch event(s)</source>
        <comment>editor-only events of a track</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivSoundFontHelper</name>
    <message>
        <source>Download FFXIV SoundFont</source>
        <translation>下载 FFXIV 音色库</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode needs the FFXIV bard SoundFont (FF14-c3c6-fixed.sf2), which is not installed yet.

Open the SoundFont download dialog now?</source>
        <translation>FFXIV 音色库模式需要 FFXIV 诗人音色库（FF14-c3c6-fixed.sf2），目前尚未安装。

现在打开音色库下载对话框吗？</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色库模式</translation>
    </message>
    <message>
        <source>Switched MIDI output to &quot;%1&quot; so the FFXIV bard SoundFont can be used.</source>
        <translation>已将 MIDI 输出切换为“%1”，以便使用 FFXIV 诗人音色库。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded. Switched MIDI output to &quot;%1&quot; so playback keeps working.</source>
        <translation>未加载任何音色库。已将 MIDI 输出切换为“%1”以保持播放正常。</translation>
    </message>
    <message>
        <source>No SoundFonts are loaded and the MIDI output could not be switched to &quot;%1&quot;. Playback will be silent until you pick another MIDI output or enable a SoundFont in the settings.</source>
        <translation>未加载任何音色库，且无法将 MIDI 输出切换为“%1”。在你选择其他 MIDI 输出或在设置中启用音色库之前，播放将保持静音。</translation>
    </message>
</context>
<context>
    <name>FfxivToggleWidget</name>
    <message>
        <source>FFXIV SoundFont Mode: ON — click to disable</source>
        <translation>FFXIV 音色库模式：开启 — 点击禁用</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode: OFF — click to enable</source>
        <translation>FFXIV 音色库模式：关闭 — 点击启用</translation>
    </message>
</context>
<context>
    <name>FfxivVoiceGaugeWidget</name>
    <message>
        <source>FFXIV voices: 0 / %1</source>
        <translation>FFXIV 声部：0 / %1</translation>
    </message>
    <message>
        <source>FFXIV voices: %1 / %2</source>
        <translation>FFXIV 声部：%1 / %2</translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s) (overflow: %1)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Max in piece: %n voice(s) (overflow: %1)</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Max in piece: %n voice(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FfxivVoiceLaneWidget</name>
    <message>
        <source>FFXIV Voice Limiter is disabled</source>
        <translation>FFXIV 声部限制器已禁用</translation>
    </message>
    <message>
        <source>Auto-fit this overflow range...</source>
        <translation>自动适配此溢出范围…</translation>
    </message>
    <message>
        <source>Auto-fit this hotspot range...</source>
        <translation>自动适配此热点范围…</translation>
    </message>
    <message>
        <source>Auto-fit whole file...</source>
        <translation>自动适配整个文件…</translation>
    </message>
    <message>
        <source>max %1</source>
        <comment>voice-load lane: the top of the scale</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>FileLengthDialog</name>
    <message>
        <source>File duration (ms): </source>
        <translation>文件时长（毫秒）： </translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>File duration</source>
        <translation>文件时长</translation>
    </message>
    <message>
        <source>Change file duration</source>
        <translation>更改文件时长</translation>
    </message>
</context>
<context>
    <name>FluidSynthEngine</name>
    <message>
        <source>Failed to create FluidSynth settings</source>
        <translation>无法创建 FluidSynth 设置</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth synthesizer</source>
        <translation>无法创建 FluidSynth 合成器</translation>
    </message>
    <message>
        <source>Failed to create FluidSynth audio driver</source>
        <translation>无法创建 FluidSynth 音频驱动</translation>
    </message>
</context>
<context>
    <name>GeneratedSplice</name>
    <message>
        <source>The variant could not be read.</source>
        <translation>无法读取该变体。</translation>
    </message>
    <message>
        <source>The variant only added notes on instruments the prompt does not have.</source>
        <translation>该变体只在提示中没有的乐器上添加了音符。</translation>
    </message>
    <message>
        <source>The variant contains no new notes.</source>
        <translation>该变体不含新音符。</translation>
    </message>
</context>
<context>
    <name>GeneratorAccount</name>
    <message>
        <source>profile &quot;%1&quot;, shared</source>
        <translation>配置「%1」，共享</translation>
    </message>
</context>
<context>
    <name>GeneratorService</name>
    <message>
        <source>The variant is not a readable MIDI file.</source>
        <translation>该变体不是可读取的 MIDI 文件。</translation>
    </message>
    <message>
        <source>this PC</source>
        <extracomment>where a model runs: on this computer; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>本机</translation>
    </message>
    <message>
        <source>the Orpheus server %1</source>
        <translation>Orpheus 服务器 %1</translation>
    </message>
    <message>
        <source>the Orpheus Space</source>
        <extracomment>where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into &quot;%1 on %2&quot; and as %1 into &quot;the default model of %1&quot;</extracomment>
        <translation>Orpheus Space</translation>
    </message>
    <message>
        <source>the midi-composer server %1</source>
        <translation>midi-composer 服务器 %1</translation>
    </message>
    <message>
        <source>the midi-composer Space</source>
        <translation>midi-composer Space</translation>
    </message>
    <message>
        <source>the default model of %1</source>
        <translation>%1 的默认模型</translation>
    </message>
    <message>
        <source>%1 on %2</source>
        <translation>%2 上的 %1</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>没有打开的文档。</translation>
    </message>
    <message>
        <source>No notes are selected.</source>
        <translation>未选中任何音符。</translation>
    </message>
    <message>
        <source>The prompt range needs 0 &lt;= startTick &lt; endTick.</source>
        <translation>提示范围需要满足 0 &lt;= startTick &lt; endTick。</translation>
    </message>
    <message>
        <source>Place the cursor (or give atTick) after the music to continue.</source>
        <translation>请把光标（或提供 atTick）放在音乐之后以续写。</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches.</source>
        <translation>请选中需要新音高的音符。</translation>
    </message>
    <message>
        <source>The selection is too long for one run - select fewer bars.</source>
        <translation>选区对一次生成来说太长 — 请少选几个小节。</translation>
    </message>
    <message>
        <source>A generation is already running (started by %1). Wait for it, or cancel it in the MidiCreator tab.</source>
        <translation>已有生成正在进行（由 %1 发起）。请等待，或在 MidiCreator 标签页中取消。</translation>
    </message>
    <message>
        <source>someone else</source>
        <extracomment>who started the running generation, when that is not known; inserted as %1 into &quot;A generation is already running (started by %1). ...&quot;</extracomment>
        <translation>其他人</translation>
    </message>
    <message>
        <source>The cancelled generation is still stopping - try again in a moment.</source>
        <translation>已取消的生成仍在停止中 — 请稍后再试。</translation>
    </message>
    <message>
        <source>&quot;%1&quot; belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.</source>
        <translation>「%1」属于转录标签页（录音转 MIDI）— 它不能作曲。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - &quot;%1&quot; cannot run on this PC. Choose a Space model.</source>
        <translation>此版本不含 ONNX Runtime —「%1」无法在本机运行。请选择 Space 模型。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed on this PC - &quot;Models...&quot; in the MidiCreator tab downloads it, or choose another model.</source>
        <translation>模型「%1」未安装在本机 — MidiCreator 标签页中的「模型…」可下载它，或选择其他模型。</translation>
    </message>
    <message>
        <source>There is no prompt to continue.</source>
        <translation>没有可续写的提示。</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator &gt; Models... downloads one).</source>
        <translation>重新音高使用本机 Orpheus 模型运行：请选择它作为模型（MidiCreator &gt; 模型… 可下载一个）。</translation>
    </message>
    <message>
        <source>No notes to re-pitch.</source>
        <translation>没有可重新音高的音符。</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot; - instruments are named as in General MIDI.</source>
        <translation>未知乐器「%1」— 乐器名称与 General MIDI 一致。</translation>
    </message>
    <message>
        <source>At most 15 instruments (%1 were asked for, names and program numbers together).</source>
        <translation>最多 15 种乐器（请求了 %1 个，名称和音色编号合计）。</translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>Unknown jobId %1 (only the last %2 jobs of each caller are kept).</source>
        <translation>未知的 jobId %1（每个调用方仅保留最近 %2 个任务）。</translation>
    </message>
    <message>
        <source>Job %1 is still running.</source>
        <translation>任务 %1 仍在运行。</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself - open the variant as a new document to look at it.</source>
        <translation>任务 %1 属于歌曲规划或 MidiPilot 创作器，其变体已由它们自行放置 — 请将变体作为新文档打开查看。</translation>
    </message>
    <message>
        <source>Insert is for continue jobs - open a compose variant as a new document.</source>
        <translation>「插入」仅适用于续写任务 — 请将作曲变体作为新文档打开。</translation>
    </message>
    <message>
        <source>The source document of job %1 was closed - open the variant as a new document instead.</source>
        <translation>任务 %1 的源文档已关闭 — 请改为将变体作为新文档打开。</translation>
    </message>
    <message>
        <source>Variant %1 of job %2 has no new pitches.</source>
        <translation>任务 %2 的变体 %1 没有新音高。</translation>
    </message>
    <message>
        <source>Job %1 belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself.</source>
        <translation>任务 %1 属于歌曲规划或 MidiPilot 创作器，其变体已由它们自行放置。</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>主窗口不可用。</translation>
    </message>
    <message>
        <source>MidiCreator #%1 v%2</source>
        <translation>MidiCreator #%1 v%2</translation>
    </message>
    <message>
        <source>The MidiCreator is generating on this PC - wait for it or cancel it first.</source>
        <translation>MidiCreator 正在本机生成 — 请先等待或取消。</translation>
    </message>
    <message>
        <source>A song is being built on this PC - wait for it or stop it first.</source>
        <translation>正在本机构建歌曲 — 请先等待或停止。</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>已取消的转录仍在完成最后一步 — 请稍后再试。</translation>
    </message>
    <message>
        <source>A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.</source>
        <translation>正在本机转录 — 请等待，或在转录标签页中取消。</translation>
    </message>
    <message>
        <source>The MidiCreator features are not available during a live collaboration session - end the session first.</source>
        <translation>实时协作会话期间无法使用 MidiCreator 功能 — 请先结束会话。</translation>
    </message>
    <message numerus="yes">
        <source>Invalid track index %1 (the document has %n track(s)).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Variant %1 does not exist (the job has %n variant(s)).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MidiCreator: re-pitch v%1 (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1: MidiCreator re-pitch v%2 (%n note(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GlueTool</name>
    <message>
        <source>Glue notes</source>
        <translation>粘连音符</translation>
    </message>
</context>
<context>
    <name>GradioClient</name>
    <message>
        <source>The server&apos;s answer is larger than %1 MB.</source>
        <translation>服务器的回答超过 %1 MB。</translation>
    </message>
    <message>
        <source>The Space is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>Space 正在启动（或其队列已满）— %1 秒后重试…</translation>
    </message>
    <message>
        <source>The server is starting (or its queue is full) - trying again in %1 s...</source>
        <translation>服务器正在启动（或其队列已满）— %1 秒后重试…</translation>
    </message>
    <message>
        <source>No answer from the server for %1 s.</source>
        <translation>服务器在 %1 秒内没有响应。</translation>
    </message>
    <message>
        <source>The connection failed.</source>
        <translation>连接失败。</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token)</source>
        <translation>HTTP %1 — 服务器拒绝了 Hugging Face 令牌（设置 &gt; MIDI 模型 &gt; Hugging Face 账户：请检查该配置的令牌）</translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login</source>
        <translation>HTTP %1 — 服务器拒绝未登录的访问</translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too)</source>
        <translation>HTTP 404 — 未找到（请检查服务器地址；被重命名或删除的 Space 也会这样回答）</translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again</source>
        <translation>HTTP 429 — 请求过多；请稍候再试</translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly</source>
        <translation>HTTP %1 — 服务器忙碌或正在启动（休眠的 Space 唤醒约需一分钟）；请稍后重试</translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own</source>
        <translation>HTTP %1 — 服务器自身发生了错误</translation>
    </message>
    <message>
        <source>The server did not answer with JSON.</source>
        <translation>服务器未返回 JSON 格式的回答。</translation>
    </message>
    <message>
        <source>The server address %1 cannot be used: a server on another computer needs an https address (plain http works only for a server on this computer, for example http://127.0.0.1:7860).</source>
        <translation>服务器地址 %1 不可用：另一台电脑上的服务器需要 https 地址（纯 http 仅适用于本机的服务器，例如 http://127.0.0.1:7860）。</translation>
    </message>
    <message>
        <source>The Space did not accept the request.</source>
        <translation>Space 未接受该请求。</translation>
    </message>
    <message>
        <source>The Space did not accept the request. %1</source>
        <translation>Space 未接受该请求。%1</translation>
    </message>
    <message>
        <source>The server sent more than %1 MB without completing a message.</source>
        <translation>服务器在消息完成前发送了超过 %1 MB 的数据。</translation>
    </message>
    <message>
        <source>The connection to the Space timed out (no data for %1 s).</source>
        <translation>与 Space 的连接超时（%1 秒无数据）。</translation>
    </message>
    <message>
        <source>The Space closed the connection before the result arrived.</source>
        <translation>Space 在结果到达前关闭了连接。</translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer. %1</source>
        <translation>服务器指定的文件地址未被获取。生成的文件仅通过 https 从服务器本身获取，或通过 http 从本机服务器获取。%1</translation>
    </message>
    <message>
        <source>The file is larger than %1 MB.</source>
        <translation>文件超过 %1 MB。</translation>
    </message>
    <message>
        <source>Unexpected upload answer.</source>
        <translation>意外的上传回答。</translation>
    </message>
    <message>
        <source>Unexpected upload answer. %1</source>
        <translation>意外的上传回答。%1</translation>
    </message>
    <message>
        <source>The Space reported an error without a message (a wrong input or an exhausted GPU quota are the usual causes).</source>
        <translation>Space 报告了错误但未说明原因（通常原因是输入错误或 GPU 配额耗尽）。</translation>
    </message>
    <message>
        <source>The Space reported an error. %1</source>
        <translation>Space 报告了错误。%1</translation>
    </message>
    <message>
        <source>The Space closed the stream before the result arrived.</source>
        <translation>Space 在结果到达前关闭了数据流。</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error.</source>
        <translation>Space 报告了意外错误。</translation>
    </message>
    <message>
        <source>The Space reported an unexpected error. %1</source>
        <translation>Space 报告了意外错误。%1</translation>
    </message>
    <message>
        <source>The Space stopped (restart or sleep). Try again in a minute.</source>
        <translation>Space 已停止（重启或休眠）。请在一分钟后重试。</translation>
    </message>
    <message>
        <source>Server text: &quot;%1&quot;</source>
        <translation>服务器原文：「%1」</translation>
    </message>
    <message>
        <source>The connection failed. %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP %1 - the server refused the Hugging Face token (Settings &gt; MIDI Models &gt; Hugging Face account: check the profile&apos;s token). %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP %1 - the server refuses access without a login. %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP 404 - not found (check the server address; a Space that was renamed or deleted answers this way too). %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP 429 - too many requests; wait a moment and try again. %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake up); try again shortly. %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>HTTP %1 - the server ran into an error of its own. %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The server named a file address that is not fetched. Generated files are fetched only over https from the server itself, or over http from a server on this computer.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>InstrumentChooser</name>
    <message>
        <source>Instrument: </source>
        <translation>乐器： </translation>
    </message>
    <message>
        <source>&lt;b&gt;Warning:&lt;/b&gt; this will edit the event at tick 0 of the file.&lt;br&gt;If there is a Program Change Event after this tick,&lt;br&gt;the instrument selected there will be audible!&lt;br&gt;If you want all other Program Change Events to be&lt;br&gt;removed, select the box below.</source>
        <translation>&lt;b&gt;警告：&lt;/b&gt;这将编辑文件中 tick 0 处的事件。&lt;br&gt;如果此 tick 之后还有音色切换事件，&lt;br&gt;在那里选择的乐器将会发声！&lt;br&gt;如果你希望移除其他所有音色切换事件，&lt;br&gt;请勾选下方选项。</translation>
    </message>
    <message>
        <source>Remove other Program Change Events</source>
        <translation>移除其他音色切换事件</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>Edited instrument for channel</source>
        <translation>已编辑通道的乐器</translation>
    </message>
    <message>
        <source>Choose Instrument for Channel %1</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>InstrumentSettingsWidget</name>
    <message>
        <source>Instruments</source>
        <translation>乐器</translation>
    </message>
    <message>
        <source>Load an instrument definition file (.ins) to map MIDI program numbers to instrument names. You can also edit names in the table below.</source>
        <translation>加载乐器定义文件（.ins）以将 MIDI 音色编号映射到乐器名称。你也可以在下表中编辑名称。</translation>
    </message>
    <message>
        <source>Definition file:</source>
        <translation>定义文件：</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <source>Clear Configuration</source>
        <translation>清除配置</translation>
    </message>
    <message>
        <source>Reset to default (no instrument definitions)</source>
        <translation>重置为默认（不使用乐器定义）</translation>
    </message>
    <message>
        <source>Instrument:</source>
        <translation>乐器：</translation>
    </message>
    <message>
        <source>Program</source>
        <translation>音色</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <source>Open Instrument Definition</source>
        <translation>打开乐器定义</translation>
    </message>
    <message>
        <source>Instrument Definitions (*.ins);;All Files (*)</source>
        <translation>乐器定义 (*.ins);;所有文件 (*)</translation>
    </message>
</context>
<context>
    <name>KeySignatureEvent</name>
    <message>
        <source>C major</source>
        <extracomment>a key: the root, then major or minor (a lower-case root is a minor key)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>G major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>D major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>E major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>B major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>F sharp major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>F major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>B flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>E flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>D flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>G flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>C sharp major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>C flat major</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>a minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>e minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>b minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>f sharp minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>c sharp minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>g sharp minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>d sharp minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>d minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>g minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>c minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>f minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>b flat minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>e flat minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>a sharp minor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>a flat minor</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>KeybindsSettingsWidget</name>
    <message>
        <source>Customize keyboard shortcuts for actions.</source>
        <translation>自定义操作的键盘快捷键。</translation>
    </message>
    <message>
        <source>Action</source>
        <translation>操作</translation>
    </message>
    <message>
        <source>Shortcut</source>
        <translation>快捷键</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>Restore All Defaults</source>
        <translation>恢复所有默认值</translation>
    </message>
    <message>
        <source>Duplicate shortcut</source>
        <translation>快捷键重复</translation>
    </message>
    <message>
        <source>Shortcut &apos;%1&apos; assigned to: %2</source>
        <translation>快捷键“%1”已分配给：%2</translation>
    </message>
    <message>
        <source>Duplicate Shortcuts</source>
        <translation>快捷键重复</translation>
    </message>
    <message>
        <source>The following shortcuts are assigned to multiple actions:

%1

Please resolve these conflicts before saving.</source>
        <translation>以下快捷键被分配给了多个操作：

%1

请在保存前解决这些冲突。</translation>
    </message>
    <message>
        <source>Keybinds</source>
        <translation>快捷键</translation>
    </message>
</context>
<context>
    <name>KnobWidget</name>
    <message>
        <source>Drag up or down (Shift: finer), or use the wheel. Double-click: default. Enter: type a value.</source>
        <translation>上下拖动（Shift：更精细），或使用滚轮。双击：默认值。回车：输入数值。</translation>
    </message>
</context>
<context>
    <name>LanLiveJoinDialog</name>
    <message>
        <source>Join LAN Live Session</source>
        <translation>加入局域网实时会话</translation>
    </message>
    <message>
        <source>Enter the 4-character pairing code your host shared with you. Both peers must be on the same local network.</source>
        <translation>输入主持人分享给你的 4 位配对代码。双方必须处于同一局域网。</translation>
    </message>
    <message>
        <source>Pairing code:</source>
        <translation>配对代码：</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>连接</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>代码必须恰好为 4 个字符。</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>正在局域网中搜索代码 %1…</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ 已连接到 %1。</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message>
        <source>⚠ No host with code %1 found in 30 seconds. Make sure both peers are on the same network and the host has clicked Start.</source>
        <translation>⚠ 30 秒内未找到代码为 %1 的主持人。请确认双方在同一网络，且主持人已点击“开始”。</translation>
    </message>
</context>
<context>
    <name>LanLiveSession</name>
    <message>
        <source>LAN session ended — file was closed.</source>
        <translation>局域网会话已结束 — 文件已关闭。</translation>
    </message>
    <message>
        <source>Could not open a TCP port for the LAN session.</source>
        <translation>无法为局域网会话打开 TCP 端口。</translation>
    </message>
    <message>
        <source>Could not bind multicast announce socket. Other peers in your LAN won&apos;t auto-discover this session.</source>
        <translation>无法绑定组播通告套接字。局域网内的其他协作者将无法自动发现此会话。</translation>
    </message>
    <message>
        <source>Hosting LAN session — code %1, port %2.</source>
        <translation>正在主持局域网会话 — 代码 %1，端口 %2。</translation>
    </message>
    <message>
        <source>A pairing code is required.</source>
        <translation>需要配对码。</translation>
    </message>
    <message>
        <source>Could not bind to the multicast group. Try the manual-IP fallback if your network blocks UDP multicast.</source>
        <translation>无法绑定组播组。如果网络屏蔽了 UDP 组播，请尝试手动 IP 方式。</translation>
    </message>
    <message>
        <source>Searching the LAN for code %1…</source>
        <translation>正在局域网中搜索代码 %1…</translation>
    </message>
    <message>
        <source>Sharing code %1 — waiting for peer(s)…</source>
        <translation>正在共享代码 %1 — 等待协作者…</translation>
    </message>
    <message>
        <source>Peer joining — establishing connection…</source>
        <translation>协作者正在加入 — 正在建立连接…</translation>
    </message>
    <message>
        <source>WAN session failed (%1): %2</source>
        <translation>互联网会话失败（%1）：%2</translation>
    </message>
    <message>
        <source>Reconnecting (attempt %1 of %2)…</source>
        <translation>正在重连（第 %1 次，共 %2 次）…</translation>
    </message>
    <message>
        <source>WAN connection failed: %1</source>
        <translation>互联网连接失败：%1</translation>
    </message>
    <message>
        <source>Starting WAN session — contacting rendezvous…</source>
        <translation>正在启动互联网会话 — 联系会合服务…</translation>
    </message>
    <message>
        <source>A rendezvous code is required.</source>
        <translation>需要会合码。</translation>
    </message>
    <message>
        <source>Code verified — gathering candidates…</source>
        <translation>代码已验证 — 正在收集候选地址…</translation>
    </message>
    <message>
        <source>Host answered — establishing connection…</source>
        <translation>主持人已响应 — 正在建立连接…</translation>
    </message>
    <message>
        <source>Rendezvous (%1): %2</source>
        <translation>会合（%1）：%2</translation>
    </message>
    <message>
        <source>Transport: %1</source>
        <translation>传输：%1</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>正在查询代码 %1…</translation>
    </message>
    <message>
        <source>LAN session ended.</source>
        <translation>局域网会话已结束。</translation>
    </message>
    <message>
        <source>Host-takeover is a host-only privilege.</source>
        <translation>收回编辑权是主持人专属权限。</translation>
    </message>
    <message>
        <source>Only the current presenter can transfer the hat.</source>
        <translation>只有当前演示者才能转交编辑权。</translation>
    </message>
    <message>
        <source>%1 has disconnected — the hat stays with you.</source>
        <translation>%1 已断开连接 — 编辑权仍在你手中。</translation>
    </message>
    <message>
        <source>the target peer</source>
        <translation>目标协作者</translation>
    </message>
    <message>
        <source>message too large</source>
        <translation>消息过大</translation>
    </message>
    <message>
        <source>rate limit</source>
        <translation>触发频率限制</translation>
    </message>
    <message>
        <source>Session is now in Show mode. You are the presenter.</source>
        <translation>会话已切换到演示模式。你是演示者。</translation>
    </message>
    <message>
        <source>Session is now in Edit mode. All peers can edit again.</source>
        <translation>会话已切换到编辑模式。所有协作者都可以编辑了。</translation>
    </message>
    <message>
        <source>Host switched the session to Show mode.</source>
        <translation>主持人已将会话切换到演示模式。</translation>
    </message>
    <message>
        <source>Host switched the session back to Edit mode.</source>
        <translation>主持人已将会话切回编辑模式。</translation>
    </message>
    <message>
        <source>Live sync paused — last edit was too large to send. Save and split the change, or leave the session and rejoin.</source>
        <translation>实时同步已暂停 — 上次编辑过大，无法发送。请保存并拆分改动，或离开会话后重新加入。</translation>
    </message>
    <message>
        <source>Connecting to %1 (%2:%3)…</source>
        <translation>正在连接 %1（%2:%3）…</translation>
    </message>
    <message>
        <source>Joined LAN session hosted by %1.</source>
        <translation>已加入由 %1 主持的局域网会话。</translation>
    </message>
    <message>
        <source>Disconnected from host. LAN session ended.</source>
        <translation>与主持人断开连接。局域网会话已结束。</translation>
    </message>
    <message>
        <source>Peer connected — %1 total.</source>
        <translation>协作者已连接 — 共 %1 位。</translation>
    </message>
    <message>
        <source>Peer disconnected — %1 remaining.</source>
        <translation>协作者已断开 — 剩余 %1 位。</translation>
    </message>
    <message>
        <source>Peer %1 reconnected at the same commit — no merge needed.</source>
        <translation>协作者 %1 在同一提交上重新连接 — 无需合并。</translation>
    </message>
    <message>
        <source>Host file is too large for the LAN transport (over 24 MB). Save a slimmer .mid before sharing.</source>
        <translation>主持人文件超出局域网传输上限（超过 24 MB）。请先保存为更精简的 .mid 再共享。</translation>
    </message>
    <message>
        <source>Host hasn&apos;t saved this file yet. Tell the host to save the .mid before joining.</source>
        <translation>主持人尚未保存此文件。请让主持人先保存 .mid 再加入。</translation>
    </message>
    <message>
        <source>Joined LAN session — synced from %1</source>
        <translation>已加入局域网会话 — 已从 %1 同步</translation>
    </message>
    <message>
        <source>Sync: extend file length</source>
        <translation>同步：延长文件长度</translation>
    </message>
    <message>
        <source>Sync: shrink file length</source>
        <translation>同步：缩短文件长度</translation>
    </message>
    <message>
        <source>Host rejected the connection.</source>
        <translation>主持人拒绝了连接。</translation>
    </message>
    <message>
        <source>Couldn&apos;t build a merge bundle from your history.</source>
        <translation>无法根据你的历史构建合并 bundle。</translation>
    </message>
    <message>
        <source>Merge was not applied - the peer is no longer connected.</source>
        <translation>未应用合并 — 协作者已断开连接。</translation>
    </message>
    <message>
        <source>Merge was not applied - the session has ended.</source>
        <translation>未应用合并 — 会话已结束。</translation>
    </message>
    <message>
        <source>Merge from %1 was not applied - the session has ended.</source>
        <translation>未应用来自 %1 的合并 — 会话已结束。</translation>
    </message>
    <message>
        <source>Host doesn&apos;t want to merge your changes right now.</source>
        <translation>主持人不希望现在合并你的更改。</translation>
    </message>
    <message>
        <source>host</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(anonymous)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Peer %1 reconnected, fast-forwarded by %n commit(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Peer %1 has unmerged commits — awaiting their bundle…</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Live edits paused for review: %n hunk(s) waiting from %1.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Live sync from %1: %n hunk(s) applied, %2 skipped.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Warning: host&apos;s file has more tracks (%1) than yours (%2). %n event(s) will be skipped — open the same .mid on both PCs.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 accepted %n change(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 rejected all %n change(s) — see log.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ %1 accepted %2 of %n change(s) — %3 skipped.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Collaboration history synced from host (%n entry(ies)).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Host has %n collaboration entry(ies) but Collaboration is disabled in your Settings — entries not adopted.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Could not adopt host&apos;s %n collaboration entry(ies) — see midieditor_ai.log for details.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Welcome back — fast-forwarded %n change(s) from %1.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ The peer accepted %n change(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer rejected all %n change(s) — see log.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The peer accepted %1 of %n change(s) — %2 skipped.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LanLiveStartDialog</name>
    <message>
        <source>LAN Live Session</source>
        <translation>局域网实时会话</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a LAN Live Session.&lt;/b&gt;&lt;br&gt;Share the code with peers on the same network. Their edits will flow into your file every second, and yours into theirs.</source>
        <translation>&lt;b&gt;你正在主持一个局域网实时会话。&lt;/b&gt;&lt;br&gt;把代码分享给同一网络中的协作者。他们的编辑会每秒流入你的文件，你的编辑也会流入他们的文件。</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>复制代码</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>仅将 4 位代码复制到剪贴板。</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>复制邀请</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>复制一段友好的邀请文字，可粘贴到 Discord / 聊天 / 邮件中。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peers&lt;/b&gt;</source>
        <translation>&lt;b&gt;已连接的协作者&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>结束会话</translation>
    </message>
    <message>
        <source>(waiting for someone to join…)</source>
        <translation>（等待有人加入…）</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ 代码 %1 已复制到剪贴板。</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI LAN live session.

In MidiEditor: Collab → Join LAN Live Session…
Code: %1

(Both PCs must be on the same local network.)</source>
        <translation>加入我的 MidiEditor AI 局域网实时会话。

在 MidiEditor 中：协作 → 加入局域网实时会话…
代码：%1

（两台电脑必须在同一局域网内。）</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ 邀请已复制 — 可粘贴到 Discord、聊天或邮件中。</translation>
    </message>
</context>
<context>
    <name>LanguagesDialog</name>
    <message>
        <source>Languages</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>English is built in. Other languages are downloaded here when you want them. A downloaded language is chosen in the Language list and is used after a restart of the editor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Language</source>
        <translation>界面语言</translation>
    </message>
    <message>
        <source>Texts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下载</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>打开文件夹</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>已取消</translation>
    </message>
    <message>
        <source>This is a development build (version %1): languages are offered for released versions only. Languages put into the languages folder by hand are listed below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Asking which languages version %1 offers...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the list is larger than allowed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the server sent the request on to a place that is not allowed</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No languages are offered for version %1 - a version that is not released, or a release without languages. Languages put into the languages folder by hand are listed below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the server answered %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Version %1 offers no other language yet.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Languages offered for version %1:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the list of languages is not valid (%1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The list of languages could not be loaded: %1. Languages that are installed are listed below.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%L1 of %L2 texts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>available</source>
        <translation>可用</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>已安装</translation>
    </message>
    <message>
        <source>update available</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>installed by hand</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1, in use</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Update</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下载 %1…</translation>
    </message>
    <message>
        <source>the languages folder %1 cannot be created</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 cannot be replaced</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 cannot be written</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>not an allowed file name: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 cannot be written: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is larger than the list says</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>无法写入磁盘</translation>
    </message>
    <message>
        <source>%1 is not the expected file (%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 已安装。</translation>
    </message>
    <message>
        <source>%1 was not installed: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove language</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove %1 from the languages folder?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 was removed.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 could not be removed completely: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The languages folder %1 cannot be created.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>LayoutSettingsWidget</name>
    <message>
        <source>%1 (Essential)</source>
        <extracomment>%1 = the name of a toolbar action that cannot be removed</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Customize Toolbar</source>
        <translation>自定义工具栏</translation>
    </message>
    <message>
        <source>Enable Customize Toolbar</source>
        <translation>启用自定义工具栏</translation>
    </message>
    <message>
        <source>Enable this to customize individual actions and their order. When disabled, uses ideal default layouts.</source>
        <translation>启用后可自定义各操作及其顺序。禁用时使用理想的默认布局。</translation>
    </message>
    <message>
        <source>Toolbar Layout</source>
        <translation>工具栏布局</translation>
    </message>
    <message>
        <source>Single row (compact)</source>
        <translation>单行（紧凑）</translation>
    </message>
    <message>
        <source>Double row (larger icons with text)</source>
        <translation>双行（较大图标带文字）</translation>
    </message>
    <message>
        <source>Toolbar Icon Size:</source>
        <translation>工具栏图标大小：</translation>
    </message>
    <message>
        <source>Toolbar Actions (drag to reorder):</source>
        <translation>工具栏操作（可拖动排序）：</translation>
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
        <translation>恢复默认</translation>
    </message>
    <message>
        <source>Standard Tool</source>
        <translation>标准工具</translation>
    </message>
    <message>
        <source>Select Left</source>
        <translation>向左选择</translation>
    </message>
    <message>
        <source>Select Right</source>
        <translation>向右选择</translation>
    </message>
    <message>
        <source>Select Single</source>
        <translation>单选</translation>
    </message>
    <message>
        <source>Select Box</source>
        <translation>框选</translation>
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
        <translation>删除音符</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>复制</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>粘贴</translation>
    </message>
    <message>
        <source>Glue Notes (Same Channel)</source>
        <translation>连接音符（同一通道）</translation>
    </message>
    <message>
        <source>Glue Notes (All Channels)</source>
        <translation>连接音符（所有通道）</translation>
    </message>
    <message>
        <source>Scissors</source>
        <translation>剪刀</translation>
    </message>
    <message>
        <source>Delete Overlaps</source>
        <translation>删除重叠音符</translation>
    </message>
    <message>
        <source>Back to Begin</source>
        <translation>回到开头</translation>
    </message>
    <message>
        <source>Back Marker</source>
        <translation>回到标记</translation>
    </message>
    <message>
        <source>Back</source>
        <translation>后退</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>暂停</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>录制</translation>
    </message>
    <message>
        <source>Forward</source>
        <translation>前进</translation>
    </message>
    <message>
        <source>Forward Marker</source>
        <translation>前进到标记</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>节拍器</translation>
    </message>
    <message>
        <source>Align Left</source>
        <translation>左对齐</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>均衡</translation>
    </message>
    <message>
        <source>Align Right</source>
        <translation>右对齐</translation>
    </message>
    <message>
        <source>Zoom Horizontal In</source>
        <translation>水平放大</translation>
    </message>
    <message>
        <source>Zoom Horizontal Out</source>
        <translation>水平缩小</translation>
    </message>
    <message>
        <source>Zoom Vertical In</source>
        <translation>垂直放大</translation>
    </message>
    <message>
        <source>Zoom Vertical Out</source>
        <translation>垂直缩小</translation>
    </message>
    <message>
        <source>Lock Screen</source>
        <translation>锁定屏幕</translation>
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
        <translation>小节</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>拍号</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Move All Directions</source>
        <translation>全方向移动</translation>
    </message>
    <message>
        <source>Move Left/Right</source>
        <translation>左右移动</translation>
    </message>
    <message>
        <source>Move Up/Down</source>
        <translation>上下移动</translation>
    </message>
    <message>
        <source>Size Change</source>
        <translation>改变大小</translation>
    </message>
    <message>
        <source>MIDI Panic</source>
        <translation>MIDI 紧急停止</translation>
    </message>
    <message>
        <source>Transpose Selection</source>
        <translation>移调所选</translation>
    </message>
    <message>
        <source>Transpose Up</source>
        <translation>升调</translation>
    </message>
    <message>
        <source>Transpose Down</source>
        <translation>降调</translation>
    </message>
    <message>
        <source>Explode Chords to Tracks</source>
        <translation>将和弦拆分到轨道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>将通道拆分到轨道</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>修复 X|V 通道</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV 鼓音拆分</translation>
    </message>
    <message>
        <source>Check FFXIV Playability</source>
        <translation>检查 FFXIV 可演奏性</translation>
    </message>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI 可视化器</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>歌词可视化器</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 服务器</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色库模式</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色库模式</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64 引擎切换（SF2/EMU）</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV 声部表</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>光标时间</translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>歌曲规划</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>转录</translation>
    </message>
    <message>
        <source>Monitor</source>
        <translation>监视器</translation>
    </message>
    <message>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>撤销</translation>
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
        <translation>日志</translation>
    </message>
    <message>
        <source>Controls how much detail the app writes to &lt;i&gt;midieditor_ai.log&lt;/i&gt; next to the executable. Pick the lowest level that still surfaces what you&apos;re investigating &amp;mdash; &lt;i&gt;Debug&lt;/i&gt; can produce hundreds of lines per second on a busy session.&lt;br&gt;&lt;br&gt;These rules apply to the whole app (Qt internals, MIDI engine, AI runner, collaboration, &amp;hellip;). For just-collab verbose logging use &lt;i&gt;Settings &amp;rarr; Collaboration &amp;rarr; Enable verbose collaboration logging&lt;/i&gt; instead.</source>
        <translation>控制程序向可执行文件旁的 &lt;i&gt;midieditor_ai.log&lt;/i&gt; 写入多少细节。请选择仍能呈现你所排查内容的最低级别 &amp;mdash; 在繁忙会话中，&lt;i&gt;调试&lt;/i&gt; 每秒可能产生数百行。&lt;br&gt;&lt;br&gt;这些规则作用于整个程序（Qt 内部、MIDI 引擎、AI 运行器、协作等）。若只想为协作启用详细日志，请改用 &lt;i&gt;设置 &amp;rarr; 协作 &amp;rarr; 启用协作详细日志&lt;/i&gt;。</translation>
    </message>
    <message>
        <source>&lt;b&gt;What gets logged&lt;/b&gt;</source>
        <translation>&lt;b&gt;记录内容&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>No logging. The file stops growing entirely.</source>
        <translation>不记录。文件完全停止增长。</translation>
    </message>
    <message>
        <source>Errors only</source>
        <translation>仅错误</translation>
    </message>
    <message>
        <source>Critical / fatal entries. Catches crashes; misses everything else.</source>
        <translation>严重/致命记录。可捕获崩溃；其他内容一律不记录。</translation>
    </message>
    <message>
        <source>Warnings (default)</source>
        <translation>警告（默认）</translation>
    </message>
    <message>
        <source>+ recoverable issues, suspect state, network warnings.</source>
        <translation>另加可恢复的问题、可疑状态、网络警告。</translation>
    </message>
    <message>
        <source>Info (verbose)</source>
        <translation>信息（详细）</translation>
    </message>
    <message>
        <source>+ lifecycle events: session start/stop, file load, sync ticks.</source>
        <translation>另加生命周期事件：会话开始/停止、文件加载、同步 tick。</translation>
    </message>
    <message>
        <source>Debug (very verbose)</source>
        <translation>调试（非常详细）</translation>
    </message>
    <message>
        <source>+ per-frame trace, every tool call, ICE candidates, raw frames.</source>
        <translation>另加逐帧跟踪、每次工具调用、ICE 候选、原始帧。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview&lt;/b&gt; &amp;mdash; sample lines you&apos;d see at the selected level</source>
        <translation>&lt;b&gt;预览&lt;/b&gt; &amp;mdash; 所选级别下会看到的样例行</translation>
    </message>
    <message>
        <source>Open log file</source>
        <translation>打开日志文件</translation>
    </message>
    <message>
        <source>Open midieditor_ai.log in your default text editor / file viewer.</source>
        <translation>用默认文本编辑器/文件查看器打开 midieditor_ai.log。</translation>
    </message>
    <message>
        <source>&lt;i&gt;Rotates at 10 MB &amp;middot; .log.1 / .2 / .3 backups&lt;/i&gt;</source>
        <translation>&lt;i&gt;达 10 MB 时轮转 &amp;middot; .log.1 / .2 / .3 备份&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Advanced &amp;mdash; per-category overrides (one Qt filter rule per line)&lt;/i&gt;</source>
        <translation>&lt;i&gt;高级 &amp;mdash; 按类别覆盖（每行一条 Qt 过滤规则）&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Standard Qt logging filter rules. Per-category overrides take precedence over the level above. One rule per line. Empty = no overrides.

Examples:
  midieditor.collab.diff=true        — enable a single category
  midieditor.collab.rtc.*.debug=false — silence rtc-only debug
  qt.*=false                          — silence all of Qt</source>
        <translation>标准 Qt 日志过滤规则。按类别覆盖优先于上方的级别设置。每行一条规则。留空 = 不覆盖。

示例：
  midieditor.collab.diff=true        — 启用单个类别
  midieditor.collab.rtc.*.debug=false — 屏蔽仅 rtc 的调试
  qt.*=false                          — 屏蔽所有 Qt 日志</translation>
    </message>
    <message>
        <source>(no log lines emitted at any severity)</source>
        <translation>（任何严重级别都不输出日志行）</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: none.&lt;/b&gt; No entries written. Pick this if you don&apos;t need a log at all.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;文件增长：无。&lt;/b&gt; 不写入任何记录。如果你完全不需要日志，请选择此项。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: minimal.&lt;/b&gt; Only critical / fatal lines (~kilobytes per session). Best when you want to keep the log file tiny but still capture crashes.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;文件增长：极少。&lt;/b&gt; 仅记录严重/致命行（每会话约几 KB）。适合希望日志文件保持很小但仍能捕获崩溃的场景。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E2; &lt;b&gt;File growth: small.&lt;/b&gt; A few hundred lines per typical session (~tens of KB). The default and the right choice for normal use.</source>
        <translation>&amp;#x1F7E2; &lt;b&gt;文件增长：较少。&lt;/b&gt; 典型会话约几百行（约几十 KB）。默认值，也是日常使用的正确选择。</translation>
    </message>
    <message>
        <source>&amp;#x1F7E1; &lt;b&gt;File growth: moderate.&lt;/b&gt; Sync-tick summaries, session lifecycle, traffic counters &amp;mdash; roughly a few MB per hour of active editing. Useful when reproducing a Live-Mode issue.</source>
        <translation>&amp;#x1F7E1; &lt;b&gt;文件增长：中等。&lt;/b&gt; 同步 tick 摘要、会话生命周期、流量计数 &amp;mdash; 活跃编辑时约每小时几 MB。复现实时模式问题时很有用。</translation>
    </message>
    <message>
        <source>&amp;#x1F534; &lt;b&gt;File growth: large + perf hit.&lt;/b&gt; Every frame, every ICE candidate, every diff iteration &amp;mdash; tens to hundreds of MB per hour, can lag the editor while writing. Use only briefly while debugging; switch back to &lt;i&gt;Warnings&lt;/i&gt; afterwards. Files rotate at 10&amp;nbsp;MB so disk usage caps at ~40&amp;nbsp;MB.</source>
        <translation>&amp;#x1F534; &lt;b&gt;文件增长：较大 + 性能下降。&lt;/b&gt; 每一帧、每个 ICE 候选、每次 diff 迭代 &amp;mdash; 每小时数十到数百 MB，写入时可能导致编辑器卡顿。仅在排查问题时短暂使用，之后请切回 &lt;i&gt;警告&lt;/i&gt;。文件在 10&amp;nbsp;MB 时轮转，因此磁盘占用上限约 40&amp;nbsp;MB。</translation>
    </message>
</context>
<context>
    <name>LyricImportDialog</name>
    <message>
        <source>Import Lyrics</source>
        <translation>导入歌词</translation>
    </message>
    <message>
        <source>Paste or type your lyrics below (one line = one phrase):</source>
        <translation>在下方粘贴或输入歌词（一行 = 一个乐句）：</translation>
    </message>
    <message>
        <source>Verse 1:
I walk along the empty road
The only one that I have ever known

Chorus:
And the stars are shining bright</source>
        <translation>主歌 1：
我独自走在这条空荡的路上
那是我唯一熟悉的路

副歌：
群星正闪耀明亮</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>选项</translation>
    </message>
    <message>
        <source>Skip empty lines (treat as phrase separators)</source>
        <translation>跳过空行（视为乐句分隔）</translation>
    </message>
    <message>
        <source>Skip lines starting with [ ] (section headers)</source>
        <translation>跳过以 [ ] 开头的行（段落标题）</translation>
    </message>
    <message>
        <source>Default phrase duration:</source>
        <translation>默认乐句时长：</translation>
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
        <translation>预览：检测到 0 个乐句</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Later</source>
        <translation>导入并稍后同步</translation>
    </message>
    <message>
        <source>Creates blocks with placeholder timings.
Use Tap-to-Sync later to set precise timings.</source>
        <translation>创建带占位时间的块。
稍后使用“点按同步”设置精确时间。</translation>
    </message>
    <message>
        <source>Import with Even Spacing</source>
        <translation>按均等间隔导入</translation>
    </message>
    <message>
        <source>Distributes phrases evenly across the file duration.</source>
        <translation>将乐句均匀分布到文件总时长内。</translation>
    </message>
    <message>
        <source>Import &amp;&amp; Sync Now</source>
        <translation>导入并立即同步</translation>
    </message>
    <message>
        <source>Import with placeholder timings and immediately
open the Tap-to-Sync dialog.</source>
        <translation>以占位时间导入，并立即
打开“点按同步”对话框。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message numerus="yes">
        <source>Preview: %n phrase(s) detected</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricManager</name>
    <message>
        <source>Edit Lyric Metadata</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Add Lyric Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove Lyric Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Move Lyric Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edit Lyric Text</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Import Lyrics from Text</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Import Lyrics from SRT</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export Lyrics to MIDI</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>清除所有歌词</translation>
    </message>
</context>
<context>
    <name>LyricMetadataDialog</name>
    <message>
        <source>Lyric Settings</source>
        <translation>歌词设置</translation>
    </message>
    <message>
        <source>These fields are used when exporting to LRC format.
They correspond to standard LRC header tags.</source>
        <translation>导出为 LRC 格式时会用到这些字段。
它们对应标准 LRC 头部标签。</translation>
    </message>
    <message>
        <source>e.g. Happy Tunes</source>
        <translation>例如：Happy Tunes</translation>
    </message>
    <message>
        <source>Artist [ar]:</source>
        <translation>艺术家 [ar]：</translation>
    </message>
    <message>
        <source>e.g. Saufen</source>
        <translation>例如：Saufen</translation>
    </message>
    <message>
        <source>Title [ti]:</source>
        <translation>标题 [ti]：</translation>
    </message>
    <message>
        <source>e.g. Greatest Hits</source>
        <translation>例如：Greatest Hits</translation>
    </message>
    <message>
        <source>Album [al]:</source>
        <translation>专辑 [al]：</translation>
    </message>
    <message>
        <source>e.g. John Doe</source>
        <translation>例如：John Doe</translation>
    </message>
    <message>
        <source>Lyrics by [by]:</source>
        <translation>作词 [by]：</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> ms</translation>
    </message>
    <message>
        <source>Positive = lyrics appear later, Negative = earlier</source>
        <translation>正值 = 歌词显示更晚，负值 = 更早</translation>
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
        <translation>同步歌词</translation>
    </message>
    <message>
        <source>Stopped: 00:00 / %1</source>
        <translation>已停止：00:00 / %1</translation>
    </message>
    <message>
        <source>Current phrase (%1 / %2):</source>
        <translation>当前乐句（%1 / %2）：</translation>
    </message>
    <message>
        <source>Upcoming:</source>
        <translation>即将到来：</translation>
    </message>
    <message>
        <source>HOLD [Space] while the phrase is being sung
Press = phrase starts    Release = phrase ends</source>
        <translation>乐句演唱期间按住 [空格]
按下 = 乐句开始    松开 = 乐句结束</translation>
    </message>
    <message>
        <source>Scroll editor</source>
        <translation>滚动编辑器</translation>
    </message>
    <message>
        <source>Scroll the background editor during playback</source>
        <translation>播放时滚动背景编辑器</translation>
    </message>
    <message>
        <source>Rewind 5s</source>
        <translation>后退 5 秒</translation>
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
        <translation>撤销上一步</translation>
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
        <translation>所有乐句已同步！</translation>
    </message>
    <message>
        <source>No lyrics available</source>
        <translation>没有可用的歌词</translation>
    </message>
    <message>
        <source>--- end of lyrics ---</source>
        <translation>--- 歌词结束 ---</translation>
    </message>
    <message>
        <source>All phrases synced! Press Done to apply timings.</source>
        <translation>所有乐句已同步！按“完成”以应用时间。</translation>
    </message>
    <message numerus="yes">
        <source>Synced: %1 / %n phrase(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>LyricTimelineWidget</name>
    <message>
        <source>Edit Text...</source>
        <translation>编辑文本…</translation>
    </message>
    <message>
        <source>Delete Block</source>
        <translation>删除块</translation>
    </message>
    <message>
        <source>Split at Cursor</source>
        <translation>在光标处拆分</translation>
    </message>
    <message>
        <source>Merge with Next</source>
        <translation>与下一块合并</translation>
    </message>
    <message>
        <source>Insert Block Before</source>
        <translation>在前插入块</translation>
    </message>
    <message>
        <source>Insert Block After</source>
        <translation>在后插入块</translation>
    </message>
    <message>
        <source>Edit Lyric</source>
        <translation>编辑歌词</translation>
    </message>
    <message>
        <source>Lyric text:</source>
        <translation>歌词文本：</translation>
    </message>
    <message>
        <source>Insert Block Here</source>
        <translation>在此插入块</translation>
    </message>
    <message>
        <source>Lyric Settings...</source>
        <translation>歌词设置…</translation>
    </message>
    <message>
        <source>No lyrics — add Text or Lyric events to see them here</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <source>Edit Lyric Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Delete Lyric Blocks</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Split Lyric Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Merge Lyric Blocks</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>MIDI Visualizer</source>
        <translation>MIDI 可视化</translation>
    </message>
    <message>
        <source>MIDI activity visualizer - shows per-channel velocity during playback</source>
        <translation>MIDI 活动可视化 — 播放时显示各通道的力度</translation>
    </message>
    <message>
        <source>Cursor Time</source>
        <translation>光标时间</translation>
    </message>
    <message>
        <source>Retro time display — cursor / playback time, length, remaining, BPM, bar; click to cycle</source>
        <translation>复古时间显示 — 光标/播放时间、总长、剩余、BPM、小节；单击切换</translation>
    </message>
    <message>
        <source>Lyric Visualizer</source>
        <translation>歌词可视化</translation>
    </message>
    <message>
        <source>Live lyric display — shows current lyrics during playback (karaoke-style)</source>
        <translation>实时歌词显示 — 播放时显示当前歌词（卡拉 OK 风格）</translation>
    </message>
    <message>
        <source>MCP Server</source>
        <translation>MCP 服务器</translation>
    </message>
    <message>
        <source>Toggle MCP Server on/off</source>
        <translation>开启/关闭 MCP 服务器</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色库模式</translation>
    </message>
    <message>
        <source>Toggle FFXIV SoundFont Mode on/off</source>
        <translation>开启/关闭 FFXIV 音色库模式</translation>
    </message>
    <message>
        <source>C64 SoundFont Mode</source>
        <translation>C64 音色库模式</translation>
    </message>
    <message>
        <source>Toggle C64 SoundFont Mode (SID waveform presets) on/off</source>
        <translation>开启/关闭 C64 音色库模式（SID 波形预设）</translation>
    </message>
    <message>
        <source>C64 Engine Switch (SF2/EMU)</source>
        <translation>C64 引擎切换（SF2/EMU）</translation>
    </message>
    <message>
        <source>Retro toolbar switch to pick the C64 engine: SoundFont or Emulation</source>
        <translation>复古工具栏开关：选择 C64 引擎（音色库或模拟）</translation>
    </message>
    <message>
        <source>FFXIV Voice Gauge</source>
        <translation>FFXIV 声部计</translation>
    </message>
    <message>
        <source>FFXIV voice-load gauge — shows how many of the 16 simultaneous voices are in use</source>
        <translation>FFXIV 声部负载计 — 显示 16 个同时发声的声部已用多少个</translation>
    </message>
    <message>
        <source>New tab (new empty document)</source>
        <translation>新建标签页（新建空白文档）</translation>
    </message>
    <message>
        <source>A second editor group is collapsed here - click to restore it</source>
        <translation>此处的第二编辑区已折叠 — 单击恢复</translation>
    </message>
    <message>
        <source>Close the collapsed second editor group and its tabs</source>
        <translation>关闭已折叠的第二编辑区及其标签页</translation>
    </message>
    <message>
        <source>Lyrics</source>
        <translation>歌词</translation>
    </message>
    <message>
        <source>FFXIV
Voices</source>
        <translation>FFXIV
声部</translation>
    </message>
    <message>
        <source>Add track</source>
        <translation>添加轨道</translation>
    </message>
    <message>
        <source>All tracks audible</source>
        <translation>所有轨道可听</translation>
    </message>
    <message>
        <source>Mute all tracks</source>
        <translation>静音所有轨道</translation>
    </message>
    <message>
        <source>Show all tracks</source>
        <translation>显示所有轨道</translation>
    </message>
    <message>
        <source>Hide all tracks</source>
        <translation>隐藏所有轨道</translation>
    </message>
    <message>
        <source>Tracks</source>
        <translation>轨道</translation>
    </message>
    <message>
        <source>All channels audible</source>
        <translation>所有通道可听</translation>
    </message>
    <message>
        <source>Mute all channels</source>
        <translation>静音所有通道</translation>
    </message>
    <message>
        <source>Show all channels</source>
        <translation>显示所有通道</translation>
    </message>
    <message>
        <source>Hide all channels</source>
        <translation>隐藏所有通道</translation>
    </message>
    <message>
        <source>Channels</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>Protocol</source>
        <translation>事件记录</translation>
    </message>
    <message>
        <source>Event</source>
        <translation>事件</translation>
    </message>
    <message>
        <source>Collaboration</source>
        <translation>协作</translation>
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
        <translation>你最后一条聊天消息未送达（%1），其他协作者没有看到。</translation>
    </message>
    <message>
        <source>Add new events to ...</source>
        <translation>添加新事件到…</translation>
    </message>
    <message>
        <source>Channel: </source>
        <translation>通道： </translation>
    </message>
    <message>
        <source>Percussion channel</source>
        <translation>打击乐通道</translation>
    </message>
    <message>
        <source>Track: </source>
        <translation>轨道： </translation>
    </message>
    <message>
        <source>MidiPilot</source>
        <translation>MidiPilot</translation>
    </message>
    <message>
        <source>Song Plan</source>
        <translation>歌曲规划</translation>
    </message>
    <message>
        <source>MidiCreator</source>
        <translation>MidiCreator</translation>
    </message>
    <message>
        <source>A whole song from a description - the language model plans, the MIDI model composes</source>
        <translation>用一段描述生成整首歌曲 — 语言模型负责规划，MIDI 模型负责作曲</translation>
    </message>
    <message>
        <source>MIDI generation with music-generation models: continue, compose, re-pitch - several variants per run</source>
        <translation>使用音乐生成模型的 MIDI 生成：续写、创作、重新音高 — 每次运行生成多个变体</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>转录</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI with a model that runs on this PC</source>
        <translation>用本机运行的模型将录音转换为 MIDI</translation>
    </message>
    <message>
        <source>CPU, memory, GPU and video memory, and what the local model servers use</source>
        <translation>CPU、内存、GPU 与显存，以及本地模型服务的占用情况</translation>
    </message>
    <message>
        <source>Auto-saved</source>
        <translation>已自动保存</translation>
    </message>
    <message>
        <source>Undo history of the active document and the undo-snapshot memory of all open tabs (structural estimate; Task Manager shows more).
It is a running total: it does not drop on Undo (undone steps stay in memory so Redo can restore them) and it does not drop when redo steps are discarded by a new edit - read it as an upper bound. Closed tabs leave the figure, but their history stays in memory until the app closes.</source>
        <translation>当前文档的撤销历史，以及所有已打开标签页的撤销快照内存（结构估算；任务管理器显示的会更多）。
这是一个累计值：撤销时不会下降（被撤销的步骤仍留在内存中，以便重做时恢复），新编辑丢弃重做步骤时也不会下降 —— 请把它理解为上限值。已关闭的标签页不再计入，但它们的历史会一直留在内存中，直到程序关闭。</translation>
    </message>
    <message>
        <source>Local</source>
        <translation>本地</translation>
    </message>
    <message>
        <source>Online</source>
        <translation>在线</translation>
    </message>
    <message>
        <source>%1: hosting (%2) — waiting for peers</source>
        <translation>%1：正在主持（%2）— 等待协作者</translation>
    </message>
    <message>
        <source>%1: joined %2</source>
        <translation>%1：已加入 %2</translation>
    </message>
    <message>
        <source>Tabs are locked for the live collaboration session</source>
        <translation>实时协作会话期间标签页已锁定</translation>
    </message>
    <message>
        <source>%1 cannot be opened. %2</source>
        <translation>无法打开 %1。%2</translation>
    </message>
    <message>
        <source>Tabs are locked</source>
        <translation>标签页已锁定</translation>
    </message>
    <message>
        <source>The live collaboration session keeps the editor on one document.</source>
        <translation>实时协作会话期间，编辑器只能停留在同一份文档上。</translation>
    </message>
    <message>
        <source>Drop to transcribe</source>
        <translation>拖放以转录</translation>
    </message>
    <message>
        <source>The recording goes to the Transcribe tab.</source>
        <translation>录音将放入「转录」标签页。</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>无法读取此录音</translation>
    </message>
    <message>
        <source>Drop to open</source>
        <translation>拖放以打开</translation>
    </message>
    <message>
        <source>Opens in a new tab in this group.</source>
        <translation>在此分组的新标签页中打开。</translation>
    </message>
    <message>
        <source>Opens in a new tab.</source>
        <translation>在新标签页中打开。</translation>
    </message>
    <message>
        <source>This file type cannot be opened</source>
        <translation>无法打开此文件类型</translation>
    </message>
    <message>
        <source>Presenter is using: %1</source>
        <translation>演示者正在使用：%1</translation>
    </message>
    <message>
        <source>New tab in this editor group</source>
        <translation>在此编辑区新建标签页</translation>
    </message>
    <message>
        <source>Sync this view to the left for comparison: scroll, cursor and playback follow the left view, and this side becomes read-only</source>
        <translation>将此视图同步到左侧以便对比：滚动、光标与播放都跟随左侧视图，右侧变为只读</translation>
    </message>
    <message>
        <source>Collapse this group (keep its tabs; Split restores it)</source>
        <translation>折叠此编辑区（保留标签页；分屏可恢复）</translation>
    </message>
    <message>
        <source>Close this group and all its tabs</source>
        <translation>关闭此编辑区及其所有标签页</translation>
    </message>
    <message>
        <source>Editor Groups</source>
        <translation>编辑区</translation>
    </message>
    <message>
        <source>Open a second file in another tab, then split to move it into a second editor group.</source>
        <translation>在另一个标签页中打开第二个文件，然后分屏将其移入第二编辑区。</translation>
    </message>
    <message>
        <source>Moved %1 into a second editor group (click a pane to focus it)</source>
        <translation>已将 %1 移入第二编辑区（单击窗格可聚焦）</translation>
    </message>
    <message>
        <source>Group 2 (%1)</source>
        <translation>编辑区 2（%1）</translation>
    </message>
    <message>
        <source>Second editor group collapsed - its tabs are kept (Split restores it)</source>
        <translation>第二编辑区已折叠 — 标签页已保留（分屏可恢复）</translation>
    </message>
    <message>
        <source>Second editor group restored</source>
        <translation>第二编辑区已恢复</translation>
    </message>
    <message>
        <source>Second editor group closed</source>
        <translation>第二编辑区已关闭</translation>
    </message>
    <message>
        <source>Untitled</source>
        <translation>未命名</translation>
    </message>
    <message>
        <source>New Tab</source>
        <translation>新建标签页</translation>
    </message>
    <message>
        <source>Open a new empty document in a tab (in the focused group)</source>
        <translation>在标签页中新建空白文档（位于当前聚焦的编辑区）</translation>
    </message>
    <message>
        <source>Split into a second editor group / close it again</source>
        <translation>分屏到第二编辑区 / 再次关闭</translation>
    </message>
    <message>
        <source>Duplicate the current document into a new tab</source>
        <translation>将当前文档复制到新标签页</translation>
    </message>
    <message>
        <source>Close All Tabs</source>
        <translation>关闭所有标签页</translation>
    </message>
    <message>
        <source>Close all tabs in both editor groups (with save prompts), then start fresh</source>
        <translation>关闭两个编辑区中的所有标签页（会提示保存），然后重新开始</translation>
    </message>
    <message>
        <source>%1 (copy)</source>
        <translation>%1（副本）</translation>
    </message>
    <message>
        <source>Clone Tab</source>
        <translation>克隆标签页</translation>
    </message>
    <message>
        <source>Could not duplicate the current document.</source>
        <translation>无法复制当前文档。</translation>
    </message>
    <message>
        <source>The editor is shutting down.</source>
        <translation>编辑器正在关闭。</translation>
    </message>
    <message>
        <source>A live collaboration session keeps the editor on one document - the result can be opened as a tab when the session has ended.</source>
        <translation>实时协作会话期间，编辑器只能停留在同一份文档上 — 会话结束后，结果可以作为标签页打开。</translation>
    </message>
    <message>
        <source>The generated file could not be read.</source>
        <translation>无法读取生成的文件。</translation>
    </message>
    <message>
        <source>A live session began: what the generator had under way was stopped. A song build can be resumed after the session.</source>
        <translation>实时会话已开始：生成器正在进行的任务已停止。会话结束后可以继续构建歌曲。</translation>
    </message>
    <message>
        <source>No variants of MidiPilot&apos;s Creator wait for a pick.</source>
        <translation>MidiPilot 创作器没有待选的变体。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime, so it cannot run models on this PC: re-pitching needs an Orpheus model running here.</source>
        <translation>此版本不含 ONNX Runtime，无法在本机运行模型：重新音高需要在本机运行 Orpheus 模型。</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - set one up in Settings &gt; MidiPilot AI.</source>
        <translation>MidiPilot 尚未配置 AI 服务商 — 请在「设置 &gt; MidiPilot AI」中配置。</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s Creator still works on other bars - pick a variant (or keep none) first.</source>
        <translation>MidiPilot 创作器仍在处理其他小节 — 请先选择一个变体（或选择不保留）。</translation>
    </message>
    <message>
        <source>MidiPilot is still answering - wait for it, or click Stop.</source>
        <translation>MidiPilot 仍在回答 — 请稍候，或点击「停止」。</translation>
    </message>
    <message>
        <source>MidiPilot stays in its current chat (the Creator mode starts a new one), or it is busy.</source>
        <translation>MidiPilot 仍停留在当前对话中（创作器模式会新建对话），或它正忙。</translation>
    </message>
    <message>
        <source>Select notes of the bars to write anew first.</source>
        <translation>请先选中要重新编写的小节中的音符。</translation>
    </message>
    <message>
        <source>bar %1</source>
        <translation>第 %1 小节</translation>
    </message>
    <message>
        <source>bars %1-%2</source>
        <translation>第 %1-%2 小节</translation>
    </message>
    <message>
        <source>Write %1 anew: </source>
        <translation>重新编写 %1： </translation>
    </message>
    <message>
        <source>Creator mode: say how %1 should sound - e.g. &quot;more drive&quot;, &quot;calmer&quot;, &quot;like before but wilder&quot;. With only some instruments&apos; notes selected, only those are written anew; the MIDI model writes variants, you listen and keep one or none.</source>
        <translation>创作器模式：描述 %1 应该是什么感觉 — 例如“更有冲劲”“更平静”“像之前但更狂野”。如果只选中了部分乐器的音符，则只重写这些音符；MIDI 模型会生成多个变体，你试听后保留一个或不保留。</translation>
    </message>
    <message>
        <source>From bar %1, write 8 bars: </source>
        <translation>从第 %1 小节起，编写 8 小节： </translation>
    </message>
    <message>
        <source>Creator mode: say what should come from bar %1 on - e.g. &quot;a calm interlude&quot;, &quot;4 bars, build up to the chorus&quot;. The MIDI model continues the music before it; you listen and keep one or none.</source>
        <translation>创作器模式：描述从第 %1 小节起应该出现什么 — 例如“一段平静的间奏”“4 小节，逐渐推向副歌”。MIDI 模型会接着前面的音乐续写；你试听后保留一个或不保留。</translation>
    </message>
    <message>
        <source>A check against the recording is still listening - wait for it or cancel it.</source>
        <translation>与录音的比对仍在监听 — 请稍候或取消。</translation>
    </message>
    <message>
        <source>Closed all tabs</source>
        <translation>已关闭所有标签页</translation>
    </message>
    <message>
        <source>Collaboration session ended - tabs unlocked</source>
        <translation>协作会话已结束 — 标签页已解锁</translation>
    </message>
    <message>
        <source>Sync on - the right view follows the left (scroll, cursor &amp; playback); right is read-only</source>
        <translation>同步已开启 — 右侧视图跟随左侧（滚动、光标与播放）；右侧为只读</translation>
    </message>
    <message>
        <source>Sync off - both views are independent again</source>
        <translation>同步已关闭 — 两个视图恢复独立</translation>
    </message>
    <message>
        <source>The primary group must keep at least one tab</source>
        <translation>主编辑区必须至少保留一个标签页</translation>
    </message>
    <message>
        <source>%1 overwrote %2</source>
        <translation>%1 覆盖了 %2</translation>
    </message>
    <message>
        <source>%1 saved %2</source>
        <translation>%1 已保存 %2</translation>
    </message>
    <message>
        <source>%1 created a new document</source>
        <translation>%1 新建了文档</translation>
    </message>
    <message>
        <source>%1 opened %2</source>
        <translation>%1 打开了 %2</translation>
    </message>
    <message>
        <source>%1 closed %2</source>
        <translation>%1 关闭了 %2</translation>
    </message>
    <message>
        <source>Could not start SID playback — check the audio output device.</source>
        <translation>无法启动 SID 播放 — 请检查音频输出设备。</translation>
    </message>
    <message>
        <source>Information</source>
        <translation>提示</translation>
    </message>
    <message>
        <source>No events recorded.</source>
        <translation>未录制到任何事件。</translation>
    </message>
    <message>
        <source>Save as MIDI</source>
        <translation>另存为 MIDI</translation>
    </message>
    <message>
        <source>This file was imported from a format that can&apos;t be saved back in place (SID / Guitar Pro / MusicXML / MuseScore).

It will be saved as a Standard MIDI file (.mid). Your original file stays untouched.</source>
        <translation>此文件来自无法原地保存的格式（SID / Guitar Pro / MusicXML / MuseScore）。

它将被保存为标准 MIDI 文件（.mid），你的原始文件保持不变。</translation>
    </message>
    <message>
        <source>Channels/Tracks mute</source>
        <translation>通道/轨道静音</translation>
    </message>
    <message>
        <source>One or more channels/tracks are not audible. They will be audible in the saved file.</source>
        <translation>一个或多个通道/轨道当前不可听，保存的文件中它们将恢复可听。</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>The file could not be saved. Please make sure that the destination directory exists and that you have the correct access rights to write into this directory.</source>
        <translation>文件无法保存。请确认目标目录存在，且你有写入该目录的权限。</translation>
    </message>
    <message>
        <source>Saved without the variant that was placed for listening - select it again in the pick window to hear it</source>
        <translation>已保存，但不包含试听时放置的变体 — 请在选择窗口中重新选中它以试听</translation>
    </message>
    <message>
        <source>Save file as...</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <source>MIDI files (*.mid *.midi);;All files (*)</source>
        <translation>MIDI 文件 (*.mid *.midi);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Open file</source>
        <translation>打开文件</translation>
    </message>
    <message>
        <source>Auto-Save Recovery</source>
        <translation>自动保存恢复</translation>
    </message>
    <message>
        <source>A more recent auto-saved backup was found for:
%1

Backup from: %2
Original from: %3

Would you like to recover the backup?</source>
        <translation>发现较新的自动保存备份：
%1

备份时间：%2
原始文件：%3

是否恢复该备份？</translation>
    </message>
    <message>
        <source>Rendering SID via the libsidplayfp engine…</source>
        <translation>正在通过 libsidplayfp 引擎渲染 SID…</translation>
    </message>
    <message>
        <source>Importing SID</source>
        <translation>正在导入 SID</translation>
    </message>
    <message>
        <source>Recovered from auto-save backup</source>
        <translation>已从自动保存备份恢复</translation>
    </message>
    <message>
        <source>The MusicXML file could not be imported. It may be malformed, empty, or use unsupported features.</source>
        <translation>无法导入 MusicXML 文件。它可能已损坏、内容为空，或使用了不支持的特性。</translation>
    </message>
    <message>
        <source>The MuseScore file could not be imported. It may be malformed, password-protected, or use an unsupported version.</source>
        <translation>无法导入 MuseScore 文件。它可能已损坏、受密码保护，或版本不受支持。</translation>
    </message>
    <message>
        <source>The Guitar Pro file could not be imported. It may be damaged or use an unsupported version.</source>
        <translation>无法导入 Guitar Pro 文件。它可能已损坏，或版本不受支持。</translation>
    </message>
    <message>
        <source>The MML file could not be imported. It may contain syntax errors.</source>
        <translation>无法导入 MML 文件。它可能存在语法错误。</translation>
    </message>
    <message>
        <source>The SID tune could not be imported. It may use a player the converter can&apos;t run yet (e.g. an RSID that installs its own IRQ with no play address).</source>
        <translation>无法导入 SID 曲目。它可能使用了转换器尚不支持的播放器（例如自带 IRQ 且没有播放地址的 RSID）。</translation>
    </message>
    <message>
        <source>The file is damaged and cannot be opened.</source>
        <translation>文件已损坏，无法打开。</translation>
    </message>
    <message>
        <source>All channels visible</source>
        <translation>所有通道可见</translation>
    </message>
    <message>
        <source>Untitled document</source>
        <translation>未命名文档</translation>
    </message>
    <message>
        <source>Save file?</source>
        <translation>保存文件？</translation>
    </message>
    <message>
        <source>Save &quot;%1&quot; before closing?</source>
        <translation>关闭前保存“%1”？</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>Close without saving</source>
        <translation>不保存并关闭</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Scalefactor</source>
        <translation>缩放系数</translation>
    </message>
    <message>
        <source>Scalefactor:</source>
        <translation>缩放系数：</translation>
    </message>
    <message>
        <source>Scale events</source>
        <translation>缩放事件</translation>
    </message>
    <message>
        <source>Align left</source>
        <translation>左对齐</translation>
    </message>
    <message>
        <source>Align right</source>
        <translation>右对齐</translation>
    </message>
    <message>
        <source>Equalize</source>
        <translation>均衡</translation>
    </message>
    <message>
        <source>Fix X|V Channels</source>
        <translation>修复 X|V 通道</translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>Fixing channels...</source>
        <translation>正在修复通道…</translation>
    </message>
    <message>
        <source>Fix X|V Channels - Result</source>
        <translation>修复 X|V 通道 — 结果</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer</source>
        <translation>FFXIV 音色库均衡器</translation>
    </message>
    <message>
        <source>FluidSynth support is not compiled in.</source>
        <translation>未编译 FluidSynth 支持。</translation>
    </message>
    <message>
        <source>Remove event(s)</source>
        <translation>删除事件</translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) stayed on their channel - a channel keeps its instrument</source>
        <translation>
            <numerusform>%n 个音色切换事件仍保留在原通道 — 通道会保留其音色</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n program change(s) not copied - the channel keeps its instrument</source>
        <translation>
            <numerusform>%n 个音色切换事件未复制 — 通道会保留其音色</numerusform>
        </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>新事件与所选事件相同</translation>
    </message>
    <message>
        <source>Keep track</source>
        <translation>保留轨道</translation>
    </message>
    <message>
        <source>Mute channel</source>
        <translation>静音通道</translation>
    </message>
    <message>
        <source>Select solo channel</source>
        <translation>选择独奏通道</translation>
    </message>
    <message>
        <source>Channel visibility changed</source>
        <translation>通道可见性已更改</translation>
    </message>
    <message>
        <source>Set Track Name</source>
        <translation>设置轨道名称</translation>
    </message>
    <message>
        <source>Edit Track Name</source>
        <translation>编辑轨道名称</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>删除轨道</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed!
 It&apos;s the last track of the file.</source>
        <translation>无法删除所选轨道！
 它是文件中的最后一条轨道。</translation>
    </message>
    <message>
        <source>Track name (New Track)</source>
        <translation>轨道名称（新轨道）</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>显示轨道</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>静音轨道</translation>
    </message>
    <message>
        <source>±2 semitones (General MIDI default)</source>
        <translation>±2 个半音（General MIDI 默认）</translation>
    </message>
    <message>
        <source>±12 semitones (Guitar/Bass VSTs)</source>
        <translation>±12 个半音（吉他/贝斯 VST 常用）</translation>
    </message>
    <message>
        <source>±24 semitones (Extreme pitch modulation)</source>
        <translation>±24 个半音（极端音高调制）</translation>
    </message>
    <message>
        <source>Custom...</source>
        <translation>自定义…</translation>
    </message>
    <message>
        <source>Pitch Bend Range</source>
        <translation>弯音范围</translation>
    </message>
    <message>
        <source>Select pitch bend sensitivity range:</source>
        <translation>选择弯音灵敏度范围：</translation>
    </message>
    <message>
        <source>Custom Pitch Bend Range</source>
        <translation>自定义弯音范围</translation>
    </message>
    <message>
        <source>Enter pitch bend range in semitones (±):</source>
        <translation>输入弯音范围（半音，±）：</translation>
    </message>
    <message>
        <source>Convert pitch bends to notes</source>
        <translation>将弯音转换为音符</translation>
    </message>
    <message>
        <source>Explode chords to tracks</source>
        <translation>将和弦拆分为轨道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>将通道拆分为轨道</translation>
    </message>
    <message>
        <source>This track only uses one channel - nothing to split.</source>
        <translation>此轨道只使用了一个通道 — 无需拆分。</translation>
    </message>
    <message>
        <source>Split channels to tracks</source>
        <translation>将通道拆分为轨道</translation>
    </message>
    <message>
        <source>FFXIV Drum Split</source>
        <translation>FFXIV 鼓组拆分</translation>
    </message>
    <message>
        <source>This track looks like the result of a previous drum split. Splitting it again can re-map notes that are already correct.

Continue anyway?</source>
        <translation>此轨道看起来是之前鼓组拆分的结果。再次拆分可能会重新映射已经正确的音符。

仍要继续吗？</translation>
    </message>
    <message>
        <source>The current track has no drum notes on channel 10 to split.</source>
        <translation>当前轨道在通道 10 上没有可拆分的鼓音符。</translation>
    </message>
    <message>
        <source>FFXIV drum split</source>
        <translation>FFXIV 鼓组拆分</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load: no notes selected</source>
        <translation>自动适配声部负载：未选择任何音符</translation>
    </message>
    <message>
        <source>MidiPilot has no AI provider yet - use &quot;Open Settings&quot; in the panel to set one up.</source>
        <translation>MidiPilot 尚未配置 AI 服务商 — 请使用面板中的“打开设置”进行配置。</translation>
    </message>
    <message>
        <source>MidiPilot is busy - try again when the current request finishes.</source>
        <translation>MidiPilot 正忙 — 请等当前请求完成后再试。</translation>
    </message>
    <message>
        <source>Delete colliding notes</source>
        <translation>删除冲突音符</translation>
    </message>
    <message>
        <source>MidiPilot could not take the request right now (busy or not configured). Try again in a moment.</source>
        <translation>MidiPilot 目前无法处理该请求（正忙或未配置）。请稍后再试。</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>克隆轨道</translation>
    </message>
    <message>
        <source>Merge Track</source>
        <translation>合并轨道</translation>
    </message>
    <message>
        <source>The selected track can&apos;t be removed.</source>
        <translation>无法删除所选轨道。</translation>
    </message>
    <message>
        <source>Move Track Up</source>
        <translation>上移轨道</translation>
    </message>
    <message>
        <source>Move Track Down</source>
        <translation>下移轨道</translation>
    </message>
    <message>
        <source>Quantize Track</source>
        <translation>量化轨道</translation>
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
        <translation>清除轨道事件</translation>
    </message>
    <message>
        <source>Move Track Events to Channel</source>
        <translation>将轨道事件移动到通道</translation>
    </message>
    <message>
        <source>PR token</source>
        <translation>PR 令牌</translation>
    </message>
    <message>
        <source>Could not decode the smart-paste token.

%1

Falling back to a regular paste.</source>
        <translation>无法解码智能粘贴令牌。

%1

将回退为普通粘贴。</translation>
    </message>
    <message>
        <source>Smart-paste token</source>
        <translation>智能粘贴令牌</translation>
    </message>
    <message>
        <source>This PR was created against a different file you have locally:

%1

Switch to it and apply the PR there?</source>
        <translation>此 PR 是针对另一个本地文件创建的：

%1

是否切换到该文件并在那里应用 PR？</translation>
    </message>
    <message>
        <source>Paste Special</source>
        <translation>选择性粘贴</translation>
    </message>
    <message>
        <source>No cross-instance clipboard data is available.
Copy events in another MidiEditor window first.</source>
        <translation>没有可用的跨实例剪贴板数据。
请先在另一个 MidiEditor 窗口中复制事件。</translation>
    </message>
    <message>
        <source>Auto-saved - the variant that was placed for listening was taken out for the backup; select it again in the pick window to hear it</source>
        <translation>已自动保存 — 试听时放置的变体已从备份中移除；请在选择窗口中重新选中它以试听</translation>
    </message>
    <message numerus="yes">
        <source>... and %n more</source>
        <translation>
            <numerusform>…以及另外 %n 条</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Auto-saved backups of %n document(s) that had not been saved to a file were found:</source>
        <translation>
            <numerusform>发现 %n 份未保存到文件的文档的自动保存备份：</numerusform>
        </translation>
    </message>
    <message>
        <source>Recover them? Each one opens in a tab of its own. &quot;No&quot; deletes the backups.</source>
        <translation>要恢复它们吗？每个文档会单独打开在一个标签页中。选择“否”将删除这些备份。</translation>
    </message>
    <message numerus="yes">
        <source>%n backup(s) could not be read and were deleted.</source>
        <translation>
            <numerusform>%n 份备份无法读取，已被删除。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Recovered %n document(s) from auto-save backups</source>
        <translation>
            <numerusform>已从自动保存备份中恢复 %n 份文档</numerusform>
        </translation>
    </message>
    <message>
        <source>Set spread-time</source>
        <translation>设置散布时间</translation>
    </message>
    <message>
        <source>Spread time [ms]</source>
        <translation>散布时间 [毫秒]</translation>
    </message>
    <message>
        <source>Spread events</source>
        <translation>散布事件</translation>
    </message>
    <message>
        <source>Spreading done</source>
        <translation>散布完成</translation>
    </message>
    <message>
        <source>File</source>
        <translation>文件</translation>
    </message>
    <message>
        <source>Edit</source>
        <translation>编辑</translation>
    </message>
    <message>
        <source>Tools</source>
        <translation>工具</translation>
    </message>
    <message>
        <source>View</source>
        <translation>视图</translation>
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
        <translation>帮助</translation>
    </message>
    <message>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <source>Open...</source>
        <translation>打开…</translation>
    </message>
    <message>
        <source>Open recent...</source>
        <translation>打开最近…</translation>
    </message>
    <message>
        <source>Save as...</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>导出音频…</translation>
    </message>
    <message>
        <source>Export MusicXML...</source>
        <translation>导出 MusicXML…</translation>
    </message>
    <message>
        <source>Transcribe Audio...</source>
        <translation>转录音频…</translation>
    </message>
    <message>
        <source>Turn a recording (wav, mp3, ...) into MIDI on this PC</source>
        <translation>在本机将录音（wav、mp3…）转换为 MIDI</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it cannot transcribe recordings</source>
        <translation>此版本的编辑器无法在本机运行模型，因此无法转录录音</translation>
    </message>
    <message>
        <source>Create PR...</source>
        <translation>创建 PR…</translation>
    </message>
    <message>
        <source>Create a shareable PR from the current file&apos;s latest commit — copy as token or save as bundle file.</source>
        <translation>从当前文件的最新提交创建一个可共享的 PR — 可复制为令牌或保存为 bundle 文件。</translation>
    </message>
    <message>
        <source>Save first</source>
        <translation>请先保存</translation>
    </message>
    <message>
        <source>Save the file first — collaboration history is stored in a sidecar next to the .mid on disk.</source>
        <translation>请先保存文件 — 协作历史会存放在 .mid 同目录下的附属文件中。</translation>
    </message>
    <message>
        <source>Could not initialize collaboration</source>
        <translation>无法初始化协作</translation>
    </message>
    <message>
        <source>Could not write the collaboration sidecar. Check directory permissions for the folder containing the MIDI file.</source>
        <translation>无法写入协作附属文件。请检查 MIDI 文件所在文件夹的目录权限。</translation>
    </message>
    <message>
        <source>Compact history...</source>
        <translation>压缩历史…</translation>
    </message>
    <message>
        <source>Strip diff data from older commits to shrink the sidecar. Authors, messages, and the hash chain are preserved.</source>
        <translation>从较旧的提交中剔除差异数据，以缩小附属文件。作者、提交信息与哈希链都会保留。</translation>
    </message>
    <message>
        <source>Compact collaboration history?</source>
        <translation>压缩协作历史？</translation>
    </message>
    <message>
        <source>This strips diff data (hunks) from commits older than the last %1.

Author, message, and hash chain are preserved — only the bulky before/after event arrays are dropped. This is one-way: removed hunks cannot be restored.

Continue?</source>
        <translation>这会从最近 %1 次之前的提交中剔除差异数据（hunk）。

作者、提交信息与哈希链都会保留 — 只丢弃体积较大的前后事件数组。此操作不可逆：被移除的 hunk 无法恢复。

继续？</translation>
    </message>
    <message>
        <source>Compact history</source>
        <translation>压缩历史</translation>
    </message>
    <message>
        <source>No older commits had hunk data — nothing to compact.</source>
        <translation>没有较旧提交包含 hunk 数据 — 无需压缩。</translation>
    </message>
    <message>
        <source>Import PR...</source>
        <translation>导入 PR…</translation>
    </message>
    <message>
        <source>Import a PR bundle file (.midiedit-pr.json) and review its hunks before merging.</source>
        <translation>导入 PR bundle 文件（.midiedit-pr.json），并在合并前审阅其 hunk。</translation>
    </message>
    <message>
        <source>Import PR bundle</source>
        <translation>导入 PR bundle</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json);;All files (*.*)</source>
        <translation>MidiEditor PR bundle (*.midiedit-pr.json);;所有文件 (*.*)</translation>
    </message>
    <message>
        <source>Import failed</source>
        <translation>导入失败</translation>
    </message>
    <message>
        <source>Could not load the PR bundle.

%1</source>
        <translation>无法加载 PR bundle。

%1</translation>
    </message>
    <message>
        <source>This file hasn&apos;t been saved yet. Save it first — &quot;work on a copy when hosting&quot; needs the original on disk to base the copy off.</source>
        <translation>此文件尚未保存。请先保存 — “托管时在副本上工作”需要磁盘上的原始文件作为副本基础。</translation>
    </message>
    <message>
        <source>Could not write the session copy to %1. The session has not started.</source>
        <translation>无法将会话副本写入 %1。会话未启动。</translation>
    </message>
    <message>
        <source>Wrote the session copy to %1 but couldn&apos;t open it. Try opening it manually.</source>
        <translation>已将会话副本写入 %1，但无法打开。请尝试手动打开。</translation>
    </message>
    <message>
        <source>Hosting on a copy: %1 (original unchanged)</source>
        <translation>已在副本上托管：%1（原始文件未改动）</translation>
    </message>
    <message>
        <source>How should peers be able to edit?</source>
        <translation>协作者应如何编辑？</translation>
    </message>
    <message>
        <source>Edit mode: every peer can edit and broadcast changes (the original co-editing behaviour).

Show mode: only you can edit; other peers see your edits live but cannot contribute. The hat (= editing rights) can be passed to a peer later, one at a time. Useful for tutorials, demos, and walkthroughs.</source>
        <translation>编辑模式：每位协作者都可编辑并广播更改（原有的共同编辑行为）。

演示模式：只有你能编辑；其他协作者可实时看到你的编辑，但不能参与。之后可以把“帽子”（编辑权）转交给某位协作者，一次一位。适合教程、演示和讲解。</translation>
    </message>
    <message>
        <source>Show</source>
        <translation>演示</translation>
    </message>
    <message>
        <source>Start LAN Live Session...</source>
        <translation>开始局域网实时会话…</translation>
    </message>
    <message>
        <source>Host a real-time co-editing session for peers on the same local network.</source>
        <translation>与同一局域网内的协作者进行实时共同编辑。</translation>
    </message>
    <message>
        <source>LAN Live Session</source>
        <translation>局域网实时会话</translation>
    </message>
    <message>
        <source>Open a MIDI file first — there&apos;s nothing to sync yet.</source>
        <translation>请先打开一个 MIDI 文件 — 目前没有可同步的内容。</translation>
    </message>
    <message>
        <source>Could not start the LAN session (TCP port or multicast bind failed).</source>
        <translation>无法启动局域网会话（TCP 端口或组播绑定失败）。</translation>
    </message>
    <message>
        <source>Join LAN Live Session...</source>
        <translation>加入局域网实时会话…</translation>
    </message>
    <message>
        <source>Connect to a peer on the same local network using their pairing code.</source>
        <translation>使用配对码连接同一局域网内的协作者。</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot; — your currently loaded file is not touched.
Choosing No ends the session.</source>
        <translation>主持人想分享此 MIDI 文件：

%1

是否打开？它会以“&lt;name&gt;_shared.mid”保存到你的共享文件夹 — 你当前加载的文件不受影响。
选择“否”将结束会话。</translation>
    </message>
    <message>
        <source>The host wants to share this MIDI file with you:

%1

Open it? It will be saved to your shared folder as &quot;&lt;name&gt;_shared.mid&quot;.
Choosing No ends the session — there&apos;s nothing to edit without a file.</source>
        <translation>主持人想与你分享此 MIDI 文件：

%1

是否打开？它会以“&lt;name&gt;_shared.mid”保存到你的共享文件夹。
选择“否”将结束会话 — 没有文件就无从编辑。</translation>
    </message>
    <message>
        <source>Could not write the received MIDI to %1.</source>
        <translation>无法将收到的 MIDI 写入 %1。</translation>
    </message>
    <message>
        <source>Could not open the received MIDI file. The session has been ended.</source>
        <translation>无法打开收到的 MIDI 文件。会话已结束。</translation>
    </message>
    <message>
        <source>Opened local copy of session file before connecting</source>
        <translation>连接前已打开会话文件的本地副本</translation>
    </message>
    <message>
        <source>Leave Live Session</source>
        <translation>离开实时会话</translation>
    </message>
    <message>
        <source>End the current Live Session.</source>
        <translation>结束当前实时会话。</translation>
    </message>
    <message>
        <source>Leave Local Live Session</source>
        <translation>离开本地实时会话</translation>
    </message>
    <message>
        <source>End the current Local Live Session.</source>
        <translation>结束当前本地实时会话。</translation>
    </message>
    <message>
        <source>Leave Online Live Session</source>
        <translation>离开在线实时会话</translation>
    </message>
    <message>
        <source>End the current Online Live Session.</source>
        <translation>结束当前在线实时会话。</translation>
    </message>
    <message>
        <source>Start WAN Live Session…</source>
        <translation>开始互联网实时会话…</translation>
    </message>
    <message>
        <source>Host a live session over the internet — share a 4-character code with one peer to connect.</source>
        <translation>通过互联网主持实时会话 — 与一位协作者共享 4 位代码即可连接。</translation>
    </message>
    <message>
        <source>Checking rendezvous…</source>
        <translation>正在检查会合服务…</translation>
    </message>
    <message>
        <source>Could not reach the rendezvous service.

Reason: %1
URL:    %2

Open Settings → Collaboration → WAN Live Session — rendezvous to switch to a different URL or clear the field to use the bundled default.</source>
        <translation>无法连接会合服务。

原因：%1
URL：    %2

打开 设置 → 协作 → 互联网实时会话 — 会合 可切换为其他 URL，或清空该字段以使用内置默认值。</translation>
    </message>
    <message>
        <source>WAN Live Session</source>
        <translation>互联网实时会话</translation>
    </message>
    <message>
        <source>Could not start the WAN session (transport setup failed).</source>
        <translation>无法启动互联网会话（传输设置失败）。</translation>
    </message>
    <message>
        <source>Join WAN Live Session…</source>
        <translation>加入互联网实时会话…</translation>
    </message>
    <message>
        <source>Connect to a peer over the internet using the 4-character code they shared with you.</source>
        <translation>使用对方分享的 4 位代码，通过互联网连接协作者。</translation>
    </message>
    <message>
        <source>Join WAN Live Session</source>
        <translation>加入互联网实时会话</translation>
    </message>
    <message>
        <source>Pause incoming live edits for review</source>
        <translation>暂停接收实时编辑以便审阅</translation>
    </message>
    <message>
        <source>Queue incoming live edits (LAN and WAN) instead of applying them immediately. Use &apos;Review pending live edits…&apos; to inspect and apply.</source>
        <translation>将收到的实时编辑（局域网和互联网）排队，而不是立即应用。使用“审阅待处理的实时编辑…”进行检查并应用。</translation>
    </message>
    <message>
        <source>Review pending live edits…</source>
        <translation>审阅待处理的实时编辑…</translation>
    </message>
    <message>
        <source>Open the cherry-pick review dialog for incoming live edits (LAN or WAN) that have been paused.</source>
        <translation>打开拣选式审阅对话框，查看已暂停的实时编辑（局域网或互联网）。</translation>
    </message>
    <message>
        <source>Review pending live edits</source>
        <translation>审阅待处理的实时编辑</translation>
    </message>
    <message>
        <source>No queued live edits to review.</source>
        <translation>没有待审阅的排队实时编辑。</translation>
    </message>
    <message>
        <source>Open a MIDI file first.</source>
        <translation>请先打开一个 MIDI 文件。</translation>
    </message>
    <message>
        <source>Switch session mode</source>
        <translation>切换会话模式</translation>
    </message>
    <message>
        <source>Host-only: flip the active session between Edit (everyone edits) and Show (you become the presenter, others watch). Useful for ad-hoc demos in the middle of a co-edit session.</source>
        <translation>仅主持人：在当前会话的“编辑”（所有人可编辑）与“演示”（你成为演示者，其他人观看）之间切换。适合共同编辑过程中临时演示。</translation>
    </message>
    <message>
        <source>Pass the hat to...</source>
        <translation>将编辑权交给…</translation>
    </message>
    <message>
        <source>Show Mode: hand editing rights to a peer. Only the current presenter can transfer the hat.</source>
        <translation>演示模式：把编辑权交给某位协作者。只有当前演示者才能转交。</translation>
    </message>
    <message>
        <source>Pass the hat</source>
        <translation>转交编辑权</translation>
    </message>
    <message>
        <source>No peers are currently connected to pass the hat to.</source>
        <translation>当前没有已连接的协作者可转交编辑权。</translation>
    </message>
    <message>
        <source>Choose a peer to hand editing rights to:</source>
        <translation>选择要移交编辑权的协作者：</translation>
    </message>
    <message>
        <source>Yield the hat</source>
        <translation>交还编辑权</translation>
    </message>
    <message>
        <source>Show Mode: hand the hat back to the host without picking a specific successor. Useful when you&apos;re done presenting and have no particular next presenter in mind.</source>
        <translation>演示模式：把编辑权交还主持人，无需指定继任者。适合演示完毕且没有特定下一位演示者时。</translation>
    </message>
    <message>
        <source>Request the hat</source>
        <translation>请求编辑权</translation>
    </message>
    <message>
        <source>Show Mode: ask the current presenter for editing rights. They will see a prompt and can accept or decline.</source>
        <translation>演示模式：向当前演示者申请编辑权。对方会看到提示，可接受或拒绝。</translation>
    </message>
    <message>
        <source>Hat request sent to the presenter.</source>
        <translation>编辑权请求已发送给演示者。</translation>
    </message>
    <message>
        <source>Take the hat</source>
        <translation>收回编辑权</translation>
    </message>
    <message>
        <source>Show Mode: host privilege — reclaim the hat when the current presenter has stopped responding.</source>
        <translation>演示模式：主持人权限 — 当当前演示者无响应时收回编辑权。</translation>
    </message>
    <message>
        <source>Hat request</source>
        <translation>编辑权请求</translation>
    </message>
    <message>
        <source>%1 is requesting the hat.</source>
        <translation>%1 正在请求编辑权。</translation>
    </message>
    <message>
        <source>Accept to hand them editing rights, or decline to keep the hat.</source>
        <translation>接受以移交编辑权，或拒绝以保留编辑权。</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>Decline</source>
        <translation>拒绝</translation>
    </message>
    <message>
        <source>Hat request from %1 declined.</source>
        <translation>已拒绝来自 %1 的编辑权请求。</translation>
    </message>
    <message>
        <source>Host took the hat (presenter was silent).</source>
        <translation>主持人收回了编辑权（演示者无响应）。</translation>
    </message>
    <message>
        <source>Presenter yielded the hat back to %1.</source>
        <translation>演示者已将编辑权交还给 %1。</translation>
    </message>
    <message>
        <source>Hat is now held by %1.</source>
        <translation>编辑权现在由 %1 持有。</translation>
    </message>
    <message>
        <source>Older peer connected</source>
        <translation>较旧版本的协作者已连接</translation>
    </message>
    <message>
        <source>Peer %1 is on an older build (pre-%2).

They will not see chat messages, Show Mode locks, or version warnings on their side. Their local edits won&apos;t reach the rest of the session if you&apos;re in Show Mode.

Consider asking them to update and reconnect.</source>
        <translation>协作者 %1 使用的是较旧版本（%2 之前）。

对方将看不到聊天消息、演示模式锁定或版本警告。如果你处于演示模式，对方的本地编辑不会同步到会话中的其他人。

建议请对方更新后重新连接。</translation>
    </message>
    <message>
        <source>Peer %1 is on v%2 — you are on v%3. Some features may behave differently between the two builds.</source>
        <translation>协作者 %1 使用 v%2 — 你使用 v%3。两个版本之间部分功能可能表现不同。</translation>
    </message>
    <message>
        <source>Host is on v%1 — you are on v%2. Some features may behave differently between the two builds.</source>
        <translation>主持人使用 v%1 — 你使用 v%2。两个版本之间部分功能可能表现不同。</translation>
    </message>
    <message>
        <source>Host is on an older build</source>
        <translation>主持人版本较旧</translation>
    </message>
    <message>
        <source>Host is on an older build (pre-%1).

Chat and Show Mode features won&apos;t work — they also can&apos;t see any warnings on their side.

Ask them to update and rejoin to get the full experience.</source>
        <translation>主持人使用的是较旧版本（%1 之前）。

聊天与演示模式功能将不可用 — 对方也看不到任何警告。

请对方更新并重新加入，以获得完整体验。</translation>
    </message>
    <message>
        <source>Switch to Edit mode</source>
        <translation>切换到编辑模式</translation>
    </message>
    <message>
        <source>Switch to Show mode</source>
        <translation>切换到演示模式</translation>
    </message>
    <message>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>撤销</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <source>Select all visible events</source>
        <translation>选择所有可见事件</translation>
    </message>
    <message>
        <source>Select all events from channel...</source>
        <translation>选择通道中的所有事件…</translation>
    </message>
    <message>
        <source>Select all events from track...</source>
        <translation>选择轨道中的所有事件…</translation>
    </message>
    <message>
        <source>Navigate selection up</source>
        <translation>向上移动选择</translation>
    </message>
    <message>
        <source>Navigate selection down</source>
        <translation>向下移动选择</translation>
    </message>
    <message>
        <source>Navigate selection left</source>
        <translation>向左移动选择</translation>
    </message>
    <message>
        <source>Navigate selection right</source>
        <translation>向右移动选择</translation>
    </message>
    <message>
        <source>Copy events</source>
        <translation>复制事件</translation>
    </message>
    <message>
        <source>Paste events</source>
        <translation>粘贴事件</translation>
    </message>
    <message>
        <source>Paste events at cursor position</source>
        <translation>在光标位置粘贴事件</translation>
    </message>
    <message>
        <source>Paste to track...</source>
        <translation>粘贴到轨道…</translation>
    </message>
    <message>
        <source>Paste to channel...</source>
        <translation>粘贴到通道…</translation>
    </message>
    <message>
        <source>Paste options...</source>
        <translation>粘贴选项…</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>保留通道</translation>
    </message>
    <message>
        <source>Paste Special...</source>
        <translation>选择性粘贴…</translation>
    </message>
    <message>
        <source>Choose how to map cross-instance clipboard tracks/channels</source>
        <translation>选择如何映射跨实例剪贴板中的轨道/通道</translation>
    </message>
    <message>
        <source>Ask MidiPilot...</source>
        <translation>询问 MidiPilot…</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <source>Current tool...</source>
        <translation>当前工具…</translation>
    </message>
    <message>
        <source>Tweak...</source>
        <translation>微调…</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>时间</translation>
    </message>
    <message>
        <source>Start time</source>
        <translation>开始时间</translation>
    </message>
    <message>
        <source>End time</source>
        <translation>结束时间</translation>
    </message>
    <message>
        <source>Note</source>
        <translation>音符</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>数值</translation>
    </message>
    <message>
        <source>Small decrease</source>
        <translation>小幅减小</translation>
    </message>
    <message>
        <source>Small increase</source>
        <translation>小幅增大</translation>
    </message>
    <message>
        <source>Medium decrease</source>
        <translation>中幅减小</translation>
    </message>
    <message>
        <source>Medium increase</source>
        <translation>中幅增大</translation>
    </message>
    <message>
        <source>Large decrease</source>
        <translation>大幅减小</translation>
    </message>
    <message>
        <source>Large increase</source>
        <translation>大幅增大</translation>
    </message>
    <message>
        <source>Note Duration...</source>
        <translation>音符时值…</translation>
    </message>
    <message>
        <source>Drag Mode</source>
        <translation>拖动模式</translation>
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
        <translation>三连音（1/3）</translation>
    </message>
    <message>
        <source>Quintuplet (1/5)</source>
        <translation>五连音（1/5）</translation>
    </message>
    <message>
        <source>Sextuplet (1/6)</source>
        <translation>六连音（1/6）</translation>
    </message>
    <message>
        <source>Septuplet (1/7)</source>
        <translation>七连音（1/7）</translation>
    </message>
    <message>
        <source>Nonuplet (1/9)</source>
        <translation>九连音（1/9）</translation>
    </message>
    <message>
        <source>8th Triplet (1/12)</source>
        <translation>八分三连音（1/12）</translation>
    </message>
    <message>
        <source>16th Triplet (1/24)</source>
        <translation>十六分三连音（1/24）</translation>
    </message>
    <message>
        <source>32nd Triplet (1/48)</source>
        <translation>三十二分三连音（1/48）</translation>
    </message>
    <message>
        <source>Remove events</source>
        <translation>删除事件</translation>
    </message>
    <message>
        <source>Remove selected events</source>
        <translation>删除所选事件</translation>
    </message>
    <message>
        <source>Equalize selection</source>
        <translation>均衡所选</translation>
    </message>
    <message>
        <source>Glue notes (same channel)</source>
        <translation>粘连音符（同通道）</translation>
    </message>
    <message>
        <source>Glue notes (all channels)</source>
        <translation>粘连音符（所有通道）</translation>
    </message>
    <message>
        <source>Delete overlaps</source>
        <translation>删除重叠</translation>
    </message>
    <message>
        <source>Strum selection</source>
        <translation>扫弦所选</translation>
    </message>
    <message>
        <source>Check FFXIV Playability...</source>
        <translation>检查 FFXIV 可演奏性…</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load...</source>
        <translation>自动适配声部负载…</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Equalizer...</source>
        <translation>FFXIV 音色库均衡器…</translation>
    </message>
    <message>
        <source>Lyrics...</source>
        <translation>歌词…</translation>
    </message>
    <message>
        <source>Import Lyrics (SRT)...</source>
        <translation>导入歌词（SRT）…</translation>
    </message>
    <message>
        <source>Import Lyrics (Text)...</source>
        <translation>导入歌词（文本）…</translation>
    </message>
    <message>
        <source>Sync Lyrics (Tap-to-Sync)...</source>
        <translation>同步歌词（点击对时）…</translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)...</source>
        <translation>导入歌词（LRC）…</translation>
    </message>
    <message>
        <source>Export Lyrics (SRT)...</source>
        <translation>导出歌词（SRT）…</translation>
    </message>
    <message>
        <source>Export Lyrics (LRC)...</source>
        <translation>导出歌词（LRC）…</translation>
    </message>
    <message>
        <source>Embed Lyrics in MIDI</source>
        <translation>将歌词嵌入 MIDI</translation>
    </message>
    <message>
        <source>Clear All Lyrics</source>
        <translation>清除所有歌词</translation>
    </message>
    <message>
        <source>Tempo Tools</source>
        <translation>速度工具</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>转换速度并保持时长…</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精简速度映射…</translation>
    </message>
    <message>
        <source>Quantify selection</source>
        <translation>量化所选</translation>
    </message>
    <message>
        <source>Quantization fractions...</source>
        <translation>量化分数…</translation>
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
        <translation>三连音</translation>
    </message>
    <message>
        <source>Whole note triplets</source>
        <translation>全音符三连音</translation>
    </message>
    <message>
        <source>Half note triplets</source>
        <translation>二分音符三连音</translation>
    </message>
    <message>
        <source>Quarter note triplets</source>
        <translation>四分音符三连音</translation>
    </message>
    <message>
        <source>8th note triplets</source>
        <translation>八分音符三连音</translation>
    </message>
    <message>
        <source>16th note triplets</source>
        <translation>十六分音符三连音</translation>
    </message>
    <message>
        <source>32nd note triplets</source>
        <translation>三十二分音符三连音</translation>
    </message>
    <message>
        <source>Other Tuplets</source>
        <translation>其他连音</translation>
    </message>
    <message>
        <source>Quintuplets</source>
        <translation>五连音</translation>
    </message>
    <message>
        <source>Quarter quintuplets</source>
        <translation>四分音符五连音</translation>
    </message>
    <message>
        <source>8th quintuplets</source>
        <translation>八分音符五连音</translation>
    </message>
    <message>
        <source>16th quintuplets</source>
        <translation>十六分音符五连音</translation>
    </message>
    <message>
        <source>Sextuplets</source>
        <translation>六连音</translation>
    </message>
    <message>
        <source>Quarter sextuplets</source>
        <translation>四分音符六连音</translation>
    </message>
    <message>
        <source>8th sextuplets</source>
        <translation>八分音符六连音</translation>
    </message>
    <message>
        <source>Dotted Notes</source>
        <translation>附点音符</translation>
    </message>
    <message>
        <source>Dotted quarter notes</source>
        <translation>附点四分音符</translation>
    </message>
    <message>
        <source>Dotted 8th notes</source>
        <translation>附点八分音符</translation>
    </message>
    <message>
        <source>Quantify tuplet</source>
        <translation>量化连音</translation>
    </message>
    <message>
        <source>Repeat tuplet quantization</source>
        <translation>重复连音量化</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>移调所选</translation>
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
        <translation>删除通道中的事件…</translation>
    </message>
    <message>
        <source>Move events to channel...</source>
        <translation>将事件移动到通道…</translation>
    </message>
    <message>
        <source>Move events to track...</source>
        <translation>将事件移动到轨道…</translation>
    </message>
    <message>
        <source>Copy events to channel...</source>
        <translation>将事件复制到通道…</translation>
    </message>
    <message>
        <source>Copy events to track...</source>
        <translation>将事件复制到轨道…</translation>
    </message>
    <message>
        <source>Set file duration</source>
        <translation>设置文件时长</translation>
    </message>
    <message>
        <source>Magnet</source>
        <translation>吸附</translation>
    </message>
    <message>
        <source>Zoom...</source>
        <translation>缩放…</translation>
    </message>
    <message>
        <source>Horizontal out</source>
        <translation>水平缩小</translation>
    </message>
    <message>
        <source>Horizontal in</source>
        <translation>水平放大</translation>
    </message>
    <message>
        <source>Vertical out</source>
        <translation>垂直缩小</translation>
    </message>
    <message>
        <source>Vertical in</source>
        <translation>垂直放大</translation>
    </message>
    <message>
        <source>Restore default zoom</source>
        <translation>恢复默认缩放</translation>
    </message>
    <message>
        <source>Zoom to fit</source>
        <translation>缩放至适应</translation>
    </message>
    <message>
        <source>Reset view</source>
        <translation>重置视图</translation>
    </message>
    <message>
        <source>Reset zoom, scroll position, and cursor to defaults</source>
        <translation>将缩放、滚动位置和光标重置为默认值</translation>
    </message>
    <message>
        <source>Compare View (side by side)</source>
        <translation>对比视图（并排）</translation>
    </message>
    <message>
        <source>Show another open document next to the editor for comparison</source>
        <translation>在编辑器旁显示另一个已打开的文档以便对比</translation>
    </message>
    <message>
        <source>Show the Song Plan tab: a whole song from a description</source>
        <translation>显示「歌曲规划」标签页：用一段描述生成整首歌曲</translation>
    </message>
    <message>
        <source>Show the MidiCreator tab: continue, compose and re-pitch with MIDI models</source>
        <translation>显示「MidiCreator」标签页：用 MIDI 模型续写、创作和重新音高</translation>
    </message>
    <message>
        <source>Show the Transcribe tab: a recording to MIDI on this PC</source>
        <translation>显示「转录」标签页：在本机将录音转换为 MIDI</translation>
    </message>
    <message>
        <source>Show the Monitor tab: processor, memory and graphics card, and what local models use</source>
        <translation>显示「监视器」标签页：处理器、内存、显卡，以及本地模型的占用情况</translation>
    </message>
    <message>
        <source>Lyric Timeline</source>
        <translation>歌词时间轴</translation>
    </message>
    <message>
        <source>Toggle Lyric Timeline panel (Ctrl+L)</source>
        <translation>显示/隐藏歌词时间轴面板（Ctrl+L）</translation>
    </message>
    <message>
        <source>Show FFXIV Voice Lane</source>
        <translation>显示 FFXIV 声部轨道</translation>
    </message>
    <message>
        <source>Always show the voice-load graph beneath the piano roll.
Plots the simultaneous voice count vs the FFXIV 16-voice ceiling.</source>
        <translation>始终在钢琴卷帘下方显示声部负载图。
绘制同时发声数与 FFXIV 16 声部上限的对比。</translation>
    </message>
    <message>
        <source>Auto-show FFXIV Voice Lane with FFXIV SoundFont Mode</source>
        <translation>在 FFXIV 音色库模式下自动显示 FFXIV 声部轨道</translation>
    </message>
    <message>
        <source>When enabled, the FFXIV Voice Lane appears automatically while
FFXIV SoundFont Mode is on and hides again when you turn it off.
Independent of the explicit &quot;Show FFXIV Voice Lane&quot; toggle above.</source>
        <translation>启用后，当 FFXIV 音色库模式开启时自动显示 FFXIV 声部轨道，
关闭时再次隐藏。
与上方显式的“显示 FFXIV 声部轨道”开关相互独立。</translation>
    </message>
    <message>
        <source>Colors...</source>
        <translation>颜色…</translation>
    </message>
    <message>
        <source>From channels</source>
        <translation>按通道</translation>
    </message>
    <message>
        <source>From tracks</source>
        <translation>按轨道</translation>
    </message>
    <message>
        <source>Raster...</source>
        <translation>网格…</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>16th sextuplets</source>
        <translation>十六分音符六连音</translation>
    </message>
    <message>
        <source>Septuplets</source>
        <translation>七连音</translation>
    </message>
    <message>
        <source>Quarter septuplets</source>
        <translation>四分音符七连音</translation>
    </message>
    <message>
        <source>8th septuplets</source>
        <translation>八分音符七连音</translation>
    </message>
    <message>
        <source>16th septuplets</source>
        <translation>十六分音符七连音</translation>
    </message>
    <message>
        <source>Dotted half notes</source>
        <translation>附点二分音符</translation>
    </message>
    <message>
        <source>Double dotted quarters</source>
        <translation>双附点四分音符</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Pause</source>
        <translation>暂停</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>录制</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Back to begin</source>
        <translation>回到开头</translation>
    </message>
    <message>
        <source>Previous measure</source>
        <translation>上一小节</translation>
    </message>
    <message>
        <source>Next measure</source>
        <translation>下一小节</translation>
    </message>
    <message>
        <source>Previous marker</source>
        <translation>上一个标记</translation>
    </message>
    <message>
        <source>Next marker</source>
        <translation>下一个标记</translation>
    </message>
    <message>
        <source>Playback speed...</source>
        <translation>播放速度…</translation>
    </message>
    <message>
        <source>Lock screen while playing</source>
        <translation>播放时锁定界面</translation>
    </message>
    <message>
        <source>Metronome</source>
        <translation>节拍器</translation>
    </message>
    <message>
        <source>Piano emulation</source>
        <translation>钢琴模拟</translation>
    </message>
    <message>
        <source>Connect Midi In/Out</source>
        <translation>连接 MIDI 输入/输出</translation>
    </message>
    <message>
        <source>Midi panic</source>
        <translation>MIDI 紧急停止</translation>
    </message>
    <message>
        <source>About MidiEditor</source>
        <translation>关于 MidiEditor</translation>
    </message>
    <message>
        <source>Manual</source>
        <translation>使用手册</translation>
    </message>
    <message>
        <source>Check for updates</source>
        <translation>检查更新</translation>
    </message>
    <message>
        <source>WebRTC STUN Test (debug)</source>
        <translation>WebRTC STUN 测试（调试）</translation>
    </message>
    <message>
        <source>WebRTC STUN Test</source>
        <translation>WebRTC STUN 测试</translation>
    </message>
    <message>
        <source>ICE gathering started. Watch the log for &apos;midieditor.collab.rtc.smoke&apos; entries — a candidate with &apos;typ srflx&apos; confirms STUN works.</source>
        <translation>ICE 收集已开始。请在日志中查看 &apos;midieditor.collab.rtc.smoke&apos; 条目 — 出现 &apos;typ srflx&apos; 的候选即表示 STUN 工作正常。</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test (debug)</source>
        <translation>WebRTC 环回测试（调试）</translation>
    </message>
    <message>
        <source>WebRTC Loopback Test</source>
        <translation>WebRTC 环回测试</translation>
    </message>
    <message>
        <source>Two in-process transports started. Watch the log — look for &apos;ROUND-TRIP COMPLETE&apos; confirming framed messages flow bidirectionally over DTLS.</source>
        <translation>已启动两个进程内传输。请查看日志 — 出现 &apos;ROUND-TRIP COMPLETE&apos; 即表示分帧消息可通过 DTLS 双向传输。</translation>
    </message>
    <message>
        <source>Auto-Update</source>
        <translation>自动更新</translation>
    </message>
    <message>
        <source>No downloadable ZIP found in this release.
Opening the release page instead.</source>
        <translation>此版本中没有可下载的 ZIP。
改为打开版本发布页面。</translation>
    </message>
    <message>
        <source>Update Scheduled</source>
        <translation>已安排更新</translation>
    </message>
    <message>
        <source>The update will be applied when you close the application.</source>
        <translation>关闭应用程序后将应用此更新。</translation>
    </message>
    <message>
        <source>Download Failed</source>
        <translation>下载失败</translation>
    </message>
    <message>
        <source>Update Check</source>
        <translation>更新检查</translation>
    </message>
    <message>
        <source>You are using the latest version.</source>
        <translation>你正在使用最新版本。</translation>
    </message>
    <message>
        <source>Update Check Failed</source>
        <translation>更新检查失败</translation>
    </message>
    <message>
        <source>Could not check for updates: %1</source>
        <translation>无法检查更新：%1</translation>
    </message>
    <message>
        <source>Paste</source>
        <translation>粘贴</translation>
    </message>
    <message>
        <source>Thin Tempo Map</source>
        <translation>精简速度映射</translation>
    </message>
    <message>
        <source>This file&apos;s tempo map already holds a single event - there is nothing to thin.</source>
        <translation>此文件的速度映射只有一个事件 — 无需精简。</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> 毫秒</translation>
    </message>
    <message>
        <source>How far any point of the piece may end up from where it was when the file was opened. Smaller keeps more tempo events, larger keeps fewer.</source>
        <translation>乐曲中任意一点相对文件打开时位置的允许偏移量。数值越小保留的速度事件越多，越大保留的越少。</translation>
    </message>
    <message>
        <source>Allowed timing shift:</source>
        <translation>允许的时值偏移：</translation>
    </message>
    <message>
        <source>Nothing to remove at this setting - every tempo event is carrying part of the timing.</source>
        <translation>在当前设置下没有可移除的事件 — 每个速度事件都承载着一部分时值。</translation>
    </message>
    <message>
        <source>Tempo map unchanged - every event carries part of the timing.</source>
        <translation>速度映射未更改 — 每个事件都承载着一部分时值。</translation>
    </message>
    <message>
        <source>Quantify events</source>
        <translation>量化事件</translation>
    </message>
    <message>
        <source>Undo %1 | ~%2 MB</source>
        <translation>撤销 %1 | 约 %2 MB</translation>
    </message>
    <message>
        <source>Import Lyrics</source>
        <translation>导入歌词</translation>
    </message>
    <message>
        <source>Import SRT Lyrics</source>
        <translation>导入 SRT 歌词</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt);;All Files (*)</source>
        <translation>SRT 字幕文件 (*.srt);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Sync Lyrics</source>
        <translation>同步歌词</translation>
    </message>
    <message>
        <source>No lyrics to sync. Import lyrics first using Import Lyrics (SRT) or Import Lyrics (Text).</source>
        <translation>没有可同步的歌词。请先使用“导入歌词（SRT）”或“导入歌词（文本）”。</translation>
    </message>
    <message>
        <source>Export Lyrics</source>
        <translation>导出歌词</translation>
    </message>
    <message>
        <source>No lyrics to export.</source>
        <translation>没有可导出的歌词。</translation>
    </message>
    <message>
        <source>Export SRT Lyrics</source>
        <translation>导出 SRT 歌词</translation>
    </message>
    <message>
        <source>SRT Subtitle Files (*.srt)</source>
        <translation>SRT 字幕文件 (*.srt)</translation>
    </message>
    <message>
        <source>Failed to export lyrics to SRT file.</source>
        <translation>无法将歌词导出到 SRT 文件。</translation>
    </message>
    <message>
        <source>Import LRC Lyrics</source>
        <translation>导入 LRC 歌词</translation>
    </message>
    <message>
        <source>LRC Lyric Files (*.lrc)</source>
        <translation>LRC 歌词文件 (*.lrc)</translation>
    </message>
    <message>
        <source>No lyrics found in the LRC file.</source>
        <translation>LRC 文件中未找到歌词。</translation>
    </message>
    <message>
        <source>Export LRC Lyrics</source>
        <translation>导出 LRC 歌词</translation>
    </message>
    <message>
        <source>Failed to export lyrics to LRC file.</source>
        <translation>无法将歌词导出到 LRC 文件。</translation>
    </message>
    <message>
        <source>Export MusicXML</source>
        <translation>导出 MusicXML</translation>
    </message>
    <message>
        <source>Nothing to export — this file has no notes.</source>
        <translation>没有可导出的内容 — 此文件没有音符。</translation>
    </message>
    <message>
        <source>MusicXML (*.musicxml)</source>
        <translation>MusicXML (*.musicxml)</translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>无法写入：
%1</translation>
    </message>
    <message>
        <source>Embed Lyrics</source>
        <translation>嵌入歌词</translation>
    </message>
    <message>
        <source>No lyrics to embed.</source>
        <translation>没有可嵌入的歌词。</translation>
    </message>
    <message>
        <source>Clear Lyrics</source>
        <translation>清除歌词</translation>
    </message>
    <message>
        <source>No lyrics to clear.</source>
        <translation>没有可清除的歌词。</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <source>Could not prepare MIDI data for export.</source>
        <translation>无法准备用于导出的 MIDI 数据。</translation>
    </message>
    <message>
        <source>Exporting audio...</source>
        <translation>正在导出音频…</translation>
    </message>
    <message>
        <source>Encoding MP3...</source>
        <translation>正在编码 MP3…</translation>
    </message>
    <message>
        <source>Exporting SID audio...</source>
        <translation>正在导出 SID 音频…</translation>
    </message>
    <message>
        <source>Export Complete</source>
        <translation>导出完成</translation>
    </message>
    <message>
        <source>Audio exported successfully to:
%1</source>
        <translation>音频已成功导出到：
%1</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <translation>打开文件夹</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Failed to export audio to:
%1

Check that SoundFonts are loaded and the output path is writable.</source>
        <translation>无法导出音频到：
%1

请确认已加载音色库，且输出路径可写。</translation>
    </message>
    <message>
        <source>Channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message numerus="yes">
        <source>%n pending review</source>
        <comment>live session status: hunks waiting for review</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>🎩 PRESENTING</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>👀 Watching %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1  •  %2</source>
        <comment>live session status: two parts of the label</comment>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%1: hosting (%2) — %n peer(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only the first of the %n files opens.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files, and recordings for Transcribe.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The editor opens MIDI files (.mid, .midi, .kar), Guitar Pro, MusicXML, MuseScore, MML and SID files.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 v%2 - Untitled Document[*]</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The file [%1] does not exist!</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Track name (Track %1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Split %1 into %2 (%3 moved)</source>
        <comment>split channels: channels, tracks, events</comment>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>Split %1 into %2 (%3 moved)</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n percussion track(s)</source>
        <comment>FFXIV drum split: created ...</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>FFXIV drum split: created %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, moved %n overlapping note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>FFXIV drum split: created %1, removed %n overlapping note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Raw peak %1/16 voices in %n overflow range(s) - more notes sound at once than the game mixes; Auto-Fit can thin them</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Channel %1: %2 notes/sec around tick %3 (cap %4) - the game drops notes above the rate; Auto-Fit&apos;s density thinning helps</source>
        <translation>通道 %1：tick %3 附近每秒 %2 个音符（上限 %4）— 游戏会丢弃超过该速率的音符；自动适配的密度稀释有所帮助</translation>
    </message>
    <message numerus="yes">
        <source>Spread %n event(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Note: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Stripped hunk data from %n commit(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Toggle MidiPilot AI assistant panel (%1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Toggle the MidiPilot dock - the AI chat and the Song Plan, MidiCreator, Transcribe and Monitor tabs (%1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Would keep &lt;b&gt;%1&lt;/b&gt; of %Ln event(s) (removing %2). Largest timing shift anywhere in the piece: %L3 ms, end of the file: %L4 ms.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>This tempo map has already been thinned in this session and sits %L1 ms away from the file as opened - the figures above count from there, not from now.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The piece is already further away than %L1 ms and the earlier thinning cannot be taken back from here - undo it first if the timing has to stay closer than that.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Tempo map thinned: %1 -&gt; %Ln event(s), largest timing shift %L2 ms from the file as opened.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from SRT file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric phrase(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to SRT file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Imported %n lyric block(s) from LRC file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n lyric block(s) to LRC file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Exported %n part(s) to MusicXML: %1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Embedded %n lyric event(s) into the MIDI file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Are you sure you want to remove all %n lyric block(s)?
This action can be undone with Ctrl+Z.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Remove all events from channel %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Move selected events to channel %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Move selected events to track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>This file&apos;s tempo map holds &lt;b&gt;%Ln&lt;/b&gt; tempo event(s). Thinning keeps the events that carry the timing and drops the rest, so the music stays where it is while the editor and the game have far less to read. The timing shift is counted from the file as it was opened, so running this tool a second time cannot move the music twice.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Monitor</source>
        <comment>tab name: the resource monitor</comment>
        <translation type="unfinished">监视器</translation>
    </message>
    <message>
        <source>Sync</source>
        <comment>toggle: this view follows the left one</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Split</source>
        <comment>verb: split the editor area</comment>
        <translation type="unfinished">拆分</translation>
    </message>
    <message>
        <source>Clone</source>
        <comment>verb: duplicate the document into a new tab</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thin</source>
        <comment>verb: thin out the tempo map</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Single mode</source>
        <translation>单音模式</translation>
    </message>
    <message>
        <source>Free-hand mode</source>
        <translation>自由绘制模式</translation>
    </message>
    <message>
        <source>Line mode</source>
        <translation>直线模式</translation>
    </message>
    <message>
        <source>Action not yet implemented: %1</source>
        <extracomment>%1 = the identifier of an unknown toolbar action</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>● LIVE</source>
        <comment>live session status</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>● LIVE [%1]</source>
        <comment>live session status; %1 = Local or Online</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Music Files (%1 %2 %3 %4 %5 %6);;MIDI Files (%1);;Guitar Pro Files (%2);;MML Files (%3);;MusicXML Files (%4);;MuseScore Files (%5);;C64 SID Files (%6);;All Files (*)</source>
        <extracomment>the file type list of the Open dialog: names before the brackets, &quot;;;&quot; between the types; %1-%6 = the file patterns</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Success</source>
        <comment>Fix X|V Channels result: heading</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mode:</source>
        <comment>Fix X|V Channels result</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tracks processed:</source>
        <comment>Fix X|V Channels result</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation type="unfinished">轨道</translation>
    </message>
    <message>
        <source>Instrument</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation type="unfinished">通道</translation>
    </message>
    <message>
        <source>Program</source>
        <comment>Fix X|V Channels result: column</comment>
        <translation type="unfinished">音色</translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; old program change(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; controller, pitch bend and aftertouch event(s) - FFXIV ignores them</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Removed &lt;b&gt;%n&lt;/b&gt; SysEx message(s) - FFXIV ignores them</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Moved the notes of &lt;b&gt;%n&lt;/b&gt; track(s) off guitar channels:</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3 (new channel, was CH%4)</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3/%4 = channels</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) &amp;rarr; CH%3</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>No free channel left for these tracks - they still play on a guitar channel:</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted &lt;b&gt;%n&lt;/b&gt; mid-song guitar switch(es)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Set the velocity of &lt;b&gt;%n&lt;/b&gt; note(s) to 127</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Renamed &lt;b&gt;%n&lt;/b&gt; track(s):</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Program taken from the track name on &lt;b&gt;%n&lt;/b&gt; channel(s):</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>T%1 %2 &amp;rarr; CH%3 program %4</source>
        <extracomment>T = track, CH = channel; %1 = track number, %2 = track name, %3 = channel, %4 = program number</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar notes on a channel without a guitar program - no switch was written for them; move them onto a guitar channel:</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>T%1 %2: %n note(s) on CH%3 (%4)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Press Ctrl+Z to undo all changes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select all events from channel %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Select all events from track %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>M:%1 B:%2 | T:%3</source>
        <comment>status bar: measure, beat, tick</comment>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>status bar: the selected events</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Import Lyrics (LRC)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>All %n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: every removed message was a reset</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n of them were GM/GS/XG resets that switched every channel to piano in playback</source>
        <extracomment>the line below &quot;Removed N SysEx messages&quot;: %n of those messages were resets</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Play / Stop</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 cloned %2 into a new tab</source>
        <extracomment>%1 = MidiPilot or the MCP client, %2 = the title of the duplicated document</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A peer name that occurs more than once in the list; %1 = the name, %2 = a running number</extracomment>
        <translation type="unfinished">%1（%2）</translation>
    </message>
</context>
<context>
    <name>MatrixWidget</name>
    <message>
        <source>Control Change</source>
        <translation>控制器变化</translation>
    </message>
    <message>
        <source>Tempo Change</source>
        <translation>速度变化</translation>
    </message>
    <message>
        <source>Time Signature</source>
        <translation>拍号</translation>
    </message>
    <message>
        <source>Key Signature</source>
        <translation>调号</translation>
    </message>
    <message>
        <source>Program Change</source>
        <translation>音色切换</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>键压</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>通道压力</translation>
    </message>
    <message>
        <source>Text</source>
        <translation>文本</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>弯音</translation>
    </message>
    <message>
        <source>System Exclusive</source>
        <translation>系统独占（SysEx）</translation>
    </message>
    <message>
        <source>(Unknown)</source>
        <translation>（未知）</translation>
    </message>
    <message>
        <source>From PR: %1</source>
        <translation>来自 PR：%1</translation>
    </message>
    <message>
        <source>Convert Tempo, Preserve Duration...</source>
        <translation>转换速度并保持时长…</translation>
    </message>
    <message>
        <source>Thin Tempo Map...</source>
        <translation>精简速度映射…</translation>
    </message>
    <message>
        <source>Zoom to Fit</source>
        <translation>缩放至适应</translation>
    </message>
    <message>
        <source>Continue from Here with MidiCreator...</source>
        <translation>从这里用 MidiCreator 续写…</translation>
    </message>
    <message>
        <source>Continue from Here with MidiPilot...</source>
        <translation>从这里用 MidiPilot 续写…</translation>
    </message>
    <message>
        <source>Show Pick Window (MidiPilot Creator)</source>
        <translation>显示选择窗口（MidiPilot 创作器）</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>选择不确定的音符</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>与录音比对…</translation>
    </message>
    <message>
        <source>Quantize Selection</source>
        <translation>量化所选</translation>
    </message>
    <message>
        <source>Auto-Fit Voice Load (selection)...</source>
        <translation>自动适配声部负载（所选）…</translation>
    </message>
    <message>
        <source>Ask MidiPilot about the selection</source>
        <translation>就所选内容询问 MidiPilot</translation>
    </message>
    <message>
        <source>Continue Selection with MidiCreator...</source>
        <translation>用 MidiCreator 续写选区…</translation>
    </message>
    <message>
        <source>Re-pitch Selection with Orpheus...</source>
        <translation>用 Orpheus 重新音高选区…</translation>
    </message>
    <message>
        <source>Regenerate These Bars with MidiPilot...</source>
        <translation>用 MidiPilot 重新生成这些小节…</translation>
    </message>
    <message>
        <source>Check Selection Against the Recording...</source>
        <translation>将选区与录音比对…</translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>复制</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>移调…</translation>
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
        <translation>移动到轨道</translation>
    </message>
    <message>
        <source>Move to Channel</source>
        <translation>移动到通道</translation>
    </message>
    <message>
        <source>Copy to Track</source>
        <translation>复制到轨道</translation>
    </message>
    <message>
        <source>Copy to Channel</source>
        <translation>复制到通道</translation>
    </message>
    <message>
        <source>Scale Selection...</source>
        <translation>缩放所选…</translation>
    </message>
    <message>
        <source>Export Selection as Audio...</source>
        <translation>将所选导出为音频…</translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (Drums)</source>
        <comment>a channel in a menu: the drum channel</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>McpToggleWidget</name>
    <message>
        <source>MCP Server running on port %1 - click to stop</source>
        <translation>MCP 服务器正在端口 %1 上运行 — 点击停止</translation>
    </message>
    <message>
        <source>MCP Server stopped - click to start</source>
        <translation>MCP 服务器已停止 — 点击启动</translation>
    </message>
</context>
<context>
    <name>MeasureTool</name>
    <message>
        <source>Insert Measures</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Number of measures:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Insert measures</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Remove measures</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiComposerBackend</name>
    <message>
        <source>The Space no longer offers the expected functions (lambda, lambda_1, run, finish_run) - its API has changed.</source>
        <translation>该 Space 不再提供预期的函数（lambda、lambda_1、run、finish_run）— 其 API 已改变。</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (%1 inputs, expected %2).</source>
        <translation>该 Space 的生成函数已改变（%1 个输入，预期 %2 个）。</translation>
    </message>
    <message>
        <source>The Space&apos;s generate function has changed (input %1 is a %2, expected a %3).</source>
        <translation>该 Space 的生成函数已改变（第 %1 个输入是 %2，预期为 %3）。</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (%1 inputs, expected 2).</source>
        <translation>该 Space 的结果函数已改变（%1 个输入，预期为 2 个）。</translation>
    </message>
    <message>
        <source>The Space&apos;s result function has changed (it returns no files).</source>
        <translation>该 Space 的结果函数已改变（未返回任何文件）。</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>该 Space 未列出任何模型。</translation>
    </message>
    <message>
        <source>Unknown model &quot;%1&quot;. Models: %2.</source>
        <translation>未知模型「%1」。可用的模型：%2。</translation>
    </message>
    <message>
        <source>Instrument program %1 is out of range (0-%2, General MIDI order).</source>
        <translation>乐器音色编号 %1 超出范围（0-%2，General MIDI 顺序）。</translation>
    </message>
    <message>
        <source>At most 15 instruments (got %1).</source>
        <translation>最多 15 种乐器（收到 %1 个）。</translation>
    </message>
    <message>
        <source>Unknown instrument &quot;%1&quot;.</source>
        <translation>未知乐器「%1」。</translation>
    </message>
    <message>
        <source>Unknown drum kit &quot;%1&quot;. Drum kits: %2.</source>
        <translation>未知鼓组「%1」。可用的鼓组：%2。</translation>
    </message>
    <message>
        <source>Unknown time signature &quot;%1&quot;. Accepted: %2.</source>
        <translation>未知拍号「%1」。可用：%2。</translation>
    </message>
    <message>
        <source>Unknown key &quot;%1&quot;. Accepted: %2.</source>
        <translation>未知调性「%1」。可用：%2。</translation>
    </message>
    <message>
        <source>Could not read the Space&apos;s configuration: %1</source>
        <translation>无法读取该 Space 的配置：%1</translation>
    </message>
    <message>
        <source>Reading the Space&apos;s configuration...</source>
        <translation>正在读取该 Space 的配置…</translation>
    </message>
    <message>
        <source>Waiting for the GPU...</source>
        <translation>正在等待 GPU…</translation>
    </message>
    <message>
        <source>Collecting the variants...</source>
        <translation>正在收集变体…</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>没有可续写的提示素材。</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>正在上传提示…</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>上传失败：%1</translation>
    </message>
    <message>
        <source>Collecting the variants failed - trying again in %1 s...</source>
        <translation>收集变体失败 — %1 秒后重试…</translation>
    </message>
    <message>
        <source>The Space returned no MIDI files.</source>
        <translation>该 Space 未返回任何 MIDI 文件。</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>已排队：第 %1 位，共 %2 位…</translation>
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
        <translation>下载失败：%1</translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiCreatorWidget</name>
    <message>
        <source>Stops the run on this PC at its next step.</source>
        <translation>在本机的下一次步骤时停止这次生成。</translation>
    </message>
    <message>
        <source>Stops waiting. The Space finishes the run anyway and it still counts against the GPU quota.</source>
        <translation>停止等待。Space 仍会完成这次运行，并且仍会计入 GPU 配额。</translation>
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
        <translation>已取消。Space 可能仍会在其端完成这次运行。</translation>
    </message>
    <message>
        <source>Generates MIDI with a music-generation model: continue your music, compose something new, or give a selection new pitches. Every run returns several variants.</source>
        <translation>用音乐生成模型生成 MIDI：续写你的音乐、创作新内容，或为选中的音符指定新的音高。每次运行都会返回多个变体。</translation>
    </message>
    <message>
        <source>Space: not checked</source>
        <translation>Space：未检查</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>检查</translation>
    </message>
    <message>
        <source>Check whether the Space is running and read its models</source>
        <translation>检查 Space 是否在运行，并读取它的模型</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>在编辑器内运行的模型：下载、搜索 Hugging Face、添加自己的文件夹</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>Continue</source>
        <extracomment>a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)</extracomment>
        <translation>续写</translation>
    </message>
    <message>
        <source>Compose new</source>
        <translation>全新创作</translation>
    </message>
    <message>
        <source>Re-pitch</source>
        <translation>重新音高</translation>
    </message>
    <message>
        <source>New pitches for the selected notes, chosen by Orpheus on this PC from the music around them: rhythm, lengths, velocities and instruments stay (a native Orpheus model).</source>
        <translation>为选中的音符生成新音高，由本机的 Orpheus 根据上下文音乐选择：节奏、长度、力度和乐器保持不变（本机 Orpheus 模型）。</translation>
    </message>
    <message>
        <source>Re-pitching needs an Orpheus model running on this PC, and this build has no ONNX Runtime to run one.</source>
        <translation>重新音高需要在本机运行的 Orpheus 模型，而此版本没有 ONNX Runtime，无法运行。</translation>
    </message>
    <message>
        <source>Selection</source>
        <translation>选区</translation>
    </message>
    <message>
        <source>Bars before the cursor:</source>
        <translation>光标之前的小节：</translation>
    </message>
    <message>
        <source>Bars before the selection the model hears:</source>
        <translation>模型在选区之前听到的小节：</translation>
    </message>
    <message>
        <source>Compose</source>
        <extracomment>the settings of the mode &quot;Compose new&quot;, as a verb: write new music from scratch</extracomment>
        <translation>作曲</translation>
    </message>
    <message>
        <source>Filter instruments...</source>
        <translation>筛选乐器…</translation>
    </message>
    <message>
        <source>From document</source>
        <translation>从文档</translation>
    </message>
    <message>
        <source>Check the instruments the open document uses</source>
        <translation>勾选当前文档用到的乐器</translation>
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
        <translation>自动</translation>
    </message>
    <message>
        <source>The tempo the model is asked for; all the way down = it chooses.</source>
        <translation>向模型指定的速度；拉到最底 = 由它自行选择。</translation>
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
        <translation>拍号：</translation>
    </message>
    <message>
        <source>Key:</source>
        <translation>调性：</translation>
    </message>
    <message>
        <source>Generation</source>
        <translation>生成</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>长度</translation>
    </message>
    <message>
        <source>Number of MIDI events to generate (more events = longer result and more GPU time)</source>
        <translation>要生成多少个 MIDI 事件（事件越多，结果越长，GPU 耗时也越多）</translation>
    </message>
    <message>
        <source>Temperature</source>
        <translation>温度</translation>
    </message>
    <message>
        <source>How freely the model chooses: lower stays closer to the prompt and the style, higher takes more chances.</source>
        <translation>模型选择的自由程度：越低越贴近提示和风格，越高越敢于尝试。</translation>
    </message>
    <message>
        <source>Top-p</source>
        <translation>Top-p</translation>
    </message>
    <message>
        <source>Only the most likely next events that together reach this share are considered.</source>
        <translation>只考虑最可能的、累计占比达到该比例的后续事件。</translation>
    </message>
    <message>
        <source>Top-k</source>
        <translation>Top-k</translation>
    </message>
    <message>
        <source>Only this many of the most likely next events are considered.</source>
        <translation>只考虑最可能的这么多个后续事件。</translation>
    </message>
    <message>
        <source>random</source>
        <extracomment>the seed field at its lowest value: each run uses a new random seed</extracomment>
        <translation>随机</translation>
    </message>
    <message>
        <source>Seed:</source>
        <translation>种子：</translation>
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
        <translation>变体</translation>
    </message>
    <message>
        <source>The runs that are kept - this tab&apos;s, MidiPilot&apos;s, MCP clients&apos;, the Song Plan&apos;s. The list below shows the selected one.</source>
        <translation>保留的运行结果 — 包括本标签页、MidiPilot、MCP 客户端、歌曲规划的。下方列表显示当前选中的那个。</translation>
    </message>
    <message>
        <source>Open as tab</source>
        <translation>作为标签页打开</translation>
    </message>
    <message>
        <source>Open the variant as a new untitled document (double-click)</source>
        <translation>把变体作为新的未命名文档打开（双击）</translation>
    </message>
    <message>
        <source>Insert into source</source>
        <translation>插入到源文档</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels - one undo step</source>
        <translation>把变体的新音符加入源文档，放进播放这些通道的轨道 — 一步撤销</translation>
    </message>
    <message>
        <source>As new tracks</source>
        <translation>作为新轨道</translation>
    </message>
    <message>
        <source>Insert the new notes into one new track per channel instead of the tracks that play those channels.</source>
        <translation>把新音符按通道分别插入新轨道，而不是插入播放这些通道的轨道。</translation>
    </message>
    <message>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Plays the variant on its own, with its own instruments - a continuation together with the bars it continued from</source>
        <translation>单独播放该变体，使用它自己的乐器 — 续写时会连同它续写自的小节一起播放</translation>
    </message>
    <message>
        <source>Play New Part</source>
        <translation>播放新部分</translation>
    </message>
    <message>
        <source>Plays a continuation from where the source ended: only what is new</source>
        <translation>从源内容结束处开始播放续写：仅播放新增部分</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may generate, and where the models on this PC run - set in Settings &gt; MIDI Models.
With a Space model the prompt material (the selection or the bars) is sent to that server; with a model on this PC nothing leaves the machine.</source>
        <translation>运行的去向、使用谁的 GPU 配额、MidiPilot 和 MCP 客户端能否生成，以及本机模型在哪里运行 — 在「设置 &gt; MIDI 模型」中配置。
使用 Space 模型时，提示素材（选区或小节）会发送到该服务器；使用本机模型时，数据不会离开本机。</translation>
    </message>
    <message>
        <source>Servers: %1</source>
        <translation>服务器：%1</translation>
    </message>
    <message>
        <source>Account: %1</source>
        <translation>账户：%1</translation>
    </message>
    <message>
        <source>AI tools: %1</source>
        <translation>AI 工具：%1</translation>
    </message>
    <message>
        <source>on</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>开</translation>
    </message>
    <message>
        <source>off</source>
        <extracomment>a setting&apos;s state, inserted into &quot;AI tools: %1&quot;</extracomment>
        <translation>关</translation>
    </message>
    <message>
        <source>Models on this PC: %1</source>
        <translation>本机模型：%1</translation>
    </message>
    <message>
        <source>Settings...</source>
        <translation>设置…</translation>
    </message>
    <message>
        <source>A generation is running - check again when it is done.</source>
        <translation>正在生成 — 完成后再试。</translation>
    </message>
    <message>
        <source>Custom server - reading its configuration...</source>
        <translation>自定义服务器 — 正在读取其配置…</translation>
    </message>
    <message>
        <source>Space: checking...</source>
        <translation>Space：检查中…</translation>
    </message>
    <message>
        <source>Space: status unknown (%1)</source>
        <translation>Space：状态未知（%1）</translation>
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
        <translation>（Space 默认）</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer (asigalov61): 10 variants, the strongest continuation; top-k and the seed do not apply.</source>
        <translation>Orpheus Music Transformer（asigalov61）：10 个变体，续写效果最强；top-k 和种子不适用。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 10 variants, the strongest continuation; no Python, no server, no quota; top-k does not apply.</source>
        <translation>编辑器内的 Orpheus Music Transformer，在本机运行（处理器或显卡，取决于「设置 &gt; MIDI 模型」）：10 个变体，续写效果最强；不需要 Python，不需要服务器，没有配额；top-k 不适用。</translation>
    </message>
    <message>
        <source>Runs inside the editor on this PC (processor or graphics card, as set in Settings &gt; MIDI Models): 8 variants, no Python, no server, no quota.</source>
        <translation>在编辑器内、本机运行（处理器或显卡，取决于「设置 &gt; MIDI 模型」）：8 个变体，不需要 Python，不需要服务器，没有配额。</translation>
    </message>
    <message>
        <source>%1 - not installed</source>
        <translation>%1 — 未安装</translation>
    </message>
    <message>
        <source>This model is not installed on this PC any more: &quot;Models...&quot; downloads it again, or choose another one.</source>
        <translation>该模型已不在本机：用「模型…」重新下载，或选择其他模型。</translation>
    </message>
    <message>
        <source>The model chosen last. It is not in the list (yet): Check reads the server&apos;s models.</source>
        <translation>上次选择的模型。它（还）不在列表中：「检查」会读取服务器的模型。</translation>
    </message>
    <message>
        <source>Orpheus does not use top-k: it chooses by top-p alone.</source>
        <translation>Orpheus 不使用 top-k：它仅按 top-p 选择。</translation>
    </message>
    <message>
        <source>The same seed with the same settings and prompt repeats a run; random = a new one every time.</source>
        <translation>相同的种子、相同的设置和提示会重复同一次运行；随机 = 每次都不同。</translation>
    </message>
    <message>
        <source>The Orpheus Space chooses its own seed: a run cannot be repeated with it.</source>
        <translation>Orpheus Space 会自行选择种子：无法用它重复同一次运行。</translation>
    </message>
    <message>
        <source>Orpheus takes at most 1.0.</source>
        <translation>Orpheus 最多接受 1.0。</translation>
    </message>
    <message>
        <source>Re-pitching needs a native Orpheus model: download one in &quot;Models...&quot;.</source>
        <translation>重新音高需要本机 Orpheus 模型：请在「模型…」中下载。</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model: &quot;%1&quot; is the chosen model now.</source>
        <translation>重新音高将使用本机 Orpheus 模型：「%1」是当前选定的模型。</translation>
    </message>
    <message>
        <source>No document is open.</source>
        <translation>没有打开的文档。</translation>
    </message>
    <message>
        <source>Select the notes that should get new pitches (read when you click Generate).</source>
        <translation>请选中需要新音高的音符（点击「生成」时读取选区）。</translation>
    </message>
    <message>
        <source>Choose a native Orpheus model above (&quot;Models...&quot; adds one).</source>
        <translation>请在上方选择本机 Orpheus 模型（「模型…」可添加）。</translation>
    </message>
    <message>
        <source>Select the notes to continue (the selection is read when you click Generate).</source>
        <translation>请选中要续写的音符（点击「生成」时读取选区）。</translation>
    </message>
    <message>
        <source>The cursor is at the very start: there is nothing before it to continue. Move it after the music (or right-click the ruler there).</source>
        <translation>光标在最开头：它之前没有可续写的内容。请把光标移到音乐之后（或在标尺上右键点击该位置）。</translation>
    </message>
    <message>
        <source>No instruments: the model chooses</source>
        <translation>未选择乐器：由模型决定</translation>
    </message>
    <message>
        <source>the MidiCreator tab</source>
        <translation>MidiCreator 标签页</translation>
    </message>
    <message>
        <source>%1 started a generation (job #%2)...</source>
        <translation>%1 开始了一次生成（任务 #%2）…</translation>
    </message>
    <message>
        <source>Failed: %1</source>
        <translation>失败：%1</translation>
    </message>
    <message>
        <source>
For your own account&apos;s GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models.</source>
        <translation>
如需使用你自己账户的 GPU 配额，请在「设置 &gt; MidiPilot AI」中添加 Hugging Face 配置（基础 URL https://router.huggingface.co/v1），并在「设置 &gt; MIDI 模型」中选择它。</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now.</source>
        <translation>
你的 Hugging Face 账户的 GPU 配额目前已用完。</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>续写</translation>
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
        <translation>运行中</translation>
    </message>
    <message>
        <source>failed</source>
        <translation>失败</translation>
    </message>
    <message>
        <source>#%1 %2 - %3 (%4)</source>
        <translation>#%1 %2 — %3（%4）</translation>
    </message>
    <message>
        <source>No runs yet</source>
        <translation>尚无运行记录</translation>
    </message>
    <message>
        <source>Opened as &quot;%1&quot;.</source>
        <translation>已作为「%1」打开。</translation>
    </message>
    <message>
        <source>Insert is for Continue results. Open this variant as a tab and copy what you like.</source>
        <translation>「插入」仅适用于「续写」的结果。请把该变体作为标签页打开，然后复制你需要的内容。</translation>
    </message>
    <message>
        <source>This run belongs to the Song Plan or MidiPilot&apos;s Creator, which placed its variant itself. Open it as a tab to look at it.</source>
        <translation>此次运行属于歌曲规划或 MidiPilot 创作器，其变体已由它们自行放置。可作为标签页打开查看。</translation>
    </message>
    <message>
        <source>The source document was closed - open the variant as a tab instead.</source>
        <translation>源文档已关闭 — 请改为把变体作为标签页打开。</translation>
    </message>
    <message>
        <source>Switch to the source document&apos;s tab first.</source>
        <translation>请先切换到源文档的标签页。</translation>
    </message>
    <message>
        <source>into %1</source>
        <translation>到 %1</translation>
    </message>
    <message>
        <source>v%1 plays from its new part.</source>
        <translation>v%1 从新部分开始播放。</translation>
    </message>
    <message>
        <source>v%1 plays.</source>
        <translation>v%1 正在播放。</translation>
    </message>
    <message>
        <source>Apply to source</source>
        <translation>应用到源文档</translation>
    </message>
    <message>
        <source>The Song Plan or MidiPilot&apos;s Creator placed this run&apos;s variants itself - inserting one again would place it twice. Open it as a tab to look at it.</source>
        <translation>歌曲规划或 MidiPilot 创作器已自行放置此次运行的变体 — 再次插入会导致重复。可作为标签页打开查看。</translation>
    </message>
    <message>
        <source>Give the selected notes of the source document this variant&apos;s pitches - one undo step</source>
        <translation>把该变体的音高赋给源文档中选中的音符 — 一步撤销</translation>
    </message>
    <message>
        <source>Add the variant&apos;s new notes to the source document, into the tracks that play those channels (or as new tracks) - one undo step</source>
        <translation>把变体的新音符加入源文档，放进播放这些通道的轨道（或作为新轨道）— 一步撤销</translation>
    </message>
    <message numerus="yes">
        <source>Configuration read: %n model(s), %1.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n instrument(s)</source>
        <comment>Configuration read: %n model(s), %1.</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Orpheus hears %1 before them</comment>
        <extracomment>inserted as %1 into &quot;The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along.&quot;</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The %n selected note(s) are the prompt; the model continues after them.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Cursor in bar %1: the %n bar(s) before it are the prompt (move the cursor or right-click the ruler to choose the position).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of max. %n instrument(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>At most %n instrument(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt was shortened by %n bar(s) to fit the model.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Only %1 of the %n selected note(s) reach the model: the selection is longer than one run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The model hears %n bar(s) less before the selection than asked for: more did not fit into one run.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s (seed %3) with %4.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Job #%1: %n variant(s) in %2 s with %3.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Started by %1.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Insert one into the source (Ctrl+Z removes it again) or open it as a tab.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open one as a tab.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %2 of %n pitch(es) changed</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s), bars %2-%3</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s), bars %2-%3</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n new note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>v%1 - %n note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n variant(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Applied v%1: %n note(s) got new pitches. Ctrl+Z restores them in one step.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were changed or removed since and were left alone.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>into %1 and %n new track(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>in %n new track(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on instruments the prompt does not have were left out.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) were left out: a note of the same key starts there already.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Space: %1 - the first run wakes it up (can take a minute)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Space: %1 - the owner has paused it, generation is not possible</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The new part starts before bar %1, where the prompt ended.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiFile</name>
    <message>
        <source>undefined</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>File opened</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Grand Piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bright Acoustic Piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Grand Piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Honky-tonk Piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Piano 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Piano 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Harpsichord</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clavinet (Clavi)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Celesta</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Glockenspiel</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Music Box</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vibraphone</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Marimba</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Xylophone</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tubular Bells</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dulcimer</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Drawbar Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Percussive Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rock Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Church Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reed Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Accordion</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Harmonica</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tango Accordion</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Guitar (nylon)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Guitar (steel)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Guitar (jazz)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Guitar (clean)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Guitar (muted)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Overdriven Guitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Distortion Guitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar harmonics</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Bass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Bass (finger)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Bass (pick)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fretless Bass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Slap Bass 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Slap Bass 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Bass 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Bass 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Violin</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Viola</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cello</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tremolo Strings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pizzicato Strings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orchestral Harp</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>String Ensemble 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>String Ensemble 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Strings 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Strings 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choir Aahs</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Voice Oohs</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Choir</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orchestra Hit</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Muted Trumpet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>French Horn</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Brass Section</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Brass 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Brass 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Soprano Sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Alto Sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tenor Sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Baritone Sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>English Horn</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Piccolo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Flute</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Recorder</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pan Flute</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Blown Bottle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shakuhachi</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Whistle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ocarina</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 1 (square)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 2 (sawtooth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 3 (calliope)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 4 (chiff)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 5 (charang)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 6 (voice)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 7 (fifths)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Lead 8 (bass + lead)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 1 (new age)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 2 (warm)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 3 (polysynth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 4 (choir)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 5 (bowed)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 6 (metallic)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 7 (halo)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pad 8 (sweep)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 1 (rain)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 2 (soundtrack)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 3 (crystal)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 4 (atmosphere)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 5 (brightness)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 6 (goblins)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 7 (echoes)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>FX 8 (sci-fi)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Banjo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shamisen</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Koto</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Kalimba</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bag pipe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fiddle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Shanai</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tinkle Bell</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agogo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steel Drums</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Woodblock</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Taiko Drum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Melodic Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth Drum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reverse Cymbal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Guitar Fret Noise</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Breath Noise</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Seashore</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bird Tweet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Telephone Ring</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Helicopter</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Applause</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Gunshot</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>out of range</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bank Select (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Modulation Wheel (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Breath Controller (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Foot Controller (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Portamento Time (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Data Entry (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel Volume (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Balance (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pan (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Expression (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effect Control 1 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effect Control 2 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bank Select (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Modulation Wheel (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Breath Controller (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Foot Controller (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Portamento Time (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel Volume (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Balance (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pan (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Expression (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effect Control 1 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effect Control 2 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 1 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 2 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 3 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 4 (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sustain Pedal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Portamento On/Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sostenuto</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Soft Pedal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Legato Footswitch</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hold 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 4</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 5</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 6</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 7</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 8</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 9</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sound Controller 10 (GM2 default: Undefined)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 5</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 6</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 7</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>General Purpose Controller 8</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Portamento Control</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effects 1 Depth (default: Reverb Send)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effects 2 Depth (default: Tremolo Depth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effects 3 Depth (default: Chorus Send)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effects 4 Depth (default: Celeste [Detune] Depth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Effects 5 Depth (default: Phaser Depth)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Data Increment</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Data Decrement</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Registered Parameter Number (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All Sound Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reset All Controllers</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Local Control On/Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All Notes Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Omni Mode Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Omni Mode On</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Poly Mode Off</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Poly Mode On</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Bass Drum</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bass Drum 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Side Stick</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic Snare</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hand Clap</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric Snare</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Floor Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Closed Hi-Hat</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High Floor Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pedal Hi-Hat</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Hi-Hat</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low-Mid Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hi-Mid Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Crash Cymbal 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High Tom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ride Cymbal 1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Chinese Cymbal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ride Bell</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tambourine</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Splash Cymbal</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cowbell</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Crash Cymbal 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vibraslap</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ride Cymbal 2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hi Bongo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Bongo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mute Hi Conga</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Hi Conga</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Conga</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High Timbale</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Timbale</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>High Agogo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Agogo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cabasa</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Maracas</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Short Whistle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Long Whistle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Short Guiro</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Long Guiro</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Claves</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hi Wood Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Low Wood Block</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mute Cuica</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Cuica</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mute Triangle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Open Triangle</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Data Entry (LSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Non-Registered Parameter Number (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Registered Parameter Number (MSB)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>New file</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiModelsSettings</name>
    <message>
        <source>processor (the graphics card is not available)</source>
        <translation>处理器（显卡不可用）</translation>
    </message>
    <message>
        <source>graphics card (%1)</source>
        <translation>显卡（%1）</translation>
    </message>
    <message>
        <source>Settings &gt; MIDI Models chooses between the processor and the graphics card.</source>
        <translation>设置 &gt; MIDI 模型 可在处理器和显卡之间选择。</translation>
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
        <translation>匿名（配置「%1」没有可用令牌）</translation>
    </message>
    <message>
        <source>profile &quot;%1&quot;</source>
        <translation>配置「%1」</translation>
    </message>
    <message>
        <source>anonymous (%1 has no usable token)</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiModelsSettingsWidget</name>
    <message>
        <source>%1: &quot;%2&quot; is not a server address.</source>
        <translation>%1：「%2」不是服务器地址。</translation>
    </message>
    <message>
        <source>%1: plain http works only for a server on this PC - a server on another machine needs an https address.</source>
        <translation>%1：纯 http 仅适用于本机的服务器 — 另一台机器上的服务器需要 https 地址。</translation>
    </message>
    <message>
        <source>MIDI Models</source>
        <translation>MIDI 模型</translation>
    </message>
    <message>
        <source>What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every change here counts at once.</source>
        <translation>MidiCreator、歌曲规划和转录标签页每次运行时使用的内容：模型在哪里运行、Space 运行计入谁的 Hugging Face 账户，以及 MidiPilot 和 MCP 客户端能否使用这些模型。运行的模型、模式和参数在各标签页中选择。此处的每次更改都会立即生效。</translation>
    </message>
    <message>
        <source>Hugging Face Spaces</source>
        <translation>Hugging Face Spaces</translation>
    </message>
    <message>
        <source>Models whose name does not end in &quot;(native)&quot; run on these servers: by default the public Hugging Face Spaces, or a local copy of a Space (for example http://127.0.0.1:7861). With such a model the prompt material - the selection or the bars - is sent to that server. A model running on this PC sends nothing anywhere.</source>
        <translation>名称不以「（本机）」结尾的模型在这些服务器上运行：默认是公共 Hugging Face Spaces，也可使用 Space 的本地副本（例如 http://127.0.0.1:7861）。使用此类模型时，提示素材（选区或小节）会发送到该服务器。在本机运行的模型不会向任何地方发送数据。</translation>
    </message>
    <message>
        <source>midi-composer server:</source>
        <translation>midi-composer 服务器：</translation>
    </message>
    <message>
        <source>Where the midi-composer models (skytnt) run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space.</source>
        <translation>midi-composer 模型（skytnt）在哪里运行：Hugging Face Space，或其本地副本（例如 http://127.0.0.1:7860）。留空：公共 Space。</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <source>Back to the public Hugging Face Space</source>
        <translation>恢复为公共 Hugging Face Space</translation>
    </message>
    <message>
        <source>Orpheus server:</source>
        <translation>Orpheus 服务器：</translation>
    </message>
    <message>
        <source>Where the Orpheus models run: the Hugging Face Space, or a local copy of it (e.g. http://127.0.0.1:7861). Empty: the public Space.</source>
        <translation>Orpheus 模型在哪里运行：Hugging Face Space，或其本地副本（例如 http://127.0.0.1:7861）。留空：公共 Space。</translation>
    </message>
    <message>
        <source>Hugging Face account</source>
        <translation>Hugging Face 账户</translation>
    </message>
    <message>
        <source>Runs on a Space use the GPU quota of a Hugging Face account. Without a token they share a small anonymous quota; with one they count against your own account. The token comes from a provider profile of the MidiPilot AI page with the base URL https://router.huggingface.co/v1 and a token that starts with hf_.</source>
        <translation>在 Space 上的运行会消耗某个 Hugging Face 账户的 GPU 配额。没有令牌时共用一份很小的匿名配额；有令牌时则计入你自己的账户。令牌来自 MidiPilot AI 页面中基础 URL 为 https://router.huggingface.co/v1、且令牌以 hf_ 开头的服务商配置。</translation>
    </message>
    <message>
        <source>Use the token of:</source>
        <translation>使用以下配置的令牌：</translation>
    </message>
    <message>
        <source>The provider profile whose Hugging Face token goes with the runs on the Spaces, so they count against your account&apos;s GPU quota. The token is sent over https only, to the Spaces set above and to huggingface.co - never to another server. A Space is another author&apos;s program: a read-only token is enough and the recommended choice.
Nobody: no token is sent and the runs are anonymous.</source>
        <translation>使用其 Hugging Face 令牌的服务商配置，使这些 Space 运行计入你账户的 GPU 配额。令牌仅通过 https 发送给上述 Space 和 huggingface.co — 绝不会发送给其他服务器。Space 是其他作者的程序：只读令牌即可，也是推荐选择。
无人：不发送令牌，运行为匿名。</translation>
    </message>
    <message>
        <source>No provider profile with a Hugging Face token yet: save one on the &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; page.</source>
        <translation>还没有含 Hugging Face 令牌的服务商配置：请在 &lt;a href=&quot;ai&quot;&gt;MidiPilot AI&lt;/a&gt; 页面中保存一个。</translation>
    </message>
    <message>
        <source>AI tools</source>
        <translation>AI 工具</translation>
    </message>
    <message>
        <source>Let MidiPilot and MCP clients use the generator and the transcriber</source>
        <translation>允许 MidiPilot 和 MCP 客户端使用生成器与转录器</translation>
    </message>
    <message>
        <source>Adds the tools generate_midi, get_generated_variant, apply_generated_variant, plan_song, change_song_plan (they use the Song Plan tab&apos;s language model) and build_song, and for recordings transcribe_audio, compare_with_recording and get_transcription_options, plus a steering guide for MidiPilot&apos;s agent mode and MCP clients.</source>
        <translation>添加工具 generate_midi、get_generated_variant、apply_generated_variant、plan_song、change_song_plan（它们使用歌曲规划标签页的语言模型）和 build_song，以及用于录音的 transcribe_audio、compare_with_recording 和 get_transcription_options，还为 MidiPilot 的代理模式和 MCP 客户端提供一份引导指南。</translation>
    </message>
    <message>
        <source>Every generation they start on a Space costs GPU quota; the guide tells them to ask before generating repeatedly. Transcribing and comparing run on this PC only.</source>
        <translation>它们在 Space 上发起的每次生成都会消耗 GPU 配额；指南会提醒它们在反复生成前先询问。转录和比对仅在本机运行。</translation>
    </message>
    <message>
        <source>Device</source>
        <translation>设备</translation>
    </message>
    <message>
        <source>Run local models on the graphics card when one can</source>
        <translation>在可能时用显卡运行本地模型</translation>
    </message>
    <message>
        <source>The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on an NVIDIA graphics card through CUDA instead of the processor. While the card cannot run them, because something is missing or there is no such card, they run on the processor.</source>
        <translation>本机模型 — 在 MidiCreator、歌曲规划和转录标签页中 — 通过 CUDA 在 NVIDIA 显卡上运行，而不是处理器。如果显卡无法运行它们（缺少组件或没有此类显卡），则改用处理器。</translation>
    </message>
    <message>
        <source>Check again</source>
        <translation>重新检查</translation>
    </message>
    <message>
        <source>Looks for the graphics card and its libraries again - after installing a driver, the CUDA Toolkit or cuDNN.</source>
        <translation>重新查找显卡及其库 — 在安装驱动、CUDA Toolkit 或 cuDNN 之后。</translation>
    </message>
    <message>
        <source>Models on this PC</source>
        <translation>本机模型</translation>
    </message>
    <message>
        <source>The models that run inside the editor are stored in this folder. &quot;Models...&quot; downloads them, searches Hugging Face for more, or adds a folder of your own - nothing is downloaded unasked.</source>
        <translation>在编辑器内运行的模型存储在此文件夹中。「模型…」可下载它们、在 Hugging Face 上搜索更多，或添加你自己的文件夹 — 不会未经询问就下载任何内容。</translation>
    </message>
    <message>
        <source>Folder:</source>
        <translation>文件夹：</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>打开文件夹</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>The model manager: download models and the runtime they run on, search Hugging Face, add your own folder</source>
        <translation>模型管理器：下载模型及其运行时、搜索 Hugging Face、添加自己的文件夹</translation>
    </message>
    <message>
        <source>Song building</source>
        <translation>歌曲构建</translation>
    </message>
    <message>
        <source>Fill sections to the end</source>
        <translation>将乐段填补到结尾</translation>
    </message>
    <message>
        <source>When one run of the model does not reach a section&apos;s end, a second run continues the missing bars.</source>
        <translation>当模型的一次生成未能到达乐段结尾时，会再生成一次来补写缺失的小节。</translation>
    </message>
    <message>
        <source>A generation is running and keeps its server - the addresses can be changed when it is done.</source>
        <translation>正在生成，且会保留其服务器 — 完成后才能更改地址。</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer 服务器</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus 服务器</translation>
    </message>
    <message>
        <source>Nobody (anonymous runs)</source>
        <translation>无人（匿名运行）</translation>
    </message>
    <message>
        <source>%1 (no usable Hugging Face token)</source>
        <translation>%1（没有可用的 Hugging Face 令牌）</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的编辑器无法在本机运行模型。</translation>
    </message>
    <message>
        <source>The graphics card is looked for when this page is shown.</source>
        <translation>显示此页面时会查找显卡。</translation>
    </message>
    <message>
        <source>Models on this PC run on the graphics card: %1.</source>
        <translation>本机模型在显卡上运行：%1。</translation>
    </message>
    <message>
        <source>Graphics card ready (%1). Models on this PC run on the processor.</source>
        <translation>显卡已就绪（%1）。本机模型在处理器上运行。</translation>
    </message>
    <message>
        <source>Models on this PC run on the processor. %1</source>
        <translation>本机模型在处理器上运行。%1</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1 is not installed yet - &quot;Models...&quot; downloads it.</source>
        <translation>运行时：ONNX Runtime %1 尚未安装 —「模型…」可下载它。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>运行时：ONNX Runtime %1，使用处理器。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>运行时：ONNX Runtime %1，使用处理器和显卡。</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>重启编辑器后生效。</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - &quot;Models...&quot; downloads it again.</source>
        <translation>%1 中的运行时未通过检查（%2）—「模型…」可重新下载。</translation>
    </message>
    <message>
        <source>The token entered for the provider &quot;Hugging Face&quot; on that page can be used as well. It goes to a Space only after you choose it here.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiPilotAuth</name>
    <message>
        <source>Using ChatGPT plan - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan limit reached - &lt;a href=&quot;%1&quot;&gt;Manage usage&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT sign-in needed - &lt;a href=&quot;%1&quot;&gt;Sign in&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ChatGPT plan not available - &lt;a href=&quot;%1&quot;&gt;Settings&lt;/a&gt;</source>
        <extracomment>%1 = an internal link target - keep the &lt;a href=&quot;%1&quot;&gt; markup as it is</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Using API key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Local endpoint</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Your ChatGPT plan&apos;s usage for MidiEditor AI is used up for now.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI. Check your plan, or ask your workspace admin.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again to keep using your plan.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MidiPilot now uses your OpenAI API key - requests are billed to your API account. This applies from your next request; nothing was resent.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiPilotWidget</name>
    <message>
        <source>The running request was stopped because you signed out of ChatGPT.</source>
        <translation>由于你退出了 ChatGPT 登录，正在运行的请求已停止。</translation>
    </message>
    <message>
        <source>Simple: single-shot edits
Agent: multi-step autonomous editing
Creator: describe bars - the MIDI model of the MidiCreator tab writes them, you listen to the variants and keep one</source>
        <translation>简单：单次编辑
代理：多步自主编辑
创作器：描述小节 — MidiCreator 标签页的 MIDI 模型会写入它们，你试听变体并保留一个</translation>
    </message>
    <message>
        <source>ChatGPT plan</source>
        <translation>ChatGPT 套餐</translation>
    </message>
    <message>
        <source>API key</source>
        <translation>API 密钥</translation>
    </message>
    <message>
        <source>How MidiPilot pays for OpenAI requests: your ChatGPT plan (sign in with ChatGPT in Settings) or your OpenAI API key.
Applies to your next request.</source>
        <translation>MidiPilot 如何为 OpenAI 请求付费：使用你的 ChatGPT 套餐（在设置中通过 ChatGPT 登录）或你的 OpenAI API 密钥。
适用于下一次请求。</translation>
    </message>
    <message>
        <source>The ChatGPT plan is not available on this system.</source>
        <translation>此系统上无法使用 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>Refresh model list from provider</source>
        <translation>从服务商刷新模型列表</translation>
    </message>
    <message>
        <source>Prompt Profiles…</source>
        <translation>提示词配置…</translation>
    </message>
    <message>
        <source>Save connection as provider profile…</source>
        <translation>将连接保存为服务商配置…</translation>
    </message>
    <message>
        <source>A ChatGPT sign-in can&apos;t be saved as a provider profile.</source>
        <translation>ChatGPT 登录无法保存为服务商配置。</translation>
    </message>
    <message>
        <source>Save provider profile</source>
        <translation>保存服务商配置</translation>
    </message>
    <message>
        <source>Name for this endpoint (provider, base URL, API key and model):</source>
        <translation>为此端点命名（服务商、基础 URL、API 密钥和模型）：</translation>
    </message>
    <message>
        <source>A provider profile named &quot;%1&quot; already exists. Overwrite it?</source>
        <translation>已存在名为「%1」的服务商配置。要覆盖它吗？</translation>
    </message>
    <message>
        <source>Could not store the provider profile.</source>
        <translation>无法保存该服务商配置。</translation>
    </message>
    <message>
        <source>Provider profile saved: %1</source>
        <translation>服务商配置已保存：%1</translation>
    </message>
    <message>
        <source>Retry tool support for this model</source>
        <translation>重新检测此模型的工具支持</translation>
    </message>
    <message>
        <source>Tool support flag cleared</source>
        <translation>工具支持标记已清除</translation>
    </message>
    <message>
        <source>Tool support will be retried for %1</source>
        <translation>将在 %1 后重新检测工具支持</translation>
    </message>
    <message>
        <source>ChatGPT plan not available on this system</source>
        <translation>此系统不支持 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>The ChatGPT plan can&apos;t be used on this system.
Switch the OpenAI entry to &quot;API key&quot;, or pick another provider.</source>
        <translation>此系统上无法使用 ChatGPT 套餐。
请将 OpenAI 条目切换为「API 密钥」，或选择其他服务商。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings</source>
        <translation>在设置中通过 ChatGPT 登录</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings to use your ChatGPT plan.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>在设置中通过 ChatGPT 登录即可使用你的 ChatGPT 套餐。
MidiPilot 可以分析、转换和生成 MIDI 事件。</translation>
    </message>
    <message>
        <source>Grant plan access in Settings</source>
        <translation>在设置中授予套餐访问权限</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in doesn&apos;t allow plan usage yet.
Open Settings and choose Grant access on the account card.</source>
        <translation>你的 ChatGPT 登录尚未获准使用套餐。
请打开设置，在账户卡片上选择「授予访问权限」。</translation>
    </message>
    <message>
        <source>ChatGPT plan not available for this account</source>
        <translation>此账户无法使用 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.
Switch the OpenAI entry to &quot;API key&quot;, or sign in with another account.</source>
        <translation>此 ChatGPT 账户或工作区无法在 MidiEditor AI 中使用其套餐。
请将 OpenAI 条目切换为「API 密钥」，或使用其他账户登录。</translation>
    </message>
    <message>
        <source>Load your plan&apos;s models</source>
        <translation>加载你套餐的模型</translation>
    </message>
    <message>
        <source>Click the refresh button next to the model list to load the models of your ChatGPT plan, then pick one.</source>
        <translation>点击模型列表旁的刷新按钮，加载你 ChatGPT 套餐的模型，然后选择一个。</translation>
    </message>
    <message>
        <source>Enter your API key in Settings to get started.
MidiPilot can analyze, transform, and generate MIDI events.</source>
        <translation>请在设置中输入你的 API 密钥以开始使用。
MidiPilot 可以分析、转换和生成 MIDI 事件。</translation>
    </message>
    <message>
        <source>Live streaming failed for this model in both Simple and Agent mode this session. Open MidiPilot Settings and click Force Streaming to try again.</source>
        <translation>本次会话中，此模型在简单和代理模式下流式传输均失败。请打开 MidiPilot 设置，点击「强制流式传输」重试。</translation>
    </message>
    <message>
        <source>Live streaming failed in Simple Mode this session. Agent Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>本次会话中，简单模式的流式传输失败；代理模式仍可使用。请打开 MidiPilot 设置，点击「强制流式传输」重试。</translation>
    </message>
    <message>
        <source>Live streaming failed in Agent Mode this session. Simple Mode still streams. Open MidiPilot Settings and click Force Streaming to retry.</source>
        <translation>本次会话中，代理模式的流式传输失败；简单模式仍可使用。请打开 MidiPilot 设置，点击「强制流式传输」重试。</translation>
    </message>
    <message>
        <source>(click ↻ to load installed models)</source>
        <translation>（点击 ↻ 加载已安装的模型）</translation>
    </message>
    <message>
        <source>(click ↻ to load your plan&apos;s models)</source>
        <translation>（点击 ↻ 加载你套餐的模型）</translation>
    </message>
    <message>
        <source>(sign in to load your plan&apos;s models)</source>
        <translation>（登录以加载你套餐的模型）</translation>
    </message>
    <message>
        <source>(click ↻ to load this endpoint&apos;s models)</source>
        <translation>（点击 ↻ 加载此端点的模型）</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings first.</source>
        <translation>请先在设置中通过 ChatGPT 登录。</translation>
    </message>
    <message>
        <source>Fetching your plan&apos;s models…</source>
        <translation>正在获取你套餐的模型…</translation>
    </message>
    <message>
        <source>Set the endpoint&apos;s base URL in MidiPilot Settings first.</source>
        <translation>请先在 MidiPilot 设置中设置该端点的基础 URL。</translation>
    </message>
    <message>
        <source>Fetching models from %1…</source>
        <translation>正在从 %1 获取模型…</translation>
    </message>
    <message>
        <source>Model refresh failed: %1</source>
        <translation>模型刷新失败：%1</translation>
    </message>
    <message>
        <source>Stopped</source>
        <translation>已停止</translation>
    </message>
    <message>
        <source>MidiPilot request was stopped.</source>
        <translation>MidiPilot 请求已停止。</translation>
    </message>
    <message>
        <source>Show Mode: MidiPilot is locked. Ask the presenter to pass you the hat to drive the AI.</source>
        <translation>演示模式：MidiPilot 已锁定。请演讲者将编辑权交给你来驱动 AI。</translation>
    </message>
    <message>
        <source>Stopped the running request — click New Chat again to clear</source>
        <translation>已停止正在运行的请求 — 再次点击「新建对话」以清除</translation>
    </message>
    <message>
        <source>Attach files</source>
        <translation>附加文件</translation>
    </message>
    <message>
        <source>Pictures, PDFs and text (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;All files (*)</source>
        <translation>图片、PDF 和文本 (*.png *.jpg *.jpeg *.gif *.webp *.bmp *.pdf *.txt *.md *.csv *.json *.xml *.musicxml *.abc *.mml *.lrc *.srt);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Rough estimate for the attachments. In Agent mode the whole conversation, attachments included, is sent again with every step.</source>
        <translation>附件的粗略估算。代理模式下，每一步都会重新发送整个对话（含附件）。</translation>
    </message>
    <message>
        <source>MidiPilot request failed: %1</source>
        <translation>MidiPilot 请求失败：%1</translation>
    </message>
    <message>
        <source>Connection change applies to your next request.</source>
        <translation>连接更改将应用于下一次请求。</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your ChatGPT plan</source>
        <translation>OpenAI：下一次请求将使用你的 ChatGPT 套餐</translation>
    </message>
    <message>
        <source>OpenAI: your next request uses your API key</source>
        <translation>OpenAI：下一次请求将使用你的 API 密钥</translation>
    </message>
    <message>
        <source>Requests use your ChatGPT plan. OpenAI shows plan usage only on ChatGPT&apos;s own settings page (Manage usage).</source>
        <translation>请求使用你的 ChatGPT 套餐。OpenAI 仅在 ChatGPT 自己的设置页面（管理用量）显示套餐用量。</translation>
    </message>
    <message>
        <source>The usage your ChatGPT plan allows MidiEditor AI is used up for now. MidiPilot does not switch to your API key on its own.</source>
        <translation>你的 ChatGPT 套餐为 MidiEditor AI 提供的用量目前已用完。MidiPilot 不会自行切换到你的 API 密钥。</translation>
    </message>
    <message>
        <source>Sign in with ChatGPT in Settings &gt; MidiPilot AI to use your plan.</source>
        <translation>请在 设置 &gt; MidiPilot AI 中通过 ChatGPT 登录以使用你的套餐。</translation>
    </message>
    <message>
        <source>This ChatGPT account or workspace can&apos;t use its plan in MidiEditor AI.</source>
        <translation>此 ChatGPT 账户或工作区无法在 MidiEditor AI 中使用其套餐。</translation>
    </message>
    <message>
        <source>Requests are billed to the account of the API key set in Settings.</source>
        <translation>请求将计入设置中所填 API 密钥的账户。</translation>
    </message>
    <message>
        <source>Requests go to a server that needs no API key.</source>
        <translation>请求将发送到无需 API 密钥的服务器。</translation>
    </message>
    <message>
        <source>Manage usage</source>
        <translation>管理用量</translation>
    </message>
    <message>
        <source>Sign in again</source>
        <translation>重新登录</translation>
    </message>
    <message>
        <source>Use API key instead</source>
        <translation>改用 API 密钥</translation>
    </message>
    <message>
        <source>Switch MidiPilot to your OpenAI API key for your next request. Those requests are billed to your API account.</source>
        <translation>将 MidiPilot 的下一次请求切换为你的 OpenAI API 密钥。这些请求会计入你的 API 账户。</translation>
    </message>
    <message>
        <source>Add an API key...</source>
        <translation>添加 API 密钥…</translation>
    </message>
    <message>
        <source>Try plan again</source>
        <translation>重试套餐</translation>
    </message>
    <message>
        <source>Use your ChatGPT plan again from your next request.</source>
        <translation>从下一次请求起再次使用你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>MidiPilot will try your ChatGPT plan again with your next request.</source>
        <translation>MidiPilot 将在下一次请求时再次尝试你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>Wait for the current request to finish, then switch.</source>
        <translation>请等待当前请求完成后再切换。</translation>
    </message>
    <message>
        <source>Using your OpenAI API key</source>
        <translation>正在使用你的 OpenAI API 密钥</translation>
    </message>
    <message>
        <source>Saved endpoint &quot;%1&quot; (provider, base URL, API key and model).
Pick another entry to switch the connection in one step.</source>
        <translation>已保存端点「%1」（服务商、基础 URL、API 密钥和模型）。
选择其他条目即可一步切换连接。</translation>
    </message>
    <message>
        <source>Where requests go. Below the separator, every saved provider
profile appears as its own entry.</source>
        <translation>请求发往何处。分隔线下方，每个已保存的服务商
配置都会作为独立条目出现。</translation>
    </message>
    <message>
        <source>Provider profile: %1 - this endpoint needs an API key</source>
        <translation>服务商配置：%1 — 此端点需要 API 密钥</translation>
    </message>
    <message>
        <source>Provider profile: %1</source>
        <translation>服务商配置：%1</translation>
    </message>
    <message>
        <source>Agent finished without making any MIDI changes — nothing to review.</source>
        <translation>代理已完成，但未做任何 MIDI 更改 — 没有可审阅的内容。</translation>
    </message>
    <message>
        <source>Some attachments could not be saved with the conversation</source>
        <translation>部分附件未能随对话保存</translation>
    </message>
    <message>
        <source>Conversation history</source>
        <translation>对话历史</translation>
    </message>
    <message>
        <source>Search…</source>
        <translation>搜索…</translation>
    </message>
    <message>
        <source>No saved conversations</source>
        <translation>没有已保存的对话</translation>
    </message>
    <message>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <source>Delete conversation</source>
        <translation>删除对话</translation>
    </message>
    <message>
        <source>Clear all history</source>
        <translation>清除全部历史</translation>
    </message>
    <message>
        <source>Clear History</source>
        <translation>清除历史</translation>
    </message>
    <message>
        <source>Delete all saved conversations?</source>
        <translation>删除所有已保存的对话？</translation>
    </message>
    <message>
        <source>This cannot be undone.</source>
        <translation>此操作无法撤销。</translation>
    </message>
    <message>
        <source>Stopped the running request — open the conversation again to load it</source>
        <translation>已停止正在运行的请求 — 再次打开该对话即可加载</translation>
    </message>
    <message>
        <source>This file&apos;s preset names another provider - keeping your ChatGPT plan.</source>
        <translation>此文件的预设指定了其他服务商 — 保留你的 ChatGPT 套餐。</translation>
    </message>
    <message>
        <source>📋 Provider profile &quot;%1&quot; applied from this file&apos;s preset.</source>
        <translation>📋 已按此文件的预设应用服务商配置「%1」。</translation>
    </message>
    <message>
        <source>📋 This file&apos;s preset asks for provider profile &quot;%1&quot;, which does not exist here - using the preset&apos;s provider and model instead.</source>
        <translation>📋 此文件的预设要求服务商配置「%1」，但此处不存在 — 已改用预设中的服务商和模型。</translation>
    </message>
    <message>
        <source>Pass either bpm or microsecondsPerQuarter, not both.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid microsecondsPerQuarter (must be an integer 60060-16777215; 500000 = 120 BPM).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid BPM value (must be 3.58-999).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>A tempo below 3.58 BPM cannot be stored in a MIDI file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Give the tempo as bpm or as microsecondsPerQuarter.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No events found in the specified range.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No events of the requested types found in the specified range.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Models updated (%n entry(ies))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠ The selected model does not support tool calling and cannot be used in Agent mode.

Pick a different model in Settings → AI (look for tool/function-calling support), or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below - the check is also repeated automatically after %n day(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n msg(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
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
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1 (Simple)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1 (Agent)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No file loaded</source>
        <translation>未加载文件</translation>
    </message>
    <message>
        <source>Welcome to MidiPilot</source>
        <translation>欢迎使用 MidiPilot</translation>
    </message>
    <message>
        <source>Open Settings</source>
        <translation>打开设置</translation>
    </message>
    <message>
        <source>New Chat — clear current conversation</source>
        <translation>新建对话 — 清空当前会话</translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>简单</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>代理</translation>
    </message>
    <message>
        <source>Creator</source>
        <translation>创作器</translation>
    </message>
    <message>
        <source>Agent (PR)</source>
        <translation>代理（PR）</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>发送</translation>
    </message>
    <message>
        <source>Stop Agent</source>
        <translation>停止代理</translation>
    </message>
    <message>
        <source>Ready</source>
        <translation>就绪</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>设置</translation>
    </message>
    <message>
        <source>Save AI Preset</source>
        <translation>保存 AI 预设</translation>
    </message>
    <message>
        <source>No file is currently open.</source>
        <translation>当前未打开任何文件。</translation>
    </message>
    <message>
        <source>%1 - waiting for your answer</source>
        <comment>agent step</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - retrying</source>
        <comment>agent step</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - failed</source>
        <comment>agent step</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agent Steps</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steps (%1/%2)</source>
        <extracomment>header of the Agent Steps pane: %1 steps done of %2</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agent self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Retrying (%1/%2)...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Ask MidiPilot... (Enter to send, Shift+Enter for newline)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Attach files - pictures, PDFs, text files and more
(you can also drop them on the panel or paste a screenshot)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Token usage: last request | session total
Scissors icon (✂) = output token limit active</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Counting notes...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Analyzing chord progressions...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tuning virtual instruments...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Checking harmony...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Crunching MIDI data...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Polishing melodies...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transposing stuff...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Quantizing to the grid...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Calculating optimal velocity...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Arranging voices...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Warming up the synths...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Double-checking the time signature...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Choosing the perfect octave...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Resolving dissonances...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Fine-tuning dynamics...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Mixing channels...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Balancing frequencies...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Aligning staccatos...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Calibrating the sustain pedal...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stacking harmonics...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Adding musical rizz...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Making it slap...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Adding groove...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vibing with the tempo...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generating fresh bars...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Dropping the beat...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cooking up a masterpiece...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Sprinkling reverb...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Rolling out the red carpet for notes...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turning it up to eleven...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Making the bass go brrrr...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Yeeting bad notes...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Adding extra sauce...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Putting the lit in polyphonic literature...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Achieving maximum bop...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Composing like it&apos;s 1791...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channeling inner Mozart...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Consulting the music theory gods...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Summoning the ghost of Beethoven...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Asking Bach for permission...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Borrowing Chopin&apos;s left hand...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Debussy would be proud...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Vivaldi called, he wants his tempo back...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Defragmenting the MIDI bus...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reticulating musical splines...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Converting feelings to hex...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Compiling emotions into bytecode...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Running notes through the algorithm...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Optimizing semibreve throughput...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Garbage-collecting unused rests...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Allocating memory for vibes...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Teaching the AI to feel rhythm...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bribing the metronome...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Negotiating with middle C...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convincing the sharps to be natural...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Apologizing to the neighbors...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Hiding the wrong notes...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Pretending to know music theory...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Googling what a fermata is...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Telling the rests to be patient...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Feeding the MIDI hamster...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Enable FFXIV Bard Performance mode — constrains output to game rules
(C3-C6 range, monophonic, max 8 tracks, FFXIV instrument names)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>off</source>
        <comment>reasoning effort, short</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>low</source>
        <comment>reasoning effort, short</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>med</source>
        <comment>reasoning effort, short for medium</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>high</source>
        <comment>reasoning effort, short</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>xhigh</source>
        <comment>reasoning effort, short for extra high</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>max</source>
        <comment>reasoning effort, short for maximum</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MidiPilot Settings...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save AI preset for this file...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not configured</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>轨道 %1</translation>
    </message>
    <message>
        <source>Ch %1</source>
        <comment>channel, short</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Measure %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n selected</source>
        <extracomment>number of selected events</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>New Chat</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Start a new conversation?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This will clear the current chat history and token counters.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&quot;%1&quot; is too large to attach.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>≈ %Ln token(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Processing...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agent running...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Model does not support tools</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not during a live session</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Note: Sending %1 surrounding events (~%2 tokens). Consider reducing the context range in Settings if responses are slow.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Actions applied.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>错误：%1</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>完成。</translation>
    </message>
    <message>
        <source>Response was truncated (output too large for Simple mode). Switch to **Agent** mode for complex compositions — it handles multi-step work like creating 8-track FFXIV songs.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Composing actions…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Self-healing retry %1/%2: %3</source>
        <extracomment>%1 = attempt, %2 = most attempts, %3 = the error</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message numerus="yes">
        <source>%1 (after %n retry attempt(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Switched to &apos;%1&apos; — the agent now reads and edits that tab. The view stays here; from now on its edits (and their undo steps) are in &apos;%1&apos;.</source>
        <extracomment>%1 = the title of the tab (twice)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(closed document)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Agent step %1: %2...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Step %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>waiting for your answer</source>
        <comment>agent step</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>OK</source>
        <comment>agent step</comment>
        <translation type="unfinished">确定</translation>
    </message>
    <message>
        <source>retrying</source>
        <comment>agent step</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>failed</source>
        <comment>agent step</comment>
        <translation type="unfinished">失败</translation>
    </message>
    <message>
        <source>tool</source>
        <comment>a tool call without a name</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Step %1 (%2): %3 - retrying with corrected instructions.</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Step %1 (%2): %3</source>
        <extracomment>%1 = step number, %2 = tool name, %3 = the reason the tool gave</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Saved %1 — the file was overwritten, as you chose for this tab.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Saved %1 — the tab continues on this file, the previous file is unchanged.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>%1 = the path of the saved file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Thinking…</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>This run worked on %n document(s): %1. Undo steps live in the document each edit was applied to - switch to that tab to undo its steps.</source>
        <extracomment>%1 = the list of tab titles</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Agent error: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MidiPilot Agent</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>The agent has reached the step limit (%n step(s)).

The task may not be complete yet. Would you like to continue?</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Continue</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message numerus="yes">
        <source>Step limit reached (%n step(s)). Continuing...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Copy</source>
        <translation>复制</translation>
    </message>
    <message>
        <source>Select All</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Warning: Some events could not be applied.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid track index or name for rename.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid track index for channel assignment.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Channel must be 0-15.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid track index for remove.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid target track index.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No events found to move.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid numerator (must be 1-32).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid denominator (must be 1, 2, 4, 8, 16, or 32).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid track index for select_and_edit.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_edit.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No events provided for select_and_edit.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid track index for select_and_delete.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Invalid tick range for select_and_delete.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n attachment(s) left the conversation, so the next message can be sent: %1. Attach them again for a model that reads them.</source>
        <extracomment>%1 = the file names</extracomment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 [in %2]</source>
        <extracomment>a step under a reloaded answer, %2 = the title of the tab it worked in</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Steps: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loaded AI preset for this file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Save AI Preset — choose MIDI file</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>MIDI Files (*.mid *.midi *.kar);;All Files (*)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom instructions for this file (optional):</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write preset file:
%1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>AI preset saved for this file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent insert events - %2 (%3)</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client), %2 = a track name, %3 = a number of events</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent delete events (%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent create track - %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent rename track %2 - %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent set channel - Track %2 - Ch %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent remove track %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent move events - %2 (%3)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent set tempo - %2 BPM</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent set time sig - %2/%3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent edit events - %2 (%3)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent delete events - %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>image</source>
        <comment>an attached picture without a name</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Task: None</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(unnamed)</source>
        <translation type="unfinished">（未命名）</translation>
    </message>
    <message>
        <source>Task: instructions you write once for a recurring job. Choose one, and from then on
a short request is enough - MidiPilot and connected MCP clients know the rest.
Applies from the next message.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ The Hugging Face model list reports no inference provider with tool calling for the selected model, so it cannot be used in Agent mode.

Pick a different model, or switch this chat to Simple mode.

If you believe this model can call tools, choose &quot;Retry tool support for this model&quot; in the ⚙ menu below. The check is made again whenever the model list is refreshed.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MidiSettingsWidget</name>
    <message>
        <source>Choose the Midi ports on your machine to which MidiEditor connects in order to play and record Midi data.</source>
        <translation>选择 MidiEditor 在你机器上用于播放和录制 MIDI 数据的 MIDI 端口。</translation>
    </message>
    <message>
        <source>Midi output: </source>
        <translation>MIDI 输出： </translation>
    </message>
    <message>
        <source>Refresh port list</source>
        <translation>刷新端口列表</translation>
    </message>
    <message>
        <source>Midi input: </source>
        <translation>MIDI 输入： </translation>
    </message>
    <message>
        <source>FluidSynth Settings</source>
        <translation>FluidSynth 设置</translation>
    </message>
    <message>
        <source>SoundFonts (top = highest priority):</source>
        <translation>音色库（顶部为最高优先级）：</translation>
    </message>
    <message>
        <source>Add...</source>
        <translation>添加…</translation>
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
        <translation>下载默认音色库…</translation>
    </message>
    <message>
        <source>Export Audio...</source>
        <translation>导出音频…</translation>
    </message>
    <message>
        <source>Driver:</source>
        <translation>驱动：</translation>
    </message>
    <message>
        <source>Rate:</source>
        <translation>采样率：</translation>
    </message>
    <message>
        <source>Reverb Engine:</source>
        <translation>混响引擎：</translation>
    </message>
    <message>
        <source>FDN Reverb (Default)</source>
        <translation>FDN 混响（默认）</translation>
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
        <translation>Dattorro 混响</translation>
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
        <translation>将增益重置为默认值（0.50）</translation>
    </message>
    <message>
        <source>Reverb</source>
        <translation>混响</translation>
    </message>
    <message>
        <source>Chorus</source>
        <translation>合唱</translation>
    </message>
    <message>
        <source>FFXIV SoundFont Mode</source>
        <translation>FFXIV 音色库模式</translation>
    </message>
    <message>
        <source>Treats all 16 channels as melodic (bank 0) and injects
per-note program changes for percussion based on track names.
Enable when using FFXIV SoundFonts.</source>
        <translation>将全部 16 个通道视为旋律通道（音色库 0），并根据轨道名称
为打击乐注入逐音符的音色切换。
使用 FFXIV 音色库时请启用。</translation>
    </message>
    <message>
        <source>Open FFXIV SoundFont Equalizer...</source>
        <translation>打开 FFXIV 音色库均衡器…</translation>
    </message>
    <message>
        <source>Per-instrument volume mixer for the FFXIV SoundFont.
Let you trim each instrument&apos;s loudness and save presets.</source>
        <translation>FFXIV 音色库的逐乐器音量混音器。
可调节每个乐器的响度并保存预设。</translation>
    </message>
    <message>
        <source>FFXIV Voice Limiter:</source>
        <translation>FFXIV 声部限制器：</translation>
    </message>
    <message>
        <source>Auto (follow FFXIV Mode)</source>
        <translation>自动（跟随 FFXIV 模式）</translation>
    </message>
    <message>
        <source>Always On</source>
        <translation>始终开启</translation>
    </message>
    <message>
        <source>Always Off</source>
        <translation>始终关闭</translation>
    </message>
    <message>
        <source>Controls the FFXIV voice-load gauge in the toolbar.
Auto: enabled while FFXIV SoundFont Mode is on.
Always On: always analyse, even with normal SoundFonts.
Always Off: hide the gauge entirely.</source>
        <translation>控制工具栏中的 FFXIV 声部负载计。
自动：FFXIV 音色库模式开启时启用。
始终开启：始终分析，即使使用普通音色库。
始终关闭：完全隐藏该计。</translation>
    </message>
    <message>
        <source>Commodore 64 / SID</source>
        <translation>Commodore 64 / SID</translation>
    </message>
    <message>
        <source>C64 sound (what the C64 toolbar button activates):</source>
        <translation>C64 声音（C64 工具栏按钮激活的方式）：</translation>
    </message>
    <message>
        <source>SoundFont — play the converted MIDI with C64 timbres</source>
        <translation>音色库 — 用 C64 音色播放转换后的 MIDI</translation>
    </message>
    <message>
        <source>Emulation — play the original SID via libsidplayfp (authentic)</source>
        <translation>模拟 — 通过 libsidplayfp 播放原始 SID（原汁原味）</translation>
    </message>
    <message>
        <source>Authentic playback: the C64 toolbar button plays the original .sid
through the libsidplayfp engine (instead of the converted MIDI).</source>
        <translation>原声播放：C64 工具栏按钮会通过 libsidplayfp 引擎播放原始 .sid
（而不是转换后的 MIDI）。</translation>
    </message>
    <message>
        <source>Emulation needs an imported .sid file. Open a .sid first to play
the original tune; a plain MIDI can only use the SoundFont.</source>
        <translation>模拟需要已导入的 .sid 文件。请先打开 .sid 以播放
原始曲目；普通 MIDI 只能使用音色库。</translation>
    </message>
    <message>
        <source>Default SID import length when no loop is detected:</source>
        <translation>未检测到循环时的默认 SID 导入时长：</translation>
    </message>
    <message>
        <source> s</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>SID tunes loop forever; when automatic loop detection fails the
importer captures this many seconds (still overridable per import).</source>
        <translation>SID 曲目会无限循环；当自动检测循环失败时，
导入器会截取这么多秒（每次导入仍可覆盖）。</translation>
    </message>
    <message>
        <source>FluidSynth Error</source>
        <translation>FluidSynth 错误</translation>
    </message>
    <message>
        <source>Failed to initialize FluidSynth.

None of the available audio drivers could be loaded.
Please check your audio setup.</source>
        <translation>无法初始化 FluidSynth。

未能加载任何可用的音频驱动。
请检查你的音频设置。</translation>
    </message>
    <message>
        <source>Select SoundFont Files</source>
        <translation>选择音色库文件</translation>
    </message>
    <message>
        <source>SoundFont Files (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;All Files (*)</source>
        <translation>音色库文件 (*.sf2 *.sf3 *.dls *.SF2 *.SF3 *.DLS);;所有文件 (*)</translation>
    </message>
    <message>
        <source>SoundFont Error</source>
        <translation>音色库错误</translation>
    </message>
    <message>
        <source>The following SoundFonts could not be loaded:

%1</source>
        <translation>以下音色库无法加载：

%1</translation>
    </message>
    <message>
        <source>FluidSynth (Built-in Synthesizer)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Midi I/O</source>
        <translation>MIDI 输入/输出</translation>
    </message>
</context>
<context>
    <name>MidiSnippet</name>
    <message>
        <source>No document is open.</source>
        <translation>没有打开的文档。</translation>
    </message>
    <message>
        <source>The prompt range is empty.</source>
        <translation>提示范围为空。</translation>
    </message>
    <message>
        <source>The selection contains no notes.</source>
        <translation>选区内没有音符。</translation>
    </message>
    <message>
        <source>There are no audible notes in the prompt range.</source>
        <translation>提示范围内没有可听见的音符。</translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: the last bar alone has more than %n event(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The prompt is too dense: its bars with notes have more than %n event(s), and the bars after them are empty.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MidiTrack</name>
    <message>
        <source>Untitled track</source>
        <translation>未命名轨道</translation>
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
        <translation>控制器变化</translation>
    </message>
    <message>
        <source>Pitch Bend</source>
        <translation>弯音</translation>
    </message>
    <message>
        <source>Key Pressure</source>
        <translation>键压</translation>
    </message>
    <message>
        <source>Channel Pressure</source>
        <translation>通道压力</translation>
    </message>
    <message>
        <source>Tempo</source>
        <translation>速度</translation>
    </message>
    <message>
        <source>Changed selection</source>
        <translation>已更改选区</translation>
    </message>
    <message>
        <source>Cleared selection</source>
        <translation>已清除选区</translation>
    </message>
    <message>
        <source>Edited velocity</source>
        <translation>已编辑力度</translation>
    </message>
    <message>
        <source>Edited Control Change Events</source>
        <translation>已编辑控制器变化事件</translation>
    </message>
    <message>
        <source>Edited Pitch Bend Events</source>
        <translation>已编辑弯音事件</translation>
    </message>
    <message>
        <source>Edited Key Pressure Events</source>
        <translation>已编辑键压事件</translation>
    </message>
    <message>
        <source>Edited Channel Pressure Events</source>
        <translation>已编辑通道压力事件</translation>
    </message>
    <message>
        <source>Edited Tempo Change Events</source>
        <translation>已编辑速度变化事件</translation>
    </message>
    <message>
        <source>Inserted Control Change Event</source>
        <translation>已插入控制器变化事件</translation>
    </message>
    <message>
        <source>Inserted Pitch Bend Event</source>
        <translation>已插入弯音事件</translation>
    </message>
    <message>
        <source>Inserted Key Pressure Event</source>
        <translation>已插入键压事件</translation>
    </message>
    <message>
        <source>Inserted Channel Pressure Event</source>
        <translation>已插入通道压力事件</translation>
    </message>
    <message>
        <source>Inserted Tempo Change Event</source>
        <translation>已插入速度变化事件</translation>
    </message>
    <message>
        <source>Changed velocity</source>
        <translation>已更改力度</translation>
    </message>
    <message>
        <source>Select Unsure Notes</source>
        <translation>选择不确定的音符</translation>
    </message>
    <message>
        <source>Check Against the Recording...</source>
        <translation>与录音比对…</translation>
    </message>
</context>
<context>
    <name>ModelChoice</name>
    <message>
        <source>&quot;%1&quot; runs on this PC, but new material and bars with drums only are written by a midi-composer model, and none is installed here. Install a midi-composer model for this PC in Models..., or choose a Space model.</source>
        <translation>「%1」在本机运行，但新素材及仅含鼓的小节由 midi-composer 模型写入，而本机未安装此类模型。请在「模型…」中为本机安装一个 midi-composer 模型，或选择 Space 模型。</translation>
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
        <translation>为每个服务商挑选你实际使用的模型。
若某服务商未选择任何模型，
则显示缓存中所有支持对话的模型。
图像、音频、视频和嵌入模型始终会被过滤掉。</translation>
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
        <translation>你的 ChatGPT 套餐为 MidiEditor AI 提供的模型。</translation>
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
        <translation>自定义</translation>
    </message>
    <message>
        <source>The Custom provider configured by hand, without a provider profile.</source>
        <translation>手动配置的自定义服务商，不使用服务商配置。</translation>
    </message>
    <message>
        <source>Provider profile &quot;%1&quot;
%2</source>
        <translation>服务商配置“%1”
%2</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <source>Clear current tab</source>
        <translation>清除当前标签页</translation>
    </message>
    <message>
        <source>Refresh from endpoint</source>
        <translation>从端点刷新</translation>
    </message>
    <message>
        <source>Fetches the model list from this profile&apos;s own endpoint.
The connection MidiPilot currently uses is not changed.</source>
        <translation>从该配置自身的端点获取模型列表。
不会更改 MidiPilot 当前使用的连接。</translation>
    </message>
    <message>
        <source>No models loaded from your ChatGPT plan yet.
Sign in under Settings → MidiPilot AI (OpenAI, &quot;ChatGPT plan&quot;),
then click &quot;Refresh from endpoint&quot; here.</source>
        <translation>尚未从你的 ChatGPT 套餐加载任何模型。
请在 设置 → MidiPilot AI（OpenAI，「ChatGPT 套餐」）中登录，
然后在此点击「从端点刷新」。</translation>
    </message>
    <message>
        <source>No cached models for %1.
Open Settings → AI and click the refresh icon next to the
model dropdown to fetch the live list, then come back here.</source>
        <translation>没有 %1 的缓存模型。
请打开 设置 → AI，点击模型下拉框旁的
刷新图标以获取实时列表，然后回到这里。</translation>
    </message>
    <message>
        <source>No cached models for the provider profile &quot;%1&quot;.
Click &quot;Refresh from endpoint&quot; to fetch its model list.</source>
        <translation>服务商配置“%1”没有缓存模型。
点击“从端点刷新”以获取其模型列表。</translation>
    </message>
    <message>
        <source>Loads the model list of your ChatGPT plan with the signed-in account.
Uses no plan usage. The connection MidiPilot uses is not changed.</source>
        <translation>使用已登录的账户加载你 ChatGPT 套餐的模型列表。
不消耗套餐用量，也不会更改 MidiPilot 使用的连接。</translation>
    </message>
    <message>
        <source>The provider profile &quot;%1&quot; no longer exists.</source>
        <translation>服务商配置“%1”已不存在。</translation>
    </message>
    <message>
        <source>Fetching models for &quot;%1&quot;…</source>
        <translation>正在为“%1”获取模型…</translation>
    </message>
    <message>
        <source>Refresh failed: %1</source>
        <translation>刷新失败：%1</translation>
    </message>
    <message>
        <source>Not signed in with ChatGPT. Sign in under Settings → MidiPilot AI first.</source>
        <translation>未通过 ChatGPT 登录。请先在 设置 → MidiPilot AI 中登录。</translation>
    </message>
    <message>
        <source>Loading the models of your ChatGPT plan…</source>
        <translation>正在加载你 ChatGPT 套餐的模型…</translation>
    </message>
    <message>
        <source>your ChatGPT sign-in has expired - sign in again in Settings.</source>
        <translation>你的 ChatGPT 登录已过期 — 请在设置中重新登录。</translation>
    </message>
    <message>
        <source>couldn&apos;t reach the ChatGPT sign-in service.</source>
        <translation>无法连接 ChatGPT 登录服务。</translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot;: %n chat model(s) cached.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1  — %L2 ctx</source>
        <comment>a model and its context window in tokens</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ModelListFetcher</name>
    <message>
        <source>Sign in with ChatGPT to load your plan&apos;s models</source>
        <translation>通过 ChatGPT 登录以加载你套餐的模型</translation>
    </message>
    <message>
        <source>Your ChatGPT sign-in has expired. Sign in again.</source>
        <translation>你的 ChatGPT 登录已过期。请重新登录。</translation>
    </message>
    <message>
        <source>Couldn&apos;t reach the ChatGPT sign-in service</source>
        <translation>无法连接 ChatGPT 登录服务</translation>
    </message>
    <message>
        <source>No base URL configured for Custom provider</source>
        <translation>自定义服务商未配置基础 URL</translation>
    </message>
    <message>
        <source>Network error: %1</source>
        <translation>网络错误：%1</translation>
    </message>
    <message>
        <source>HTTP %1: %2</source>
        <translation>HTTP %1：%2</translation>
    </message>
    <message>
        <source>HTTP %1: unexpected redirect, not followed</source>
        <translation>HTTP %1：意外的重定向，未跟随</translation>
    </message>
    <message>
        <source>Invalid JSON response</source>
        <translation>JSON 响应无效</translation>
    </message>
    <message>
        <source>No usable chat models in response</source>
        <translation>响应中没有可用的对话模型</translation>
    </message>
</context>
<context>
    <name>MuScriptorGenerator</name>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>此版本不含 ONNX Runtime — 转录不可用。</translation>
    </message>
    <message>
        <source>%1 must be a positive number</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 leaves no room for the frames and the tokens</source>
        <extracomment>why a model&apos;s muscriptor.json is refused - quoted after a colon; %1 an entry of that file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No transcription model in &quot;%1&quot; (it needs frontend.onnx, decoder.onnx and muscriptor.json).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&quot;%1&quot; does not describe a MuScriptor export for the editor: %2.</source>
        <extracomment>%1 the file muscriptor.json, %2 what is wrong in it (&quot;frames must be a positive number&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a MuScriptor export for the editor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The recording is empty.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>None of the listed instruments is one the model knows.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Too many instruments for the model&apos;s context.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Too many notes sound at once for the model (%1 at %2 s).</source>
        <extracomment>%1 how many notes, %2 where in the recording (seconds)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model&apos;s front end gave %1 rows where %2 were expected: the export does not match its muscriptor.json.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>MuScriptorTokens</name>
    <message>
        <source>Acoustic piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric piano</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Chromatic percussion</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Organ</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic guitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clean electric guitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Distorted electric guitar</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Acoustic bass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Electric bass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Violin</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Viola</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cello</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Contrabass</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orchestral harp</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Timpani</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>String ensemble</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth strings</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Voice</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Orchestra hit</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trumpet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trombone</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tuba</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>French horn</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Brass section</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Soprano and alto sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tenor sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Baritone sax</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Oboe</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>English horn</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Bassoon</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Clarinet</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Flutes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth lead</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Synth pad</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Drums</source>
        <translation type="unfinished">鼓</translation>
    </message>
</context>
<context>
    <name>NToleQuantizationDialog</name>
    <message>
        <source>Tuplet Quantization</source>
        <translation>连音量化</translation>
    </message>
    <message>
        <source>tuplet: </source>
        <translation>连音： </translation>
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
        <translation>确定</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>%1th note</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>NativeBackend</name>
    <message>
        <source>A generation is already running.</source>
        <translation>已有生成正在进行。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本机生成器不可用。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it or add a folder with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>模型「%1」未安装 — 请下载它，或用 MidiCreator 中的「模型…」添加文件夹。</translation>
    </message>
    <message>
        <source>The prompt is not a MIDI file.</source>
        <translation>提示不是 MIDI 文件。</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>正在加载模型…</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>正在等待上一次运行停止…</translation>
    </message>
    <message>
        <source>The native generator returned no variants.</source>
        <translation>本机生成器未返回任何变体。</translation>
    </message>
    <message numerus="yes">
        <source>Generating on the graphics card (%n variant(s))...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Generating on this PC (%n variant(s))...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n event(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; or the key &quot;%2&quot; - it chooses that itself.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model cannot be given the meter &quot;%1&quot; - it chooses that itself.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model cannot be given the key &quot;%1&quot; - it chooses that itself.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>NativeDevice</name>
    <message>
        <source>this build of the editor cannot run models on this PC</source>
        <translation>此版本的编辑器无法在本机运行模型</translation>
    </message>
    <message>
        <source>a restart of the editor (the runtime&apos;s graphics card support is installed; the processor runtime stays in use until then)</source>
        <translation>重启编辑器（运行时的显卡支持已安装；在此之前仍使用处理器运行时）</translation>
    </message>
    <message>
        <source>the runtime&apos;s graphics card support (&quot;Models...&quot; downloads it)</source>
        <translation>运行时的显卡支持（「模型…」可下载它）</translation>
    </message>
    <message>
        <source>no NVIDIA graphics card</source>
        <translation>没有 NVIDIA 显卡</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1)</source>
        <translation>用于 CUDA 12 的 cuDNN 9（%1）</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1)</source>
        <translation>CUDA 12 运行时（%1）</translation>
    </message>
    <message>
        <source>cuDNN 9 for CUDA 12 (%1 does not load - Windows error %2)</source>
        <translation>用于 CUDA 12 的 cuDNN 9（%1 无法加载 — Windows 错误 %2）</translation>
    </message>
    <message>
        <source>CUDA 12 runtime (%1 does not load - Windows error %2)</source>
        <translation>CUDA 12 运行时（%1 无法加载 — Windows 错误 %2）</translation>
    </message>
    <message>
        <source>a CUDA device (the driver does not answer - update the NVIDIA driver)</source>
        <translation>CUDA 设备（驱动无响应 — 请更新 NVIDIA 驱动）</translation>
    </message>
    <message>
        <source>a newer NVIDIA driver (it supports CUDA %1, CUDA 12 is needed)</source>
        <translation>更新的 NVIDIA 驱动（它支持 CUDA %1，需要 CUDA 12）</translation>
    </message>
    <message>
        <source>the driver supports CUDA %1, the runtime is %2 - should the card fail, a newer driver helps</source>
        <translation>驱动支持 CUDA %1，运行时为 %2 — 若显卡出问题，更新驱动可能有帮助</translation>
    </message>
    <message>
        <source>CUDA is only checked on Windows</source>
        <translation>仅在 Windows 上检查 CUDA</translation>
    </message>
    <message>
        <source>graphics card (CUDA)</source>
        <translation>显卡（CUDA）</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>处理器</translation>
    </message>
    <message>
        <source>For the graphics card: an NVIDIA card with a current driver, the CUDA Toolkit 12.x (developer.nvidia.com/cuda-downloads - version 12, not 13) and cuDNN 9 for CUDA 12 (developer.nvidia.com/cudnn-downloads); the editor finds them in their install folders.</source>
        <translation>如需使用显卡：支持当前驱动的 NVIDIA 显卡、CUDA Toolkit 12.x（developer.nvidia.com/cuda-downloads — 版本 12，不是 13）以及用于 CUDA 12 的 cuDNN 9（developer.nvidia.com/cudnn-downloads）；编辑器会在各自的安装文件夹中查找它们。</translation>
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
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not a midi-composer (v2) export.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本机生成器不可用。</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The prompt is empty.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives hidden states of another size than a midi-composer (v2) export.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; gives logits of another size than a midi-composer (v2) export.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>NativeModels</name>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the lighter model: a third of the size and clearly faster, a little less accurate. For a PC whose processor or graphics card is too slow for medium. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>将录音转换为 MIDI（转录标签页）— 更轻量的模型：体积为三分之一，明显更快，准确度略低。适用于处理器或显卡对 medium 来说太慢的电脑。作者权重已为编辑器转换 — 仅限非商业用途。</translation>
    </message>
    <message>
        <source>Turns a recording into MIDI (the Transcribe tab) - the one to start with: more accurate than small, three times the size and slower; fastest on a graphics card. The authors&apos; weights converted for the editor - non-commercial use only.</source>
        <translation>将录音转换为 MIDI（转录标签页）— 首选模型：比 small 更准确，体积为其三倍、速度更慢；在显卡上最快。作者权重已为编辑器转换 — 仅限非商业用途。</translation>
    </message>
    <message>
        <source>Finds tempo, bars and time signature for a transcription. The authors&apos; model converted for the editor.</source>
        <translation>为转录查找速度、小节和拍号。作者的模型已为编辑器转换。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the base model, converted for the editor (4 bit): continue, compose, re-pitch.</source>
        <translation>Orpheus Music Transformer 基础模型，已为编辑器转换（4 位）：续写、作曲、重新音高。</translation>
    </message>
    <message>
        <source>Orpheus Music Transformer, the large quality fine-tune, converted for the editor (4 bit): more detail, slower.</source>
        <translation>Orpheus Music Transformer 大型高质量微调版，已为编辑器转换（4 位）：细节更多，速度更慢。</translation>
    </message>
    <message>
        <source>The generic model - the Space&apos;s default. A good all-rounder.</source>
        <translation>通用模型 — 该 Space 的默认模型。全能之选。</translation>
    </message>
    <message>
        <source>A generic model of the same size with its own training.</source>
        <translation>同体积的通用模型，训练数据不同。</translation>
    </message>
    <message>
        <source>The large one (24 layers): more detail, about twice as slow and twice the memory.</source>
        <translation>大型版本（24 层）：细节更多，速度约慢一倍，内存约多一倍。</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on J-pop.</source>
        <translation>tv2o-medium 在 J-pop 上的微调版。</translation>
    </message>
    <message>
        <source>tv2o-medium fine-tuned on Touhou game music.</source>
        <translation>tv2o-medium 在东方游戏音乐上的微调版。</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>未说明</translation>
    </message>
    <message>
        <source>A community model built like tv2o-medium.</source>
        <translation>按 tv2o-medium 架构构建的社区模型。</translation>
    </message>
    <message>
        <source>Found on Hugging Face.</source>
        <translation>在 Hugging Face 上找到。</translation>
    </message>
    <message>
        <source>No folder.</source>
        <translation>无文件夹。</translation>
    </message>
    <message>
        <source>The folder does not exist.</source>
        <translation>文件夹不存在。</translation>
    </message>
    <message>
        <source>It needs model_base.onnx and model_token.onnx (a midi-composer ONNX export), orpheus.onnx (an Orpheus export for the editor), frontend.onnx, decoder.onnx and muscriptor.json (a MuScriptor export for the editor), or beat_frontend.onnx, beat_model.onnx and beat_this.json (the beat tracker).</source>
        <translation>它需要 model_base.onnx 和 model_token.onnx（midi-composer 的 ONNX 导出），或 orpheus.onnx（为编辑器导出的 Orpheus），frontend.onnx、decoder.onnx 和 muscriptor.json（为编辑器导出的 MuScriptor），或 beat_frontend.onnx、beat_model.onnx 和 beat_this.json（节拍跟踪器）。</translation>
    </message>
    <message>
        <source>Its tokenizer is %1 - only v2 models work (not the older midi-model).</source>
        <translation>其分词器为 %1 — 仅支持 v2 模型（不支持较旧的 midi-model）。</translation>
    </message>
    <message>
        <source>midi-composer (native, on this PC)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (native, own)</source>
        <extracomment>a model folder of the user&apos;s own that runs in the editor; %1 = its name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (native)</source>
        <extracomment>a model that runs in the editor; %1 = its name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 has %2 bytes instead of %3</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 cannot be read</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the check of %1 was stopped</source>
        <extracomment>a downloaded file&apos;s check, given up by Cancel; %1 is the file name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is not the published file</source>
        <extracomment>a downloaded file&apos;s check; %1 is the file name; inserted into &quot;not the expected file (%1) - ...&quot;</extracomment>
        <translation type="unfinished"></translation>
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
        <translation>从 Hugging Face 下载一次到 %1，之后所有运算都在本机进行。</translation>
    </message>
    <message>
        <source>Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, no quota, nothing leaves the PC. You choose which: they come from their authors&apos; Hugging Face pages into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add a folder of your own.</source>
        <translation>这些模型在编辑器内、在本机（处理器或显卡）上运行 — 不需要 Python，不需要服务器，没有配额，数据不会离开本机。由你选择用哪些：它们会从作者的 Hugging Face 页面下载到 %1，不会未经询问就下载任何内容。大小、许可证和可用性都实时从 Hugging Face 读取。任何 midi-composer 的 ONNX 导出都可使用：可以搜索更多、输入仓库 ID，或添加自己的文件夹。</translation>
    </message>
    <message>
        <source>Where to start</source>
        <translation>从哪里开始</translation>
    </message>
    <message>
        <source>For the Transcribe tab: &quot;MuScriptor medium&quot; turns a recording into MIDI (small is the lighter one, for a slower PC), and &quot;Beat This!&quot; adds tempo, bars and time signature. The other models compose - they are for MidiCreator and Song Plan.</source>
        <translation>转录标签页：「MuScriptor medium」把录音转换为 MIDI（small 是更轻量的版本，适合较慢的电脑），「Beat This!」则补充速度、小节和拍号。其他模型用于作曲 — 它们服务于 MidiCreator 和歌曲规划。</translation>
    </message>
    <message>
        <source>For MidiCreator and Song Plan, to start with: &quot;midi-composer tv2o-medium&quot; composes and continues in both, and &quot;Orpheus medium&quot; adds its own continuations and re-pitching (in Song Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the Transcribe tab.</source>
        <translation>MidiCreator 和歌曲规划的起步选择：「midi-composer tv2o-medium」在两者中都能作曲和续写，「Orpheus medium」提供自己的续写和重新音高（在歌曲规划中会与 midi-composer 模型配合使用）。MuScriptor 和 Beat This! 用于转录标签页。</translation>
    </message>
    <message>
        <source>The column &quot;For&quot; says what a model is used for, and &quot;recommended&quot; marks the ones to start with: &quot;Orpheus medium&quot; and &quot;midi-composer tv2o-medium&quot; for MidiCreator and Song Plan, &quot;MuScriptor medium&quot; and &quot;Beat This!&quot; for the Transcribe tab.</source>
        <translation>「用途」列说明模型的用途，标有「推荐」的是起步之选：MidiCreator 和歌曲规划用「Orpheus medium」和「midi-composer tv2o-medium」，转录标签页用「MuScriptor medium」和「Beat This!」。</translation>
    </message>
    <message>
        <source>On the project&apos;s Hugging Face account &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt;, converted for the editor: %2. The midi-composer models come from their authors&apos; own pages.</source>
        <translation>项目的 Hugging Face 账号 &lt;a href=&quot;https://huggingface.co/%1&quot;&gt;huggingface.co/%1&lt;/a&gt; 上提供了为编辑器转换的版本：%2。midi-composer 系列模型来自其作者自己的页面。</translation>
    </message>
    <message>
        <source>For an NVIDIA graphics card: the runtime&apos;s GPU build with its CUDA provider. The card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings &gt; MIDI Models &gt; Device says what is missing.</source>
        <translation>使用 NVIDIA 显卡时：运行时的 GPU 版本及其 CUDA 提供程序。显卡还需要最新的驱动、CUDA Toolkit 12.x 和 cuDNN 9 —「设置 &gt; MIDI 模型 &gt; 设备」会提示缺少什么。</translation>
    </message>
    <message>
        <source>Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)</source>
        <translation>搜索 Hugging Face（例如 midi-model），或输入仓库 ID（用户/名称）</translation>
    </message>
    <message>
        <source>Search</source>
        <translation>搜索</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <source>Asks Hugging Face again about the models it could not reach</source>
        <translation>重新向 Hugging Face 查询此前无法访问的模型</translation>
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
        <translation>许可证</translation>
    </message>
    <message>
        <source>Also as Space</source>
        <translation>也可作为 Space</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <source>What the model is used for - the tab that lists it once it is downloaded. &quot;recommended&quot; marks the one to start with.</source>
        <translation>模型的用途 — 下载后会出现在对应的标签页中。标有「推荐」的是起步之选。</translation>
    </message>
    <message>
        <source>Every model in this list runs on this PC once it is downloaded. Some also run online on a Hugging Face Space - without a download, but the bars of the prompt are sent there and the Space&apos;s GPU quota applies.</source>
        <translation>此列表中的模型下载后都在本机运行。有些也可在 Hugging Face Space 上在线运行 — 无需下载，但提示词的小节会被发送到那里，并占用该 Space 的 GPU 配额。</translation>
    </message>
    <message>
        <source>More information</source>
        <translation>更多信息</translation>
    </message>
    <message>
        <source>All models...</source>
        <translation>所有模型…</translation>
    </message>
    <message>
        <source>Shows the whole model manager - the downloads go on</source>
        <translation>显示完整的模型管理器 — 下载继续进行</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下载</translation>
    </message>
    <message>
        <source>Cancel download</source>
        <translation>取消下载</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Hugging Face page</source>
        <translation>Hugging Face 页面</translation>
    </message>
    <message>
        <source>Add folder...</source>
        <translation>添加文件夹…</translation>
    </message>
    <message>
        <source>A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor (frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! (beat_frontend.onnx, beat_model.onnx, beat_this.json)</source>
        <translation>ONNX 模型导出的文件夹：midi-composer（model_base.onnx、model_token.onnx、config.json — 例如量化后的小型副本）、Orpheus（orpheus.onnx）、MuScriptor（frontend.onnx、decoder.onnx、muscriptor.json）或节拍跟踪器 Beat This!（beat_frontend.onnx、beat_model.onnx、beat_this.json）</translation>
    </message>
    <message>
        <source>Remove from list</source>
        <translation>从列表中移除</translation>
    </message>
    <message>
        <source>Your own folder or a model you added - files on disk stay (a partial download is offered for deletion)</source>
        <translation>你自己的文件夹或添加的模型 — 磁盘上的文件会保留（部分下载的内容可选择删除）</translation>
    </message>
    <message>
        <source>Open folder</source>
        <translation>打开文件夹</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>cancelled</source>
        <translation>已取消</translation>
    </message>
    <message>
        <source>Download running</source>
        <translation>正在下载</translation>
    </message>
    <message>
        <source>Stop the download? What has arrived stays - the next Download continues there.</source>
        <translation>停止下载吗？已下载的部分会保留 — 下次「下载」会从那里继续。</translation>
    </message>
    <message>
        <source>installed</source>
        <translation>已安装</translation>
    </message>
    <message>
        <source>not usable: %1</source>
        <translation>不可用：%1</translation>
    </message>
    <message>
        <source>downloading...</source>
        <translation>正在下载…</translation>
    </message>
    <message>
        <source>being downloaded in another window</source>
        <translation>正在另一个窗口中下载</translation>
    </message>
    <message>
        <source>installed (no longer on Hugging Face)</source>
        <translation>已安装（Hugging Face 上已不存在）</translation>
    </message>
    <message>
        <source>installed (Hugging Face not reachable)</source>
        <translation>已安装（无法连接 Hugging Face）</translation>
    </message>
    <message>
        <source>Hugging Face not reachable (%1) - Refresh asks again</source>
        <translation>无法连接 Hugging Face（%1）—「刷新」会重新查询</translation>
    </message>
    <message>
        <source>checking...</source>
        <translation>正在检查…</translation>
    </message>
    <message>
        <source>gated - needs a Hugging Face account, which downloads here do not use</source>
        <translation>受限 — 需要 Hugging Face 账号，此处的下载不使用账号</translation>
    </message>
    <message>
        <source>no ONNX export</source>
        <translation>无 ONNX 导出</translation>
    </message>
    <message>
        <source>not complete on Hugging Face</source>
        <translation>在 Hugging Face 上不完整</translation>
    </message>
    <message>
        <source>Hugging Face names no size for its files</source>
        <translation>Hugging Face 未给出文件大小</translation>
    </message>
    <message>
        <source>partly downloaded - Download continues</source>
        <translation>已部分下载 —「下载」将继续</translation>
    </message>
    <message>
        <source>found - Download adds it</source>
        <translation>已找到 —「下载」会将其加入</translation>
    </message>
    <message>
        <source>available</source>
        <translation>可用</translation>
    </message>
    <message>
        <source>your folder</source>
        <translation>你的文件夹</translation>
    </message>
    <message>
        <source>%1 - recommended</source>
        <translation>%1 — 推荐</translation>
    </message>
    <message>
        <source>The one to start with for this use.</source>
        <translation>适合该用途的起步之选。</translation>
    </message>
    <message>
        <source>Downloaded from huggingface.co/%1</source>
        <translation>下载自 huggingface.co/%1</translation>
    </message>
    <message>
        <source>none stated</source>
        <translation>未注明</translation>
    </message>
    <message>
        <source>Only on this PC - no Space runs this model.</source>
        <translation>仅在本机运行 — 没有 Space 提供该模型。</translation>
    </message>
    <message>
        <source>%1 Space</source>
        <translation>%1 Space</translation>
    </message>
    <message>
        <source>Also runs online on the %1 Space as &quot;%2&quot; - choose it in the model list without downloading.</source>
        <translation>也可在 %1 Space 上以「%2」在线运行 — 无需下载，直接在选择模型列表中选用。</translation>
    </message>
    <message>
        <source>the transcription model (%1, non-commercial use only)</source>
        <translation>转录模型（%1，仅限非商业用途）</translation>
    </message>
    <message>
        <source>finds tempo, bars and time signature</source>
        <translation>识别速度、小节和拍号</translation>
    </message>
    <message>
        <source>composes and continues</source>
        <translation>作曲与续写</translation>
    </message>
    <message>
        <source>%1 - %2 (%3)</source>
        <translation>%1 — %2（%3）</translation>
    </message>
    <message>
        <source>ONNX Runtime %1 - what the models run on (%2)</source>
        <translation>ONNX Runtime %1 — 模型的运行环境（%2）</translation>
    </message>
    <message>
        <source>ONNX Runtime - what the models run on</source>
        <translation>ONNX Runtime — 模型的运行环境</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>%1 could not be downloaded: %2 &quot;Refresh&quot; asks Hugging Face again.</source>
        <translation>无法下载 %1：%2 「刷新」会重新向 Hugging Face 查询。</translation>
    </message>
    <message>
        <source>Asking Hugging Face about %1...</source>
        <translation>正在向 Hugging Face 查询 %1…</translation>
    </message>
    <message>
        <source>Everything is installed.</source>
        <translation>全部已安装。</translation>
    </message>
    <message>
        <source>not on Hugging Face anymore</source>
        <translation>Hugging Face 上已不存在</translation>
    </message>
    <message>
        <source>no readable answer from Hugging Face</source>
        <translation>Hugging Face 未给出可读的响应</translation>
    </message>
    <message>
        <source>Checking %1...</source>
        <translation>正在检查 %1…</translation>
    </message>
    <message>
        <source>Searching Hugging Face for &quot;%1&quot;...</source>
        <translation>正在 Hugging Face 上搜索「%1」…</translation>
    </message>
    <message>
        <source>Search failed: %1</source>
        <translation>搜索失败：%1</translation>
    </message>
    <message numerus="yes">
        <source>No other models for &quot;%1&quot; that can be downloaded (%n gated one(s) left out - they need a Hugging Face account).</source>
        <translation>
            <numerusform>没有其他可下载的「%1」模型（已略过 %n 个受限模型 — 它们需要 Hugging Face 账号）。</numerusform>
        </translation>
    </message>
    <message>
        <source>No other models for &quot;%1&quot;.</source>
        <translation>没有其他「%1」模型。</translation>
    </message>
    <message numerus="yes">
        <source>Checking %n model(s) for an ONNX export...</source>
        <translation>
            <numerusform>正在检查 %n 个模型是否有 ONNX 导出…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n compatible model(s) found - select one to download.</source>
        <translation>
            <numerusform>找到 %n 个兼容模型 — 选择一个下载。</numerusform>
        </translation>
    </message>
    <message>
        <source>No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 tokenizer).</source>
        <translation>未找到兼容模型（需要 onnx/model_base.onnx、onnx/model_token.onnx 以及 v2 分词器）。</translation>
    </message>
    <message numerus="yes">
        <source>%n gated one(s) left out - they need a Hugging Face account.</source>
        <translation>
            <numerusform>已略过 %n 个受限模型 — 它们需要 Hugging Face 账号。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n could not be checked (%1).</source>
        <translation>
            <numerusform>%n 个无法检查（%1）。</numerusform>
        </translation>
    </message>
    <message>
        <source>%1 could not be checked: %2</source>
        <translation>无法检查 %1：%2</translation>
    </message>
    <message>
        <source>%1 has no ONNX export (onnx/model_base.onnx and onnx/model_token.onnx).</source>
        <translation>%1 没有 ONNX 导出（onnx/model_base.onnx 和 onnx/model_token.onnx）。</translation>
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
        <translation>%1 受限：需要具有访问权限的 Hugging Face 账号，此处的下载不使用账号。</translation>
    </message>
    <message>
        <source>%1 is in the list - select it to download.</source>
        <translation>%1 已在列表中 — 选择它即可下载。</translation>
    </message>
    <message>
        <source>%1 added - Download fetches it.</source>
        <translation>已添加 %1 —「下载」会获取它。</translation>
    </message>
    <message>
        <source>%1 uses tokenizer %2 - only v2 models run natively.</source>
        <translation>%1 使用分词器 %2 — 只有 v2 模型可以在本机运行。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的编辑器无法在本机运行模型。</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.</source>
        <translation>本机模型依赖 ONNX Runtime %1。它尚未安装 — 需要一次性下载 %2。</translation>
    </message>
    <message>
        <source>Models on this PC need ONNX Runtime %1 next to the editor.</source>
        <translation>本机模型需要 ONNX Runtime %1 与编辑器放在一起。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor.</source>
        <translation>运行时：ONNX Runtime %1，使用处理器。</translation>
    </message>
    <message>
        <source>Runtime: ONNX Runtime %1, on the processor and the graphics card.</source>
        <translation>运行时：ONNX Runtime %1，使用处理器和显卡。</translation>
    </message>
    <message>
        <source>Restart the editor to use it.</source>
        <translation>重启编辑器后生效。</translation>
    </message>
    <message>
        <source>The runtime in %1 did not pass its check (%2) - download it again.</source>
        <translation>%1 中的运行时未通过检查（%2）— 请重新下载。</translation>
    </message>
    <message>
        <source>Another editor window is downloading the runtime.</source>
        <translation>另一个编辑器窗口正在下载运行时。</translation>
    </message>
    <message>
        <source>Download runtime again (%1)</source>
        <translation>重新下载运行时（%1）</translation>
    </message>
    <message>
        <source>Download runtime (%1)</source>
        <translation>下载运行时（%1）</translation>
    </message>
    <message>
        <source>Download graphics card support again (%1)</source>
        <translation>重新下载显卡支持（%1）</translation>
    </message>
    <message>
        <source>With graphics card support (%1)</source>
        <translation>包含显卡支持（%1）</translation>
    </message>
    <message>
        <source>Add graphics card support (%1)</source>
        <translation>添加显卡支持（%1）</translation>
    </message>
    <message>
        <source>The runtime is installed already.</source>
        <translation>运行时已安装。</translation>
    </message>
    <message>
        <source>Could not create %1.</source>
        <translation>无法创建 %1。</translation>
    </message>
    <message>
        <source>ONNX Runtime with graphics card support</source>
        <translation>带显卡支持的 ONNX Runtime</translation>
    </message>
    <message>
        <source>ONNX Runtime</source>
        <translation>ONNX Runtime</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <translation>正在下载 %1…</translation>
    </message>
    <message>
        <source>Another MidiEditor AI window (process %1) is downloading into %2. Wait until it is done - the list shows the result when this window opens again.</source>
        <translation>另一个 MidiEditor AI 窗口（进程 %1）正在下载到 %2。请等待完成 — 本窗口重新打开时列表会显示结果。</translation>
    </message>
    <message>
        <source>%1 cannot be locked for the download.</source>
        <translation>无法锁定 %1 以进行下载。</translation>
    </message>
    <message>
        <source>Not enough disk space: %1 needed, %2 free.</source>
        <translation>磁盘空间不足：需要 %1，可用 %2。</translation>
    </message>
    <message>
        <source>Deletes the partly downloaded files of this model</source>
        <translation>删除该模型已下载的部分文件</translation>
    </message>
    <message>
        <source>Your folder: %1</source>
        <translation>你的文件夹：%1</translation>
    </message>
    <message>
        <source>Source: huggingface.co/%1.</source>
        <translation>来源：huggingface.co/%1。</translation>
    </message>
    <message>
        <source>Also on the %1 Space as &quot;%2&quot; (online, no download).</source>
        <translation>也可在 %1 Space 上以「%2」在线使用（无需下载）。</translation>
    </message>
    <message>
        <source>Its authors&apos; conditions of use are shown before the download.</source>
        <translation>下载前会显示作者的使用条件。</translation>
    </message>
    <message>
        <source>Updated %1.</source>
        <translation>已更新 %1。</translation>
    </message>
    <message>
        <source>Folder: %1</source>
        <translation>文件夹：%1</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC, so it downloads none.</source>
        <translation>此版本的编辑器无法在本机运行模型，因此不会下载任何模型。</translation>
    </message>
    <message>
        <source>%1 was not downloaded.</source>
        <translation>%1 未下载。</translation>
    </message>
    <message>
        <source>Runtime</source>
        <translation>运行时</translation>
    </message>
    <message>
        <source>Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the editor&apos;s data folder). Download it now, before %3?</source>
        <translation>本机模型依赖 ONNX Runtime %1，它尚未安装（%2，会一次性下载到编辑器的数据文件夹）。是否现在下载，然后再继续 %3？</translation>
    </message>
    <message>
        <source>%1 was not downloaded: Hugging Face does not offer its files right now.</source>
        <translation>%1 未下载：Hugging Face 目前未提供其文件。</translation>
    </message>
    <message>
        <source>%1 was not downloaded: its folder would lie outside the models folder.</source>
        <translation>%1 未下载：其文件夹会位于模型文件夹之外。</translation>
    </message>
    <message>
        <source>Downloading %1 from huggingface.co/%2...</source>
        <translation>正在从 huggingface.co/%2 下载 %1…</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>转录</translation>
    </message>
    <message>
        <source>Transcribe: tempo, bars</source>
        <translation>转录：速度、小节</translation>
    </message>
    <message>
        <source>MidiCreator, Song Plan</source>
        <translation>MidiCreator、歌曲规划</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>在转录标签页中名为「%1」。</translation>
    </message>
    <message>
        <source>The Transcribe tab uses it to find tempo and bars.</source>
        <translation>转录标签页用它来识别速度和小节。</translation>
    </message>
    <message>
        <source>It is &quot;%1&quot; in the model lists.</source>
        <translation>在模型列表中名为「%1」。</translation>
    </message>
    <message>
        <source>Conditions of use - %1</source>
        <translation>使用条件 — %1</translation>
    </message>
    <message>
        <source>%1 is the work of %2. Its weights are licensed %3 - &lt;b&gt;non-commercial use only&lt;/b&gt; - and its authors add the conditions below. What you download is a copy converted for the editor (&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;); the same license and conditions apply to it. The authors&apos; own page: &lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</source>
        <translation>%1 是 %2 的作品。其权重以 %3 授权 — &lt;b&gt;仅限非商业用途&lt;/b&gt; — 作者还附加了以下条件。你下载的是为编辑器转换过的副本（&lt;a href=&quot;https://huggingface.co/%4&quot;&gt;huggingface.co/%4&lt;/a&gt;），同样适用该许可证和条件。作者原页面：&lt;a href=&quot;%5&quot;&gt;%5&lt;/a&gt;</translation>
    </message>
    <message>
        <source>The license: &lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</source>
        <translation>许可证：&lt;a href=&quot;https://creativecommons.org/licenses/by-nc/4.0/&quot;&gt;creativecommons.org/licenses/by-nc/4.0&lt;/a&gt;</translation>
    </message>
    <message>
        <source>I have read the license and these conditions and accept them.</source>
        <translation>我已阅读许可证和上述条件并接受。</translation>
    </message>
    <message>
        <source>Could not write %1: %2</source>
        <translation>无法写入 %1：%2</translation>
    </message>
    <message>
        <source>Downloading %1: %2 of %3</source>
        <translation>正在下载 %1：%2 / %3</translation>
    </message>
    <message>
        <source>the window was closed</source>
        <translation>窗口已关闭</translation>
    </message>
    <message>
        <source>could not write to the disk</source>
        <translation>无法写入磁盘</translation>
    </message>
    <message>
        <source>the server did not send the file</source>
        <translation>服务器未发送文件</translation>
    </message>
    <message>
        <source>The connection broke off (%1) - trying again in %2 s (%3 of %4)...</source>
        <translation>连接中断（%1）— 将在 %2 秒后重试（%3 / %4）…</translation>
    </message>
    <message>
        <source>%1 was left out: %2</source>
        <translation>已跳过 %1：%2</translation>
    </message>
    <message>
        <source>not the expected file (%1) - it was removed, the checked files stay</source>
        <translation>不是预期的文件（%1）— 已将其移除，校验通过的文件保留</translation>
    </message>
    <message>
        <source>could not rename %1</source>
        <translation>无法重命名 %1</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2. Download continues where it stopped.</source>
        <translation>%1 的下载已停止：%2。下载会从停止处继续。</translation>
    </message>
    <message>
        <source>Download of %1 stopped: %2</source>
        <translation>%1 的下载已停止：%2</translation>
    </message>
    <message>
        <source>%1 is installed.</source>
        <translation>%1 已安装。</translation>
    </message>
    <message>
        <source>Not downloaded (not needed to run): %1.</source>
        <translation>未下载（运行不需要）：%1。</translation>
    </message>
    <message>
        <source>Stopping...</source>
        <translation>正在停止…</translation>
    </message>
    <message>
        <source>A generation or a transcription is running and may be reading the model&apos;s files - try again when it is done.</source>
        <translation>正在进行生成或转录，可能正在读取模型文件 — 请在其完成后再试。</translation>
    </message>
    <message>
        <source>Delete model</source>
        <translation>删除模型</translation>
    </message>
    <message>
        <source>Delete %1 (%2) from this PC? You can download it again later.</source>
        <translation>要从本机删除 %1（%2）吗？之后可以重新下载。</translation>
    </message>
    <message>
        <source>%1 deleted.</source>
        <translation>%1 已删除。</translation>
    </message>
    <message>
        <source>Could not delete everything in %1 - is the model still in use (another editor window)?</source>
        <translation>无法删除 %1 中的全部内容 — 模型是否仍在使用中（另一个编辑器窗口）？</translation>
    </message>
    <message>
        <source>Delete partial download</source>
        <translation>删除部分下载</translation>
    </message>
    <message>
        <source>Delete the partly downloaded files of %1 (%2)? A later Download starts from the beginning.</source>
        <translation>删除 %1（%2）已下载的部分文件吗？之后的下载将从头开始。</translation>
    </message>
    <message>
        <source>%1 is being downloaded by another window - nothing was deleted.</source>
        <translation>另一个窗口正在下载 %1 — 未删除任何内容。</translation>
    </message>
    <message>
        <source>The partial download of %1 was deleted.</source>
        <translation>%1 的部分下载已删除。</translation>
    </message>
    <message>
        <source>Could not delete everything in %1.</source>
        <translation>无法删除 %1 中的全部内容。</translation>
    </message>
    <message>
        <source>Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)</source>
        <translation>ONNX 模型文件夹（midi-composer、Orpheus、MuScriptor、Beat This!）</translation>
    </message>
    <message>
        <source>Not a usable model</source>
        <translation>不是可用的模型</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the Transcribe tab.</source>
        <translation>已添加 — 在转录标签页中名为「%1」。</translation>
    </message>
    <message>
        <source>Added - the Transcribe tab uses it to find tempo and bars.</source>
        <translation>已添加 — 转录标签页用它来识别速度和小节。</translation>
    </message>
    <message>
        <source>Added - it is &quot;%1&quot; in the model lists.</source>
        <translation>已添加 — 在模型列表中名为「%1」。</translation>
    </message>
    <message>
        <source>%1 has a partial download (%2). Delete those files as well?</source>
        <translation>%1 有部分下载（%2）。是否一并删除这些文件？</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Native models on the graphics card (CUDA) instead of the processor.</source>
        <translation>原生模型改在显卡（CUDA）上运行，而不是处理器。</translation>
    </message>
    <message>
        <source>Graphics card</source>
        <translation>显卡</translation>
    </message>
    <message>
        <source>Native models on the graphics card: %1.
Off: on the processor.</source>
        <translation>原生模型在显卡上运行：%1。
关闭：使用处理器。</translation>
    </message>
    <message>
        <source>&lt; %1</source>
        <comment>less than a size</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>NativeRuntime</name>
    <message>
        <source>it is not ONNX Runtime</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>it does not answer</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; &quot;it&quot; is the DLL</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>it is version %1, the editor needs %2</source>
        <extracomment>why an onnxruntime.dll cannot be used - quoted after a colon or in parentheses; %1 its version, %2 the one needed</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no package</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses: there is no list of files to check it against</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is missing</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 has the wrong size</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is not the expected file</source>
        <extracomment>why a downloaded runtime failed its check - quoted in parentheses; %1 is a file name</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close other programs, or choose a smaller model.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Close what else uses the graphics card - a game, a video or stream, another model or another MidiEditor AI window (the %1 tab shows who holds video memory; %2 there releases what a window holds) - or run on the processor (%3 &gt; %4 &gt; %5).</source>
        <extracomment>%1 the resource monitor&apos;s tab, %2 its button that releases the models, %3 &gt; %4 &gt; %5 the settings page and section of the device</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generation failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Re-pitching failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transcription failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tempo detection failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loading the model failed: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generation stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Generation stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Re-pitching stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Re-pitching stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transcription stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Transcription stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tempo detection stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Tempo detection stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loading the model stopped: the graphics card ran out of memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Loading the model stopped: there is not enough free memory. %1 (ONNX Runtime: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - models on this PC are not available.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Another ONNX Runtime is already loaded in the editor (%1): %2. Restart the editor - if this comes back, remove that onnxruntime.dll or the program that puts it into other programs.</source>
        <extracomment>%1 a folder, %2 why that DLL cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: the runtime in %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 a folder, %2 why its files failed the check (&quot;onnxruntime.dll is missing&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 does not load (Windows error %2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 the number of the Windows error</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The runtime for models on this PC could not be loaded: %1 is not usable (%2). &quot;Models...&quot; downloads it again.</source>
        <extracomment>%1 the DLL&apos;s path, %2 why it cannot be used (&quot;it is version 1.17.0, the editor needs 1.24.4&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The runtime for models on this PC is not installed - &quot;Models...&quot; downloads it.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>NewNoteTool</name>
    <message>
        <source>Create note</source>
        <translation>创建音符</translation>
    </message>
    <message>
        <source>Create Program Change Event</source>
        <translation>创建音色切换事件</translation>
    </message>
    <message>
        <source>Create Time Signature Event</source>
        <translation>创建拍号事件</translation>
    </message>
    <message>
        <source>Create Tempo Change Event</source>
        <translation>创建速度变化事件</translation>
    </message>
    <message>
        <source>Create Key Signature Event</source>
        <translation>创建调号事件</translation>
    </message>
    <message>
        <source>Create Control Change Event</source>
        <translation>创建控制器变化事件</translation>
    </message>
    <message>
        <source>Create Key Pressure Event</source>
        <translation>创建键压事件</translation>
    </message>
    <message>
        <source>Create Channel Pressure Event</source>
        <translation>创建通道压力事件</translation>
    </message>
    <message>
        <source>Create Text Event</source>
        <translation>创建文本事件</translation>
    </message>
    <message>
        <source>Create Unknown Event</source>
        <translation>创建未知事件</translation>
    </message>
    <message>
        <source>Create SysEx Event</source>
        <translation>创建 SysEx 事件</translation>
    </message>
    <message>
        <source>Create Pitch Bend Event</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>OrpheusBackend</name>
    <message>
        <source>The Space does not offer the expected handlers (update_state_from_dropdown, generate_music_and_state) - it may have changed.</source>
        <translation>该 Space 未提供预期的处理函数（update_state_from_dropdown、generate_music_and_state）— 它可能已经改变。</translation>
    </message>
    <message>
        <source>generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.</source>
        <translation>generate_music_and_state 接收 %1 个输入，预期为 %2 个 — 该 Space 已改变。</translation>
    </message>
    <message>
        <source>Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.</source>
        <translation>generate_music_and_state 的第 %1 个输入是 %2，预期为 %3 — 该 Space 已改变。</translation>
    </message>
    <message>
        <source>generate_music_and_state returns no MIDI files - the Space has changed.</source>
        <translation>generate_music_and_state 未返回任何 MIDI 文件 — 该 Space 已改变。</translation>
    </message>
    <message>
        <source>The Space lists no models.</source>
        <translation>该 Space 未列出任何模型。</translation>
    </message>
    <message>
        <source>Could not read the Orpheus Space&apos;s configuration: %1</source>
        <translation>无法读取 Orpheus Space 的配置：%1</translation>
    </message>
    <message>
        <source>Re-pitching runs with a native Orpheus model only (MidiCreator &gt; Models...: download one).</source>
        <translation>重新音高仅能使用本机 Orpheus 模型运行（MidiCreator &gt; 模型…：下载一个）。</translation>
    </message>
    <message>
        <source>Reading the Orpheus Space&apos;s configuration...</source>
        <translation>正在读取 Orpheus Space 的配置…</translation>
    </message>
    <message>
        <source>Orpheus composes from instruments: choose at least one pitched instrument (drums alone are not enough).</source>
        <translation>Orpheus 基于乐器作曲：请至少选择一种有音高的乐器（仅鼓是不够的）。</translation>
    </message>
    <message>
        <source>There is no prompt material to continue.</source>
        <translation>没有可续写的提示素材。</translation>
    </message>
    <message>
        <source>Orpheus continues from pitched instruments - the prompt has drums only. Use midi-composer for it, or include an instrument.</source>
        <translation>Orpheus 从有音高的乐器续写 — 提示中只有鼓。请改用 midi-composer，或加入一种乐器。</translation>
    </message>
    <message>
        <source>Unknown Orpheus model &quot;%1&quot;. Models: %2.</source>
        <translation>未知的 Orpheus 模型「%1」。可用的模型：%2。</translation>
    </message>
    <message>
        <source>Uploading the prompt...</source>
        <translation>正在上传提示…</translation>
    </message>
    <message>
        <source>Upload failed: %1</source>
        <translation>上传失败：%1</translation>
    </message>
    <message>
        <source>Choosing the model %1...</source>
        <translation>正在选择模型 %1…</translation>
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
        <translation>Orpheus Space 未返回任何 MIDI 文件。</translation>
    </message>
    <message>
        <source>Queued: position %1 of %2...</source>
        <translation>已排队：第 %1 位，共 %2 位…</translation>
    </message>
    <message>
        <source>Orpheus is composing (10 variants)...</source>
        <translation>Orpheus 正在作曲（10 个变体）…</translation>
    </message>
    <message>
        <source>Download failed: %1</source>
        <translation>下载失败：%1</translation>
    </message>
    <message>
        <source>A variant has no new notes.</source>
        <translation>某个变体没有新音符。</translation>
    </message>
    <message>
        <source>No variant could be placed on the song&apos;s grid: %1</source>
        <translation>没有变体可以放置到歌曲的网格上：%1</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - native models are not available.</source>
        <translation>此版本不含 ONNX Runtime — 本机模型不可用。</translation>
    </message>
    <message>
        <source>The model &quot;%1&quot; is not installed - download it (or add its folder) with &quot;Models...&quot; in the MidiCreator.</source>
        <translation>模型「%1」未安装 — 请用 MidiCreator 中的「模型…」下载它（或添加其文件夹）。</translation>
    </message>
    <message>
        <source>Loading the Orpheus model...</source>
        <translation>正在加载 Orpheus 模型…</translation>
    </message>
    <message>
        <source>Waiting for the previous run to stop...</source>
        <translation>正在等待上一次运行停止…</translation>
    </message>
    <message>
        <source>The native Orpheus model returned no variants.</source>
        <translation>本机 Orpheus 模型未返回任何变体。</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on the graphics card...</source>
        <translation>Orpheus 正在显卡上选择新音高…</translation>
    </message>
    <message>
        <source>Orpheus is choosing new pitches on this PC...</source>
        <translation>Orpheus 正在本机选择新音高…</translation>
    </message>
    <message>
        <source>None of the chosen notes reached the model (muted, or outside the prompt).</source>
        <translation>选中的音符没有一个到达模型（已静音，或不在提示范围内）。</translation>
    </message>
    <message numerus="yes">
        <source>One run writes about %n note(s) at most - %1 were asked for, the rest is left out.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Downloading %n variant(s)...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on the graphics card (%n variant(s))...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Orpheus is composing on this PC (%n variant(s))...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>stopped ... after %2 of up to %3</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>OrpheusConvert</name>
    <message>
        <source>Not a MIDI file.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>SMPTE timing is not supported.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The variant does not repeat the end of the prompt - it cannot be placed.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The variant does not repeat the seed - it cannot be placed.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>OrpheusGenerator</name>
    <message>
        <source>Not enough graphics card memory: the cache of %1 variants takes %2 MB, and the run needs about %3 MB beside it, but only %4 MB are left. A shorter prompt would fit. %5</source>
        <extracomment>%1 the variants, %2-%4 sizes in MB, %5 what to do (a whole sentence)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No Orpheus model in &quot;%1&quot; (it needs orpheus.onnx).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model in &quot;%1&quot; is not an Orpheus export for the editor (GroupQueryAttention with a cache buffer).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - the native generator is not available.</source>
        <translation>此版本不含 ONNX Runtime — 本机生成器不可用。</translation>
    </message>
    <message>
        <source>No model loaded.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The passage is too long for the model (%1 tokens, at most %2).</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>OrtShared</name>
    <message>
        <source>The graphics card could not be used (%1) - running on the processor.</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The graphics card has not enough memory for the model&apos;s cache (%1 MB) - running on the processor.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <source>ONNX Runtime does not start: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The beat tracker could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The model could not be loaded: %1</source>
        <extracomment>%1 is ONNX Runtime&apos;s error message</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not enough graphics card memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB) - a shorter prompt would fit. %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Not enough main memory for the model&apos;s cache (%1 MB). %2</source>
        <extracomment>%1 the cache&apos;s size, %2 what to do (a whole sentence)</extracomment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PasteSpecialDialog</name>
    <message>
        <source>Paste Special</source>
        <translation>选择性粘贴</translation>
    </message>
    <message>
        <source>Where should the pasted events go?</source>
        <translation>粘贴的事件应放到哪里？</translation>
    </message>
    <message>
        <source>Create new tracks for pasted events  (recommended)</source>
        <translation>为粘贴的事件创建新轨道（推荐）</translation>
    </message>
    <message>
        <source>Adds one new track per source track. Channels are preserved. Best for cross-instance pastes — you can audition the pasted material in isolation before merging.</source>
        <translation>每个来源轨道新增一条轨道。通道保持不变。最适合跨实例粘贴 — 你可以先单独试听粘贴的内容，再合并。</translation>
    </message>
    <message>
        <source>Preserve source track + channel mapping (1:1)</source>
        <translation>保留来源轨道与通道映射（1:1）</translation>
    </message>
    <message>
        <source>Reuses an existing target track when its name matches a source track. Otherwise creates a new track with the source&apos;s name. Channels are preserved.</source>
        <translation>当已有目标轨道名称与来源轨道匹配时复用它。否则以来源名称新建轨道。通道保持不变。</translation>
    </message>
    <message>
        <source>Paste to current edit track + channel  (legacy)</source>
        <translation>粘贴到当前编辑轨道与通道（旧方式）</translation>
    </message>
    <message>
        <source>Collapses every regular event onto the current edit target. Meta events keep their dedicated channels (16/17/18).</source>
        <translation>将所有普通事件折叠到当前编辑目标。元事件保留其专属通道（16/17/18）。</translation>
    </message>
    <message>
        <source>Skip notes already present at the target (avoid duplicates)</source>
        <translation>跳过目标处已存在的音符（避免重复）</translation>
    </message>
    <message>
        <source>When checked, note events that would land exactly on an identical existing note (same channel, position and pitch) are not pasted, so a repeated paste doesn&apos;t create invisible stacked duplicates.</source>
        <translation>勾选后，若音符事件会精确落在完全相同的现有音符上（通道、位置和音高均相同），则不粘贴，因此重复粘贴不会产生看不见的堆叠重复。</translation>
    </message>
    <message>
        <source>Don&apos;t ask again — use this for the rest of the session</source>
        <translation>不再询问 — 本次会话剩余时间均使用此设置</translation>
    </message>
    <message>
        <source>Make this the new default (persists across launches)</source>
        <translation>将其设为新的默认值（跨启动保持）</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>轨道 %1</translation>
    </message>
    <message numerus="yes">
        <source>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n source track(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n channel(s)</source>
        <comment>Clipboard: %n event(s), %1 (%2), %3 (%4), %5 of music.</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⚠  %n of these notes are already present here (they were pasted to this spot before). Paste again anyway?</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PerformanceSettingsWidget</name>
    <message>
        <source>System &amp; Performance</source>
        <translation>系统与性能</translation>
    </message>
    <message>
        <source>Updates</source>
        <translation>更新</translation>
    </message>
    <message>
        <source>Check for updates at startup</source>
        <translation>启动时检查更新</translation>
    </message>
    <message>
        <source>Automatically check for new versions when the application starts.</source>
        <translation>应用程序启动时自动检查新版本。</translation>
    </message>
    <message>
        <source>If unchecked, MidiEditor AI will not contact the GitHub release API on startup.</source>
        <translation>取消勾选后，MidiEditor AI 启动时不会访问 GitHub 版本发布 API。</translation>
    </message>
    <message>
        <source>High DPI Scaling</source>
        <translation>高 DPI 缩放</translation>
    </message>
    <message>
        <source>Ignore system UI scaling</source>
        <translation>忽略系统界面缩放</translation>
    </message>
    <message>
        <source>Disable high DPI scaling for UI elements</source>
        <translation>禁用界面元素的高 DPI 缩放</translation>
    </message>
    <message>
        <source>Provides smallest UI but may be hard to read on high DPI displays.
Changes apply on restart.</source>
        <translation>界面最小，但在高 DPI 显示器上可能不易阅读。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Ignore system font scaling</source>
        <translation>忽略系统字体缩放</translation>
    </message>
    <message>
        <source>Keep fonts at their original sizes regardless of system DPI.</source>
        <translation>无论系统 DPI 如何，字体都保持原始大小。</translation>
    </message>
    <message>
        <source>Prevents fonts from scaling with system DPI.
Changes apply on restart.</source>
        <translation>防止字体随系统 DPI 缩放。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Use rounded scaling behavior</source>
        <translation>使用取整缩放</translation>
    </message>
    <message>
        <source>Use integer scaling instead of fractional.</source>
        <translation>使用整数缩放而非分数缩放。</translation>
    </message>
    <message>
        <source>Integer scaling (100%, 200%) may provide sharper text than fractional scaling (125%, 150%) but result in a larger ui.
Changes apply on restart.</source>
        <translation>整数缩放（100%、200%）可能比分数缩放（125%、150%）文字更清晰，但界面会更大。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Unlock widget minimum sizes</source>
        <translation>解除控件最小尺寸限制</translation>
    </message>
    <message>
        <source>When enabled, allows widget tabs to be resized to very small sizes without snapping closed. Useful for compact layouts.</source>
        <translation>启用后，允许将控件标签页缩小到极小尺寸而不会自动吸附关闭。适合紧凑布局。</translation>
    </message>
    <message>
        <source>Allows resizing widgets smaller than their normal minimum size.
Changes apply on restart.</source>
        <translation>允许将控件缩小到低于常规最小尺寸。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Rendering Quality</source>
        <translation>渲染质量</translation>
    </message>
    <message>
        <source>Enable software anti-aliasing</source>
        <translation>启用软件抗锯齿</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing. Smoother edges but reduces performance.</source>
        <translation>基于 CPU 的抗锯齿。边缘更平滑，但会降低性能。</translation>
    </message>
    <message>
        <source>Enable software smooth pixmap transforms</source>
        <translation>启用软件平滑位图变换</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms. Smoother scaling but reduces performance.</source>
        <translation>基于 CPU 的平滑位图变换。缩放更平滑，但会降低性能。</translation>
    </message>
    <message>
        <source>Note: Software rendering tearing is controlled by graphics drivers / compositor settings, not by this application.</source>
        <translation>注意：软件渲染的撕裂由显卡驱动/合成器设置控制，与本应用无关。</translation>
    </message>
    <message>
        <source>Hardware Acceleration</source>
        <translation>硬件加速</translation>
    </message>
    <message>
        <source>Enable GPU acceleration for MIDI events</source>
        <translation>为 MIDI 事件启用 GPU 加速</translation>
    </message>
    <message>
        <source>Use OpenGL for GPU-accelerated MIDI rendering.</source>
        <translation>使用 OpenGL 进行 GPU 加速的 MIDI 渲染。</translation>
    </message>
    <message>
        <source>GPU acceleration uses direct OpenGL widgets for maximum performance.
Changes apply on restart.</source>
        <translation>GPU 加速使用直接 OpenGL 控件以获得最佳性能。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Hardware anti-aliasing (MSAA):</source>
        <translation>硬件抗锯齿（MSAA）：</translation>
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
        <translation>基于 GPU 的抗锯齿。数值越高边缘越平滑，但会降低性能。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Changes apply on restart.</source>
        <translation>更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Enable hardware smooth transforms</source>
        <translation>启用硬件平滑变换</translation>
    </message>
    <message>
        <source>GPU-based texture filtering for smoother scaling but reduces performance.</source>
        <translation>基于 GPU 的纹理过滤，缩放更平滑，但会降低性能。</translation>
    </message>
    <message>
        <source>Enable VSync</source>
        <translation>启用垂直同步</translation>
    </message>
    <message>
        <source>Synchronizes OpenGL rendering with display refresh rate. Prevents tearing but may reduce responsiveness.
Changes apply on restart.</source>
        <translation>将 OpenGL 渲染与显示器刷新率同步。可防止撕裂，但可能降低响应速度。
更改将在重启后生效。</translation>
    </message>
    <message>
        <source>Auto-Save</source>
        <translation>自动保存</translation>
    </message>
    <message>
        <source>Enable auto-save</source>
        <translation>启用自动保存</translation>
    </message>
    <message>
        <source>Automatically save a backup copy after a period of inactivity.</source>
        <translation>在一段时间无操作后自动保存备份副本。</translation>
    </message>
    <message>
        <source>Saves a backup copy (.autosave) alongside your file; documents without a file name are backed up in the editor&apos;s data folder.
Your original file is never overwritten. The backup is deleted on normal save/exit.</source>
        <translation>在文件旁保存一份备份副本（.autosave）；没有文件名的文档会备份到编辑器的数据文件夹中。
原文件绝不会被覆盖。正常保存或退出时会删除该备份。</translation>
    </message>
    <message>
        <source>Save after idle (seconds):</source>
        <translation>空闲后保存（秒）：</translation>
    </message>
    <message>
        <source> sec</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Auto-save triggers after this many seconds of no editing activity - and after twice that time at the latest while the editing never pauses.</source>
        <translation>在无编辑活动达到这么多秒后触发自动保存 — 若编辑始终未停歇，最迟在此时长的两倍后触发。</translation>
    </message>
    <message>
        <source>Playback</source>
        <translation>播放</translation>
    </message>
    <message>
        <source>Lock side panels during playback</source>
        <translation>播放时锁定侧边面板</translation>
    </message>
    <message>
        <source>When enabled, the Tracks, Channels, Event and Protocol panels are disabled while a MIDI file is playing (legacy behaviour). Disable to keep them interactive so you can toggle track/channel visibility live.</source>
        <translation>启用后，MIDI 文件播放时轨道、通道、事件和事件记录面板将被禁用（旧版行为）。禁用则保持可交互，可在播放时实时切换轨道/通道可见性。</translation>
    </message>
    <message>
        <source>Off (default): you can show/hide tracks and channels while the song is playing.
On: panels are read-only during playback (matches MidiEditor 1.4.1 and earlier).</source>
        <translation>关闭（默认）：播放歌曲时可以显示/隐藏轨道和通道。
开启：播放期间面板为只读（与 MidiEditor 1.4.1 及更早版本一致）。</translation>
    </message>
    <message>
        <source>Reset to Default</source>
        <translation>恢复默认</translation>
    </message>
    <message>
        <source>CPU-based anti-aliasing for the note grid. Smoother edges but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>音符网格的 CPU 抗锯齿。边缘更平滑，但会降低性能。无论是否启用 GPU 加速都会生效。</translation>
    </message>
    <message>
        <source>CPU-based smooth pixmap transforms for the note grid. Smoother scaling but reduces performance. Applies with and without GPU acceleration.</source>
        <translation>音符网格的 CPU 平滑位图变换。缩放更平滑，但会降低性能。无论是否启用 GPU 加速都会生效。</translation>
    </message>
    <message>
        <source>Active now: OpenGL (GPU acceleration).</source>
        <translation>当前生效：OpenGL（GPU 加速）。</translation>
    </message>
    <message>
        <source>Software rendering takes effect after a restart.</source>
        <translation>软件渲染将在重启后生效。</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration is ignored at %1% display scaling. Enable &apos;Ignore system UI scaling&apos; above to use it (restart required).</source>
        <translation>当前生效：软件渲染 — 在 %1% 显示缩放下 GPU 加速被忽略。启用上方的“忽略系统界面缩放”即可使用（需重启）。</translation>
    </message>
    <message>
        <source>Active now: software rendering - GPU acceleration takes effect after a restart.</source>
        <translation>当前生效：软件渲染 — GPU 加速将在重启后生效。</translation>
    </message>
    <message>
        <source>Active now: software rendering.</source>
        <translation>当前生效：软件渲染。</translation>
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
        <translation>&lt;i&gt;正在加载更新说明…&lt;/i&gt;</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>&lt;i&gt;No patch notes available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;此版本没有可用的更新说明。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load patch notes. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PrApply</name>
    <message>
        <source>Merge PR: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Merge PR from %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Revert: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Revert from %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PrCreateDialog</name>
    <message>
        <source>Create PR</source>
        <translation>创建 PR</translation>
    </message>
    <message>
        <source>Describe what changed (visible to peers)</source>
        <translation>描述更改内容（协作者可见）</translation>
    </message>
    <message>
        <source>Message:</source>
        <translation>说明：</translation>
    </message>
    <message>
        <source>Copy token</source>
        <translation>复制令牌</translation>
    </message>
    <message>
        <source>Save bundle...</source>
        <translation>保存包…</translation>
    </message>
    <message>
        <source>Post to Discord</source>
        <translation>发布到 Discord</translation>
    </message>
    <message>
        <source>POST a Discord embed with the smart-paste token + bundle attachment.</source>
        <translation>向 Discord POST 一条嵌入消息，包含智能粘贴令牌和包附件。</translation>
    </message>
    <message>
        <source>Configure a webhook URL in Settings → Collaboration first.</source>
        <translation>请先在 设置 → 协作 中配置 webhook 地址。</translation>
    </message>
    <message>
        <source>&lt;i&gt;Nothing to share — no new commits since your last PR. Save some changes first, then come back here.&lt;/i&gt;</source>
        <translation>&lt;i&gt;无可分享的内容 — 自上次 PR 以来没有新提交。请先保存一些更改，再回到这里。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ Last-shared anchor not found in history — showing all commits (sidecar may have been restored or edited).&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color: #e0a020;&apos;&gt;⚠ 在历史记录中未找到上次分享的锚点 — 正在显示所有提交（sidecar 可能已被恢复或编辑）。&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Token size: %1 — fits in a Discord embed code block. Recipient pastes with Ctrl+V.</source>
        <translation>令牌大小：%1 — 可放入 Discord 嵌入消息的代码块。接收方用 Ctrl+V 粘贴。</translation>
    </message>
    <message>
        <source>Token size: %1 — too large for inline chat. Use Save bundle… and share the file, or Post to Discord (the bundle is uploaded as an attachment).</source>
        <translation>令牌大小：%1 — 对聊天内嵌来说过大。请使用“保存包…”，然后分享该文件，或“发布到 Discord”（包会作为附件上传）。</translation>
    </message>
    <message>
        <source>Token size: %1 — very large. Discord attachment limit is 25 MB; sharing should still work, but consider splitting the work into multiple smaller PRs.</source>
        <translation>令牌大小：%1 — 非常大。Discord 附件上限为 25 MB；分享仍应可用，但建议把工作拆分成多个较小的 PR。</translation>
    </message>
    <message>
        <source>✓ Token copied to clipboard (%1). Paste it anywhere — Discord, DM, email, …</source>
        <translation>✓ 令牌已复制到剪贴板（%1）。可粘贴到任何地方 — Discord、私信、邮件……</translation>
    </message>
    <message>
        <source>Save PR bundle</source>
        <translation>保存 PR 包</translation>
    </message>
    <message>
        <source>MidiEditor PR bundle (*.midiedit-pr.json)</source>
        <translation>MidiEditor PR 包 (*.midiedit-pr.json)</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>Could not write the bundle file. Check directory permissions.</source>
        <translation>无法写入包文件。请检查目录权限。</translation>
    </message>
    <message>
        <source>✓ Bundle saved to %1</source>
        <translation>✓ 包已保存到 %1</translation>
    </message>
    <message>
        <source>Posting to Discord webhook… (size: %1)</source>
        <translation>正在发布到 Discord webhook…（大小：%1）</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;From session&lt;/b&gt; &lt;code&gt;%1…&lt;/code&gt; &amp;nbsp; &lt;b&gt;Author:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;%n commit(s) since last share &amp;nbsp;·&amp;nbsp; %3:&lt;/b&gt; +%4 added &amp;nbsp; ⋅%5 removed &amp;nbsp; ~%6 modified</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n hunk(s)</source>
        <comment>%n commit(s) since last share - %3:</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>PrReviewDialog</name>
    <message>
        <source>Review AI changes — %1</source>
        <translation>审阅 AI 更改 — %1</translation>
    </message>
    <message>
        <source>Review PR — %1</source>
        <translation>审阅 PR — %1</translation>
    </message>
    <message>
        <source>m. %1</source>
        <translation>第 %1 小节</translation>
    </message>
    <message>
        <source>m. %1–%2</source>
        <translation>第 %1–%2 小节</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>（未知）</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your file ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;与你的文件一致 ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different session ⚠&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;会话不同 ⚠&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: gray;&apos;&gt;(initial commit)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: gray;&apos;&gt;（初始提交）&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #66cc66;&apos;&gt;matches your current head ✓&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #66cc66;&apos;&gt;与你当前 head 一致 ✓&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;span style=&apos;color: #e0a020;&apos;&gt;different from your current head ⚠ — bundle is from an older or diverged version&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color: #e0a020;&apos;&gt;与你当前 head 不同 ⚠ — 该包来自较旧或已分叉的版本&lt;/span&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;From:&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;Created:&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;Session:&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;Parent:&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;Message:&lt;/b&gt; %8</source>
        <translation>&lt;b&gt;来自：&lt;/b&gt; %1 &amp;nbsp;&amp;nbsp; &lt;b&gt;创建于：&lt;/b&gt; %2&lt;br&gt;&lt;b&gt;会话：&lt;/b&gt; &lt;code&gt;%3…&lt;/code&gt; &amp;nbsp; %4&lt;br&gt;&lt;b&gt;父提交：&lt;/b&gt; &lt;code&gt;%5%6&lt;/code&gt; &amp;nbsp; %7&lt;br&gt;&lt;b&gt;说明：&lt;/b&gt; %8</translation>
    </message>
    <message>
        <source>&lt;i&gt;Some hunks may not apply cleanly because the file has changed since this PR was created. Hunks marked &lt;b&gt;⚠ N/M found&lt;/b&gt; reference events that no longer exist; the rest will still apply.&lt;/i&gt;</source>
        <translation>&lt;i&gt;由于该 PR 创建后文件已发生变化，部分差异块可能无法干净地应用。标记为 &lt;b&gt;⚠ 找到 N/M 个&lt;/b&gt; 的差异块引用了已不存在的事件；其余部分仍会应用。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR was created in a different collaboration session than your current file. Applying it will mix events from another session into this file. Proceed only if you know what you&apos;re doing.&lt;/i&gt;</source>
        <translation>&lt;i&gt;该 PR 创建时所处的协作会话与你当前文件不同。应用它会把另一会话的事件混入此文件。除非你清楚自己在做什么，否则请谨慎操作。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;This PR contains no hunks (initial commit or no event-level changes).&lt;/i&gt;</source>
        <translation>&lt;i&gt;该 PR 不包含任何差异块（初始提交或没有事件级更改）。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <source>Select none</source>
        <translation>全不选</translation>
    </message>
    <message>
        <source>Invert</source>
        <translation>反选</translation>
    </message>
    <message>
        <source>Keep selected (revert rest)</source>
        <translation>保留所选（还原其余）</translation>
    </message>
    <message>
        <source>Apply selected hunks</source>
        <translation>应用所选的差异块</translation>
    </message>
    <message>
        <source>Revert all</source>
        <translation>全部还原</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Nothing selected</source>
        <translation>未选择任何内容</translation>
    </message>
    <message>
        <source>Select at least one hunk to apply, or click Cancel.</source>
        <translation>请至少选择一个要应用的差异块，或点击取消。</translation>
    </message>
    <message>
        <source>Apply failed</source>
        <translation>应用失败</translation>
    </message>
    <message>
        <source>The PR could not be applied. %1</source>
        <translation>无法应用该 PR。%1</translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified</source>
        <translation>已合并：+%1 个新增，⋅%2 个移除，~%3 个修改</translation>
    </message>
    <message>
        <source>PR merged</source>
        <translation>PR 已合并</translation>
    </message>
    <message>
        <source>All changes kept</source>
        <translation>已保留全部更改</translation>
    </message>
    <message>
        <source>Revert failed</source>
        <translation>还原失败</translation>
    </message>
    <message>
        <source>Some hunks could not be reverted. %1</source>
        <translation>部分差异块无法还原。%1</translation>
    </message>
    <message>
        <source>AI changes reviewed</source>
        <translation>AI 更改已审阅</translation>
    </message>
    <message>
        <source>revert all AI changes</source>
        <translation>还原所有 AI 更改</translation>
    </message>
    <message numerus="yes">
        <source>Kept all %n hunk(s). The AI&apos;s changes remain in the file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>rejected %1 of %n hunk(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Kept %1 of %n hunk(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified (%5 skipped)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 Reverted: -%2 added, +%3 removed, ~%4 modified</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Merged: +%1 added, ⋅%2 removed, ~%3 modified (%4 skipped — see details below)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>ch %1  trk %2  %3   +%4  ⋅%5  ~%6</source>
        <comment>a change in a list: channel, track, bars, notes added / removed / changed</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>⚠ %1/%2 found</source>
        <comment>PR review: of the events the change expects, this many are in the file</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>PromptProfilesDialog</name>
    <message>
        <source>Prompt Profiles</source>
        <translation>提示词配置</translation>
    </message>
    <message>
        <source>Bind a system prompt override to one or more models. The
&apos;GPT-5.5 Decisive&apos; built-in adds a short &apos;commit-after-one-
paragraph&apos; rule for the GPT-5.5 family without affecting any
other model. Built-in profiles are read-only — duplicate to
edit. Use &quot;name*&quot; patterns to bind to a model family.</source>
        <translation>将系统提示词覆盖绑定到一个或多个模型。
内置的“GPT-5.5 Decisive”为 GPT-5.5 系列添加了一条简短的
“一段后提交”规则，且不影响任何其他模型。
内置配置为只读 — 请复制后编辑。
使用“名称*”模式可绑定到某个模型系列。</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <translation>复制</translation>
    </message>
    <message>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <source>Name:</source>
        <translation>名称：</translation>
    </message>
    <message>
        <source>Append to default prompt (instead of replacing)</source>
        <translation>追加到默认提示词（而非替换）</translation>
    </message>
    <message>
        <source>Checked: the editor&apos;s default system prompt is sent first, then
this profile&apos;s text is appended. Unchecked: this profile fully
replaces the default — use with care.</source>
        <translation>勾选：先发送编辑器的默认系统提示词，然后
追加此配置的文本。不勾选：此配置将完全
替换默认提示词 — 请谨慎使用。</translation>
    </message>
    <message>
        <source>Hide pitch-bend events from this model (schema-level)</source>
        <translation>对此模型隐藏弯音事件（架构层面）</translation>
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
        <translation>在代理模式下，从绑定此配置的模型的工具架构中
移除 pitch_bend 事件类型，这样那些写入占位弯音
而非其计划音符的模型
就无法再这样做。
在简单模式下无效（那里没有工具架构），
对 MCP 客户端也无效
（它们始终收到完整架构）。
如果你希望此模型写入真实弯音或颤音，请关闭此项。</translation>
    </message>
    <message>
        <source>System prompt body...
Tip: keep it short and rule-based. The AI sees this on every turn.</source>
        <translation>系统提示词正文……
提示：保持简短且基于规则。AI 每一轮都会看到它。</translation>
    </message>
    <message>
        <source>Bind to models:</source>
        <translation>绑定到模型：</translation>
    </message>
    <message>
        <source>Model</source>
        <translation>模型</translation>
    </message>
    <message>
        <source>Provider:Model pattern</source>
        <translation>服务商:模型 模式</translation>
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
        <translation>新建配置</translation>
    </message>
    <message numerus="yes">
        <source>%n char(s) / ~%1</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n token(s)</source>
        <comment>%n char(s) / ~%1</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Built-in profile bindings are read-only. Duplicate the profile to edit them.</source>
        <translation>内置配置绑定为只读。请复制该配置后再编辑。</translation>
    </message>
    <message>
        <source>%1  (custom)</source>
        <translation type="unfinished"></translation>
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
        <translation>自定义</translation>
    </message>
    <message>
        <source>A profile can also be a task: instructions for a job that comes up again and again. Choose the task in the MidiPilot panel, and from then on a short request is enough. The text may tell the AI to ask you something first.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Applies:</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>For the chosen models</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>When I choose it as the task</source>
        <extracomment>prompt profile, &quot;Applies: ...&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>For the chosen models: added on its own whenever one of them is used.
When I choose it as the task: added while it is the chosen task, whatever
the model - for MidiPilot and for connected MCP clients.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Turn on FFXIV mode when this task is chosen</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Leaving the task does not turn FFXIV mode off again.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(task)</source>
        <comment>mark behind a prompt profile&apos;s name</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>RecordDialog</name>
    <message>
        <source>Add to track: </source>
        <translation>添加到轨道： </translation>
    </message>
    <message>
        <source>Same as selected for new events</source>
        <translation>新事件与所选事件相同</translation>
    </message>
    <message>
        <source>Keep channel</source>
        <translation>保留通道</translation>
    </message>
    <message>
        <source>Select events to add:</source>
        <translation>选择要添加的事件：</translation>
    </message>
    <message>
        <source>Note on/off Events</source>
        <translation>音符开/关事件</translation>
    </message>
    <message>
        <source>Control Change Events</source>
        <translation>控制器变化事件</translation>
    </message>
    <message>
        <source>Pitch Bend Events</source>
        <translation>弯音事件</translation>
    </message>
    <message>
        <source>Channel Pressure Events</source>
        <translation>通道压力事件</translation>
    </message>
    <message>
        <source>Key Pressure Events</source>
        <translation>键压事件</translation>
    </message>
    <message>
        <source>Program Change Events</source>
        <translation>音色切换事件</translation>
    </message>
    <message>
        <source>System Exclusive Events</source>
        <translation>系统独占事件</translation>
    </message>
    <message>
        <source>Tempo Change Events</source>
        <translation>速度变化事件</translation>
    </message>
    <message>
        <source>Time Signature Events</source>
        <translation>拍号事件</translation>
    </message>
    <message>
        <source>Key Signature Events</source>
        <translation>调号事件</translation>
    </message>
    <message>
        <source>Text Events</source>
        <translation>文本事件</translation>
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
        <translation>确定</translation>
    </message>
    <message>
        <source>Added recorded events</source>
        <translation>已添加录制的事件</translation>
    </message>
    <message>
        <source>Cancel?</source>
        <translation>取消？</translation>
    </message>
    <message>
        <source>Do you really want to cancel? The recorded events will be lost.</source>
        <translation>确定要取消吗？已录制的事件将丢失。</translation>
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
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Add to channel: </source>
        <translation type="unfinished"></translation>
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
        <translation>本地模型的任务管理器。浅色区域：整台机器 — 深色区域：本地模型（下方的服务器，以及编辑器在加载或运行其模型时所占用）。</translation>
    </message>
    <message>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
    <message>
        <source>Memory</source>
        <translation>内存</translation>
    </message>
    <message>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <source>Dedicated GPU memory</source>
        <translation>专用 GPU 内存</translation>
    </message>
    <message>
        <source>Shared GPU memory</source>
        <translation>共享 GPU 内存</translation>
    </message>
    <message>
        <source>The busiest GPU engine, like the Task Manager counts it. Depending on the driver, CUDA work (the models) shows up as &quot;3D&quot;, &quot;Compute&quot; or &quot;CUDA&quot;.</source>
        <translation>最繁忙的 GPU 引擎，与任务管理器的统计方式一致。取决于驱动，CUDA 工作（模型）可能显示为「3D」「Compute」或「CUDA」。</translation>
    </message>
    <message>
        <source>Video memory on the graphics card (VRAM). Models that do not fit spill into shared GPU memory, which is much slower.</source>
        <translation>显卡上的显存（VRAM）。放不下的模型会溢出到共享 GPU 内存，速度慢得多。</translation>
    </message>
    <message>
        <source>System memory the GPU borrows when its own memory is full.</source>
        <translation>显卡自身显存已满时借用的系统内存。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Model servers&lt;/b&gt;</source>
        <translation>&lt;b&gt;模型服务器&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Free Model Memory</source>
        <translation>释放模型内存</translation>
    </message>
    <message>
        <source>The models that run inside the editor (MidiCreator, Song Plan) keep their memory for the next run. This lets go of it - the graphics card&apos;s too, apart from a small part the driver keeps until the editor is closed. The next run loads the model again. The transcriber gives its memory back after every job by itself.</source>
        <translation>在编辑器内运行的模型（MidiCreator、歌曲规划）会为下次运行保留内存。此操作会释放它 — 显卡上的也会释放，除了一小部分驱动会保留到编辑器关闭。下次运行时会重新加载模型。转录器会在每次任务后自行归还内存。</translation>
    </message>
    <message>
        <source>A generation is running - its model lets go of the memory when it ends.</source>
        <translation>正在生成 — 其模型会在结束后释放内存。</translation>
    </message>
    <message>
        <source>The models let go of their memory. The next run loads them again.</source>
        <translation>模型已释放内存。下次运行时会重新加载。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Video memory by process&lt;/b&gt;</source>
        <translation>&lt;b&gt;按进程的显存&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Resource monitoring is only available on Windows for now.</source>
        <translation>资源监视目前仅在 Windows 上可用。</translation>
    </message>
    <message>
        <source>Starts when this tab is shown.</source>
        <translation>显示此标签页时开始。</translation>
    </message>
    <message>
        <source>Paused while this tab is not shown.</source>
        <translation>未显示此标签页时暂停。</translation>
    </message>
    <message>
        <source>Updated every second while this tab is shown - the graphs show the last two minutes.</source>
        <translation>显示此标签页时每秒更新 — 图表显示最近两分钟。</translation>
    </message>
    <message>
        <source>midi-composer</source>
        <translation>midi-composer</translation>
    </message>
    <message>
        <source>midi-composer server</source>
        <translation>midi-composer 服务器</translation>
    </message>
    <message>
        <source>Orpheus</source>
        <translation>Orpheus</translation>
    </message>
    <message>
        <source>Orpheus server</source>
        <translation>Orpheus 服务器</translation>
    </message>
    <message>
        <source>its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC</source>
        <translation>其 Space 模型使用 Hugging Face Space（%1 = %2）— 它们在那里运行，不在本机</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <source>its Space models use %1 - a server on another machine</source>
        <translation>其 Space 模型使用 %1 — 另一台机器上的服务器</translation>
    </message>
    <message>
        <source>%1 (local, not in use)</source>
        <translation>%1（本地，未使用）</translation>
    </message>
    <message>
        <source>To use it: Settings &gt; MIDI Models &gt; %1 = http://127.0.0.1:%2</source>
        <translation>如需使用：设置 &gt; MIDI 模型 &gt; %1 = http://127.0.0.1:%2</translation>
    </message>
    <message>
        <source>MidiPilot (%1)</source>
        <translation>MidiPilot（%1）</translation>
    </message>
    <message>
        <source>a remote service</source>
        <extracomment>shown after MidiPilot&apos;s name when its AI provider is not on this machine: &quot;MidiPilot (OpenAI) - a remote service&quot;</extracomment>
        <translation>远程服务</translation>
    </message>
    <message>
        <source>Ollama (profile &quot;%1&quot;)</source>
        <translation>Ollama（配置「%1」）</translation>
    </message>
    <message>
        <source>transcribing</source>
        <translation>正在转录</translation>
    </message>
    <message>
        <source>generating with %1</source>
        <translation>正在用 %1 生成</translation>
    </message>
    <message>
        <source>a model stays loaded for the next run (Free Model Memory lets go of it)</source>
        <translation>模型保持加载以供下次运行（「释放模型内存」可释放它）</translation>
    </message>
    <message>
        <source>no model loaded - the models marked (native) and the transcriber run here while they are used</source>
        <translation>未加载模型 — 标有（本机）的模型和转录器在使用时才在此运行</translation>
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
        <translation>显卡：%1，%2 显存</translation>
    </message>
    <message>
        <source>No GPU counters on this system (Windows 10 1709 or later reports them).</source>
        <translation>此系统没有 GPU 计数器（Windows 10 1709 或更高版本会提供）。</translation>
    </message>
    <message>
        <source>%1, PID %2</source>
        <translation>%1，PID %2</translation>
    </message>
    <message>
        <source>process</source>
        <translation>进程</translation>
    </message>
    <message>
        <source>CPU %1 &amp;middot; RAM %2 &amp;middot; VRAM %3 &amp;middot; GPU %4</source>
        <translation>CPU %1 · 内存 %2 · 显存 %3 · GPU %4</translation>
    </message>
    <message>
        <source>Inside the editor</source>
        <translation>编辑器内部</translation>
    </message>
    <message>
        <source>this window</source>
        <translation>此窗口</translation>
    </message>
    <message>
        <source>A local copy runs on %1:%2 but is not in use</source>
        <translation>本地副本运行于 %1:%2，但未使用</translation>
    </message>
    <message>
        <source>on this PC</source>
        <extracomment>after a local server&apos;s address: &quot;127.0.0.1:7860 - on this PC&quot;</extracomment>
        <translation>本机</translation>
    </message>
    <message>
        <source>not running - start the local server</source>
        <translation>未运行 — 请启动本地服务器</translation>
    </message>
    <message>
        <source>no model loaded</source>
        <translation>未加载模型</translation>
    </message>
    <message>
        <source>%1% on the GPU</source>
        <translation>GPU 占用 %1%</translation>
    </message>
    <message>
        <source>No process reports video memory.</source>
        <translation>没有进程报告显存占用。</translation>
    </message>
    <message>
        <source>another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)</source>
        <translation>另一个 MidiEditor AI 窗口（在其监视器标签页中点击「释放模型内存」可释放其模型）</translation>
    </message>
    <message>
        <source>Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every card; the graphs show the card that holds most of the models&apos; memory)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%1, PID %2 + %n child process(es)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ReturningPeerDialog</name>
    <message>
        <source>Returning peer</source>
        <translation>返回的协作者</translation>
    </message>
    <message>
        <source>&lt;i&gt;Latest commit:&lt;/i&gt; %1</source>
        <translation>&lt;i&gt;最新提交：&lt;/i&gt; %1</translation>
    </message>
    <message>
        <source>• &lt;b&gt;Accept all&lt;/b&gt; merges every hunk and broadcasts the result to the peer.&lt;br&gt;• &lt;b&gt;Review…&lt;/b&gt; lets you cherry-pick which hunks to keep (rejected ones are reverted on the peer side).&lt;br&gt;• &lt;b&gt;Reject&lt;/b&gt; disconnects %1 — their changes stay on their machine only.</source>
        <translation>• &lt;b&gt;全部接受&lt;/b&gt; 会合并所有差异块，并将结果广播给该协作者。&lt;br&gt;• &lt;b&gt;审阅…&lt;/b&gt; 可让你挑选要保留的差异块（被拒绝的会在协作者端还原）。&lt;br&gt;• &lt;b&gt;拒绝&lt;/b&gt; 会断开 %1 — 其更改只保留在其机器上。</translation>
    </message>
    <message>
        <source>Reject</source>
        <translation>拒绝</translation>
    </message>
    <message>
        <source>Review…</source>
        <translation>审阅…</translation>
    </message>
    <message>
        <source>Accept all</source>
        <translation>全部接受</translation>
    </message>
    <message>
        <source>Reject merge</source>
        <translation>拒绝合并</translation>
    </message>
    <message>
        <source>Reason (optional, shown to %1):</source>
        <translation>原因（可选，将展示给 %1）：</translation>
    </message>
    <message>
        <source>Host dismissed the merge prompt.</source>
        <translation>主持人关闭了合并提示。</translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1 wants to merge their changes into your session.&lt;/b&gt;&lt;br&gt;While they were away they made changes that you don&apos;t have:&lt;br&gt;&lt;b&gt;%n hunk(s)&lt;/b&gt; across the file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RtcRendezvousClient</name>
    <message>
        <source>Unsupported HTTP method: %1</source>
        <translation>不支持的 HTTP 方法：%1</translation>
    </message>
    <message>
        <source>invalid JSON response from rendezvous</source>
        <translation>rendezvous 返回了无效的 JSON</translation>
    </message>
    <message>
        <source>rendezvous returned no code</source>
        <translation>rendezvous 未返回代码</translation>
    </message>
    <message>
        <source>session record expired on rendezvous</source>
        <translation>rendezvous 上的会话记录已过期</translation>
    </message>
    <message>
        <source>session expired on rendezvous</source>
        <translation>rendezvous 上的会话已过期</translation>
    </message>
    <message>
        <source>code expired or not found</source>
        <translation>代码已过期或未找到</translation>
    </message>
    <message>
        <source>code not found / session expired</source>
        <translation>代码未找到 / 会话已过期</translation>
    </message>
    <message>
        <source>joinerId collision (retry with a fresh ID)</source>
        <translation>joinerId 冲突（请用新 ID 重试）</translation>
    </message>
    <message>
        <source>session is full — host has reached the peer cap</source>
        <translation>会话已满 — 主持人已达到协作者上限</translation>
    </message>
    <message>
        <source>timeout waiting for host answer (code %1)</source>
        <translation>等待主持人应答超时（代码 %1）</translation>
    </message>
    <message>
        <source>Timed out after %1 ms (no response)</source>
        <translation>超过 %1 毫秒无响应</translation>
    </message>
    <message>
        <source>Timed out after %1 ms — %2</source>
        <translation>超过 %1 毫秒 — %2</translation>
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
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SelectionNavigator</name>
    <message>
        <source>Tweak selection</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
</context>
<context>
    <name>SidImporter</name>
    <message>
        <source>SID Import - No Loop Detected</source>
        <translation>SID 导入 — 未检测到循环</translation>
    </message>
    <message>
        <source>No loop was detected in this tune, so it has no natural end (a SID plays forever).

How many seconds should be imported?
Tip: you can read the length from your SID player.</source>
        <translation>未在此曲目中检测到循环，因此它没有自然结尾（SID 会无限播放）。

应导入多少秒？
提示：你可以从 SID 播放器中读取时长。</translation>
    </message>
</context>
<context>
    <name>SizeChangeTool</name>
    <message>
        <source>Change Event Duration</source>
        <translation>更改事件时值</translation>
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
        <translation>为乐段结尾补全的那次生成已取消 — 该乐段保持原样；「继续」会接着处理下一个。</translation>
    </message>
    <message>
        <source>The generation was cancelled - Resume builds the section again.</source>
        <translation>生成已取消 —「继续」会重新构建该乐段。</translation>
    </message>
    <message>
        <source>A song is being built - its next section needs the MIDI model. Wait until it is done, or stop it in the Song Plan tab.</source>
        <translation>正在构建歌曲 — 下一个乐段需要 MIDI 模型。请等待完成，或在歌曲规划标签页中停止。</translation>
    </message>
    <message>
        <source>The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.</source>
        <translation>规划器正忙于处理来自歌曲规划标签页的请求 — 请等待或在彼处取消。</translation>
    </message>
    <message>
        <source>The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.</source>
        <translation>规划器正忙于处理来自 %1 的请求 — 请等待，或在歌曲规划标签页中取消。</translation>
    </message>
    <message>
        <source>Describe the style or the song first.</source>
        <translation>请先描述风格或歌曲。</translation>
    </message>
    <message>
        <source>No language model - choose one in the Song Plan tab or set up MidiPilot&apos;s provider in the Settings.</source>
        <translation>没有语言模型 — 请在歌曲规划标签页中选择一个，或在设置中配置 MidiPilot 的服务商。</translation>
    </message>
    <message>
        <source>Planning the song with %1...</source>
        <translation>正在用 %1 规划歌曲…</translation>
    </message>
    <message>
        <source>Say what should change.</source>
        <translation>请说明需要修改什么。</translation>
    </message>
    <message>
        <source>Changing the plan with %1...</source>
        <translation>正在用 %1 修改规划…</translation>
    </message>
    <message>
        <source>A song is already being built.</source>
        <translation>已有歌曲正在构建中。</translation>
    </message>
    <message>
        <source>The plan is not valid.</source>
        <translation>规划无效。</translation>
    </message>
    <message>
        <source>Main window not available.</source>
        <translation>主窗口不可用。</translation>
    </message>
    <message>
        <source>A generation is running - wait for it first.</source>
        <translation>正在生成 — 请先等待完成。</translation>
    </message>
    <message>
        <source>Song: %1</source>
        <translation>歌曲：%1</translation>
    </message>
    <message>
        <source>you pick the variants, the language model suggests</source>
        <translation>由你挑选变体，语言模型给出建议</translation>
    </message>
    <message>
        <source>you pick the variants</source>
        <translation>由你挑选变体</translation>
    </message>
    <message>
        <source>the language model picks the variants</source>
        <translation>由语言模型挑选变体</translation>
    </message>
    <message>
        <source>the score picks the variants</source>
        <translation>由乐谱挑选变体</translation>
    </message>
    <message>
        <source>the Song Builder</source>
        <translation>歌曲构建器</translation>
    </message>
    <message>
        <source>MIDI model: %1.</source>
        <translation>MIDI 模型：%1。</translation>
    </message>
    <message>
        <source>MIDI model: %1; new material and bars with drums only: %2.</source>
        <translation>MIDI 模型：%1；新素材及仅含鼓的小节：%2。</translation>
    </message>
    <message>
        <source>There is no stopped song to continue.</source>
        <translation>没有可继续的已停止歌曲。</translation>
    </message>
    <message>
        <source>Resumed with another MIDI model: %1.</source>
        <translation>已改用另一个 MIDI 模型继续：%1。</translation>
    </message>
    <message>
        <source>score %1: %2</source>
        <translation>乐谱 %1：%2</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>歌曲的标签页已关闭。</translation>
    </message>
    <message>
        <source>A band track of the song was removed - the build cannot continue.</source>
        <translation>歌曲的某个乐队轨道已被移除 — 无法继续构建。</translation>
    </message>
    <message>
        <source>Song: %1 (repeat of %2)</source>
        <translation>歌曲：%1（重复 %2）</translation>
    </message>
    <message>
        <source>repeat of %1</source>
        <translation>重复 %1</translation>
    </message>
    <message>
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 with %5...</source>
        <translation>乐段 %1/%2：%3 — %4，使用 %5…</translation>
    </message>
    <message>
        <source>new material</source>
        <translation>新素材</translation>
    </message>
    <message>
        <source>continued</source>
        <translation>续写</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - waits until this PC&apos;s processor or graphics card is free (%4)</source>
        <translation>乐段 %1/%2：%3 — 正在等待本机的处理器或显卡空闲（%4）</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the run for its last bars could not start (%4).</source>
        <translation>乐段 %1/%2：%3 — 为其最后几个小节的生成无法启动（%4）。</translation>
    </message>
    <message>
        <source>no variants</source>
        <translation>没有变体</translation>
    </message>
    <message>
        <source>score %1 (the only variant that fills the section): %2</source>
        <translation>乐谱 %1（唯一能填满该乐段的变体）：%2</translation>
    </message>
    <message>
        <source>score %1 (no AI pick - no language model): %2</source>
        <translation>乐谱 %1（无 AI 挑选 — 没有语言模型）：%2</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - the language model picks a variant...</source>
        <translation>乐段 %1/%2：%3 — 语言模型正在挑选变体…</translation>
    </message>
    <message>
        <source>The plan could not be read: %1</source>
        <translation>无法读取规划：%1</translation>
    </message>
    <message>
        <source>The language model&apos;s answer could not be read - no suggestion.</source>
        <translation>无法读取语言模型的回答 — 没有建议。</translation>
    </message>
    <message>
        <source>AI: %1</source>
        <translation>AI：%1</translation>
    </message>
    <message>
        <source>score %1 (AI answer unusable): %2</source>
        <translation>乐谱 %1（AI 回答不可用）：%2</translation>
    </message>
    <message>
        <source>The language model could not suggest a variant: %1</source>
        <translation>语言模型无法给出变体建议：%1</translation>
    </message>
    <message>
        <source>score %1 (AI error: %2)</source>
        <translation>乐谱 %1（AI 错误：%2）</translation>
    </message>
    <message>
        <source>score %1 (v%2 had nothing to place): %3</source>
        <translation>乐谱 %1（v%2 没有可放置的内容）：%3</translation>
    </message>
    <message>
        <source>%1: no variant had notes for the section - Resume generates it again.</source>
        <translation>%1：没有任何变体含有该乐段的音符 —「继续」会重新生成。</translation>
    </message>
    <message>
        <source>Song: %1 (start of %2)</source>
        <translation>歌曲：%1（%2 的开始）</translation>
    </message>
    <message>
        <source>Song: %1 (marker)</source>
        <translation>歌曲：%1（标记）</translation>
    </message>
    <message>
        <source>Song: %1 (v%2)</source>
        <translation>歌曲：%1（v%2）</translation>
    </message>
    <message>
        <source>another generation is running</source>
        <translation>另一次生成正在进行</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - no run for its empty end: %4</source>
        <translation>乐段 %1/%2：%3 — 其空白结尾没有可用生成：%4</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.</source>
        <translation>乐段 %1/%2：%3 — 为其最后几个小节的 %4 失败（%5）；该乐段保持原样。</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4 had nothing for its last bars.</source>
        <translation>乐段 %1/%2：%3 — %4 在其最后几个小节没有内容。</translation>
    </message>
    <message>
        <source>filled %1 with %2</source>
        <translation>用 %2 填补了 %1</translation>
    </message>
    <message>
        <source>Section %1/%2: %3 - %4</source>
        <translation>乐段 %1/%2：%3 — %4</translation>
    </message>
    <message>
        <source>Song: %1 (end, v%2)</source>
        <translation>歌曲：%1（结尾，v%2）</translation>
    </message>
    <message>
        <source>two more runs</source>
        <extracomment>inserted as %3 into &quot;%1 - filled %2 with %3&quot; and as %2 into &quot;%1 - %2 filled %n more bar(s)&quot;</extracomment>
        <translation>再进行两次生成</translation>
    </message>
    <message>
        <source>a variation of %1</source>
        <translation>%1 的变奏</translation>
    </message>
    <message>
        <source>continues the song</source>
        <translation>延续歌曲</translation>
    </message>
    <message>
        <source>Keeps the selected variant for this section - the next section is built on it.</source>
        <translation>为本乐段保留选中的变体 — 下一乐段将基于它构建。</translation>
    </message>
    <message>
        <source>Let the Language Model Pick the Rest</source>
        <translation>让语言模型挑选其余部分</translation>
    </message>
    <message>
        <source>Let the Score Pick the Rest</source>
        <translation>让乐谱挑选其余部分</translation>
    </message>
    <message>
        <source>The language model picks this section and the remaining ones - the build no longer waits.</source>
        <translation>语言模型将挑选本乐段及其余乐段 — 构建不再等待。</translation>
    </message>
    <message>
        <source>The score picks this section and the remaining ones - the build no longer waits.</source>
        <translation>乐谱将挑选本乐段及其余乐段 — 构建不再等待。</translation>
    </message>
    <message>
        <source>No section waits for a pick.</source>
        <translation>没有乐段在等待挑选。</translation>
    </message>
    <message>
        <source>There is no variant %1.</source>
        <translation>没有变体 %1。</translation>
    </message>
    <message>
        <source>v%1 has nothing for the section&apos;s instruments - pick another one.</source>
        <translation>v%1 没有该乐段乐器所需的内容 — 请另选一个。</translation>
    </message>
    <message>
        <source>your pick</source>
        <extracomment>why a variant was kept: the user chose it; inserted as the last argument into &quot;compose (%1) v%2 - %3&quot;, &quot;variation of %1 (%2) v%3 - %4&quot; and &quot;continue (%1) v%2 - %3&quot;</extracomment>
        <translation>你的选择</translation>
    </message>
    <message>
        <source>New variants could not be made (%1); the earlier ones wait for your pick again.</source>
        <translation>无法生成新变体（%1）；之前的变体再次等待你的挑选。</translation>
    </message>
    <message>
        <source>The language model picks the remaining sections.</source>
        <translation>语言模型将挑选其余乐段。</translation>
    </message>
    <message>
        <source>The score picks the remaining sections.</source>
        <translation>乐谱将挑选其余乐段。</translation>
    </message>
    <message numerus="yes">
        <source>the last %n bar(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Building &quot;%1&quot; for %2: %n section(s), %3 (weirdness %4%, accuracy %5%, %6).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Building &quot;%1&quot; for %2: %n section(s), %3</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 (%n bar(s))...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; more runs continue it to the end.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n voice(s)</source>
        <comment>one run of the model writes about %4 of its %n bar(s) for %5</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - one run of the model writes about %4 of its %n bar(s) for %5; the last bars may stay empty (shorter sections or fewer instruments fill them).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - its last %n bar(s) stayed empty; %4 continues it from bar %5 with %6...</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 filled %2 of its %n empty bar(s) at the end</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Section %1/%2: %3 - %n variant(s) wait for your pick (listen to them in the pick window).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Section %1/%2: %3&lt;/b&gt; - %n bar(s) from bar %4, %5. Listen to the variants, then use one.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1. %2 (bars %3-%4, %n note(s)): %5</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&quot;%1&quot; is done: %n section(s), %2, about %3:%4.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>&quot;%1&quot; is done: %n section(s), %2</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>from its bar %1 (count-in skipped), %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>compose (%1) v%2 - %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>variation of %1 (%2) v%3 - %4</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>continue (%1) v%2 - %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - left out (no track of the band for it): %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 (an undo step of its own: the song was edited meanwhile)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - filled %2 with %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%1 - %2 filled %n more bar(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty: one run of the model writes about %3 for this band</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>one run of the model writes about %3 for this band</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - the last %2 of its %n bar(s) are empty</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>your pick - the language model&apos;s too: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>your pick (the language model suggested v%1: %2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>your pick (the score&apos;s: v%1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) were filled to their end by more runs.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) end with empty bars - the list says which.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>repeat of %1 (%2)</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>SongPlan</name>
    <message>
        <source>no notes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no notes for the section&apos;s instruments</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>drums no</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no kick</source>
        <extracomment>one thing the drums of a variant lack; these items form the list in &quot;drums %1&quot;</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no snare</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no hats/cymbals</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>drums yes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>drums %1</source>
        <comment>what the drums of a variant lack: a list</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>channel %1</source>
        <translation>通道 %1</translation>
    </message>
    <message>
        <source>%1 doubles %2 %3%</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead missing</source>
        <extracomment>the requested lead instrument plays nothing; one item of a variant&apos;s score summary (the list that starts with &quot;covers %1/%2 bars, %3/%4 instruments&quot;)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>no lead</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead plays chords, in %1/%2 bars</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead plays chords</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure, in %3/%4 bars)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), loops a %2-note figure)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es), in %2/%3 bars)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead tune %1% (%n pitch(es))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive, loops a %1-note figure</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), repetitive</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es), loops a %1-note figure</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>lead %n pitch(es)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>first section: the lead is missing</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>first section: the lead plays chords</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>first section: the lead has only %n pitch(es)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>covers %1/%2 bars, %3/%4 instruments</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1% in key</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>fits the song %1%</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1% off the grid</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>a list</source>
        <extracomment>a value of the plan that was a list (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>an object</source>
        <extracomment>a value of the plan that was an object (in &quot;... is not a number&quot; corrections)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 is not a number - %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 read as %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 is not true or false - %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 %2 clamped to %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No JSON object found in the plan.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The plan is not valid JSON: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>time signature &quot;%1&quot; not available - 4/4</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>key &quot;%1&quot; not understood - auto</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>band entry %1 is not a GM program 0-127 - dropped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>instrument %1 listed twice - once is kept</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>more than %1 band instruments - the rest dropped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The plan needs a band: &quot;band&quot;: [GM program numbers].</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead %1 is not a GM program 0-127 - no lead</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead %1 was not in the band - added</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>lead %1 is not in the full band - no lead</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>drum kit &quot;%1&quot; not available - Standard</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The plan has no sections.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>more than %1 sections - the rest dropped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: source &quot;%2&quot; unknown - compose</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: instrument %2 is not in the band - dropped</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 repeats &quot;%2&quot;, which is no earlier section - continue</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 varies &quot;%2&quot;, which is no earlier section - continue</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 is the first section - compose (nothing to continue yet)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>the plan has %1 bars - at most %2: the last %n section(s) dropped</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SongPlanWidget</name>
    <message>
        <source>The fields show what %1 asked for. &lt;a href=&quot;restore&quot;&gt;Restore your description&lt;/a&gt;</source>
        <translation>字段显示 %1 所要求的内容。&lt;a href=&quot;restore&quot;&gt;恢复你的描述&lt;/a&gt;</translation>
    </message>
    <message>
        <source>A song is being built from the plan on screen - the new plan waits in &lt;b&gt;Recent plans&lt;/b&gt;; load it from there after the build.</source>
        <translation>正在根据屏幕上的规划构建歌曲 — 新规划在&lt;b&gt;最近的规划&lt;/b&gt;中等待；构建完成后可从那里加载。</translation>
    </message>
    <message>
        <source>Plan ready. Check it, change it in the chat line or the JSON, then build.</source>
        <translation>规划已就绪。请检查，可在对话栏或 JSON 中修改，然后构建。</translation>
    </message>
    <message>
        <source>Planner failed: %1</source>
        <translation>规划器失败：%1</translation>
    </message>
    <message>
        <source>Planner: the plan request was cancelled.</source>
        <translation>规划器：规划请求已取消。</translation>
    </message>
    <message>
        <source>The plan request was cancelled - the plan on screen is unchanged.</source>
        <translation>规划请求已取消 — 屏幕上的规划未变。</translation>
    </message>
    <message>
        <source>the Song Plan tab</source>
        <translation>歌曲规划标签页</translation>
    </message>
    <message>
        <source>Stopped: %1</source>
        <translation>已停止：%1</translation>
    </message>
    <message>
        <source>Build stopped: %1</source>
        <translation>构建已停止：%1</translation>
    </message>
    <message>
        <source>
For your own GPU quota add a Hugging Face profile in Settings &gt; MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings &gt; MIDI Models, then Resume - or choose a model on this PC as MIDI model and Resume.</source>
        <translation>
如需使用你自己的 GPU 配额，请在「设置 &gt; MidiPilot AI」中添加 Hugging Face 配置（基础 URL https://router.huggingface.co/v1），并在「设置 &gt; MIDI 模型」中选择它，然后点击「继续」— 或者选择一个本机模型作为 MIDI 模型并点击「继续」。</translation>
    </message>
    <message>
        <source>
The GPU quota of your Hugging Face account is used up for now. Resume goes on once it is back, or at once with a model on this PC chosen as MIDI model - while the song&apos;s tab stays open (a build cannot be resumed after the editor restarts).</source>
        <translation>
你的 Hugging Face 账户的 GPU 配额目前已用完。配额恢复后「继续」会接着进行，或者当下选择本机模型作为 MIDI 模型即可立即继续 — 期间请保持歌曲标签页打开（编辑器重启后无法继续构建）。</translation>
    </message>
    <message>
        <source>Stopped by you.</source>
        <translation>已由你停止。</translation>
    </message>
    <message>
        <source>Stopped. Resume goes on from there: a section that was being generated is generated again, a waiting pick offers the same variants again.</source>
        <translation>已停止。继续会从那里接着进行：正在生成的乐段会重新生成，等待选择的变体会再次提供相同的选项。</translation>
    </message>
    <message>
        <source>Describe a song: a language model plans it, the MIDI model composes it section by section.</source>
        <translation>描述一首歌：语言模型负责规划，MIDI 模型逐乐段作曲。</translation>
    </message>
    <message>
        <source>Song</source>
        <translation>歌曲</translation>
    </message>
    <message>
        <source>The language model that plans the song, changes the plan and picks the variants - independent of MidiPilot&apos;s. The list shows the provider profiles of Settings &gt; MidiPilot AI with their model and favourites; the keys stay there.</source>
        <translation>负责规划歌曲、修改规划和挑选变体的语言模型 — 独立于 MidiPilot 的连接。列表显示「设置 &gt; MidiPilot AI」中的服务商配置及其模型和收藏；密钥仍保存在那里。</translation>
    </message>
    <message>
        <source>Language model:</source>
        <translation>语言模型：</translation>
    </message>
    <message>
        <source>pirate metal, accordion and fiddle, fast shanty feel</source>
        <translation>海盗金属，手风琴与小提琴，快速船歌感</translation>
    </message>
    <message>
        <source>Style:</source>
        <translation>风格：</translation>
    </message>
    <message>
        <source>An upbeat anthem about a storm at sea: a lonely accordion intro, a big singalong chorus, a heavy breakdown before the last chorus.</source>
        <translation>一首关于海上风暴的昂扬颂歌：孤独的手风琴前奏、气势磅礴的合唱、最后一段副歌前的沉重间奏。</translation>
    </message>
    <message>
        <source>Song:</source>
        <translation>歌曲：</translation>
    </message>
    <message>
        <source>no synths, no slow ballad parts</source>
        <translation>不要合成器，不要缓慢的抒情段落</translation>
    </message>
    <message>
        <source>The planner leaves these out, and the variant picker avoids them. The MIDI model itself reads no text.</source>
        <translation>规划器会排除这些内容，变体选择也会避开它们。MIDI 模型本身不读取任何文本。</translation>
    </message>
    <message>
        <source>Exclude:</source>
        <translation>排除：</translation>
    </message>
    <message>
        <source>Length</source>
        <translation>时长</translation>
    </message>
    <message>
        <source> min</source>
        <translation> 分钟</translation>
    </message>
    <message>
        <source>About how long the song should be.</source>
        <translation>歌曲大致应有的时长。</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>Weirdness</source>
        <translation>冒险度</translation>
    </message>
    <message>
        <source>How adventurous the generator is: its temperature, top-p and top-k per section (and how unusual the planner may get).</source>
        <translation>生成器的冒险程度：各乐段的温度、top-p 和 top-k（以及规划器可以多不寻常）。</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>准确度</translation>
    </message>
    <message>
        <source>How strictly each section must have the wanted instruments, stay in key and fit the style when one of its variants is picked.</source>
        <translation>挑选变体时，每个乐段必须在多大程度上具备所需乐器、保持调性并符合风格。</translation>
    </message>
    <message>
        <source>Create plan</source>
        <translation>创建规划</translation>
    </message>
    <message>
        <source>Planner</source>
        <translation>规划器</translation>
    </message>
    <message>
        <source>What the language model is asked and what it answers: your request, its thinking (when the provider sends a summary) and every section as soon as it is written</source>
        <translation>向语言模型提出的请求及其回答：你的请求、它的思考（当服务商发送摘要时），以及每个乐段一经写出就显示。</translation>
    </message>
    <message>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <source>Empties the planner&apos;s conversation (the plan stays) - not while the planner writes</source>
        <translation>清空规划器的对话（规划保持不变）— 规划器写作时不可用</translation>
    </message>
    <message>
        <source>Plan</source>
        <translation>规划</translation>
    </message>
    <message>
        <source>#</source>
        <translation>#</translation>
    </message>
    <message>
        <source>Section</source>
        <translation>乐段</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>小节</translation>
    </message>
    <message>
        <source>Result</source>
        <extracomment>column header: what a built section came out as (its bars and notes)</extracomment>
        <translation>结果</translation>
    </message>
    <message>
        <source>How</source>
        <extracomment>column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)</extracomment>
        <translation>方式</translation>
    </message>
    <message>
        <source>Change the plan, e.g. &quot;longer chorus, add a breakdown after chorus 2&quot;</source>
        <translation>修改规划，例如“加长副歌，在第 2 段副歌后加一段间奏”</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>发送</translation>
    </message>
    <message>
        <source>Plan as JSON (editable)</source>
        <translation>以 JSON 查看规划（可编辑）</translation>
    </message>
    <message>
        <source>The last plans - created, changed, built here or by MidiPilot or an MCP client. Picking one loads it; the plan on screen is kept in the list, also an edit that is not finished.</source>
        <translation>最近的规划 — 在此处、MidiPilot 或 MCP 客户端中创建、修改、构建的。选择一个即可加载；屏幕上的规划也会保留在列表中，包括尚未完成的编辑。</translation>
    </message>
    <message>
        <source>Loaded the plan &quot;%1&quot; from the recent plans.</source>
        <translation>已从最近的规划中加载「%1」。</translation>
    </message>
    <message>
        <source>Loaded an unfinished edit from the recent plans.</source>
        <translation>已从最近的规划中加载未完成的编辑。</translation>
    </message>
    <message>
        <source>Build</source>
        <translation>构建</translation>
    </message>
    <message>
        <source>Variant pick:</source>
        <translation>变体选择：</translation>
    </message>
    <message>
        <source>The score picks</source>
        <translation>由乐谱挑选</translation>
    </message>
    <message>
        <source>The language model picks</source>
        <translation>由语言模型挑选</translation>
    </message>
    <message>
        <source>You pick - listen first</source>
        <translation>由你挑选 — 先试听</translation>
    </message>
    <message>
        <source>You pick - the language model suggests</source>
        <translation>由你挑选 — 语言模型给出建议</translation>
    </message>
    <message>
        <source>Who picks each section&apos;s variant from the ones the MIDI model wrote:
- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - fast, no language-model calls;
- the language model: from the variants&apos; summaries and the section&apos;s intent;
- you: the build waits after every section and a window lists the variants - each one goes into the song for listening, on its own or with the song before it. The next section is built on the one you use. With &quot;the language model suggests&quot; its pick is marked.</source>
        <translation>谁从 MIDI 模型写出的变体中为每个乐段挑选：
- 乐谱：启发式规则（覆盖的小节、乐器、鼓、旋律主奏、调性）— 快速，不调用语言模型；
- 语言模型：依据变体摘要和乐段意图；
- 你：每个乐段之后构建会等待，窗口会列出变体 — 每个都能放入歌曲试听，单独或连同前面的歌曲。下一乐段会基于你采用的那个构建。选择「语言模型给出建议」时，它的选择会被标记。</translation>
    </message>
    <message>
        <source>Pick Variant...</source>
        <translation>选择变体…</translation>
    </message>
    <message>
        <source>Opens the pick window again - a section waits for your pick.</source>
        <translation>再次打开选择窗口 — 有乐段在等待你的选择。</translation>
    </message>
    <message>
        <source>MIDI model:</source>
        <translation>MIDI 模型：</translation>
    </message>
    <message>
        <source>The model that writes the notes. With Orpheus (asigalov61) every continue and variation comes from Orpheus (10 variants, the strongest continuation) while new material (compose) comes from midi-composer (skytnt), which takes tempo, meter, key and instruments natively. &quot;As in the plan&quot; uses the plan&apos;s &quot;model&quot; field. Models marked &quot;(native)&quot; run inside the editor - choose them with &quot;Models...&quot;. An Orpheus model on this PC composes with a midi-composer model on this PC: install one too. The build&apos;s first line names the models and where they run.</source>
        <translation>写出音符的模型。使用 Orpheus（asigalov61）时，每次续写和变奏都来自 Orpheus（10 个变体，续写效果最强），而新素材（作曲）来自 midi-composer（skytnt），它原生支持速度、拍号、调性和乐器。「与规划一致」使用规划中的「model」字段。标有「（本机）」的模型在编辑器内运行 — 用「模型…」选择它们。本机 Orpheus 模型需要配合本机 midi-composer 模型作曲：请也安装一个。构建的第一行会说明所用模型及其运行位置。</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download, search Hugging Face, add your own folder</source>
        <translation>在编辑器内运行的模型：下载、搜索 Hugging Face、添加自己的文件夹</translation>
    </message>
    <message>
        <source>Build song</source>
        <translation>构建歌曲</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Ends the build at once: the section being generated is dropped (a run on a Space still counts against its GPU quota). A section whose end is being filled keeps what it has. With no build running it ends a plan request that is being written.</source>
        <translation>立即结束构建：正在生成的乐段会被丢弃（在 Space 上的运行仍会计入其 GPU 配额）。正在填充结尾的乐段会保留已有内容。没有构建进行时，会结束正在写作的规划请求。</translation>
    </message>
    <message>
        <source>Resume</source>
        <translation>继续</translation>
    </message>
    <message>
        <source>Goes on where the build stopped, with the build&apos;s own plan and the MIDI model, variant pick, weirdness and accuracy shown now: the section that was being generated is generated again; a waiting pick offers the same variants again. Works while the song&apos;s tab stays open - a build cannot be resumed after the editor restarts.</source>
        <translation>从构建停止处接着进行，使用构建自己的规划，以及当前显示的 MIDI 模型、变体选择、冒险度和准确度：正在生成的乐段会重新生成；等待选择的变体会再次提供相同选项。仅在歌曲标签页保持打开时有效 — 编辑器重启后无法继续构建。</translation>
    </message>
    <message>
        <source>Unfinished edit (not a valid plan): %1</source>
        <translation>未完成的编辑（不是有效的规划）：%1</translation>
    </message>
    <message>
        <source>Recent plans (%1)</source>
        <translation>最近的规划（%1）</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>As in the plan (midi-composer by default)</source>
        <translation>与规划一致（默认 midi-composer）</translation>
    </message>
    <message>
        <source>MidiPilot&apos;s connection (%1)</source>
        <translation>MidiPilot 的连接（%1）</translation>
    </message>
    <message>
        <source>Your description is back in the fields.</source>
        <translation>你的描述已恢复回字段中。</translation>
    </message>
    <message>
        <source>Restored your description.</source>
        <translation>已恢复你的描述。</translation>
    </message>
    <message>
        <source>Planner (%1): planning &quot;%2&quot;...</source>
        <translation>规划器（%1）：正在规划「%2」…</translation>
    </message>
    <message>
        <source>You: %1</source>
        <translation>你：%1</translation>
    </message>
    <message>
        <source>&lt;b&gt;Not sent:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;未发送：&lt;/b&gt;%1</translation>
    </message>
    <message>
        <source>Planner: %1</source>
        <translation>规划器：%1</translation>
    </message>
    <message>
        <source>No plan yet - describe the song and click Create plan (or write the JSON).</source>
        <translation>尚无规划 — 请描述歌曲并点击「创建规划」（或直接编写 JSON）。</translation>
    </message>
    <message>
        <source>&lt;b&gt;The plan has an error:&lt;/b&gt; %1</source>
        <translation>&lt;b&gt;规划有错误：&lt;/b&gt;%1</translation>
    </message>
    <message>
        <source>Corrected: %1</source>
        <translation>已更正：%1</translation>
    </message>
    <message>
        <source>repeat %1</source>
        <translation>重复 %1</translation>
    </message>
    <message>
        <source>continue</source>
        <translation>续写</translation>
    </message>
    <message>
        <source>Create plan sends your description to the language model - its answer shows here while it is written.</source>
        <translation>创建规划会把你的描述发送给语言模型 — 它的回答会在写作过程中显示在这里。</translation>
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
        <translation>没有任何改动。</translation>
    </message>
    <message numerus="yes">
        <source>%n section(s) changed or new.</source>
        <translation>
            <numerusform>有 %n 个乐段被修改或新增。</numerusform>
        </translation>
    </message>
    <message>
        <source>Removed: %1.</source>
        <translation>已移除：%1。</translation>
    </message>
    <message>
        <source>Writing the plan... %1 s</source>
        <translation>正在编写规划… %1 秒</translation>
    </message>
    <message>
        <source>Thinking... %1 s</source>
        <translation>思考中… %1 秒</translation>
    </message>
    <message>
        <source>Waiting for the language model... %1 s (it may think a while before it writes)</source>
        <translation>正在等待语言模型… %1 秒（它可能先思考一会儿再写作）</translation>
    </message>
    <message>
        <source>The plan is not valid: %1</source>
        <translation>规划无效：%1</translation>
    </message>
    <message>
        <source>Pick a Variant - Song Plan</source>
        <translation>选择变体 — 歌曲规划</translation>
    </message>
    <message>
        <source>Resume continues the plan the build started with - the plan that was on screen is kept in Recent plans.</source>
        <translation>「继续」会沿用构建开始时的那份规划 — 之前屏幕上的规划已保留在「最近的规划」中。</translation>
    </message>
    <message>
        <source>Resumed.</source>
        <translation>已继续。</translation>
    </message>
    <message>
        <source>Cancel plan</source>
        <translation>取消规划</translation>
    </message>
    <message>
        <source>Ends the plan request that is being written - the plan on screen stays.</source>
        <translation>结束正在写作的规划请求 — 屏幕上的规划保留。</translation>
    </message>
    <message>
        <source>Sends the description to the language model.</source>
        <translation>把描述发送给语言模型。</translation>
    </message>
    <message>
        <source>Models on this PC run on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>本机模型运行在 %1 上。&lt;a href=&quot;settings&quot;&gt;设置…&lt;/a&gt;</translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Planner: plan ready - %n section(s), %1</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Planner: plan ready - %n section(s), %1.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>MIDI model: %n variant(s) in %1 s (seed %2).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - %n section(s), %2</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>%1 - %n section(s), %2</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>bars %1-%2, %n note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n generator run(s) (one per compose, continue and vary section) - repeats are copied.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s))</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Writing the plan...&lt;/b&gt; %1 - %2 BPM, %3, key %4, %n section(s) so far&lt;br&gt;Band: %5</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4, %n bar(s), about %5:%6&lt;br&gt;Band: %7</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s)</source>
        <comment>Plan ready - %n section(s), %1</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the changed plan - %n section(s) so far... %1 s</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Writing the plan - %n section(s) so far... %1 s</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1 + drums (%2) - lead: %3</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 + drums (%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 - lead: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1 Play it - every section is one undo step.</source>
        <comment>%1: what was built</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>repeat %1 (%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>continue: %1 + drums</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>continue: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2 + drums</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>vary %1 (first %n bar(s)): %2</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>compose: %1 + drums</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>compose: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; - %2 BPM, %3, key %4&lt;br&gt;Band: %5</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%1. &lt;b&gt;%2&lt;/b&gt; - %n bar(s), %3</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>changed: %1</source>
        <comment>a section of the plan</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>new: %1</source>
        <comment>a section of the plan</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt; (%1 s)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;b&gt;Cancelled&lt;/b&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1 (%2 s)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;b&gt;Failed:&lt;/b&gt; %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3 (%4 s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Plan ready&lt;/b&gt; - %n section(s), %1, about %2:%3.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SplitChannelsDialog</name>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>将通道拆分为轨道</translation>
    </message>
    <message>
        <source>This will create a separate track for each MIDI channel.
Track names are derived from GM Program Change events.</source>
        <translation>将为每个 MIDI 通道创建一条独立轨道。
轨道名称来自 GM 音色切换事件。</translation>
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
        <translation>轨道名称</translation>
    </message>
    <message>
        <source>Notes</source>
        <extracomment>column header: the number of notes in the channel</extracomment>
        <translation>音符数</translation>
    </message>
    <message>
        <source>Drums</source>
        <translation>鼓</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>选项</translation>
    </message>
    <message>
        <source>Keep Channel 9 (Drums) on original track</source>
        <translation>在原始轨道上保留通道 9（鼓）</translation>
    </message>
    <message>
        <source>When checked, drum events stay on the source track instead of getting their own track</source>
        <translation>勾选后，鼓事件保留在来源轨道上，而不是单独成轨</translation>
    </message>
    <message>
        <source>Remove empty source track after split</source>
        <translation>拆分后移除空的来源轨道</translation>
    </message>
    <message>
        <source>Deletes the original track if no events remain on it</source>
        <translation>若原始轨道不再有任何事件则将其删除</translation>
    </message>
    <message>
        <source>New track position</source>
        <translation>新轨道位置</translation>
    </message>
    <message>
        <source>Insert after source track</source>
        <translation>插入到来源轨道之后</translation>
    </message>
    <message>
        <source>Insert at end of track list</source>
        <translation>插入到轨道列表末尾</translation>
    </message>
    <message>
        <source>None (single drum track)</source>
        <translation>无（单一鼓轨道）</translation>
    </message>
    <message>
        <source>Drum Kit Preset</source>
        <translation>鼓组预设</translation>
    </message>
    <message>
        <source>Split Channel 9 (Drums) into separate tracks by instrument group:</source>
        <translation>按乐器分组将通道 9（鼓）拆分为多条轨道：</translation>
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
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>StrummerDialog</name>
    <message>
        <source>Strummer</source>
        <translation>扫弦</translation>
    </message>
    <message>
        <source>Start (Timing)</source>
        <translation>起始（时序）</translation>
    </message>
    <message>
        <source>Strength (ms):</source>
        <translation>强度（毫秒）：</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the start of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>应用于音符起始的毫秒偏移。
正值从低音向高音扫弦。
负值从高音向低音扫弦。</translation>
    </message>
    <message>
        <source>Tension (-1.0 to 1.0):</source>
        <translation>张力（-1.0 到 1.0）：</translation>
    </message>
    <message>
        <source>Controls the acceleration of the strum.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>控制扫弦的加速度。
0 为线性。
正值加速（先慢后快）。
负值减速（先快后慢）。</translation>
    </message>
    <message>
        <source>End (Timing)</source>
        <translation>结束（时序）</translation>
    </message>
    <message>
        <source>Offset in milliseconds applied to the end of the notes.
Positive values strum from low to high pitch.
Negative values strum from high to low pitch.</source>
        <translation>应用于音符结束的毫秒偏移。
正值从低音向高音扫弦。
负值从高音向低音扫弦。</translation>
    </message>
    <message>
        <source>Controls the acceleration of the end offset.
0 is linear.
Positive values accelerate (starts slow, ends fast).
Negative values decelerate (starts fast, ends slow).</source>
        <translation>控制结束偏移的加速度。
0 为线性。
正值加速（先慢后快）。
负值减速（先快后慢）。</translation>
    </message>
    <message>
        <source>Velocity</source>
        <translation>力度</translation>
    </message>
    <message>
        <source>Strength:</source>
        <translation>强度：</translation>
    </message>
    <message>
        <source>Velocity change applied across the strum.
Positive: increases velocity (crescendo).
Negative: decreases velocity (diminuendo).</source>
        <translation>在扫弦过程中应用的力度变化。
正值：增强力度（渐强）。
负值：减弱力度（渐弱）。</translation>
    </message>
    <message>
        <source>Tension:</source>
        <translation>张力：</translation>
    </message>
    <message>
        <source>Controls the curve of velocity change.</source>
        <translation>控制力度变化的曲线。</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>选项</translation>
    </message>
    <message>
        <source>Preserve end</source>
        <translation>保持结束</translation>
    </message>
    <message>
        <source>If checked, note endings are fixed, so changing start time changes note duration.
If unchecked, note duration is preserved (end moves with start).</source>
        <translation>勾选后，音符结束时间固定，因此更改起始时间会改变时值。
不勾选时，时值保持不变（结束时间随起始时间移动）。</translation>
    </message>
    <message>
        <source>Alternate direction</source>
        <translation>交替方向</translation>
    </message>
    <message>
        <source>If checked, strum direction alternates (Up, Down, Up...) for consecutive chords.</source>
        <translation>勾选后，连续和弦的扫弦方向交替（上、下、上…）。</translation>
    </message>
    <message>
        <source>Relative strength (per note)</source>
        <translation>相对强度（按音符）</translation>
    </message>
    <message>
        <source>If checked, the strength value is applied per note step (e.g. 0, 1s, 2s...).
If unchecked, strength is the total range (e.g. 0, 0.33s, 0.66s, 1s).</source>
        <translation>勾选后，强度按每个音符步进应用（如 0、1s、2s…）。
不勾选时，强度是总范围（如 0、0.33s、0.66s、1s）。</translation>
    </message>
    <message>
        <source>Strum across tracks</source>
        <translation>跨轨道扫弦</translation>
    </message>
    <message>
        <source>If checked, selected notes from different tracks are treated as a single chord.
Notes keep their original track assignment.</source>
        <translation>勾选后，来自不同轨道的所选音符会被视为一个和弦。
音符仍保留其原有的轨道归属。</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>OK</source>
        <translation>确定</translation>
    </message>
</context>
<context>
    <name>StrummerTool</name>
    <message>
        <source>Strum notes</source>
        <translation>扫弦音符</translation>
    </message>
</context>
<context>
    <name>SystemPromptDialog</name>
    <message>
        <source>Load Default</source>
        <translation>载入默认</translation>
    </message>
    <message>
        <source>Restore the hardcoded default for the current tab</source>
        <translation>恢复当前标签页的内置默认内容</translation>
    </message>
    <message>
        <source>Export to JSON</source>
        <translation>导出为 JSON</translation>
    </message>
    <message>
        <source>Save all prompts to a JSON file</source>
        <translation>将所有提示词保存到 JSON 文件</translation>
    </message>
    <message>
        <source>Import from JSON</source>
        <translation>从 JSON 导入</translation>
    </message>
    <message>
        <source>Load prompts from a JSON file</source>
        <translation>从 JSON 文件载入提示词</translation>
    </message>
    <message>
        <source>Reset All to Defaults</source>
        <translation>全部恢复默认</translation>
    </message>
    <message>
        <source>Restore all prompts to hardcoded defaults and delete the JSON file</source>
        <translation>将所有提示词恢复为内置默认并删除 JSON 文件</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <source>Reset to Defaults</source>
        <translation>恢复默认</translation>
    </message>
    <message>
        <source>Export Failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <source>Import Failed</source>
        <translation>导入失败</translation>
    </message>
    <message>
        <source>Validation Error</source>
        <translation>校验错误</translation>
    </message>
    <message>
        <source>Save Failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>System Prompt Editor</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Simple</source>
        <translation>简单</translation>
    </message>
    <message>
        <source>Agent</source>
        <translation>代理</translation>
    </message>
    <message>
        <source>FFXIV Compact</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Custom prompts active from: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Using hardcoded default prompts. Edit and save to create a custom system_prompts.json.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>This will restore all prompts to hardcoded defaults and delete the custom JSON file.

Continue?</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Reset to defaults. Custom prompts file removed.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Export System Prompts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>JSON Files (*.json)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write to:
%1</source>
        <translation>无法写入：
%1</translation>
    </message>
    <message>
        <source>Exported to: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Import System Prompts</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Imported from: %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not load the JSON file. Make sure it has:
- Valid JSON syntax
- &quot;version&quot;: 1
- &quot;prompts&quot; object with prompt keys</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>All prompts must be non-empty. Use &apos;Load Default&apos; to restore a default prompt.</source>
        <extracomment>&apos;Load Default&apos; is the button of this dialog</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Could not write to:
%1

Check file permissions.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>TempoConversionDialog</name>
    <message>
        <source>Convert Tempo (Preserve Duration)</source>
        <translation>转换速度（保持时长）</translation>
    </message>
    <message>
        <source>Source BPM (detected):</source>
        <translation>源 BPM（已检测）：</translation>
    </message>
    <message>
        <source>Target BPM:</source>
        <translation>目标 BPM：</translation>
    </message>
    <message>
        <source>Whole project</source>
        <translation>整个项目</translation>
    </message>
    <message>
        <source>Selected tracks</source>
        <translation>所选的轨道</translation>
    </message>
    <message>
        <source>Selected channels</source>
        <translation>所选的通道</translation>
    </message>
    <message>
        <source>Selected events</source>
        <translation>所选的事件</translation>
    </message>
    <message>
        <source>Open this dialog from a track, channel or selection context menu to use this scope.</source>
        <translation>请从轨道、通道或所选内容的右键菜单打开此对话框以使用该范围。</translation>
    </message>
    <message>
        <source>Apply to:</source>
        <translation>应用于：</translation>
    </message>
    <message>
        <source>Pre-filled tracks: %1</source>
        <translation>已预填轨道：%1</translation>
    </message>
    <message>
        <source>Pre-filled channels: %1</source>
        <translation>已预填通道：%1</translation>
    </message>
    <message>
        <source>Tempo map handling</source>
        <translation>速度映射处理</translation>
    </message>
    <message>
        <source>Replace with single fixed tempo at tick 0</source>
        <translation>在 tick 0 替换为单一固定速度</translation>
    </message>
    <message>
        <source>Scale existing tempo map (preserve curves)</source>
        <translation>缩放现有速度映射（保留曲线）</translation>
    </message>
    <message>
        <source>Scale events only (leave tempo map untouched)</source>
        <translation>仅缩放事件（不改动速度映射）</translation>
    </message>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope.</source>
        <translation>速度映射是共享的，因此从部分范围修改它会导致范围外的内容也重新计时。</translation>
    </message>
    <message>
        <source>(preview)</source>
        <translation>（预览）</translation>
    </message>
    <message>
        <source>Convert</source>
        <translation>转换</translation>
    </message>
    <message>
        <source>Error: %1</source>
        <translation>错误：%1</translation>
    </message>
    <message>
        <source>
Tempo events: −%1 / +%2</source>
        <translation>
速度事件：−%1 / +%2</translation>
    </message>
    <message numerus="yes">
        <source>Pre-filled with %n selected event(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Scale: %1× — %n event(s) affected
Duration: %2 → %3</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoConversionService</name>
    <message>
        <source>The tempo map is shared, so changing it from a partial scope would retime everything outside the scope. Use &quot;%1&quot; for partial scopes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>Source and target BPM must be &gt; 0.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Source and target BPM must be between 1 and 999.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Source and target BPM are identical — nothing to convert.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The scaled tick positions would leave the representable range. Use a smaller target BPM.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The tempo map stores whole BPM values: converting to %1 BPM instead of %2.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Convert tempo (preserve duration): %1 → %2 BPM</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>%n tempo event(s) would scale beyond the 1-999 BPM range and are clamped, so those passages do NOT keep their duration.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TempoDialog</name>
    <message>
        <source>Edit Tempo</source>
        <translation>编辑速度</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Tempo&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;编辑速度&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Smooth Transition</source>
        <translation>平滑过渡</translation>
    </message>
    <message>
        <source>Beats (Quarters) per Minute:</source>
        <translation>每分钟拍数（四分音符）：</translation>
    </message>
    <message>
        <source>Starting From:</source>
        <translation>起始于：</translation>
    </message>
    <message>
        <source>New Tempo:</source>
        <translation>新速度：</translation>
    </message>
    <message>
        <source>Curve:</source>
        <translation>曲线：</translation>
    </message>
    <message>
        <source>Linear</source>
        <translation>线性</translation>
    </message>
    <message>
        <source>Ease-in (gentle start)</source>
        <translation>缓入（起步平缓）</translation>
    </message>
    <message>
        <source>Ease-out (gentle end)</source>
        <translation>缓出（收尾平缓）</translation>
    </message>
    <message>
        <source>S-curve (gentle start and end)</source>
        <translation>S 曲线（首尾平缓）</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>确定</translation>
    </message>
</context>
<context>
    <name>TempoMapThinner</name>
    <message>
        <source>No file loaded.</source>
        <translation>未加载文件。</translation>
    </message>
    <message>
        <source>This file has no tempo channel.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Thin tempo map: %1 -&gt; %2 event(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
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
        <translation>已启动进程</translation>
    </message>
    <message>
        <source>Trying to set Input Port to %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Found port %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Trying to set Output Port to %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Giving up: MIDI port not found</source>
        <translation>放弃：未找到 MIDI 端口</translation>
    </message>
</context>
<context>
    <name>TextEvent</name>
    <message>
        <source>General text</source>
        <translation>普通文本</translation>
    </message>
    <message>
        <source>Copyright</source>
        <translation>版权</translation>
    </message>
    <message>
        <source>Trackname</source>
        <translation>轨道名称</translation>
    </message>
    <message>
        <source>Instrument name</source>
        <translation>乐器名称</translation>
    </message>
    <message>
        <source>Lyric</source>
        <translation>歌词</translation>
    </message>
    <message>
        <source>Marker</source>
        <translation>标记</translation>
    </message>
    <message>
        <source>Comment</source>
        <translation>注释</translation>
    </message>
</context>
<context>
    <name>TimeDisplay</name>
    <message>
        <source>POS</source>
        <extracomment>time display tag, at most 3-4 letters: the playback position</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>LEN</source>
        <extracomment>time display tag, at most 3-4 letters: the length of the song</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>REM</source>
        <extracomment>time display tag, at most 3-4 letters: the time remaining</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>BPM</source>
        <extracomment>time display tag, at most 3-4 letters: beats per minute</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>BAR</source>
        <extracomment>time display tag, at most 3-4 letters: the bar (measure) and beat</extracomment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>TimeDisplayWidget</name>
    <message>
        <source>Cursor / playback time.
Left-click: cycle readout (position, length, remaining, BPM, bar).
Right-click: cycle colour theme.</source>
        <translation>光标/播放时间。
左键点击：切换读数（位置、长度、剩余、BPM、小节）。
右键点击：切换配色主题。</translation>
    </message>
</context>
<context>
    <name>TimeSignatureDialog</name>
    <message>
        <source>Change Meter</source>
        <translation>更改拍号</translation>
    </message>
    <message>
        <source>&lt;h3&gt;Edit Time Signature&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;编辑拍号&lt;/h3&gt;</translation>
    </message>
    <message>
        <source>Number of Beats:</source>
        <translation>每小节拍数：</translation>
    </message>
    <message>
        <source>Beat Type:</source>
        <translation>拍号类型：</translation>
    </message>
    <message>
        <source>Use new Time Signature...</source>
        <translation>使用新拍号…</translation>
    </message>
    <message>
        <source>... Until End of Song</source>
        <translation>…直到乐曲结束</translation>
    </message>
    <message>
        <source>... Until Next Time Signature</source>
        <translation>…直到下一个拍号</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Accept</source>
        <translation>确定</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>Cannot read input field for number of beats.</source>
        <translation>无法读取拍数输入框。</translation>
    </message>
    <message>
        <source>The next Time Signature Event would not be on Downbeat.</source>
        <translation>下一个拍号事件不在强拍上。</translation>
    </message>
    <message>
        <source>Change Time Signature</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ToolDefinitions</name>
    <message>
        <source>%1: Delete colliding notes</source>
        <extracomment>undo step; %1 = who made it (MidiPilot / an MCP client)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent setup channel pattern</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent transpose notes - %2 semitones</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent split chords to tracks - Track %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Agent copy notes to track - Track %2 to Track %3</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ToolNames</name>
    <message>
        <source>Standard Tool</source>
        <translation>标准工具</translation>
    </message>
    <message>
        <source>Create new Events</source>
        <translation>创建新事件</translation>
    </message>
    <message>
        <source>Eraser (remove Events)</source>
        <translation>橡皮擦（移除事件）</translation>
    </message>
    <message>
        <source>Select single Events</source>
        <translation>选择单个事件</translation>
    </message>
    <message>
        <source>Select Events (Box)</source>
        <translation>选择事件（框选）</translation>
    </message>
    <message>
        <source>Select all Events on the left side</source>
        <translation>选择左侧所有事件</translation>
    </message>
    <message>
        <source>Select all Events on the right side</source>
        <translation>选择右侧所有事件</translation>
    </message>
    <message>
        <source>Move Events (all directions)</source>
        <translation>移动事件（所有方向）</translation>
    </message>
    <message>
        <source>Move Events (up and down)</source>
        <translation>移动事件（上下）</translation>
    </message>
    <message>
        <source>Move Events (left and right)</source>
        <translation>移动事件（左右）</translation>
    </message>
    <message>
        <source>Change the duration of the selected event</source>
        <translation>更改所选事件的时值</translation>
    </message>
    <message>
        <source>Insert or delete measures</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edit time signatures</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Edit tempo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Glue notes</source>
        <translation>粘连音符</translation>
    </message>
    <message>
        <source>Split notes</source>
        <translation>拆分音符</translation>
    </message>
    <message>
        <source>Delete overlapping notes</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Strummer</source>
        <extracomment>the tool that spreads the notes of a chord like a strum on a guitar</extracomment>
        <translation>扫弦</translation>
    </message>
</context>
<context>
    <name>TrackListItem</name>
    <message>
        <source>New Track</source>
        <translation>新建轨道</translation>
    </message>
    <message>
        <source>Track visible</source>
        <translation>轨道可见</translation>
    </message>
    <message>
        <source>Track audible</source>
        <translation>轨道可发声</translation>
    </message>
    <message>
        <source>Rename track</source>
        <translation>重命名轨道</translation>
    </message>
    <message>
        <source>Remove track</source>
        <translation>移除轨道</translation>
    </message>
    <message>
        <source>Hide track</source>
        <translation>隐藏轨道</translation>
    </message>
    <message>
        <source>Show track</source>
        <translation>显示轨道</translation>
    </message>
    <message>
        <source>Mute track</source>
        <translation>静音轨道</translation>
    </message>
    <message>
        <source>Track %1</source>
        <translation>轨道 %1</translation>
    </message>
</context>
<context>
    <name>TrackListWidget</name>
    <message>
        <source>Reorder tracks</source>
        <translation>重新排序轨道</translation>
    </message>
    <message>
        <source>Clone Track</source>
        <translation>克隆轨道</translation>
    </message>
    <message>
        <source>Merge Track Into</source>
        <translation>合并轨道到</translation>
    </message>
    <message>
        <source>Track %1: %2</source>
        <translation>轨道 %1：%2</translation>
    </message>
    <message>
        <source>Move Track</source>
        <translation>移动轨道</translation>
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
        <translation>量化轨道</translation>
    </message>
    <message>
        <source>Transpose Track</source>
        <translation>移调轨道</translation>
    </message>
    <message>
        <source>Transpose...</source>
        <translation>移调…</translation>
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
        <translation>将和弦拆分为轨道</translation>
    </message>
    <message>
        <source>Split Channels to Tracks</source>
        <translation>将通道拆分为轨道</translation>
    </message>
    <message>
        <source>Select All Events</source>
        <translation>选择所有事件</translation>
    </message>
    <message>
        <source>Move Events to Channel</source>
        <translation>将事件移动到通道</translation>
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
        <translation>转换速度并保持时长…</translation>
    </message>
</context>
<context>
    <name>TranscribeCheck</name>
    <message>
        <source>No document is open.</source>
        <translation>没有打开的文档。</translation>
    </message>
    <message>
        <source>There is no reading of the recording to compare with.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The document has no notes.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1: Check against the recording - %2 removed, %3 added</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing was changed: the document has no marker of its shift against the recording, and the shift that fits best (%1 s) fits hardly better than another one - music that repeats every beat or bar does that.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Nothing was changed: none of the document&apos;s notes is of an instrument every reading could write, so nothing tells whether it lines up with the recording.</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>Nothing was changed: %1 of this document&apos;s %n note(s) are in no reading, so it is not a transcription of this recording as it stands (the wrong document, or it does not line up).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeCheckDialog</name>
    <message>
        <source>Check Against the Recording</source>
        <translation>与录音比对</translation>
    </message>
    <message>
        <source>The recording the document is checked against. Empty: the one transcribed or checked last.</source>
        <translation>用于比对文档的录音。留空：使用上次转录或检查的录音。</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>录音：</translation>
    </message>
    <message>
        <source>How often the model reads the recording, cut at other places each time. Readings that exist from this session are used again; each new one takes as long as a transcription. One reading misses about half of the notes.</source>
        <translation>模型读取录音的次数，每次在不同位置切分。本次会话已有的读取会被复用；每次新读取的耗时相当于一次转录。一次读取大约会漏掉一半音符。</translation>
    </message>
    <message>
        <source>Readings:</source>
        <translation>读取次数：</translation>
    </message>
    <message>
        <source>start</source>
        <extracomment>the &quot;from&quot; measure field at its lowest value: from the start of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>起点</translation>
    </message>
    <message>
        <source>end</source>
        <extracomment>the &quot;to&quot; measure field at its lowest value: up to the end of the song (&quot;Measures start to end&quot;)</extracomment>
        <translation>终点</translation>
    </message>
    <message>
        <source>Measures</source>
        <translation>小节</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>between the two measure fields: &quot;Measures 3 to 8&quot;</extracomment>
        <translation>至</translation>
    </message>
    <message>
        <source>Scope:</source>
        <translation>范围：</translation>
    </message>
    <message>
        <source>Track:</source>
        <translation>轨道：</translation>
    </message>
    <message>
        <source> ms</source>
        <translation> 毫秒</translation>
    </message>
    <message>
        <source>How far a note&apos;s start may be from where a reading heard it. A transcription snapped to the grid here gets the extra room by itself.</source>
        <translation>音符起点与某次读取听到的位置之间允许的偏差。已吸附到网格的转录会自动获得额外余量。</translation>
    </message>
    <message>
        <source>Tolerance:</source>
        <translation>容差：</translation>
    </message>
    <message>
        <source>A note counts in any octave (for arrangements that moved parts)</source>
        <translation>音符在任何八度都计入（适用于移调过声部的编曲）</translation>
    </message>
    <message>
        <source>The document is later than the recording by</source>
        <translation>文档比录音晚</translation>
    </message>
    <message>
        <source>Off: the shift a transcription made here notes in its file, or else the one that fits the notes best.</source>
        <translation>关闭：使用此处转录时生成的偏移；若没有，则使用最贴合音符的偏移。</translation>
    </message>
    <message>
        <source> s</source>
        <translation> 秒</translation>
    </message>
    <message>
        <source>Clean up (one undo step)</source>
        <translation>清理（一步撤销）</translation>
    </message>
    <message>
        <source>Remove the notes in scope that fewer readings have than</source>
        <translation>删除范围内的音符，当其被读取到的次数少于</translation>
    </message>
    <message>
        <source>1 = the notes no reading has</source>
        <translation>1 = 没有任何读取听到的音符</translation>
    </message>
    <message>
        <source>Add the missing notes in scope that at least this many readings heard:</source>
        <translation>补上范围内缺失的音符，至少被这么多次读取听到：</translation>
    </message>
    <message>
        <source>Check</source>
        <translation>检查</translation>
    </message>
    <message>
        <source>Cancel Listening</source>
        <translation>取消监听</translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>已取消监听录音。</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>The document was closed.</source>
        <translation>文档已关闭。</translation>
    </message>
    <message>
        <source>Every track</source>
        <translation>所有轨道</translation>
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
        <translation>用于比对的录音</translation>
    </message>
    <message>
        <source>Document: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>文档：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;The document was closed.&lt;/b&gt;</source>
        <translation>&lt;b&gt;文档已关闭。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Check and Clean Up</source>
        <translation>检查并清理</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>文件「%1」不存在。</translation>
    </message>
    <message>
        <source>The scope ends before it starts.</source>
        <translation>范围的终点在起点之前。</translation>
    </message>
    <message>
        <source>Checking...</source>
        <translation>正在检查…</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>转录</translation>
    </message>
    <message>
        <source>Done - the clean-up is one undo step (Edit &gt; Undo). The numbers describe the document before it.</source>
        <translation>完成 — 清理是一步撤销（编辑 &gt; 撤销）。数字描述的是清理前的文档。</translation>
    </message>
    <message>
        <source>Done.</source>
        <translation>完成。</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) removed</source>
        <translation>
            <numerusform>已删除 %n 个音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) added</source>
        <translation>
            <numerusform>已添加 %n 个音符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: no track plays their instrument.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 个缺失音符未添加：没有轨道演奏其乐器。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n missing note(s) were not added: a note of that pitch already starts there.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 个缺失音符未添加：该音高处已有音符开始。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;%n held note(s) now end where an added note of the same pitch starts.&lt;/p&gt;</source>
        <translation>
            <numerusform>&lt;p&gt;%n 个保持音现已结束于同音高新增音符的起点。&lt;/p&gt;</numerusform>
        </translation>
    </message>
    <message>
        <source>Notes in scope: %1 - heard by every reading: %2 - by none: %3</source>
        <translation>范围内的音符：%1 — 每次读取都听到的：%2 — 没有任何读取听到的：%3</translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) not judged: some readings were limited to %1 and could not write their instrument.</source>
        <translation>
            <numerusform>%n 个音符未作判断：部分读取被限制在 %1 内，无法写出其乐器。</numerusform>
        </translation>
    </message>
    <message>
        <source>Missing (heard, not written): %1</source>
        <translation>缺失（听到但未写入）：%1</translation>
    </message>
    <message>
        <source>The document&apos;s shift against the recording is unclear: no shift was used. Give it above if you know it.</source>
        <translation>文档相对录音的偏移不明确：未使用偏移。如果你知道，请在上方指定。</translation>
    </message>
    <message>
        <source>The document is %1 s later than the recording (%2).</source>
        <translation>文档比录音晚 %1 秒（%2）。</translation>
    </message>
    <message>
        <source>A snapped transcription: notes on the grid are compared with extra room.</source>
        <translation>已吸附的转录：对网格上的音符比对时使用额外余量。</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Per track&lt;/b&gt; (notes / heard by none / heard by all)&lt;br&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;按轨道&lt;/b&gt;（音符 / 无人听到 / 全部听到）&lt;br&gt;</translation>
    </message>
    <message>
        <source>%1 %2: %3 / %4 / %5</source>
        <translation>%1 %2：%3 / %4 / %5</translation>
    </message>
    <message>
        <source>%1 (%2 unheard, %3 missing)</source>
        <translation>%1（%2 个未听到，%3 个缺失）</translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Measures that fit worst:&lt;/b&gt; %1&lt;/p&gt;</source>
        <translation>&lt;p&gt;&lt;b&gt;吻合最差的小节：&lt;/b&gt;%1&lt;/p&gt;</translation>
    </message>
    <message>
        <source>drum %1</source>
        <translation>鼓 %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;One reading only misses about half of what is played: &quot;no reading has it&quot; means little.&lt;/p&gt;</source>
        <translation>&lt;p&gt;仅一次读取大约会漏掉演奏内容的一半：「没有读取听到」意义不大。&lt;/p&gt;</translation>
    </message>
    <message>
        <source>&lt;p&gt;A note no reading has is probably not in the recording - but a reading misses notes too: keep one that the harmony, the rhythm or a repeat of the passage asks for.&lt;/p&gt;</source>
        <translation>&lt;p&gt;没有任何读取听到的音符很可能不在录音中 — 但读取也会漏掉音符：请保留和声、节奏或段落重复所要求的那个。&lt;/p&gt;</translation>
    </message>
    <message>
        <source>argument</source>
        <extracomment>where the shift of the document came from: given in the dialog (or by the AI)</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>the file&apos;s marker</source>
        <extracomment>where the shift of the document came from: a marker stored in the MIDI file</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>estimated from the notes</source>
        <extracomment>where the shift of the document came from</extracomment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>(untitled)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>音色 %1</translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s), used again.&lt;/p&gt;</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;%1&lt;/b&gt; checked against &lt;b&gt;%2&lt;/b&gt; - %n reading(s).&lt;/p&gt;</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>%1; %2</source>
        <comment>notes in a list: the ones so far, the next one</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>measure %1, %2 (track %3)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1 - and %n more&lt;/p&gt;</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Notes no reading has&lt;/b&gt; (first ones): %1&lt;/p&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>measure %1, %2 (%3, heard by %4)</source>
        <translation type="unfinished"></translation>
    </message>
    <message numerus="yes">
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1 - and %n more&lt;/p&gt;</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>&lt;p&gt;&lt;b&gt;Missing notes&lt;/b&gt; (most readings first): %1&lt;/p&gt;</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>TranscribeService</name>
    <message>
        <source>Audio files (%1);;All files (*)</source>
        <translation>音频文件 (%1);;所有文件 (*)</translation>
    </message>
    <message>
        <source>The file&apos;s name does not say which audio format it is - this installation reads %1.</source>
        <translation>文件名未标明音频格式 — 此安装可读取 %1。</translation>
    </message>
    <message>
        <source>.%1 is not an audio format this installation reads - it reads %2.</source>
        <translation>.%1 不是此安装可读取的音频格式 — 可读取 %2。</translation>
    </message>
    <message>
        <source>A transcription is already running.</source>
        <translation>已有转录正在进行。</translation>
    </message>
    <message>
        <source>This build has no ONNX Runtime - transcription is not available.</source>
        <translation>此版本不含 ONNX Runtime — 转录不可用。</translation>
    </message>
    <message>
        <source>No transcription model is installed - add a folder with a MuScriptor export with &quot;Models...&quot;.</source>
        <translation>未安装转录模型 — 请用「模型…」添加一个含 MuScriptor 导出的文件夹。</translation>
    </message>
    <message>
        <source>The file &quot;%1&quot; does not exist.</source>
        <translation>文件「%1」不存在。</translation>
    </message>
    <message>
        <source>The cancelled transcription is still finishing its last step - try again in a moment.</source>
        <translation>已取消的转录仍在完成最后一步 — 请稍后再试。</translation>
    </message>
    <message>
        <source>Qt Multimedia has no audio decoder in this installation.</source>
        <translation>此安装中的 Qt Multimedia 没有音频解码器。</translation>
    </message>
    <message>
        <source>The audio file could not be read: %1</source>
        <translation>无法读取音频文件：%1</translation>
    </message>
    <message>
        <source>A cover picture inside the file can be the reason: save the recording without it, or convert it to WAV.</source>
        <translation>文件内的封面图片可能是原因：请保存不含封面的录音，或转换为 WAV。</translation>
    </message>
    <message>
        <source>Reading %1...</source>
        <translation>正在读取 %1…</translation>
    </message>
    <message>
        <source>The recording&apos;s sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the file may be damaged.</source>
        <translation>录音的采样率 %1 Hz 不在正常范围（%2 至 %3 Hz）— 文件可能已损坏。</translation>
    </message>
    <message>
        <source>Not enough memory for this recording.</source>
        <translation>内存不足以处理此录音。</translation>
    </message>
    <message>
        <source>Reading %1... %2 %</source>
        <translation>正在读取 %1… %2 %</translation>
    </message>
    <message>
        <source>bar %1 (at %2:%3) in %4/4</source>
        <translation>第 %1 小节（%2:%3），%4/4 拍</translation>
    </message>
    <message numerus="yes">
        <source>%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the bar lines follow them: %1.</source>
        <translation>
            <numerusform>有 %n 个小节改用其他长度，因为强拍移到了该处小节中的另一拍，而小节线会跟随它们：%1。</numerusform>
        </translation>
    </message>
    <message>
        <source>The file holds no audio that could be read.</source>
        <translation>文件中没有可读取的音频。</translation>
    </message>
    <message>
        <source>%1:%2 min</source>
        <translation>%1:%2 分钟</translation>
    </message>
    <message>
        <source>Preparing %1 of audio...</source>
        <translation>正在准备 %1 的音频…</translation>
    </message>
    <message>
        <source>Preparing %1 of audio... %2 %</source>
        <translation>正在准备 %1 的音频… %2 %</translation>
    </message>
    <message>
        <source>No beat tracker is installed (download it with &quot;Models...&quot;) - written at %1 BPM in the recording&apos;s own time.</source>
        <translation>未安装节拍跟踪器（请用「模型…」下载）— 按录音自身时序以 %1 BPM 写入。</translation>
    </message>
    <message>
        <source>Finding the beat...</source>
        <translation>正在查找节拍…</translation>
    </message>
    <message>
        <source>%1 Written at %2 BPM in the recording&apos;s own time.</source>
        <translation>%1 已按录音自身时序以 %2 BPM 写入。</translation>
    </message>
    <message>
        <source>No beat was found.</source>
        <translation>未找到节拍。</translation>
    </message>
    <message>
        <source>Loading the model...</source>
        <translation>正在加载模型…</translation>
    </message>
    <message>
        <source>on the graphics card</source>
        <translation>在显卡上</translation>
    </message>
    <message>
        <source>on the processor</source>
        <translation>在处理器上</translation>
    </message>
    <message>
        <source>The model found no notes in this recording.</source>
        <translation>模型在此录音中未找到任何音符。</translation>
    </message>
    <message>
        <source>The transcription failed: %1</source>
        <translation>转录失败：%1</translation>
    </message>
    <message>
        <source>The transcription failed.</source>
        <translation>转录失败。</translation>
    </message>
    <message numerus="yes">
        <source>The recording is longer than %n minute(s).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Transcribing %1: %2 of %3 s, %n note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 and %n more</source>
        <comment>bars in a list: the listed ones, how many are not listed</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TranscribeTools</name>
    <message>
        <source>No recording was transcribed or compared in this session yet: choose the recording to compare with.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>The document was closed meanwhile.</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>Listening to the recording was cancelled.</source>
        <translation>已取消监听录音。</translation>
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
        <translation>用本机的 MuScriptor 模型将录音转换为 MIDI。结果会作为新标签页打开，每种乐器一条轨道。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC (it was built without ONNX Runtime): transcription is not available.</source>
        <translation>此版本的编辑器无法在本机运行模型（构建时未包含 ONNX Runtime）：无法使用转录功能。</translation>
    </message>
    <message>
        <source>An audio file - or drop one here</source>
        <translation>音频文件 — 或将文件拖到此处</translation>
    </message>
    <message>
        <source>Browse...</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <source>Recording:</source>
        <translation>录音：</translation>
    </message>
    <message>
        <source>None installed yet - see &quot;Models...&quot;</source>
        <translation>尚未安装 — 见「模型…」</translation>
    </message>
    <message>
        <source>Models...</source>
        <translation>模型…</translation>
    </message>
    <message>
        <source>Models that run inside the editor: download MuScriptor and the beat tracker, or add the folder of an export of your own</source>
        <translation>在编辑器内运行的模型：下载 MuScriptor 和节拍跟踪器，或添加你自己的导出文件夹</translation>
    </message>
    <message>
        <source>Model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>No transcription model is installed yet. &lt;a href=&quot;setup&quot;&gt;Set it up for me&lt;/a&gt; downloads what a transcription needs: &quot;MuScriptor medium&quot; (about 600 MB; or the lighter &quot;MuScriptor small&quot;) and, for tempo and bars, &quot;Beat This!&quot; (80 MB). &quot;Models...&quot; shows every model, or adds the folder of an export of your own.</source>
        <translation>尚未安装转录模型。&lt;a href=&quot;setup&quot;&gt;帮我配置&lt;/a&gt; 会下载转录所需的内容：「MuScriptor medium」（约 600 MB；或更轻量的「MuScriptor small」），以及用于速度和小节的「Beat This!」（80 MB）。「模型…」可查看所有模型，或添加自己的导出文件夹。</translation>
    </message>
    <message>
        <source>Tempo and bars</source>
        <translation>速度与小节</translation>
    </message>
    <message>
        <source>Detect tempo, bars and time signature</source>
        <translation>检测速度、小节和拍号</translation>
    </message>
    <message>
        <source>A beat tracker listens for the beats: the file gets the song&apos;s tempo (a tempo map when the band speeds up or slows down), a time signature, and bar lines on the downbeats. For that the music is delayed by a part of a bar, and the notes are moved onto the beats by the few milliseconds they lag. Where the downbeats move to another beat of the bar later in the song, one bar gets another length so that the bar lines stay on them - the summary names these bars.</source>
        <translation>节拍跟踪器会监听节拍：文件会获得歌曲的速度（乐队加速或减速时生成速度映射）、拍号，以及落在强拍上的小节线。为此音乐会延迟约一个小节的一部分，音符会按滞后的几毫秒移到节拍上。若歌曲后段强拍移到小节中的另一拍，某个小节会改用其他长度，使小节线仍落在强拍上 — 摘要会列出这些小节。</translation>
    </message>
    <message>
        <source>Tempo changes: automatic</source>
        <translation>速度变化：自动</translation>
    </message>
    <message>
        <source>Follow the performance</source>
        <translation>跟随演奏</translation>
    </message>
    <message>
        <source>One tempo for the song</source>
        <translation>整首歌曲使用单一速度</translation>
    </message>
    <message>
        <source>Automatic writes one tempo for a steady song and a tempo map for one that drifts.</source>
        <translation>自动：稳定歌曲写入单一速度，速度漂移的歌曲则生成速度映射。</translation>
    </message>
    <message>
        <source>Time signature: detect</source>
        <translation>拍号：检测</translation>
    </message>
    <message>
        <source>%1/4</source>
        <translation>%1/4</translation>
    </message>
    <message>
        <source>Detected from where the downbeats fall. When the bars come out with the wrong length, give the number of quarter beats in a bar here and transcribe again.</source>
        <translation>根据强拍位置检测得出。若小节长度不正确，请在此指定每小节的四分音符数，然后重新转录。</translation>
    </message>
    <message>
        <source>Beat: as tracked</source>
        <translation>拍：按跟踪结果</translation>
    </message>
    <message>
        <source>Beat: half as fast</source>
        <translation>拍：减速一半</translation>
    </message>
    <message>
        <source>Beat: twice as fast</source>
        <translation>拍：加速一倍</translation>
    </message>
    <message>
        <source>A beat tracker can count a song at twice or at half the tempo it is felt in. &quot;Half as fast&quot; takes every other tracked beat as the beat, &quot;twice as fast&quot; puts a beat between every two. The notes stay where they are: the tempo, the beat lines and the bars change. Set it when the tempo in the summary is twice or half the song&apos;s, and transcribe again.</source>
        <translation>节拍跟踪器可能以歌曲实际感受速度的两倍或一半来计数。「减速一半」把每隔一个跟踪拍当作一拍，「加速一倍」则在每两拍之间插入一拍。音符位置不变：速度、拍线和小节会改变。若摘要中的速度是歌曲的两倍或一半，请设置它并重新转录。</translation>
    </message>
    <message>
        <source>Bar lines: on the downbeats</source>
        <translation>小节线：位于强拍</translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) later</source>
        <translation>
            <numerusform>小节线：延后 %n 拍</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Bar lines: %n beat(s) earlier</source>
        <translation>
            <numerusform>小节线：提前 %n 拍</numerusform>
        </translation>
    </message>
    <message>
        <source>The bar lines go where the beat tracker hears the downbeats, through the whole song. When every bar starts on the wrong beat, move the bar lines by whole beats here and transcribe again.</source>
        <translation>小节线会按节拍跟踪器听到的强拍位置放置，贯穿整首歌曲。若每个小节都从小节中错误的拍开始，请在此按整拍移动小节线并重新转录。</translation>
    </message>
    <message>
        <source>No beat tracker is installed: &quot;Models...&quot; downloads &quot;Beat This!&quot; (80 MB), or adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, beat_this.json).</source>
        <translation>尚未安装节拍跟踪器：「模型…」可下载「Beat This!」（80 MB），或添加你自己的导出文件夹（beat_frontend.onnx、beat_model.onnx、beat_this.json）。</translation>
    </message>
    <message>
        <source>The recording&apos;s own time at one tempo</source>
        <translation>录音自身的时序，单一速度</translation>
    </message>
    <message>
        <source>Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the file. The tempo only decides where the bar lines fall.</source>
        <translation>不做任何移动：录音中第 12.34 秒的音符在文件中仍在第 12.34 秒。速度只决定小节线的位置。</translation>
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
        <translation>吸附到网格</translation>
    </message>
    <message>
        <source> %</source>
        <translation> %</translation>
    </message>
    <message>
        <source>off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Moves note starts and ends towards the subdivision of the beat they sit on (eighths, sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy for editing and notation, less of the performance&apos;s feel.</source>
        <translation>将音符的起止点移向它们所在的节拍细分（八分、十六分、三连音 — 按音符测量）：100% 完全对齐，50% 对齐一半。便于编辑和记谱，但会损失一些演奏感。</translation>
    </message>
    <message>
        <source>Accuracy</source>
        <translation>准确度</translation>
    </message>
    <message>
        <source>Readings</source>
        <translation>读取次数</translation>
    </message>
    <message>
        <source>How often the model reads the recording. Every reading cuts the music into its 5 s pieces at other places, so the readings miss and make up different notes - and a note most of them have is far more often right. On the test songs two readings (the first finding the instruments) found clearly more of the notes and far more of the drum hits; three and four free readings gave fewer wrong notes. Each reading takes as long as one transcription.</source>
        <translation>模型读取录音的次数。每次读取会把音乐在其 5 秒片段的其他位置切开，因此各次读取会漏掉或补出不同的音符 — 而大多数读取都有的音符往往更可靠。在测试歌曲上，两次读取（第一次识别乐器）明显找到了更多音符和更多鼓点；三四次自由读取则减少了错误音符。每次读取的耗时相当于一次转录。</translation>
    </message>
    <message>
        <source>Keep: automatic</source>
        <translation>保留：自动</translation>
    </message>
    <message>
        <source>Keep what any reading heard</source>
        <translation>保留任一次读取听到的音符</translation>
    </message>
    <message>
        <source>Keep what two readings heard</source>
        <translation>保留两次读取听到的音符</translation>
    </message>
    <message>
        <source>Keep what three readings heard</source>
        <translation>保留三次读取听到的音符</translation>
    </message>
    <message>
        <source>Keep what all four heard</source>
        <translation>保留四次读取都听到的音符</translation>
    </message>
    <message>
        <source>Automatic keeps a note that two of three or four readings have (with two readings: that either has) and every drum hit any reading heard - drums are rarely made up and often missed. Fewer readings asked for = more notes, more wrong ones among them; more = fewer notes, nearly all of them right.</source>
        <translation>自动：保留三次或四次读取中有两次听到的音符（两次读取时：任一读到即可），以及任一次读取听到的所有鼓点 — 鼓点很少被凭空补出，却常被漏掉。要求读取次数越少 = 音符越多，其中错误也越多；越多 = 音符越少，但几乎都正确。</translation>
    </message>
    <message>
        <source>Unsure notes quieter</source>
        <translation>不确定的音符降低力度</translation>
    </message>
    <message>
        <source>A note that not every reading had gets a lower velocity: the unsure ones show in the velocity lane and can be picked out there.</source>
        <translation>并非每次读取都有的音符会获得更低的力度：不确定的音符会显示在力度轨中，可在那里挑出。</translation>
    </message>
    <message>
        <source>First find the instruments</source>
        <translation>先识别乐器</translation>
    </message>
    <message>
        <source>With two readings or more and &quot;Let the model decide&quot;: the first reading finds out which instruments play (those with at least 2 % of the notes), the others are limited to them. Without it the model spreads notes over instruments that are not there. On the test songs this was the strongest single lever - above all for the drums. Naming the instruments under &quot;Only these&quot; is more accurate still: an instrument the first reading missed cannot come back.</source>
        <translation>两次或更多读取且选择「让模型决定」时：第一次读取会识别出演奏了哪些乐器（占音符至少 2% 的），其余读取则限制在这些乐器内。否则模型会把音符分配到并不存在的乐器上。在测试歌曲上，这是最有效的单项设置 — 尤其是对鼓。在「仅限这些」下指定乐器会更准确：第一次读取漏掉的乐器将无法再出现。</translation>
    </message>
    <message>
        <source>Instruments</source>
        <translation>乐器</translation>
    </message>
    <message>
        <source>Let the model decide</source>
        <translation>让模型决定</translation>
    </message>
    <message>
        <source>Only these:</source>
        <translation>仅限这些：</translation>
    </message>
    <message>
        <source>A hard limit: no other instrument can come out. Naming the instruments that really play helps a lot when the model hears everything as piano.</source>
        <translation>硬性限制：不会出现其他乐器。当模型把所有声音都听成钢琴时，指定实际演奏的乐器帮助很大。</translation>
    </message>
    <message>
        <source>Use Found Instruments</source>
        <translation>使用已识别的乐器</translation>
    </message>
    <message>
        <source>After a run in which the model chose the instruments: checks the ones it found under &quot;Only these&quot;. Add what it missed - it often hears wind and string melodies as organ - and transcribe again: a list that names what plays gives the most accurate result.</source>
        <translation>在一次由模型选择乐器的运行之后：勾选它在「仅限这些」下识别出的乐器。补上它漏掉的 — 它常把管乐和弦乐旋律听成管风琴 — 然后重新转录：列出实际演奏乐器的清单能带来最准确的结果。</translation>
    </message>
    <message>
        <source>Transcribe</source>
        <translation>转录</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Open Again</source>
        <translation>再次打开</translation>
    </message>
    <message>
        <source>Opens the last transcription as a new tab once more</source>
        <translation>再次把上次转录作为新标签页打开</translation>
    </message>
    <message>
        <source>Select Unsure</source>
        <translation>选择不确定的音符</translation>
    </message>
    <message>
        <source>Selects the notes of the transcription that not every reading heard (the quieter ones) - to listen to them, check them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;. Needs several readings and &quot;Unsure notes quieter&quot;.</source>
        <translation>选中转录中并非每次读取都有的音符（力度较低的那些）— 以便试听、在力度轨中查看，或向 MidiPilot 询问「选中的音符」。需要多次读取并启用「不确定的音符降低力度」。</translation>
    </message>
    <message>
        <source>Check...</source>
        <translation>检查…</translation>
    </message>
    <message>
        <source>Checks the transcription (or, when its tab is closed, the document in front) against the recording: the notes no reading has and the notes several readings heard that are missing - and removes or adds them on request, one undo step. Needs no AI provider.</source>
        <translation>将转录结果（若其标签页已关闭，则用当前文档）与录音比对：找出没有任何读取得到的音符，以及多次读取听到但缺失的音符 — 并按请求删除或补上它们，一步撤销。无需 AI 服务商。</translation>
    </message>
    <message>
        <source>MuScriptor&apos;s weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and Kyutai). Transcribe only recordings you have the rights to. The model hears no dynamics: the velocities say nothing about how loud a note was played.</source>
        <translation>MuScriptor 的权重可免费用于非商业用途（CC BY-NC 4.0，Mirelo 与 Kyutai）。请仅转录你拥有权利的录音。模型听不到力度变化：力度值并不表示音符实际演奏得多响。</translation>
    </message>
    <message>
        <source>Checked under &quot;Only these&quot;: %1. Add the instruments that play but are missing - the model often hears wind and string melodies as organ - and transcribe again.</source>
        <translation>已在「仅限这些」下勾选：%1。请补上演奏了但缺失的乐器 — 模型常把管乐和弦乐旋律听成管风琴 — 然后重新转录。</translation>
    </message>
    <message>
        <source>This build of the editor cannot run models on this PC.</source>
        <translation>此版本的编辑器无法在本机运行模型。</translation>
    </message>
    <message>
        <source>Used only when no beat can be found.</source>
        <translation>仅在找不到节拍时使用。</translation>
    </message>
    <message>
        <source>The tempo the notes are written at: with the song&apos;s real tempo they sit near the grid.</source>
        <translation>音符写入时采用的速度：使用歌曲的真实速度时，音符会靠近网格。</translation>
    </message>
    <message>
        <source>Check at least one instrument, or let the model decide</source>
        <translation>请至少勾选一种乐器，或让模型决定</translation>
    </message>
    <message>
        <source>Choose a Recording</source>
        <translation>选择录音</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <translation>%1（%2）</translation>
    </message>
    <message>
        <source>graphics card</source>
        <translation>显卡</translation>
    </message>
    <message>
        <source>processor</source>
        <translation>处理器</translation>
    </message>
    <message>
        <source>no clear time signature (give one under &quot;Time signature&quot; if the bars matter)</source>
        <translation>没有明确的拍号（若小节很重要，请在「拍号」下指定）</translation>
    </message>
    <message>
        <source>%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)</source>
        <translation>%1/4（可能：%2% 的小节吻合 — 若不对请手动设置）</translation>
    </message>
    <message>
        <source>%1 BPM, %2.</source>
        <translation>%1 BPM，%2。</translation>
    </message>
    <message>
        <source>Every other tracked beat is counted as a beat (half as fast).</source>
        <translation>每隔一个跟踪拍计为一拍（减速一半）。</translation>
    </message>
    <message>
        <source>A beat is counted between every two tracked beats (twice as fast).</source>
        <translation>每两个跟踪拍之间计一拍（加速一倍）。</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so bar lines fall on the downbeats.</source>
        <translation>音乐比录音中晚 %1 秒开始，使小节线落在强拍上。</translation>
    </message>
    <message>
        <source>The music starts %1 s later than in the recording, so beat lines fall on the beats.</source>
        <translation>音乐比录音中晚 %1 秒开始，使拍线落在节拍上。</translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) later than the tracked downbeats.</source>
        <translation>
            <numerusform>小节线比跟踪到的强拍延后 %n 拍。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>The bar lines are set %n beat(s) earlier than the tracked downbeats.</source>
        <translation>
            <numerusform>小节线比跟踪到的强拍提前 %n 拍。</numerusform>
        </translation>
    </message>
    <message>
        <source>Snapped %1 % of the way to 1/%2 of a beat.</source>
        <translation>已向 1/%2 拍的位置吸附 %1%。</translation>
    </message>
    <message>
        <source>Not snapped: the notes sit on no clear subdivision.</source>
        <translation>未吸附：音符不在任何明确的细分位置上。</translation>
    </message>
    <message numerus="yes">
        <source>Snapping put %n note(s) onto the next one of the same key: they are one note in the file.</source>
        <translation>
            <numerusform>吸附使 %n 个音符落到同键位的下一个音符上：它们在文件中是一个音符。</numerusform>
        </translation>
    </message>
    <message>
        <source>The bars are %1/4, as asked.</source>
        <translation>小节为 %1/4，符合要求。</translation>
    </message>
    <message>
        <source>program %1</source>
        <translation>音色 %1</translation>
    </message>
    <message>
        <source>More instruments than MIDI channels: %1 share the track &quot;%2&quot;, which plays them all with one sound.</source>
        <translation>乐器数量多于 MIDI 通道：%1 种乐器共用轨道「%2」，该轨道用一种音色演奏它们全部。</translation>
    </message>
    <message numerus="yes">
        <source>The first reading found %1; the other %n reading(s) were limited to them.</source>
        <translation>
            <numerusform>第一次读取识别出 %1；其余 %n 次读取被限制在这些乐器内。</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;Use Found Instruments&quot; checks them under &quot;Only these&quot; - add what is missing and transcribe again for a more accurate result.</source>
        <translation>「使用已识别的乐器」会在「仅限这些」下勾选它们 — 请补上缺失的并重新转录，以获得更准确的结果。</translation>
    </message>
    <message>
        <source>%1 in all %2</source>
        <translation>共 %2 个中有 %1 个</translation>
    </message>
    <message>
        <source>%1 in %2</source>
        <translation>%2 个中有 %1 个</translation>
    </message>
    <message numerus="yes">
        <source>The %n note(s) not every reading had are quieter - &quot;Select Unsure&quot; picks them out.</source>
        <translation>
            <numerusform>%n 个并非每次读取都有的音符力度较低 —「选择不确定的音符」可将其挑出。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) were too dense for the model to finish.</source>
        <translation>
            <numerusform>有 %n 个片段过于密集，模型无法完成。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n passage(s) gave the model no usable numbers and have no notes - the audio file may be damaged there.</source>
        <translation>
            <numerusform>有 %n 个片段没有给模型可用数据，因而没有音符 — 音频文件在该处可能已损坏。</numerusform>
        </translation>
    </message>
    <message>
        <source>Everything came out as piano. If other instruments play, check them under &quot;Only these&quot; and transcribe again.</source>
        <translation>所有内容都被识别成了钢琴。若有其他乐器演奏，请在「仅限这些」下勾选它们并重新转录。</translation>
    </message>
    <message>
        <source>The transcription is kept: &quot;Open Again&quot; opens it after the session.</source>
        <translation>转录已保留：「再次打开」会在会话结束后打开它。</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab was closed - &quot;Open Again&quot; opens it once more.</source>
        <translation>转录的标签页已关闭 —「再次打开」会再次打开它。</translation>
    </message>
    <message>
        <source>The transcription&apos;s tab could not be brought to the front.</source>
        <translation>无法将转录的标签页置于前台。</translation>
    </message>
    <message numerus="yes">
        <source>The %n unsure note(s) are on hidden channels or tracks - show them to select them.</source>
        <translation>
            <numerusform>%n 个不确定的音符位于隐藏的通道或轨道中 — 请显示它们以便选中。</numerusform>
        </translation>
    </message>
    <message>
        <source>No note of the transcription is below full velocity (%1) any more.</source>
        <translation>转录中已没有力度低于满值（%1）的音符。</translation>
    </message>
    <message>
        <source>Select unsure notes</source>
        <translation>选择不确定的音符</translation>
    </message>
    <message numerus="yes">
        <source>%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity lane, or ask MidiPilot about &quot;the selected notes&quot;.</source>
        <translation>
            <numerusform>已选中 %n 个不确定的音符（力度低于 %1）— 可播放它们、在力度轨中查看，或向 MidiPilot 询问「选中的音符」。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n more on hidden channels or tracks were left out.</source>
        <translation>
            <numerusform>另有 %n 个位于隐藏通道或轨道中的音符被略过。</numerusform>
        </translation>
    </message>
    <message>
        <source>Set up Transcribe</source>
        <translation>配置转录功能</translation>
    </message>
    <message>
        <source>&lt;b&gt;Transcribe turns a recording into MIDI - with a model that runs on this PC.&lt;/b&gt;</source>
        <translation>&lt;b&gt;转录可使用本机运行的模型，将录音转换为 MIDI。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Take the smaller model instead (MuScriptor small) - for an older PC</source>
        <translation>改用更小的模型（MuScriptor small）— 适合较旧的电脑</translation>
    </message>
    <message>
        <source>A third of the size and clearly faster, a little less accurate. The larger one can be added later with &quot;Models...&quot;.</source>
        <translation>体积只有三分之一，速度明显更快，准确度略低。之后可用「模型…」添加较大的那个。</translation>
    </message>
    <message>
        <source>The editor can set it up for you now:&lt;ul&gt;%1&lt;/ul&gt;About %2 MB, downloaded once from Hugging Face. After that, transcribing needs no connection and no recording leaves this PC. Other models can be added or removed at any time with &quot;Models...&quot;.&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;More information&lt;/a&gt;</source>
        <translation>编辑器现在可以为你配置：&lt;ul&gt;%1&lt;/ul&gt;约 %2 MB，从 Hugging Face 一次性下载。之后转录无需联网，录音也不会离开本机。随时可用「模型…」添加或移除其他模型。&lt;br&gt;&lt;br&gt;&lt;a href=&quot;%3&quot;&gt;更多信息&lt;/a&gt;</translation>
    </message>
    <message>
        <source>Download</source>
        <translation>下载</translation>
    </message>
    <message>
        <source>Not now</source>
        <translation>暂不</translation>
    </message>
    <message>
        <source>Setting up Transcribe</source>
        <translation>正在配置转录功能</translation>
    </message>
    <message>
        <source>Transcribe is ready: choose a recording - or drop one here - and press Transcribe.</source>
        <translation>转录已就绪：选择一段录音 — 或拖到此处 — 然后点击「转录」。</translation>
    </message>
    <message>
        <source>Runs on the %1. &lt;a href=&quot;settings&quot;&gt;Settings...&lt;/a&gt;</source>
        <translation>运行于 %1。&lt;a href=&quot;settings&quot;&gt;设置…&lt;/a&gt;</translation>
    </message>
    <message>
        <source>%1 is not a recording - Transcribe takes audio files (%2).</source>
        <translation>%1 不是录音 — 转录仅支持音频文件（%2）。</translation>
    </message>
    <message>
        <source>This recording cannot be read</source>
        <translation>无法读取此录音</translation>
    </message>
    <message>
        <source>Not a recording</source>
        <translation>不是录音</translation>
    </message>
    <message>
        <source>A transcription is running - this recording is set for the next one.</source>
        <translation>正在转录 — 此录音已设为下一次转录的对象。</translation>
    </message>
    <message>
        <source>Release to set it as the recording, then click Transcribe.</source>
        <translation>松开以将其设为录音，然后点击「转录」。</translation>
    </message>
    <message>
        <source>Drop the recording here</source>
        <translation>将录音拖到此处</translation>
    </message>
    <message numerus="yes">
        <source>Listened to %1 (%n reading(s)) for a comparison.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n note(s) on %1 in %2 s (%3 s of audio, %4): %5</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n track(s)</source>
        <comment>%n note(s) on %1 in %2 s</comment>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 BPM on average, %2; the tempo follows the performance (%n change(s)).</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard: %2.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%1 - up to %n minute(s)</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>TransposeDialog</name>
    <message>
        <source>Transpose Selection</source>
        <translation>移调所选</translation>
    </message>
    <message>
        <source>Number of semitones: </source>
        <translation>半音数： </translation>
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
        <translation>确定</translation>
    </message>
    <message>
        <source>Transpose selection</source>
        <translation>移调所选</translation>
    </message>
</context>
<context>
    <name>TweakTarget</name>
    <message>
        <source>Tweak</source>
        <comment>undo step: a value changed by the tweak keys</comment>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>UiTextJoin</name>
    <message>
        <source>%1, %2</source>
        <comment>a list: the parts so far, the next part</comment>
        <translation type="unfinished">%1，%2</translation>
    </message>
    <message>
        <source>%1 %2</source>
        <comment>two sentences in a row</comment>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>%1
%2</source>
        <comment>two messages on two lines</comment>
        <translation type="unfinished"></translation>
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
        <translation>&lt;b&gt;版本 %1&lt;/b&gt; 已发布 &amp;nbsp;（当前：%2）</translation>
    </message>
    <message>
        <source>&lt;i&gt;Loading changelog...&lt;/i&gt;</source>
        <translation>&lt;i&gt;正在加载更新日志…&lt;/i&gt;</translation>
    </message>
    <message>
        <source>The app will save your work and restart automatically.</source>
        <translation>程序将保存你的工作并自动重启。</translation>
    </message>
    <message>
        <source>Update Now</source>
        <translation>立即更新</translation>
    </message>
    <message>
        <source>After Exit</source>
        <translation>退出后</translation>
    </message>
    <message>
        <source>Download Manual</source>
        <translation>手动下载</translation>
    </message>
    <message>
        <source>Skip</source>
        <translation>跳过</translation>
    </message>
    <message>
        <source>&lt;i&gt;No changelog details available for this version.&lt;/i&gt;</source>
        <translation>&lt;i&gt;此版本没有可用的更新日志详情。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;a href=&apos;%1&apos;&gt;Full Changelog&lt;/a&gt; &amp;nbsp; | &amp;nbsp; &lt;a href=&apos;%2&apos;&gt;Website&lt;/a&gt;</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>&lt;i&gt;Could not load changelog. Check the &lt;a href=&apos;%1&apos;&gt;website&lt;/a&gt; for details.&lt;/i&gt;</source>
        <translation type="unfinished"></translation>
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
        <translation>选择变体</translation>
    </message>
    <message>
        <source>Variant</source>
        <translation>变体</translation>
    </message>
    <message>
        <source>Score</source>
        <extracomment>column header: the rating the editor gave a variant (a number, not sheet music)</extracomment>
        <translation>评分</translation>
    </message>
    <message>
        <source>Notes</source>
        <translation>音符</translation>
    </message>
    <message>
        <source>Pick</source>
        <extracomment>column header (a noun): who recommends the variant - the score, the language model or both</extracomment>
        <translation>选择</translation>
    </message>
    <message>
        <source>What the score says</source>
        <translation>评分给出的评价</translation>
    </message>
    <message>
        <source>The variants in the score&apos;s order (the ones that fill the range first). The selected one is in the document for listening, exactly as it would be used. Double-click plays it.</source>
        <translation>按评分排序的变体（优先列出填满范围的）。选中的变体会放入文档供试听，与实际使用完全一致。双击可播放。</translation>
    </message>
    <message>
        <source>Play Alone</source>
        <translation>单独播放</translation>
    </message>
    <message>
        <source>Plays only the range with the selected variant. Space plays again (as the last Play) or stops.</source>
        <translation>仅播放该范围及选中的变体。空格键会再次播放（与上次播放相同）或停止。</translation>
    </message>
    <message>
        <source>Play in Context</source>
        <translation>在上下文中播放</translation>
    </message>
    <message>
        <source>Plays bars of the piece before the range, the range, and - where the piece goes on - bars after it: to hear whether the transitions fit.</source>
        <translation>播放该范围之前的几个小节、范围本身，以及后续部分存在时其后的几个小节：以判断衔接是否自然。</translation>
    </message>
    <message>
        <source>1 bar</source>
        <translation>1 小节</translation>
    </message>
    <message>
        <source>2 bars</source>
        <translation>2 小节</translation>
    </message>
    <message>
        <source>4 bars</source>
        <translation>4 小节</translation>
    </message>
    <message>
        <source>8 bars</source>
        <translation>8 小节</translation>
    </message>
    <message>
        <source>From the start</source>
        <translation>从开头</translation>
    </message>
    <message>
        <source>How much of the piece around the range &quot;Play in Context&quot; plays</source>
        <translation>「在上下文中播放」会播放范围前后多少内容</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Play a variant when it is selected (compare them with the arrow keys)</source>
        <translation>选中变体时自动播放（可用方向键比较）</translation>
    </message>
    <message>
        <source>Use This Variant</source>
        <translation>使用此变体</translation>
    </message>
    <message>
        <source>Generate Again</source>
        <translation>再次生成</translation>
    </message>
    <message>
        <source>New variants for the same range</source>
        <translation>为同一范围生成新变体</translation>
    </message>
    <message>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>Hides this window - the variants keep waiting; the panel that asked opens it again.</source>
        <translation>隐藏此窗口 — 变体继续等待；发起请求的面板会再次打开它。</translation>
    </message>
    <message>
        <source>No variant is in the document right now - one that is only there for listening is not saved with it. Select or play a variant to put it in again.</source>
        <translation>当前文档中没有变体 — 仅供试听的变体不会随文档保存。请选择一个变体或播放它，以重新放入。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Waiting for the next variants...&lt;/b&gt;</source>
        <translation>&lt;b&gt;正在等待下一批变体…&lt;/b&gt;</translation>
    </message>
    <message>
        <source>&lt;b&gt;No variants wait for a pick.&lt;/b&gt;</source>
        <translation>&lt;b&gt;没有变体在等待挑选。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>The language model suggests v%1: %2</source>
        <translation>语言模型建议 v%1：%2</translation>
    </message>
    <message>
        <source>score</source>
        <translation>评分</translation>
    </message>
    <message>
        <source>language model</source>
        <translation>语言模型</translation>
    </message>
    <message>
        <source>Keeps the selected variant.</source>
        <translation>保留选中的变体。</translation>
    </message>
    <message>
        <source>none</source>
        <translation>无</translation>
    </message>
    <message>
        <source>Known once it was put into the document</source>
        <translation>放入文档后即可得知</translation>
    </message>
    <message>
        <source>Nothing of it fits the range</source>
        <translation>没有任何内容适合该范围</translation>
    </message>
    <message>
        <source>Notes it places in the range</source>
        <translation>它在范围内放置的音符</translation>
    </message>
    <message>
        <source>v%1 has nothing that fits the range - pick another one.</source>
        <translation>v%1 没有适合该范围的内容 — 请另选一个。</translation>
    </message>
    <message>
        <source>v%1 plays in context - Space or Stop ends it.</source>
        <translation>v%1 正在上下文中播放 — 按空格或「停止」结束。</translation>
    </message>
    <message>
        <source>v%1 plays - Space or Stop ends it.</source>
        <translation>v%1 正在播放 — 按空格或「停止」结束。</translation>
    </message>
    <message>
        <source>New variants are being generated...</source>
        <translation>正在生成新变体…</translation>
    </message>
    <message numerus="yes">
        <source>v%1 is in the document for listening: %n note(s). &quot;Use This Variant&quot; keeps it.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message>
        <source>score + language model</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>VariantPicker</name>
    <message>
        <source>Not available here.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>VariantPreview</name>
    <message>
        <source>Nothing to play.</source>
        <translation>没有可播放的内容。</translation>
    </message>
    <message>
        <source>The song&apos;s tab was closed.</source>
        <translation>歌曲的标签页已关闭。</translation>
    </message>
    <message>
        <source>No MIDI output - choose one in the Settings (MIDI I/O).</source>
        <translation>没有 MIDI 输出 — 请在设置（MIDI 输入/输出）中选择。</translation>
    </message>
    <message>
        <source>The song&apos;s tab could not be brought to the front.</source>
        <translation>无法将歌曲的标签页置于前台。</translation>
    </message>
    <message>
        <source>The SID emulation is armed (C64 button): Play plays the original tune. Switch it off to listen to the variants.</source>
        <translation>SID 模拟已启用（C64 按钮）：播放会播放原曲。请关闭它以试听变体。</translation>
    </message>
    <message>
        <source>The comparison&apos;s sync lock plays the left document: unlock it, or show the song on the left.</source>
        <translation>比对的同步锁定会播放左侧文档：请解除锁定，或将歌曲显示在左侧。</translation>
    </message>
    <message>
        <source>Playback did not start - is a MIDI output chosen (Settings &gt; MIDI I/O)?</source>
        <translation>播放未开始 — 是否已选择 MIDI 输出（设置 &gt; MIDI 输入/输出）？</translation>
    </message>
    <message>
        <source>The variant could not be read.</source>
        <translation>无法读取该变体。</translation>
    </message>
</context>
<context>
    <name>WanConnectionTest</name>
    <message>
        <source>Test exceeded the overall %1 s budget.</source>
        <translation>测试超出总时长上限 %1 秒。</translation>
    </message>
    <message>
        <source>Probing rendezvous /health…</source>
        <translation>正在探测 rendezvous /health…</translation>
    </message>
    <message>
        <source>Rendezvous /health failed: %1</source>
        <translation>Rendezvous /health 失败：%1</translation>
    </message>
    <message>
        <source>Posting session to rendezvous…</source>
        <translation>正在向 rendezvous 提交会话…</translation>
    </message>
    <message>
        <source>Code %1 received — peer verifying…</source>
        <translation>已收到代码 %1 — 协作者正在验证…</translation>
    </message>
    <message>
        <source>Generating answer for joiner…</source>
        <translation>正在为加入方生成应答…</translation>
    </message>
    <message>
        <source>ICE + DTLS handshake in progress…</source>
        <translation>正在建立 ICE + DTLS 握手…</translation>
    </message>
    <message>
        <source>Peer generating offer…</source>
        <translation>协作者正在生成 offer…</translation>
    </message>
    <message>
        <source>Connection up — measuring latency…</source>
        <translation>连接已建立 — 正在测量延迟…</translation>
    </message>
    <message>
        <source>Starting host transport…</source>
        <translation>正在启动主持端传输…</translation>
    </message>
    <message>
        <source>Test cancelled.</source>
        <translation>测试已取消。</translation>
    </message>
    <message>
        <source>timeout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>rendezvous (health)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>rendezvous (host %1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>rendezvous (peer %1)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>transport (host)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>transport (peer)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <source>aborted</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>WebRtcJoinDialog</name>
    <message>
        <source>Join WAN Live Session</source>
        <translation>加入互联网实时会话</translation>
    </message>
    <message>
        <source>Enter the 4-character code your peer shared with you. The connection runs directly between your machines once the rendezvous matches you up — your edits don&apos;t pass through any server.</source>
        <translation>输入协作者分享给你的 4 位代码。一旦 rendezvous 完成匹配，连接将直接在你的机器之间建立 — 你的编辑不会经过任何服务器。</translation>
    </message>
    <message>
        <source>Session code:</source>
        <translation>会话代码：</translation>
    </message>
    <message>
        <source>Connect</source>
        <translation>连接</translation>
    </message>
    <message>
        <source>Code must be exactly 4 characters.</source>
        <translation>代码必须恰好为 4 个字符。</translation>
    </message>
    <message>
        <source>Looking up code %1…</source>
        <translation>正在查询代码 %1…</translation>
    </message>
    <message>
        <source>remote peer</source>
        <translation>远程协作者</translation>
    </message>
    <message>
        <source>✓ Connected to %1.</source>
        <translation>✓ 已连接到 %1。</translation>
    </message>
    <message>
        <source>⚠ %1</source>
        <translation>⚠ %1</translation>
    </message>
    <message numerus="yes">
        <source>⚠ Could not connect within %n second(s). Double-check the code, or have your peer click Start again to mint a fresh one.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
<context>
    <name>WebRtcStartDialog</name>
    <message>
        <source>WAN Live Session</source>
        <translation>互联网实时会话</translation>
    </message>
    <message>
        <source>&lt;b&gt;You&apos;re hosting a WAN Live Session.&lt;/b&gt;&lt;br&gt;Send the code to one peer over chat or voice. They paste it into &lt;i&gt;Join WAN Live Session…&lt;/i&gt; and you&apos;re connected — edits flow directly between your machines, no server in the middle.</source>
        <translation>&lt;b&gt;你正在主持一个互联网实时会话。&lt;/b&gt;&lt;br&gt;通过聊天或语音把代码发给一位协作者。对方将其粘贴到 &lt;i&gt;加入互联网实时会话…&lt;/i&gt; 即可连接 — 编辑会直接在你的机器之间传输，中间没有服务器。</translation>
    </message>
    <message>
        <source>Copy code</source>
        <translation>复制代码</translation>
    </message>
    <message>
        <source>Copy just the 4-character code to the clipboard.</source>
        <translation>仅将 4 位代码复制到剪贴板。</translation>
    </message>
    <message>
        <source>Copy invite</source>
        <translation>复制邀请</translation>
    </message>
    <message>
        <source>Copy a friendly invitation message you can paste into Discord / chat / email.</source>
        <translation>复制一段友好的邀请文字，可粘贴到 Discord / 聊天 / 邮件中。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Connected peer&lt;/b&gt;</source>
        <translation>&lt;b&gt;已连接的协作者&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Stop session</source>
        <translation>结束会话</translation>
    </message>
    <message>
        <source>Contacting rendezvous…</source>
        <translation>正在联系 rendezvous…</translation>
    </message>
    <message>
        <source>Share this code with your peer — waiting for them to join…</source>
        <translation>将代码分享给协作者 — 等待对方加入…</translation>
    </message>
    <message>
        <source>(waiting for peer…)</source>
        <translation>（等待协作者…）</translation>
    </message>
    <message>
        <source>✓ Code %1 copied to clipboard.</source>
        <translation>✓ 代码 %1 已复制到剪贴板。</translation>
    </message>
    <message>
        <source>Join my MidiEditor AI live session.

In MidiEditor: Collab → Join WAN Live Session…
Code: %1

(Code expires in 5 minutes.)</source>
        <translation>加入我的 MidiEditor AI 实时会话。

在 MidiEditor 中：协作 → 加入互联网实时会话…
代码：%1

（代码 5 分钟后过期。）</translation>
    </message>
    <message>
        <source>✓ Invitation copied — paste it into Discord, chat, or email.</source>
        <translation>✓ 邀请已复制 — 可粘贴到 Discord、聊天或邮件中。</translation>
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
        <translation>已发布到 Discord webhook（HTTP %1）。</translation>
    </message>
    <message>
        <source>Discord webhook returned HTTP %1.</source>
        <translation>Discord webhook 返回 HTTP %1。</translation>
    </message>
    <message>
        <source>Webhook error: %1 returned HTTP %2.</source>
        <translation>Webhook 错误：%1 返回 HTTP %2。</translation>
    </message>
    <message>
        <source>Webhook error: could not reach %1 (network error %2).</source>
        <translation>Webhook 错误：无法访问 %1（网络错误 %2）。</translation>
    </message>
</context>
<context>
    <name>WelcomeBackDialog</name>
    <message>
        <source>Welcome back</source>
        <translation>欢迎回来</translation>
    </message>
    <message>
        <source>&lt;b&gt;Welcome back to the session hosted by %1.&lt;/b&gt;</source>
        <translation>&lt;b&gt;欢迎回到由 %1 主持的会话。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No host-side changes to apply.</source>
        <translation>没有需要应用的主持人端更改。</translation>
    </message>
    <message>
        <source>OK, got it</source>
        <translation>好的，知道了</translation>
    </message>
    <message numerus="yes">
        <source>Applied &lt;b&gt;%n change(s)&lt;/b&gt; from the host into your file.</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;span style=&apos;color:#c66;&apos;&gt;The host turned down %n of your commit(s).&lt;/span&gt; Your pre-merge state has been saved to the same folder so you can recover any rejected work manually:</source>
        <translation type="unfinished">
            <numerusform></numerusform>
        </translation>
    </message>
</context>
</TS>
