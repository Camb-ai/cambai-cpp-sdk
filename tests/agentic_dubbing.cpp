// Model-only regression tests. No backend or language model calls.
#include "CppRestOpenAPIClient/model/EndToEndDubbingRequestPayload.h"
#include "CppRestOpenAPIClient/model/OrchestratorPipelineResult.h"
#include <stdexcept>

using namespace org::openapitools::client;
using namespace org::openapitools::client::model;

static void require(bool condition) {
    if (!condition) {
        throw std::runtime_error("Agentic dubbing regression check failed");
    }
}

int main() {
    EndToEndDubbingRequestPayload payload;
    require(!payload.modeIsSet() && !payload.promptIsSet());
    require(!payload.toJson().has_field(_XPLATSTR("mode")));
    require(!payload.toJson().has_field(_XPLATSTR("prompt")));
    auto omitted = std::make_shared<MultipartFormData>();
    payload.toMultipart(omitted, _XPLATSTR(""));
    require(!omitted->hasContent(_XPLATSTR("mode")));
    require(!omitted->hasContent(_XPLATSTR("prompt")));

    payload.setMode(_XPLATSTR("standard"));
    require(payload.toJson().at(_XPLATSTR("mode")).as_string() == _XPLATSTR("standard"));
    require(!payload.toJson().has_field(_XPLATSTR("prompt")));
    payload.setMode(_XPLATSTR("agentic"));
    payload.setPrompt(utility::conversions::to_string_t("Keep names: García.\nUse a \"formal\" tone."));
    auto json = payload.toJson();
    require(json.at(_XPLATSTR("mode")).as_string() == _XPLATSTR("agentic"));
    require(json.at(_XPLATSTR("prompt")).as_string() == payload.getPrompt());
    EndToEndDubbingRequestPayload decoded;
    require(decoded.fromJson(web::json::value::parse(json.serialize())));
    require(decoded.getMode() == payload.getMode());
    require(decoded.getPrompt() == payload.getPrompt());

    auto multipart = std::make_shared<MultipartFormData>();
    payload.toMultipart(multipart, _XPLATSTR(""));
    EndToEndDubbingRequestPayload multipartDecoded;
    require(multipartDecoded.fromMultiPart(multipart, _XPLATSTR("")));
    require(multipartDecoded.getMode() == payload.getMode());
    require(multipartDecoded.getPrompt() == payload.getPrompt());
    auto prefixed = std::make_shared<MultipartFormData>();
    payload.toMultipart(prefixed, _XPLATSTR("dub"));
    require(prefixed->hasContent(_XPLATSTR("dub.mode")));
    require(prefixed->hasContent(_XPLATSTR("dub.prompt")));

    payload.setPrompt(_XPLATSTR(""));
    require(payload.promptIsSet());
    require(payload.toJson().at(_XPLATSTR("prompt")).as_string().empty());
    payload.unsetMode();
    payload.unsetPrompt();
    require(!payload.modeIsSet() && !payload.promptIsSet());
    require(!payload.toJson().has_field(_XPLATSTR("mode")));
    require(!payload.toJson().has_field(_XPLATSTR("prompt")));
    EndToEndDubbingRequestPayload nulls;
    require(nulls.fromJson(web::json::value::parse(_XPLATSTR("{\"mode\":null,\"prompt\":null}"))));
    require(!nulls.modeIsSet() && !nulls.promptIsSet());

    // Agentic messages were previously discarded by the empty Message model.
    for (const auto& state : {_XPLATSTR("PENDING"), _XPLATSTR("SUCCESS"), _XPLATSTR("ERROR")}) {
        auto response = web::json::value::parse(_XPLATSTR("{\"run_id\":42,\"message\":{\"side\":\"agent\",\"detail\":\"stopped without output\",\"agent\":{\"runs\":[],\"agent\":{\"turnRunning\":false}}}}"));
        response[_XPLATSTR("status")] = web::json::value::string(state);
        OrchestratorPipelineResult status;
        require(status.fromJson(response));
        require(status.getRunId() == 42);
        require(status.getStatus()->toJson() == response.at(_XPLATSTR("status")));
        require(status.getMessage()->toJson() == response.at(_XPLATSTR("message")));
        require(status.toJson().at(_XPLATSTR("message")) == response.at(_XPLATSTR("message")));
    }
    Message message;
    for (const auto& raw : {_XPLATSTR("\"legacy message\""), _XPLATSTR("{}"), _XPLATSTR("{\"side\":null,\"detail\":\"\",\"agent\":{}}"), _XPLATSTR("{\"side\":\"run\",\"detail\":\"render failed\",\"agent\":{}}")}) {
        auto value = web::json::value::parse(raw);
        require(message.fromJson(value));
        require(message.toJson() == value);
    }
    OrchestratorPipelineResult noMessage;
    require(noMessage.fromJson(web::json::value::parse(_XPLATSTR("{\"status\":\"PENDING\",\"message\":null}"))));
    require(!noMessage.messageIsSet());
}
