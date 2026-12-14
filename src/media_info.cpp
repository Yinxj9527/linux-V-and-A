#include <iomanip>
#include <iostream>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/error.h>
}

void print_error(const char* action, int error)
{
    char message[AV_ERROR_MAX_STRING_SIZE];
    av_strerror(error, message, sizeof(message));
    std::cerr << action << ": " << message << '\n';
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <media-file>\n";
        return 2;
    }

    AVFormatContext* format = nullptr;
    int result = avformat_open_input(&format, argv[1], nullptr, nullptr);
    if (result < 0) {
        print_error("Cannot open file", result);
        return 1;
    }

    result = avformat_find_stream_info(format, nullptr);
    if (result < 0) {
        print_error("Cannot read stream information", result);
        avformat_close_input(&format);
        return 1;
    }

    std::cout << "File: " << argv[1] << '\n';
    std::cout << "Container: "
              << (format->iformat->long_name ? format->iformat->long_name
                                              : format->iformat->name)
              << '\n';

    if (format->duration != AV_NOPTS_VALUE) {
        std::cout << "Duration: " << std::fixed << std::setprecision(3)
                  << static_cast<double>(format->duration) / AV_TIME_BASE
                  << " seconds\n";
    } else {
        std::cout << "Duration: unknown\n";
    }

    if (format->bit_rate > 0) {
        std::cout << "Bit rate: " << format->bit_rate << " bit/s\n";
    } else {
        std::cout << "Bit rate: unknown\n";
    }

    std::cout << "Streams: " << format->nb_streams << '\n';
    for (unsigned int i = 0; i < format->nb_streams; ++i) {
        const AVCodecParameters* codec = format->streams[i]->codecpar;
        const char* type = av_get_media_type_string(codec->codec_type);
        std::cout << "  #" << i << ": " << (type ? type : "unknown")
                  << ", " << avcodec_get_name(codec->codec_id);

        if (codec->codec_type == AVMEDIA_TYPE_VIDEO) {
            std::cout << ", " << codec->width << " x " << codec->height;
        } else if (codec->codec_type == AVMEDIA_TYPE_AUDIO) {
            std::cout << ", " << codec->sample_rate << " Hz, "
                      << codec->channels << " channel(s)";
        }
        std::cout << '\n';
    }

    avformat_close_input(&format);
    return 0;
}
