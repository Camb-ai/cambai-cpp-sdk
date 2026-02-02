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

    auto payload = std::make_shared<CreateTextToVoiceRequestPayload>();
    payload->setText(utility::conversions::to_string_t("A voice prompt description"));
    payload->setGender(std::make_shared<Gender>());
    // payload->getGender()->setValue(Gender::eGender::MALE); // If applicable
    payload->setAge(30);

    try {
        std::cout << "Starting Text-to-Voice..." << std::endl;
        auto task = client.getTextToVoiceApi()->createTextToVoiceTextToVoicePost(payload, boost::none);
        auto result = task.get();
        
        utility::string_t taskId = result->getTaskId();
        std::cout << "Task Created. ID: " << utility::conversions::to_utf8string(taskId) << std::endl;
        
        bool finished = false;
        while (!finished) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            auto statusTask = client.getTextToVoiceApi()->getTextToVoiceStatusTextToVoiceTaskIdGet(taskId, boost::none, boost::none);
            auto statusPipeline = statusTask.get();
            auto statusEnum = statusPipeline->getStatus()->getValue();

            if (statusEnum == TaskStatus::eTaskStatus::SUCCESS) {
                std::cout << "Task SUCCESS!" << std::endl;
                int32_t runId = statusPipeline->getRunId();
                
                auto infoTask = client.getTextToVoiceApi()->getTextToVoiceResultTextToVoiceResultRunIdGet(runId);
                auto info = infoTask.get();
                std::cout << "Result: " << utility::conversions::to_utf8string(info->toJson().serialize()) << std::endl;
                finished = true;
            } else if (statusEnum == TaskStatus::eTaskStatus::ERROR) {
                std::cout << "Task ERROR!" << std::endl;
                finished = true;
            } else {
                 std::cout << "Pending..." << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
