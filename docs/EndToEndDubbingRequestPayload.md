# EndToEndDubbingRequestPayload

Request body for `POST /apis/dub`. Existing fields keep their meaning in both modes.

| Field | Type | Description |
| --- | --- | --- |
| mode | optional `ModeEnum` | `STANDARD` or `AGENTIC`, serialized as `standard` or `agentic`. The server defaults to `standard` when omitted. |
| prompt | optional string | Additional agent direction, used only in `agentic` mode. Ignored in standard mode. |

Use `setMode(EndToEndDubbingRequestPayload::ModeEnum::AGENTIC)` or `ModeEnum::STANDARD`.
`getMode` returns `ModeEnum`; check `modeIsSet` before reading it. `unsetMode`
clears the set flag. Mode uses enum storage plus a set flag, matching the generated
`CreateStreamTTSRequestPayload` enum properties. Both fields are serialized only
when set; a fresh payload omits mode rather than sending a client default.
`toModeEnum` and `fromModeEnum` convert the wire strings. Unknown mode strings,
including empty or uppercase values, throw `std::invalid_argument` during JSON
or multipart parsing, matching the generated enum conversion pattern.

Prompt retains its optional string storage and `setPrompt`, `getPrompt`,
`promptIsSet`, `unsetPrompt` methods, including explicit empty strings.
JSON null leaves either field unset when reading into a fresh model.

Agentic mode requires `target_language` or `target_languages`; missing targets
return HTTP 400 with `invalid_input: Provide \`target_language\` or \`target_languages\`.`
A prompt adds direction such as tone, audience or names to retain. It never
replaces the target language. Do not use a prompt as the only language selection.

See the [Dub API](DubApi.md) and [agentic example](../examples/agentic_dubbing.cpp).
