// Model-only regression tests. No backend or language model calls.
#include "CppRestOpenAPIClient/model/EndToEndDubbingRequestPayload.h"
#include "CppRestOpenAPIClient/model/OrchestratorPipelineResult.h"
#include <stdexcept>
#include <string>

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

    using ModeEnum = EndToEndDubbingRequestPayload::ModeEnum;
    for (const auto mode : {ModeEnum::STANDARD, ModeEnum::AGENTIC}) {
        const auto wire = mode == ModeEnum::STANDARD ? _XPLATSTR("standard") : _XPLATSTR("agentic");
        payload.setMode(mode);
        require(payload.modeIsSet());
        require(payload.getMode() == mode);
        require(payload.fromModeEnum(mode) == wire);
        require(payload.toModeEnum(wire) == mode);
        require(payload.toJson().at(_XPLATSTR("mode")).as_string() == wire);
        require(!payload.toJson().has_field(_XPLATSTR("prompt")));
        EndToEndDubbingRequestPayload jsonMode;
        require(jsonMode.fromJson(payload.toJson()));
        require(jsonMode.modeIsSet() && jsonMode.getMode() == mode);
        auto parts = std::make_shared<MultipartFormData>();
        payload.toMultipart(parts, _XPLATSTR(""));
        utility::string_t multipartWire;
        require(ModelBase::fromHttpContent(parts->getContent(_XPLATSTR("mode")), multipartWire));
        require(multipartWire == wire);
        EndToEndDubbingRequestPayload multipartMode;
        require(multipartMode.fromMultiPart(parts, _XPLATSTR("")));
        require(multipartMode.modeIsSet() && multipartMode.getMode() == mode);
    }
    payload.setMode(ModeEnum::AGENTIC);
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
    auto unsetParts = std::make_shared<MultipartFormData>();
    payload.toMultipart(unsetParts, _XPLATSTR(""));
    require(!unsetParts->hasContent(_XPLATSTR("mode")));

    // Generated enum conversion rejects unknown wire strings with invalid_argument.
    for (const auto& wire : {_XPLATSTR("unknown"), _XPLATSTR(""), _XPLATSTR("STANDARD"), _XPLATSTR("AGENTIC")}) {
        auto invalidJson = web::json::value::object();
        invalidJson[_XPLATSTR("mode")] = web::json::value::string(wire);
        EndToEndDubbingRequestPayload invalid;
        bool rejected = false;
        try {
            invalid.fromJson(invalidJson);
        } catch (const std::invalid_argument& error) {
            rejected = true;
            require(std::string(error.what()) == "Invalid value for conversion to ModeEnum");
        }
        require(rejected && !invalid.modeIsSet());
        require(!invalid.toJson().has_field(_XPLATSTR("mode")));

        auto parts = std::make_shared<MultipartFormData>();
        parts->add(ModelBase::toHttpContent(_XPLATSTR("mode"), utility::string_t(wire)));
        rejected = false;
        try {
            invalid.fromMultiPart(parts, _XPLATSTR(""));
        } catch (const std::invalid_argument& error) {
            rejected = true;
            require(std::string(error.what()) == "Invalid value for conversion to ModeEnum");
        }
        require(rejected && !invalid.modeIsSet());
        require(!invalid.toJson().has_field(_XPLATSTR("mode")));
    }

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
