#include <iostream>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

struct FileStats {
    size_t count = 0;
    uintmax_t size = 0;
};

bool hasExtension(const fs::path& path, const std::initializer_list<std::string>& exts) {
    std::string ext = path.extension().string();
    for (const auto& e : exts) {
        if (ext == e)
            return true;
    }
    return false;
}

int main(int argc, char* argv[]) {
    setlocale(0, "");
    fs::path directory;

    if (argc >= 2) {
        directory = argv[1];
    }
    else {
        std::string input;
        std::cout << "Введіть шлях до директорії: ";
        std::getline(std::cin, input);
        directory = input;
    }

    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        std::cerr << "Помилка: директорія не існує або шлях некоректний.\n";
        return 1;
    }

    FileStats textFiles, imageFiles, exeFiles, otherFiles;

    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (!entry.is_regular_file())
            continue;

        uintmax_t fileSize = entry.file_size();
        const fs::path& path = entry.path();

        if (hasExtension(path, { ".txt" })) {
            textFiles.count++;
            textFiles.size += fileSize;
        }
        else if (hasExtension(path, { ".jpg", ".png", ".bmp" })) {
            imageFiles.count++;
            imageFiles.size += fileSize;
        }
        else if (hasExtension(path, { ".exe" })) {
            exeFiles.count++;
            exeFiles.size += fileSize;
        }
        else {
            otherFiles.count++;
            otherFiles.size += fileSize;
        }
    }

    std::cout << "\nАналіз директорії: " << directory << "\n\n";

    std::cout << "Текстові файли (.txt)\n";
    std::cout << "Кількість: " << textFiles.count << "\n";
    std::cout << "Розмір: " << textFiles.size << " байт\n\n";

    std::cout << "Зображення (.jpg, .png, .bmp)\n";
    std::cout << "Кількість: " << imageFiles.count << "\n";
    std::cout << "Розмір: " << imageFiles.size << " байт\n\n";

    std::cout << "Виконувані файли (.exe)\n";
    std::cout << "Кількість: " << exeFiles.count << "\n";
    std::cout << "Розмір: " << exeFiles.size << " байт\n\n";

    std::cout << "Інші файли\n";
    std::cout << "Кількість: " << otherFiles.count << "\n";
    std::cout << "Розмір: " << otherFiles.size << " байт\n";

    return 0;
}
