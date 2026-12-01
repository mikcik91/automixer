#pragma once

#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

// Minimal RIFF WAV reader/writer for the offline CLI tool.
// Reads PCM 16/24/32-bit and IEEE float 32-bit; always writes 32-bit float.
// Multi-channel (N mono channels interleaved) is fully supported.
namespace wav {

struct AudioData {
    int                             sampleRate = 48000;
    std::vector<std::vector<float>> channels; // channels[c][frame]
    int                             numFrames() const {
        return channels.empty() ? 0 : (int)channels[0].size();
    }
};

inline std::uint32_t readU32(const std::uint8_t* p) {
    return (std::uint32_t)p[0] | ((std::uint32_t)p[1] << 8) | ((std::uint32_t)p[2] << 16) |
           ((std::uint32_t)p[3] << 24);
}
inline std::uint16_t readU16(const std::uint8_t* p) {
    return (std::uint16_t)((std::uint16_t)p[0] | ((std::uint16_t)p[1] << 8));
}

inline bool read(const std::string& path, AudioData& out, std::string& error) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        error = "cannot open input file: " + path;
        return false;
    }

    std::uint8_t header[12];
    file.read((char*)header, 12);
    if (!file || std::string((const char*)header, 4) != "RIFF" ||
        std::string((const char*)header + 8, 4) != "WAVE") {
        error = "not a RIFF/WAVE file: " + path;
        return false;
    }

    std::uint16_t             format = 0, numCh = 0, bits = 0;
    std::uint32_t             sampleRate = 0;
    std::vector<std::uint8_t> dataBytes;

    while (file) {
        std::uint8_t chunkHeader[8];
        file.read((char*)chunkHeader, 8);
        if (file.gcount() < 8)
            break;
        const std::string         chunkId((const char*)chunkHeader, 4);
        const std::uint32_t       chunkSize = readU32(chunkHeader + 4);
        std::vector<std::uint8_t> bytes(chunkSize);
        if (chunkSize > 0) {
            file.read((char*)bytes.data(), (std::streamsize)chunkSize);
            if (file.gcount() < (std::streamsize)chunkSize) {
                error = "truncated chunk in " + path;
                return false;
            }
        }
        if (chunkId == "fmt " && chunkSize >= 16) {
            format     = readU16(bytes.data());
            numCh      = readU16(bytes.data() + 2);
            sampleRate = readU32(bytes.data() + 4);
            bits       = readU16(bytes.data() + 14);
        } else if (chunkId == "data") {
            dataBytes = std::move(bytes);
        }
        // Chunks are word-aligned.
        if (chunkSize % 2 != 0)
            file.get();
    }

    if (numCh == 0 || dataBytes.empty()) {
        error = "missing fmt or data chunk in " + path;
        return false;
    }
    const bool isFloat = (format == 3);
    const bool isPcm   = (format == 1);
    if (!(isPcm || isFloat) || (isPcm && bits != 16 && bits != 24 && bits != 32) ||
        (isFloat && bits != 32)) {
        error = "unsupported WAV format (format " + std::to_string(format) + ", " +
                std::to_string(bits) + "-bit): " + path;
        return false;
    }

    const int bytesPerSample = bits / 8;
    const int bytesPerFrame  = bytesPerSample * numCh;
    const int numFrames      = (int)(dataBytes.size() / bytesPerFrame);

    out.sampleRate = (int)sampleRate;
    out.channels.assign(numCh, std::vector<float>(numFrames));
    for (int f = 0; f < numFrames; ++f) {
        const std::uint8_t* frame = dataBytes.data() + f * bytesPerFrame;
        for (int c = 0; c < (int)numCh; ++c) {
            const std::uint8_t* s = frame + c * bytesPerSample;
            if (isFloat) {
                std::uint32_t bits32 = readU32(s);
                float         value;
                static_assert(sizeof(value) == sizeof(bits32));
                std::memcpy(&value, &bits32, sizeof(value));
                out.channels[c][f] = value;
            } else if (bits == 16) {
                out.channels[c][f] = (float)(std::int16_t)readU16(s) / 32768.0f;
            } else if (bits == 24) {
                std::int32_t v =
                    (std::int32_t)s[0] | ((std::int32_t)s[1] << 8) | ((std::int32_t)s[2] << 16);
                if (v & 0x800000)
                    v |= ~0xFFFFFF; // sign-extend
                out.channels[c][f] = (float)v / 8388608.0f;
            } else {
                out.channels[c][f] = (float)(std::int32_t)readU32(s) / 2147483648.0f;
            }
        }
    }
    return true;
}

inline bool write(const std::string& path, const AudioData& audio, std::string& error) {
    std::ofstream file(path, std::ios::binary);
    if (!file) {
        error = "cannot open output file: " + path;
        return false;
    }

    const int     numCh         = (int)audio.channels.size();
    const int     numFrames     = audio.numFrames();
    const int     bytesPerFrame = 4 * numCh;
    std::uint32_t dataSize      = (std::uint32_t)numFrames * bytesPerFrame;

    auto u32 = [](std::uint32_t v) {
        return std::string{(char)(v & 0xFF), (char)((v >> 8) & 0xFF), (char)((v >> 16) & 0xFF),
                           (char)((v >> 24) & 0xFF)};
    };
    auto u16 = [](std::uint16_t v) {
        return std::string{(char)(v & 0xFF), (char)((v >> 8) & 0xFF)};
    };

    file << "RIFF" << u32(36 + dataSize) << "WAVE";
    file << "fmt " << u32(16) << u16(3 /* IEEE float */) << u16((std::uint16_t)numCh)
         << u32((std::uint32_t)audio.sampleRate)
         << u32((std::uint32_t)(audio.sampleRate * bytesPerFrame))
         << u16((std::uint16_t)bytesPerFrame) << u16(32);
    file << "data" << u32(dataSize);

    std::vector<char> frame(bytesPerFrame);
    for (int f = 0; f < numFrames; ++f) {
        for (int c = 0; c < numCh; ++c) {
            float         v = audio.channels[c][f];
            char*         p = frame.data() + c * 4;
            std::uint32_t bits;
            std::memcpy(&bits, &v, 4);
            p[0] = (char)(bits & 0xFF);
            p[1] = (char)((bits >> 8) & 0xFF);
            p[2] = (char)((bits >> 16) & 0xFF);
            p[3] = (char)((bits >> 24) & 0xFF);
        }
        file.write(frame.data(), bytesPerFrame);
    }
    return (bool)file;
}

} // namespace wav
