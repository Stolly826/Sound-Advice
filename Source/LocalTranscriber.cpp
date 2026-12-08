#include "LocalTranscriber.h"

#include <juce_audio_basics/juce_audio_basics.h>
#include <whisper.h>
#include <cmath>
#include <limits>
#include <vector>

namespace
{
    constexpr double kWhisperSampleRate = 16000.0;
    constexpr juce::int64 kWhisperModelSize = 77691713;
    // Pin the model revision and size so incomplete or changed downloads are rejected.
    constexpr char kWhisperModelUrl[] =
        "https://huggingface.co/ggerganov/whisper.cpp/resolve/"
        "5359861c739e955e79d9a303bcbc70fb988958b1/ggml-tiny.bin";

    juce::File getWhisperModelFile()
    {
        return juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
            .getChildFile("SoundAdvice").getChildFile("models").getChildFile("ggml-tiny.bin");
    }

    bool isValidWhisperModel(const juce::File& file)
    {
        if (!file.existsAsFile()
            || file.getSize() != kWhisperModelSize)
            return false;

        auto input = file.createInputStream();
        return input != nullptr && input->readInt() == 0x67676d6c;
    }

    juce::Result ensureWhisperModel(const juce::File& modelFile)
    {
        if (isValidWhisperModel(modelFile))
            return juce::Result::ok();

        const auto directoryResult = modelFile.getParentDirectory().createDirectory();
        if (directoryResult.failed())
            return juce::Result::fail("The Whisper model folder could not be created.");

        const auto temporaryFile = modelFile.getSiblingFile(modelFile.getFileName() + ".download");
        if (temporaryFile.existsAsFile() && !temporaryFile.deleteFile())
            return juce::Result::fail("An incomplete Whisper model download could not be removed.");

        int httpStatus = 0;
        const auto options = juce::URL::InputStreamOptions(juce::URL::ParameterHandling::inAddress)
            .withConnectionTimeoutMs(30000)
            .withStatusCode(&httpStatus);
        auto input = juce::URL(kWhisperModelUrl).createInputStream(options);
        if (input == nullptr)
            return juce::Result::fail(
                "The Whisper model could not be downloaded. Check your internet connection and try again.");
        if (httpStatus != 200)
            return juce::Result::fail("The Whisper model download failed (HTTP "
                                      + juce::String(httpStatus) + ").");

        juce::Result transferResult = juce::Result::ok();
        {
            juce::FileOutputStream output(temporaryFile);
            if (!output.openedOk())
                return juce::Result::fail("The Whisper model could not be saved to the app data folder.");

            char buffer[64 * 1024];
            juce::int64 downloadedBytes = 0;
            while (!input->isExhausted())
            {
                const int bytesRead = input->read(buffer, static_cast<int>(sizeof(buffer)));
                if (bytesRead <= 0)
                    break;

                downloadedBytes += bytesRead;
                if (downloadedBytes > kWhisperModelSize)
                {
                    transferResult = juce::Result::fail("The downloaded Whisper model has an unexpected size.");
                    break;
                }

                if (!output.write(buffer, static_cast<size_t>(bytesRead)))
                {
                    transferResult = juce::Result::fail("The Whisper model could not be written to disk.");
                    break;
                }
            }

            output.flush();
            if (transferResult.wasOk() && output.getStatus().failed())
                transferResult = juce::Result::fail("The Whisper model could not be written to disk.");
            if (transferResult.wasOk() && downloadedBytes != kWhisperModelSize)
                transferResult = juce::Result::fail("The downloaded Whisper model is incomplete.");
        }

        if (transferResult.failed())
        {
            temporaryFile.deleteFile();
            return transferResult;
        }

        if (!isValidWhisperModel(temporaryFile))
        {
            temporaryFile.deleteFile();
            return juce::Result::fail("The downloaded Whisper model is incomplete or invalid.");
        }

        if (!temporaryFile.moveFileTo(modelFile))
        {
            temporaryFile.deleteFile();
            return juce::Result::fail("The Whisper model could not be installed in the app data folder.");
        }

        return juce::Result::ok();
    }
}

juce::Result LocalTranscriber::transcribe(const juce::File& audioFile,
                                          juce::String& transcript)
{
    if (!audioFile.existsAsFile())
        return juce::Result::fail("The song's audio file could not be found.");

    const auto modelFile = getWhisperModelFile();
    const auto modelResult = ensureWhisperModel(modelFile);
    if (modelResult.failed())
        return modelResult;

    juce::AudioFormatManager formatManager;
    formatManager.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(audioFile));
    if (!reader)
        return juce::Result::fail("The audio file format is not supported.");

    if (reader->sampleRate <= 0.0 || reader->numChannels == 0
        || reader->lengthInSamples <= 0
        || reader->lengthInSamples > std::numeric_limits<int>::max())
        return juce::Result::fail("The audio file has invalid or unsupported dimensions.");

    const int numSamples = static_cast<int>(reader->lengthInSamples);
    const int numChannels = static_cast<int>(reader->numChannels);
    juce::AudioBuffer<float> source(numChannels, numSamples);
    if (!reader->read(source.getArrayOfWritePointers(), numChannels, 0, numSamples))
        return juce::Result::fail("The audio file could not be decoded.");

    std::vector<float> mono(static_cast<size_t>(numSamples) + 4, 0.0f);
    const float channelScale = 1.0f / static_cast<float>(numChannels);
    for (int channel = 0; channel < numChannels; ++channel)
    {
        const auto* samples = source.getReadPointer(channel);
        for (int i = 0; i < numSamples; ++i)
            mono[static_cast<size_t>(i)] += samples[i] * channelScale;
    }

    const auto outputSamples64 = static_cast<juce::int64>(std::llround(
        static_cast<double>(numSamples) * kWhisperSampleRate / reader->sampleRate));
    if (outputSamples64 <= 0 || outputSamples64 > std::numeric_limits<int>::max())
        return juce::Result::fail("The audio file is too long to transcribe.");

    std::vector<float> resampled(static_cast<size_t>(outputSamples64));
    juce::LagrangeInterpolator resampler;
    resampler.process(reader->sampleRate / kWhisperSampleRate,
                      mono.data(), resampled.data(), static_cast<int>(outputSamples64));

    auto contextParams = whisper_context_default_params();
    contextParams.use_gpu = false;
    std::unique_ptr<whisper_context, decltype(&whisper_free)> context(
        whisper_init_from_file_with_params(modelFile.getFullPathName().toRawUTF8(), contextParams),
        &whisper_free);
    if (!context)
        return juce::Result::fail("Whisper could not load this model. Choose a valid GGML model file.");

    auto params = whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
    params.n_threads = juce::jlimit(1, 8, juce::SystemStats::getNumCpus());
    params.print_realtime = false;
    params.print_progress = false;
    params.print_timestamps = false;
    params.print_special = false;
    params.language = "auto";

    if (whisper_full(context.get(), params, resampled.data(),
                     static_cast<int>(resampled.size())) != 0)
        return juce::Result::fail("Whisper could not transcribe this audio file.");

    transcript.clear();
    for (int i = 0; i < whisper_full_n_segments(context.get()); ++i)
    {
        const auto* segment = whisper_full_get_segment_text(context.get(), i);
        if (segment != nullptr)
        {
            const auto text = juce::String::fromUTF8(segment).trim();
            if (text.isNotEmpty())
            {
                if (transcript.isNotEmpty())
                    transcript << "\n";
                transcript << text;
            }
        }
    }

    if (transcript.isEmpty())
        return juce::Result::fail("Whisper did not detect any speech in this song.");

    return juce::Result::ok();
}
