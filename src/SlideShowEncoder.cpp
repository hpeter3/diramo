/*
 * MOT SlideShow implementation.
 *
 * Protocol implementation heavily inspired by:
 *   Open Digital Radio ODR-PadEnc
 *   https://github.com/Opendigitalradio/ODR-PadEnc
 *
 * ODR-PadEnc is licensed under the GNU General Public License v3 or later.
 * TODO: NOTICE/THIRD-PARTY-NOTICES file for documenting this
*/

#include "SlideShowEncoder.hpp"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <algorithm>
#include <iterator>
#include <string>
#include <utility>

namespace diramo {

namespace {
// TODO
//constexpr std::size_t MAX_SEGMENT_LENGTH = 1013;

// MOT content type
constexpr std::uint8_t MOT_CONTENT_TYPE_IMAGE = 0x02;

// MOT image subtypes
constexpr std::uint16_t MOT_CONTENT_SUBTYPE_JFIF = 0x001;
constexpr std::uint16_t MOT_CONTENT_SUBTYPE_PNG  = 0x003;

constexpr std::uint8_t MOT_PARAMETER_TRIGGER_TIME = 0x05;
constexpr std::uint8_t MOT_PARAMETER_CONTENT_NAME = 0x0C;

// DAB Complete EBU Latin charset, stored in the upper nibble.
constexpr std::uint8_t DAB_CHARSET_COMPLETE_EBU_LATIN = 0x0F;


class MOTHeader {
public:
    MOTHeader(
        std::size_t bodySize,
        std::uint8_t contentType,
        std::uint16_t contentSubtype)
        : m_headerSize(0),
          m_data(7, 0x00)
    {
        // Body size: 28 bits
        m_data[0] = static_cast<std::uint8_t>((bodySize >> 20) & 0xFF);
        m_data[1] = static_cast<std::uint8_t>((bodySize >> 12) & 0xFF);
        m_data[2] = static_cast<std::uint8_t>((bodySize >> 4) & 0xFF);
        m_data[3] = static_cast<std::uint8_t>((bodySize << 4) & 0xF0);

        // Initial header size = 7 bytes
        incrementHeaderSize(m_data.size());

        // Content type
        m_data[5] |= static_cast<std::uint8_t>(
            (contentType << 1) & 0x7E);

        // Content subtype: 9 bits
        m_data[5] |= static_cast<std::uint8_t>(
            (contentSubtype >> 8) & 0x01);

        m_data[6] |= static_cast<std::uint8_t>(
            contentSubtype & 0xFF);
    }

    void addExtension(
        std::uint8_t parameterId,
        const std::uint8_t* data,
        std::size_t size)
    {
        std::uint8_t pli;

        switch (size) {
        case 0:
            pli = 0x00;
            break;

        case 1:
            pli = 0x01;
            break;

        case 4:
            pli = 0x02;
            break;

        default:
            pli = 0x03;
            break;
        }

        if (pli == 0x03) {
            addExtensionVarSize(parameterId, data, size);
        } else {
            addExtensionFixedSize(
                pli,
                parameterId,
                data,
                size);
        }
    }

    const std::vector<std::uint8_t>& data() const {
        return m_data;
    }

private:
    void incrementHeaderSize(std::size_t size) {
        m_headerSize += size;

        m_data[3] &= 0xF0;
        m_data[3] |= static_cast<std::uint8_t>((m_headerSize >> 9) & 0x0F);

        m_data[4] = static_cast<std::uint8_t>((m_headerSize >> 1) & 0xFF);

        m_data[5] &= 0x7F;
        m_data[5] |= static_cast<std::uint8_t>((m_headerSize << 7) & 0x80);
    }

    void addParamHeader(std::uint8_t pli, std::uint8_t parameterId)
    {
        // PLI = 2 bits
        // Parameter ID = 6 bits
        const std::uint8_t header = static_cast<std::uint8_t>(((pli & 0x03U) << 6) | (parameterId & 0x3FU));

        m_data.push_back(header);
    }

    void addExtensionFixedSize(
        std::uint8_t pli,
        std::uint8_t parameterId,
        const std::uint8_t* data,
        std::size_t size)
    {
        addParamHeader(pli, parameterId);

        for (std::size_t i = 0; i < size; ++i)
            m_data.push_back(data[i]);

        incrementHeaderSize(1 + size);
    }

    void addExtensionVarSize(
        std::uint8_t parameterId,
        const std::uint8_t* data,
        std::size_t size)
    {
        addParamHeader(0x03, parameterId);

        // Longer field lengths use 15 instead of 7 bits.
        const bool extendedLength = size > 127;

        if (extendedLength) {
            m_data.push_back(
                static_cast<std::uint8_t>(
                    0x80U | ((size >> 8) & 0x7FU)));

            m_data.push_back(
                static_cast<std::uint8_t>(size & 0xFFU));
        } else {
            m_data.push_back(
                static_cast<std::uint8_t>(size & 0x7FU));
        }

        for (std::size_t i = 0; i < size; ++i)
            m_data.push_back(data[i]);

        incrementHeaderSize(
            1 +
            (extendedLength ? 2 : 1) +
            size);
    }

    std::size_t m_headerSize = 0;
    std::vector<std::uint8_t> m_data;
};
}


MOTObject SlideShowEncoder::encode(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
        throw std::runtime_error(
            "SlideShowEncoder: failed to open image: " + filename);

    const std::istreambuf_iterator<char> begin(file);
    const std::istreambuf_iterator<char> end;
    std::vector<std::uint8_t> image(begin, end);
    if (image.empty())
        throw std::runtime_error(
            "SlideShowEncoder: image is empty: " + filename);

    // Determine image type from magic bytes.
    bool isJpeg =
        image.size() >= 3 &&
        image[0] == 0xFF &&
        image[1] == 0xD8 &&
        image[2] == 0xFF;

    bool isPng =
        image.size() >= 8 &&
        image[0] == 0x89 &&
        image[1] == 0x50 &&
        image[2] == 0x4E &&
        image[3] == 0x47 &&
        image[4] == 0x0D &&
        image[5] == 0x0A &&
        image[6] == 0x1A &&
        image[7] == 0x0A;

    if (!isJpeg && !isPng)
        throw std::runtime_error(
            "SlideShowEncoder: unsupported image format: " + filename);

    const std::uint16_t subtype =
        isJpeg
            ? MOT_CONTENT_SUBTYPE_JFIF
            : MOT_CONTENT_SUBTYPE_PNG;

    MOTHeader header(
        image.size(),
        MOT_CONTENT_TYPE_IMAGE,
        subtype);

    // TriggerTime: NOW.
    // ODR-PadEnc uses four zero bytes here.
    const std::uint8_t triggerTime[4] = {
        0x00, 0x00, 0x00, 0x00
    };

    header.addExtension(
        MOT_PARAMETER_TRIGGER_TIME,
        triggerTime,
        sizeof(triggerTime));

    // ContentName.
    // First byte contains the DAB charset in the upper nibble.
    // For now use 0000.jpg / 0000.png, matching ODR-PadEnc's
    // initial slide naming scheme.
    const std::string contentName =
        isJpeg ? "0000.jpg" : "0000.png";

    std::vector<std::uint8_t> contentNameData;
    contentNameData.reserve(1 + contentName.size());

    contentNameData.push_back(
        static_cast<std::uint8_t>(
            DAB_CHARSET_COMPLETE_EBU_LATIN << 4));

    contentNameData.insert(
        contentNameData.end(),
        contentName.begin(),
        contentName.end());

    header.addExtension(
        MOT_PARAMETER_CONTENT_NAME,
        contentNameData.data(),
        contentNameData.size());

MOTObject result;

result.header = header.data();
result.body = std::move(image);

return result;
}

}