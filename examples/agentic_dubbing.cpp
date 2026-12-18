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

    CambAIClient client(argv[1]);
    auto payload = std::make_shared<EndToEndDubbingRequestPayload>();
    payload->setVideoUrl(utility::conversions::to_string_t("https://example.com/video.mp4"));
    auto source = std::make_shared<Languages>();
    source->setValue(Languages::eLanguages::EN_US);
    payload->setSourceLanguage(source);
    auto target = std::make_shared<Languages>();
    target->setValue(Languages::eLanguages::ES_ES);
    payload->setTargetLanguage(target);
    payload->setMode(EndToEndDubbingRequestPayload::ModeEnum::AGENTIC);
    payload->setPrompt(utility::conversions::to_string_t("Keep the tone formal."));

    try {
        auto task = client.getDubApi()->endToEndDubbingDubPost(payload, boost::none).get();
        auto taskId = task->getTaskId(); // agent_<id>, passed unchanged to the status method.
        std::cout << "Task created: " << utility::conversions::to_utf8string(taskId) << std::endl;
        // Agentic dubs may take minutes. Poll for up to 30 minutes in this example.
        for (int attempt = 0; attempt < 180; ++attempt) {
            auto status = client.getDubApi()->getEndToEndDubbingStatusDubTaskIdGet(taskId, boost::none).get();
            if (status->getStatus()->getValue() == TaskStatus::eTaskStatus::SUCCESS) {
                auto result = client.getDubApi()->getDubbedRunInfoDubResultRunIdGet(status->getRunId()).get();
                std::cout << utility::conversions::to_utf8string(result->toJson().serialize()) << std::endl;
                return 0;
            }
            if (status->getStatus()->getValue() == TaskStatus::eTaskStatus::ERROR) {
                if (status->messageIsSet() && status->getMessage()) {
                    std::cerr << utility::conversions::to_utf8string(status->getMessage()->toJson().serialize()) << std::endl;
                }
                return 1;
            }
            std::this_thread::sleep_for(std::chrono::seconds(10));
        }
        std::cerr << "Polling timed out; resume polling task " << utility::conversions::to_utf8string(taskId) << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
