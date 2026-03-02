#include "CambAIClient.h"
#include <iostream>
#include <string>

using namespace cambai;
using namespace org::openapitools::client::model;

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <API_KEY>" << std::endl;
    return 1;
  }

  std::string apiKey = argv[1];
  CambAIClient client(apiKey);

  // 1. Create Streaming TTS Task
  auto ttsPayload = std::make_shared<CreateStreamTTSRequestPayload>();
  ttsPayload->setText(utility::conversions::to_string_t(
      "Hello from Camb AI C++ SDK Streaming!"));

  // Set Language
  ttsPayload->setLanguage(CreateStreamTTSRequestPayload::LanguageEnum::EN_US);

  ttsPayload->setVoiceId(20303); // Example voice

  // Set Speech Model
  ttsPayload->setSpeechModel(
      CreateStreamTTSRequestPayload::Speech_modelEnum::MARS_8);

  try {
    auto task = client.getTextToSpeechApi()->ttsTtsStreamPost(ttsPayload);
    auto result = task.get(); // Wait for task creation

    std::cout << "Streaming TTS successful!" << std::endl;

  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
