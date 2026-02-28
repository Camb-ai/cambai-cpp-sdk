# C++ SDK Quickstart

Get started with the Camb.ai C++ SDK in minutes

## Overview

The Camb.ai C++ SDK provides a high-performance interface to integrate text-to-speech into your applications. This quickstart will have you generating speech in under 5 minutes.

## Installation

### Prerequisites

- **CMake** (3.10+)
- **cpprestsdk** (libcpprest-dev)
- **Boost** (libboost-all-dev)
- **OpenSSL** (libssl-dev)

### Installation Steps

1. Clone the repository:

```bash
git clone https://github.com/Camb-ai/cambai-cpp-sdk.git
```

1. Add to your `CMakeLists.txt`:

```cmake
add_subdirectory(cambai-cpp-sdk)
target_link_libraries(your_app PRIVATE CppRestOpenAPIClient)
```

## Authentication

Get your API key from [CAMB.AI Studio](https://studio.camb.ai/) and initialize the client:

```cpp
#include "CambAIClient.h"

cambai::CambAIClient client("your_api_key_here");
```

## Quick Start

### Streaming Text-to-Speech

Generate speech and handle the response stream. This example shows how to initiate the request:

```cpp
#include "CambAIClient.h"
#include <iostream>

using namespace cambai;
using namespace org::openapitools::client::model;

int main() {
    CambAIClient client(getenv("CAMB_API_KEY"));

    auto payload = std::make_shared<CreateStreamTTSRequestPayload>();
    payload->setText(utility::conversions::to_string_t("Hello! Welcome to Camb.ai."));
    payload->setVoiceId(147320);
    
    auto lang = std::make_shared<Languages>();
    lang->setValue(Languages::eLanguages::EN_US);
    payload->setLanguage(lang);
    
    payload->setSpeechModel(utility::conversions::to_string_t("mars-8-flash"));

    try {
        auto task = client.getTextToSpeechApi()->ttsTtsStreamPost(payload);
        auto result = task.get();
        // Result contains the audio data
        std::cout << "Successfully initiated TTS stream." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
```

## Choosing a Model

Camb.ai offers three MARS models optimized for different use cases:

### MARS Flash

```cpp
payload->setSpeechModel(utility::conversions::to_string_t("mars-8-flash"));
```

**Best for**: Real-time voice agents, low-latency applications  
**Sample rate**: 22.05kHz

### MARS Pro

```cpp
payload->setSpeechModel(utility::conversions::to_string_t("mars-8-pro"));
```

**Best for**: Audio production, high-quality content  
**Sample rate**: 48kHz

### MARS Instruct

```cpp
payload->setSpeechModel(utility::conversions::to_string_t("mars-8-instruct"));
payload->setUserInstructions(utility::conversions::to_string_t("Speak in a warm tone"));
```

**Best for**: Fine-grained control over tone and style  
**Sample rate**: 22.05kHz

## Listing Available Voices

Discover available voices for your application:

```cpp
auto task = client.voiceCloning()->listVoicesListVoicesGet();
auto voices = task.get();

for (const auto& voice : voices) {
    std::cout << "ID: " << voice->getId() << ", Name: " << utility::conversions::to_utf8string(voice->getVoiceName()) << std::endl;
}
```

## Language Support

Specify the language using the `Languages` enum wrapper:

```cpp
auto lang = std::make_shared<Languages>();
lang->setValue(Languages::eLanguages::EN_US); // English (US)
payload->setLanguage(lang);

lang->setValue(Languages::eLanguages::ES_ES); // Spanish
payload->setLanguage(lang);
```

## Error Handling

The SDK uses asynchronous tasks (`pplx::task`). Use `.get()` within a `try-catch` block to handle errors:

```cpp
try {
    auto result = client.tts()->ttsTtsStreamPost(payload).get();
} catch (const std::exception& e) {
    std::cerr << "Exception: " << e.what() << std::endl;
}
```

## Using Custom Provider

### Baseten Deployment

Initialize the client with your custom provider implementation. [Baseten Provider Example](https://github.com/Camb-ai/cambai-cpp-sdk/blob/master/examples/baseten_provider_example.cpp)

```cpp
auto baseten = std::make_shared<BasetenProvider>("YOUR_BASETEN_API_KEY", "YOUR_BASETEN_URL");
client.setTtsProvider(baseten);
```

## Next Steps

| | |
| --- | --- |
| **🎙️ Voice Agents** <br> Build real-time voice agents with Pipecat <br> [Learn more](/tutorials/pipecat) | **🔗 LiveKit Integration** <br> Create voice agents with LiveKit <br> [Learn more](/tutorials/livekit) |
| **📄 API Reference** <br> Explore the full TTS API <br> [Learn more](/api-reference/endpoint/create-tts-stream) | **🔊 Voice Library** <br> Browse available voices <br> [Learn more](/api-reference/endpoint/list-voices) |

## Resources

- [GitHub: camb-ai/cambai-cpp-sdk](https://github.com/Camb-ai/cambai-cpp-sdk)
- [SDK Examples](https://github.com/Camb-ai/cambai-cpp-sdk/tree/master/examples)
- [API Reference](https://docs.camb.ai/api-reference/endpoint/create-tts-stream)
