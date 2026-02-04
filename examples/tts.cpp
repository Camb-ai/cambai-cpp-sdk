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
    
    // Set Language correctly using Enum wrapper
    auto lang = std::make_shared<Languages>();
    lang->setValue(Languages::eLanguages::EN_US);
    ttsPayload->setLanguage(lang);
    
    ttsPayload->setVoiceId(20303); // Example voice

    try {
        // Pass boost::none for optional runId
        auto task = client.getTextToSpeechApi()->createTtsTtsPost(ttsPayload, boost::none);
        auto result = task.get(); // Wait for task creation
        
        std::cout << "TTS Task Created. ID: " << utility::conversions::to_utf8string(result->getTaskId()) << std::endl;
        
        // 2. Poll for completion
        utility::string_t taskId = result->getTaskId();
        bool finished = false;
        
        while (!finished) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            
            // Pass boost::none for optional runId
            auto statusTask = client.getTextToSpeechApi()->getTtsResultTtsTaskIdGet(taskId, boost::none);
            auto statusResult = statusTask.get();
            
            // Checking status from OrchestratorPipelineResult
            if (statusResult->getStatus()) {
                 auto statusEnum = statusResult->getStatus()->getValue();
                 if (statusEnum == TaskStatus::eTaskStatus::SUCCESS) {
                     std::cout << "Task SUCCESS!" << std::endl;
                     finished = true;
                 } else if (statusEnum == TaskStatus::eTaskStatus::ERROR) {
                     std::cout << "Task ERROR!" << std::endl;
                     finished = true;
                 } else {
                     std::cout << "Pending..." << std::endl;
                 }
            }
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
