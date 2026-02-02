#ifndef CAMBAI_CLIENT_H
#define CAMBAI_CLIENT_H

#include "CppRestOpenAPIClient/ApiClient.h"
#include "CppRestOpenAPIClient/api/TextToSpeechApi.h"
#include "CppRestOpenAPIClient/api/TextToVoiceApi.h"
#include "CppRestOpenAPIClient/api/TextToAudioApi.h"
#include "CppRestOpenAPIClient/api/DubApi.h"
#include "CppRestOpenAPIClient/api/VoiceCloningApi.h"
#include "CppRestOpenAPIClient/model/CreateTTSRequestPayload.h"
#include "CppRestOpenAPIClient/model/CreateTTSOut.h"

#include <memory>
#include <string>

namespace cambai {

using namespace org::openapitools::client::api;
using namespace org::openapitools::client::model;

// Interface for TTS Provider
class ITtsProvider {
public:
    virtual ~ITtsProvider() = default;
    virtual pplx::task<std::shared_ptr<CreateTTSOut>> tts(
        std::shared_ptr<CreateTTSRequestPayload> payload
    ) = 0;
};

// Default Provider implementation
class DefaultTtsProvider : public ITtsProvider {
public:
    DefaultTtsProvider(std::shared_ptr<TextToSpeechApi> api);
    pplx::task<std::shared_ptr<CreateTTSOut>> tts(
        std::shared_ptr<CreateTTSRequestPayload> payload
    ) override;
private:
    std::shared_ptr<TextToSpeechApi> m_api;
};

class CambAIClient {
public:
    CambAIClient(const std::string& apiKey);
    
    void setTtsProvider(std::shared_ptr<ITtsProvider> provider);
    
    // Unified interface support
    std::shared_ptr<ITtsProvider> tts();

    // Raw API Access
    std::shared_ptr<TextToSpeechApi> getTextToSpeechApi();
    std::shared_ptr<TextToVoiceApi> getTextToVoiceApi();
    std::shared_ptr<TextToAudioApi> getTextToAudioApi();
    std::shared_ptr<DubApi> getDubApi();
    std::shared_ptr<VoiceCloningApi> getVoiceCloningApi();

private:
    std::shared_ptr<org::openapitools::client::api::ApiClient> m_apiClient;
    std::shared_ptr<TextToSpeechApi> m_rawTtsApi;
    std::shared_ptr<TextToVoiceApi> m_textToVoiceApi;
    std::shared_ptr<TextToAudioApi> m_textToAudioApi;
    std::shared_ptr<DubApi> m_dubApi;
    std::shared_ptr<VoiceCloningApi> m_voiceCloningApi;
    
    std::shared_ptr<ITtsProvider> m_ttsProvider;
};

}

#endif
