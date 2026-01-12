#include "Parser.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
#include <cctype>

static std::string trim(const std::string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string toLower(const std::string &s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return result;
}

static std::vector<std::string> split(const std::string &s, char delim) {
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std::string item;
    while (std::getline(ss, item, delim)) {
        tokens.push_back(trim(item));
    }
    return tokens;
}

JobDescription parseJobDescription(const std::string &filename) {
    JobDescription job;
    std::ifstream in(filename);

    if (!in) {
        std::cerr << "Error: Cannot open job description file: " << filename << std::endl;
        return job;
    }

    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;

        std::string key = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        std::string keyLower = toLower(key);

        if (keyLower == "title") {
            job.title = value;
        } else if (keyLower == "required skills") {
            job.requiredSkills = split(value, ',');
        } else if (keyLower == "preferred skills") {
            job.preferredSkills = split(value, ',');
        } else if (keyLower == "minimum experience (years)") {
            try { job.minimumExperienceYears = std::stoi(value); }
            catch (...) {}
        } else if (keyLower == "education") {
            job.education = value;
        }
    }

    return job;
}

Candidate parseResume(const std::string &filename) {
    Candidate cand;
    std::ifstream in(filename);

    if (!in) {
        std::cerr << "Error: Cannot open resume file: " << filename << std::endl;
        return cand;
    }

    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;

        std::string key = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        std::string keyLower = toLower(key);

        if (keyLower == "name") {
            cand.name = value;
        } else if (keyLower == "skills") {
            cand.skills = split(value, ',');
        } else if (keyLower == "experience (years)") {
            try { cand.experienceYears = std::stoi(value); }
            catch (...) {}
        } else if (keyLower == "education") {
            cand.education = value;
        }
    }

    return cand;
}

std::vector<Candidate> parseResumesFile(const std::string &filename) {
    std::vector<Candidate> candidates;
    std::ifstream in(filename);

    if (!in) {
        std::cerr << "Error: Cannot open resumes file: " << filename << std::endl;
        return candidates;
    }

    Candidate current;
    std::string line;

    auto hasData = [](const Candidate &c) {
        return !c.name.empty() ||
               !c.skills.empty() ||
               c.experienceYears != 0 ||
               !c.education.empty();
    };

    while (std::getline(in, line)) {
        line = trim(line);

        if (line == "---") {
            if (hasData(current)) {
                candidates.push_back(current);
                current = Candidate{};
            }
            continue;
    }

        if (line.empty()) continue;

        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) continue;

        std::string key = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        std::string keyLower = toLower(key);

        if (keyLower == "name") {
            current.name = value;
        } else if (keyLower == "skills") {
            current.skills = split(value, ',');
        } else if (keyLower == "experience (years)") {
            try { current.experienceYears = std::stoi(value); }
            catch (...) {}
        } else if (keyLower == "education") {
            current.education = value;
        }
    }

    if (hasData(current)) {
        candidates.push_back(current);
    }

    return candidates;
}