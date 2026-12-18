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


    auto dubPayload = std::make_shared<EndToEndDubbingRequestPayload>();
    dubPayload->setVideoUrl(utility::conversions::to_string_t("https://example.com/video.mp4"));
    
    auto srcLang = std::make_shared<Languages>();
    srcLang->setValue(Languages::eLanguages::EN_US);
    dubPayload->setSourceLanguage(srcLang);
    
    auto targetLang = std::make_shared<Languages>();
    targetLang->setValue(Languages::eLanguages::ES_ES);
    dubPayload->setTargetLanguage(targetLang);
    // Leave mode and prompt unset to keep the standard pipeline.
    // See agentic_dubbing.cpp for agent-directed dubbing.
    
    try {
        std::cout << "Starting Dubbing..." << std::endl;
        // Correct method name: endToEndDubbingDubPost
        auto task = client.getDubApi()->endToEndDubbingDubPost(dubPayload, boost::none);
        auto result = task.get();
        
        utility::string_t taskId = result->getTaskId();
        std::cout << "Task Created. ID: " << utility::conversions::to_utf8string(taskId) << std::endl;
        
        // Polling
         // Correct method name: getEndToEndDubbingStatusDubTaskIdGet
         // auto statusTask = client.getDubApi()->getEndToEndDubbingStatusDubTaskIdGet(taskId, boost::none);
         std::cout << "Polling implemented similarly via getEndToEndDubbingStatusDubTaskIdGet" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
