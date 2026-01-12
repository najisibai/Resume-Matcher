#include "Output.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <vector>
#include <string>
#include <cctype>
#include <set>

void printRankedCandidates(const std::vector<Candidate> &candidates) {
    std::cout << "\n=====================================\n";
    std::cout << " Ranked Candidates\n";
    std::cout << "=====================================\n\n";

    std::cout << std::left << std::setw(3)  << "#"
              << std::left << std::setw(22) << "Name"
              << std::right << std::setw(10) << "Score"
              << std::right << std::setw(16) << "Skill Match (%)"
              << std::right << std::setw(8)  << "Exp(Y)"
              << std::right << std::setw(12) << "Category"
              << "\n";

    std::cout << std::string(80, '-') << "\n";

    int rank = 1;
    for (const auto &cand : candidates) {
        std::cout << std::left << std::setw(3)  << rank
                  << std::left << std::setw(22) << cand.name
                  << std::right << std::setw(9)  << std::fixed << std::setprecision(2) << cand.matchScore
                  << std::right << std::setw(15) << std::fixed << std::setprecision(2) << cand.skillMatchPercent
                  << std::right << std::setw(7)  << cand.experienceYears
                  << std::right << std::setw(12) << cand.matchCategory
                  << "\n";
        rank++;
    }
    std::cout << "\n";
}

void exportToCSV(const std::vector<Candidate> &candidates, const std::string &filename) {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: Unable to write to CSV file: " << filename << "\n";
        return;
    }

    out << "Rank,Name,Score,SkillMatchPercent,ExperienceYears,Category\n";

    int rank = 1;
    for (const auto &cand : candidates) {
        out << rank << ","
            << "\"" << cand.name << "\"" << ","
            << std::fixed << std::setprecision(2) << cand.matchScore << ","
            << std::fixed << std::setprecision(2) << cand.skillMatchPercent << ","
            << cand.experienceYears << ","
            << "\"" << cand.matchCategory << "\""
            << "\n";
        rank++;
    }
}

static std::string toLowerLocalOut(const std::string &s) {
    std::string res = s;
    std::transform(res.begin(), res.end(), res.begin(),
                   [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
    return res;
}

static bool containsCaseInsensitiveOut(const std::vector<std::string> &vec,
                                       const std::string &value) {
    std::string target = toLowerLocalOut(value);
    for (const auto &s : vec) {
        if (toLowerLocalOut(s) == target) return true;
    }
    return false;
}

void showCandidateDetails(const JobDescription &job, const Candidate &candidate) {
    std::vector<std::string> matchedRequired;
    std::vector<std::string> missingRequired;
    std::vector<std::string> matchedPreferred;

    for (const auto &req : job.requiredSkills) {
        if (containsCaseInsensitiveOut(candidate.skills, req)) {
            matchedRequired.push_back(req);
        } else {
            missingRequired.push_back(req);
        }
    }

    for (const auto &pref : job.preferredSkills) {
        if (containsCaseInsensitiveOut(candidate.skills, pref)) {
            matchedPreferred.push_back(pref);
        }
    }

    std::cout << "\n=====================================\n";
    std::cout << " Details for: " << candidate.name << "\n";
    std::cout << "=====================================\n";
    std::cout << "Score: " << std::fixed << std::setprecision(2)
              << candidate.matchScore << " (" << candidate.matchCategory << " match)\n";
    std::cout << "Experience: " << candidate.experienceYears << " year(s)\n";
    std::cout << "Education: " << candidate.education << "\n\n";

    auto printList = [](const std::string &label,
                        const std::vector<std::string> &items) {
        std::cout << label;
        if (items.empty()) {
            std::cout << "None\n";
            return;
        }
        for (std::size_t i = 0; i < items.size(); ++i) {
            std::cout << items[i];
            if (i + 1 < items.size()) std::cout << ", ";
        }
        std::cout << "\n";
    };

    printList("Matched required skills: ", matchedRequired);
    printList("Missing required skills: ", missingRequired);
    printList("Matched preferred skills: ", matchedPreferred);

    std::cout << "\nAll candidate skills: ";
    if (candidate.skills.empty()) {
        std::cout << "None\n";
    } else {
        for (std::size_t i = 0; i < candidate.skills.size(); ++i) {
            std::cout << candidate.skills[i];
            if (i + 1 < candidate.skills.size()) std::cout << ", ";
        }
        std::cout << "\n";
    }
}