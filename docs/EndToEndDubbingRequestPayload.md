# EndToEndDubbingRequestPayload

Request body for `POST /apis/dub`. Existing fields keep their meaning in both modes.

| Field | Type | Description |
| --- | --- | --- |
| mode | optional string | `standard` or `agentic`. The server defaults to `standard` when omitted. |
| prompt | optional string | Additional agent direction, used only in `agentic` mode. Ignored in standard mode. |

Use `setMode`, `getMode`, `modeIsSet`, `unsetMode` and the equivalent `Prompt`
methods. Both fields use optional storage and are serialized only when set,
including when explicitly set to an empty string. JSON null is treated as unset
when reading into a fresh model, consistent with other optional string fields.
Allowed mode values are validated by the server.

Agentic mode requires `target_language` or `target_languages`; missing targets
return HTTP 400 with `invalid_input: Provide \`target_language\` or \`target_languages\`.`
A prompt adds direction such as tone, audience or names to retain. It never
replaces the target language. Do not use a prompt as the only language selection.

See the [Dub API](DubApi.md) and [agentic example](../examples/agentic_dubbing.cpp).
