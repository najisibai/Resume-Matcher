#include "Matcher.h"
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

static std::string trimLocal(const std::string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static std::string toLowerLocal(const std::string &s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return result;
}

static bool containsCaseInsensitiveLocal(const std::vector<std::string> &vec,
                                         const std::string &value)
{
    std::string target = toLowerLocal(trimLocal(value));
    for (const auto &item : vec) {
        if (toLowerLocal(item) == target) return true;
    }
    return false;
}

double computeMatchScore(const JobDescription &job, Candidate &cand) {
    int requiredCount = job.requiredSkills.size();
    int matchedRequired = 0;

    for (const auto &req : job.requiredSkills) {
        if (containsCaseInsensitiveLocal(cand.skills, req)) {
            matchedRequired++;
        }
    }

    double requiredMatchPercent = (requiredCount > 0)
        ? (static_cast<double>(matchedRequired) / requiredCount) * 100.0
        : 0.0;

    int matchedPreferred = 0;
    for (const auto &pref : job.preferredSkills) {
        if (containsCaseInsensitiveLocal(cand.skills, pref)) {
            matchedPreferred++;
        }
    }

    double preferredBonus = std::min(matchedPreferred * 2.0, 100.0);

    double experienceScore = (job.minimumExperienceYears > 0)
        ? std::min((static_cast<double>(cand.experienceYears) /
                    job.minimumExperienceYears) * 100.0, 100.0)
        : 100.0;

    const double skillWeight = 0.70;
    const double experienceWeight = 0.20;
    const double preferredWeight = 0.10;

       double finalScore =
        requiredMatchPercent * skillWeight +
        experienceScore      * experienceWeight +
        preferredBonus       * preferredWeight;

    cand.skillMatchPercent = requiredMatchPercent;
    cand.matchScore = finalScore;

    if (finalScore >= 80.0) {
        cand.matchCategory = "Strong";
    } else if (finalScore >= 50.0) {
        cand.matchCategory = "Medium";
    } else {
        cand.matchCategory = "Weak";
    }

    return finalScore;
}