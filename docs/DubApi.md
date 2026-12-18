# DubApi

## Create a dub

`endToEndDubbingDubPost(payload, boost::none)` calls `POST /apis/dub`.
The [request model](EndToEndDubbingRequestPayload.md) accepts optional `mode`
and `prompt`. Omit mode or set `EndToEndDubbingRequestPayload::ModeEnum::STANDARD`
to keep the existing pipeline. Set `ModeEnum::AGENTIC` for the `agentic` wire value.
An AI dubbing agent then creates the project, translates, voices,
reviews its takes and renders. All existing request options keep their meaning.
A target language is required in agentic mode. The optional prompt adds direction
and is ignored in standard mode.

The response is unchanged, with a `task_id`. Agentic task IDs start with `agent_`.

## Poll status

`getEndToEndDubbingStatusDubTaskIdGet(taskId, boost::none)` calls
`GET /apis/dub/{task_id}`. Pass the complete ID, including `agent_`.
Agentic dubs may take minutes even for short clips; poll until a terminal status.

- `PENDING`: the agent or run is working.
- `SUCCESS`: every requested language has a final render.
- `ERROR`: the task failed or stopped without all requested renders.

`run_id` appears once the agent creates the run. Status still includes
`status`, `run_id`, `exception_reason` and `message`. For agentic tasks,
`message` is an object containing `side`, `detail` and `agent`. `side` is
`agent`, `run` or null; `agent` contains the agent status. Access the complete
JSON with `status->getMessage()->toJson()` after checking `messageIsSet()`
and the pointer. The Message wrapper preserves arbitrary JSON, including
legacy strings, without changing the status accessor types.

## Fetch results

On success, call `getDubbedRunInfoDubResultRunIdGet(runId)` for
`GET /apis/dub-result/{run_id}`. This endpoint is unchanged.

See the [agentic example](../examples/agentic_dubbing.cpp).
Backend production rollout is pending; SDK release must wait for it.
