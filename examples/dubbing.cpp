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

    auto payload = std::make_shared<CreateTranslationRequestPayload>(); // Verify DubApi uses this or specialized payload
    // DubApi::createDubDubPost usually takes EndToEndDubbingRequestPayload?
    
    auto dubPayload = std::make_shared<EndToEndDubbingRequestPayload>();
    dubPayload->setVideoUrl(utility::conversions::to_string_t("https://example.com/video.mp4"));
    dubPayload->setSourceLanguage(item_Languages::eLanguages::EN_US);
    
    // Target Languages is list
    // dubPayload->setTargetLanguages(...);
    // Vector of int32 or Languages?
    // Need to check schema for array handling.
    
    try {
        std::cout << "Starting Dubbing..." << std::endl;
        auto task = client.getDubApi()->createDubDubPost(dubPayload);
        auto result = task.get();
        
        utility::string_t taskId = result->getTaskId();
        std::cout << "Task Created. ID: " << utility::conversions::to_utf8string(taskId) << std::endl;
        
        // Polling
         std::cout << "Polling implemented similarly via getDubbingStatusDubbingTaskIdGet" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
