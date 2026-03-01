#include "CambAIClient.h"
#include <algorithm>
#include <iostream>

using namespace cambai;
using namespace org::openapitools::client::model;

class BasetenProvider : public ITtsProvider {
public:
  BasetenProvider(const std::string &apiKey, const std::string &marsUrl)
      : m_apiKey(apiKey), m_marsUrl(marsUrl) {}

  void setReferenceAudio(const std::string &refAudio) { m_refAudio = refAudio; }
  void setReferenceLanguage(const std::string &refLang) { m_refLang = refLang; }

  pplx::task<std::shared_ptr<CreateTTSOut>>
  tts(std::shared_ptr<CreateTTSRequestPayload> payload) override {
    // Here you would implement the actual HTTP call to Baseten using m_marsUrl
    // and m_apiKey Mapping 'payload' fields to Baseten's expected JSON format.

    std::cout << "[BasetenProvider] Sending Request to: " << m_marsUrl
              << std::endl;
    std::cout << "[BasetenProvider] Text: "
              << utility::conversions::to_utf8string(payload->getText())
              << std::endl;
    if (!m_refAudio.empty()) {
      std::cout << "[BasetenProvider] Using Reference Audio len: "
                << m_refAudio.length() << std::endl;
    }

    // Simulating async response
    auto res = std::make_shared<CreateTTSOut>();
    res->setTaskId(utility::conversions::to_string_t("baseten-simulated-task"));

    return pplx::task_from_result(res);
  }

private:
  std::string m_apiKey;
  std::string m_marsUrl;
  std::string m_refAudio;
  std::string m_refLang;
};

int main(int argc, char *argv[]) {
  // Initialize standard client
  CambAIClient client("CAMB_KEY");

  // Initialize Baseten Provider
  auto baseten = std::make_shared<BasetenProvider>(
      "BASETEN_KEY", "https://model-url.baseten.co/...");
  baseten->setReferenceAudio("base64_audio_data...");
  Languages refLangObj;
  refLangObj.setValue(Languages::eLanguages::EN_US);
  std::string refLangStr = utility::conversions::to_utf8string(refLangObj);
  std::transform(refLangStr.begin(), refLangStr.end(), refLangStr.begin(),
                 ::tolower);
  std::replace(refLangStr.begin(), refLangStr.end(), '_', '-');
  baseten->setReferenceLanguage(refLangStr);

  // Configure client to use Baseten provider
  client.setTtsProvider(baseten);

  // Use Unified Interface
  auto payload = std::make_shared<CreateTTSRequestPayload>();
  payload->setText(
      utility::conversions::to_string_t("Hello World and my dear friends"));

  auto lang = std::make_shared<Languages>();
  lang->setValue(Languages::eLanguages::EN_US);
  payload->setLanguage(lang);

  payload->setSpeechModel(utility::conversions::to_string_t("mars-flash"));

  try {
    std::cout << "Calling TTS via Client with Baseten Provider..." << std::endl;
    auto task = client.tts()->tts(payload);
    auto result = task.get();

    std::cout << "Result Task ID: "
              << utility::conversions::to_utf8string(result->getTaskId())
              << std::endl;
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
