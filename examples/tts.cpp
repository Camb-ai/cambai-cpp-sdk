#include "CambAIClient.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace cambai;
using namespace org::openapitools::client::model;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <API_KEY>" << std::endl;
        return 1;
    }

    std::string apiKey = argv[1];
    CambAIClient client(apiKey);

    // 1. Create TTS Task
    auto ttsPayload = std::make_shared<CreateTTSRequestPayload>();
    ttsPayload->setText(utility::conversions::to_string_t("Hello from Camb AI C++ SDK!"));
    ttsPayload->setLanguageId(item_Languages::eLanguages::EN_US); // Using Enum
    ttsPayload->setVoiceId(20303); // Example voice
    // ttsPayload->setSpeechModel? Check fields

    try {
        auto task = client.getTextToSpeechApi()->createTtsTtsPost(ttsPayload);
        auto result = task.get(); // Wait for task creation
        
        std::cout << "TTS Task Created. ID: " << utility::conversions::to_utf8string(result->getTaskId()) << std::endl;
        
        // 2. Poll for completion
        utility::string_t taskId = result->getTaskId();
        bool finished = false;
        
        while (!finished) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            
            auto statusTask = client.getTextToSpeechApi()->getTtsResultTtsTaskIdGet(taskId);
            auto status = statusTask.get();
            
            // detailedStatus? status?
            // Check OrchestratorPipelineResult fields
            // Assuming getStatus() returns string like "SUCCESS", "PENDING"
            
            // For now, let's just print status (need to check model)
             std::cout << "Checking status..." << std::endl;
             
             // TODO: Check actual status field in OrchestratorPipelineResult
             // If success, break
             finished = true; // Temporary break to avoid infinite loop until I check model
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
