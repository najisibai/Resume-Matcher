#ifndef CANDIDATE_H
#define CANDIDATE_H

#include <string>
#include <vector>

struct Candidate {
    std::string name;
    std::vector<std::string> skills;
    int experienceYears = 0;
    std::string education;

    double matchScore = 0.0;
    double skillMatchPercent = 0.0;

    std::string matchCategory; 

};

#endif // CANDIDATE_H