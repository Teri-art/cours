#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <stdexcept>
#include <cctype>
#include <algorithm>

static inline std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace((unsigned char)s[start])) start++;
    size_t end = s.size();
    while (end > start && std::isspace((unsigned char)s[end - 1])) end--;
    return s.substr(start, end - start);
}


class ini_parser {
private:
    std::map<std::string, std::map<std::string, std::string>> data; 

public:
    explicit ini_parser(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open file: " + filename);
        }

        std::string line;
        std::string current_section;
        int line_number = 0;

        while (std::getline(file, line)) {
            line_number++;
            
            size_t pos_comment = line.find(';');
            if (pos_comment != std::string::npos) {
                line = line.substr(0, pos_comment);
            }

            line = trim(line);
            if (line.empty()) continue;

           
            if (line.front() == '[' && line.back() == ']') {
                current_section = trim(line.substr(1, line.size() - 2));
                if (current_section.empty()) {
                    throw std::runtime_error("Empty section name on line " + std::to_string(line_number));
                }
                continue;
            }

           
            size_t pos_eq = line.find('=');
            if (pos_eq == std::string::npos) {
                throw std::runtime_error("Incorrect string (no '=') on line " + std::to_string(line_number));
            }

            std::string key = trim(line.substr(0, pos_eq));
            std::string value = trim(line.substr(pos_eq + 1));

            if (key.empty()) {
                throw std::runtime_error("Empty variable name on line" + std::to_string(line_number));
            }

            data[current_section][key] = value;
        }
    }

    template<typename T>
    T get_value(const std::string& section_and_key) const {
      
        size_t dot = section_and_key.find('.');
        if (dot == std::string::npos) {
            throw std::runtime_error("Invalid request format, Section.key required");
        }
        std::string section = section_and_key.substr(0, dot);
        std::string key = section_and_key.substr(dot + 1);

        auto it_sec = data.find(section);
        if (it_sec == data.end()) {
            throw std::runtime_error("Section '" + section + "' not found");
        }

        auto it_key = it_sec->second.find(key);
        if (it_key == it_sec->second.end()) {
         
            std::ostringstream oss;
            oss << "Variable '" << key << "' not found in the section '" << section << "'. Available variables: ";
            for (auto& kv : it_sec->second) {
                oss << kv.first << " ";
            }
            throw std::runtime_error(oss.str());
        }

        std::istringstream iss(it_key->second);
        T result{};
        if (!(iss >> result)) {
            throw std::runtime_error("Failed to convert value '" + it_key->second + "'");
        }
        return result;
    }

    template<>
    std::string get_value<std::string>(const std::string& section_and_key) const {
        size_t dot = section_and_key.find('.');
        if (dot == std::string::npos) {
            throw std::runtime_error("Invalid request format, Section.key required");
        }
        std::string section = section_and_key.substr(0, dot);
        std::string key = section_and_key.substr(dot + 1);

        auto it_sec = data.find(section);
        if (it_sec == data.end()) {
            throw std::runtime_error("Section '" + section + "' not found");
        }

        auto it_key = it_sec->second.find(key);
        if (it_key == it_sec->second.end()) {
            std::ostringstream oss;
            oss << "Variable '" << key << "' not found in the section  '" << section << "'. Available variables: ";
            for (auto& kv : it_sec->second) {
                oss << kv.first << " ";
            }
            throw std::runtime_error(oss.str());
        }
        return it_key->second;
    }
};

int main() {
    try {
        ini_parser parser("config.ini");

        int v1 = parser.get_value<int>("Section1.var1");
        std::string v2 = parser.get_value<std::string>("Section1.var2");
        double v3 = parser.get_value<double>("Section1.var1"); 

        std::cout << "Section1.var1 = " << v1 << std::endl;
        std::cout << "Section1.var2 = " << v2 << std::endl;
        std::cout << "Section1.var1 as double = " << v3 << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
    }
}
