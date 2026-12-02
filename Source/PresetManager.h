#pragma once

#include "PluginParameters.h"
#include <juce_audio_processors/juce_audio_processors.h>

// Factory presets: named parameter deltas applied on top of the current
// APVTS state. Applied from the message thread via setValueNotifyingHost,
// so the host sees automation and the audio thread picks the values up
// through the usual lock-free parameter pointers.
class PresetManager {
  public:
    explicit PresetManager(juce::AudioProcessorValueTreeState& s)
        : apvts(s), presets(buildFactoryPresets()) {}

    juce::StringArray names() const {
        juce::StringArray result;
        for (const auto& p : presets)
            result.add(p.name);
        return result;
    }

    void apply(int index) const {
        if (index < 0 || index >= (int)presets.size())
            return;
        for (const auto& [id, raw] : presets[(size_t)index].values) {
            auto* param = apvts.getParameter(id);
            if (param != nullptr)
                param->setValueNotifyingHost(param->convertTo0to1(raw));
        }
    }

  private:
    struct Preset {
        juce::String                                name;
        std::vector<std::pair<juce::String, float>> values; // param ID -> raw value
    };

    // Parameter choice indices: channel mode 0/1/2 = Auto/Manual/Priority,
    // algorithm 0/1 = Gated NOM/Dugan.
    static std::vector<Preset> buildFactoryPresets() {
        std::vector<Preset> presets;

        presets.push_back({"Conference Room (Dugan)",
                           {{"gateThreshold", -45.0f},
                            {"attack", 5.0f},
                            {"release", 150.0f},
                            {"gainRamp", 30.0f},
                            {"maxNOM", 8.0f},
                            {"ch1Mode", 2.0f}, // Priority: chairperson mic
                            {"ch1Priority", 2.0f}}});

        std::vector<std::pair<juce::String, float>> panel;
        for (int ch = 0; ch < 8; ++ch) {
            panel.push_back({juce::String("ch") + juce::String(ch + 1) + "Mode",
                             ch < 4 ? 0.0f : 1.0f}); // panelists Auto, audience Manual
            if (ch >= 4)
                panel.push_back({juce::String("ch") + juce::String(ch + 1) + "ManualGain", -6.0f});
        }
        panel.push_back({"gateThreshold", -45.0f});
        presets.push_back({"Panel Discussion (Dugan)", std::move(panel)});

        presets.push_back({"Podcast (Gated NOM)",
                           {{"algorithm", 0.0f},
                            {"gateThreshold", -50.0f},
                            {"attack", 3.0f},
                            {"release", 200.0f},
                            {"maxNOM", 2.0f}}});

        presets.push_back({"Live Speech (one mic at a time)",
                           {{"algorithm", 0.0f},
                            {"gateThreshold", -40.0f},
                            {"attack", 2.0f},
                            {"release", 300.0f},
                            {"maxNOM", 1.0f}}});

        std::vector<std::pair<juce::String, float>> manual;
        for (int ch = 0; ch < 8; ++ch) {
            manual.push_back({juce::String("ch") + juce::String(ch + 1) + "Mode", 1.0f});
            manual.push_back({juce::String("ch") + juce::String(ch + 1) + "ManualGain", 0.0f});
        }
        presets.push_back({"Manual Pass-Through", std::move(manual)});

        return presets;
    }

    juce::AudioProcessorValueTreeState& apvts;
    std::vector<Preset>                 presets;

    JUCE_DECLARE_NON_COPYABLE(PresetManager)
};
