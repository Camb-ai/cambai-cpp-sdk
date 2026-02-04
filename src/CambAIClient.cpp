#include "CambAIClient.h"

namespace cambai {

DefaultTtsProvider::DefaultTtsProvider(std::shared_ptr<TextToSpeechApi> api)
    : m_api(api) {}

pplx::task<std::shared_ptr<CreateTTSOut>> DefaultTtsProvider::tts(
    std::shared_ptr<CreateTTSRequestPayload> payload
) {
    return m_api->createTtsTtsPost(payload, boost::none);
}

CambAIClient::CambAIClient(const std::string& apiKey) {
    auto config = std::make_shared<ApiConfiguration>();
    config->setBaseUrl(utility::conversions::to_string_t("https://client.camb.ai/apis")); 
    config->setApiKey(utility::conversions::to_string_t("APIKeyHeader"), utility::conversions::to_string_t(apiKey));
    
    m_apiClient = std::make_shared<ApiClient>(config);
    
    m_rawTtsApi = std::make_shared<TextToSpeechApi>(m_apiClient);
    m_textToVoiceApi = std::make_shared<TextToVoiceApi>(m_apiClient);
    m_textToAudioApi = std::make_shared<TextToAudioApi>(m_apiClient);
    m_dubApi = std::make_shared<DubApi>(m_apiClient);
    m_voiceCloningApi = std::make_shared<VoiceCloningApi>(m_apiClient);
    
    // Default provider
    m_ttsProvider = std::make_shared<DefaultTtsProvider>(m_rawTtsApi);
}

void CambAIClient::setTtsProvider(std::shared_ptr<ITtsProvider> provider) {
    m_ttsProvider = provider;
}

std::shared_ptr<ITtsProvider> CambAIClient::tts() {
    return m_ttsProvider;
}

std::shared_ptr<TextToSpeechApi> CambAIClient::getTextToSpeechApi() { return m_rawTtsApi; }
std::shared_ptr<TextToVoiceApi> CambAIClient::getTextToVoiceApi() { return m_textToVoiceApi; }
std::shared_ptr<TextToAudioApi> CambAIClient::getTextToAudioApi() { return m_textToAudioApi; }
std::shared_ptr<DubApi> CambAIClient::getDubApi() { return m_dubApi; }
std::shared_ptr<VoiceCloningApi> CambAIClient::getVoiceCloningApi() { return m_voiceCloningApi; }

}
