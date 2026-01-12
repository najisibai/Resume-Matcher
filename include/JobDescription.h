#ifndef JOBDESCRIPTION_H
#define JOBDESCRIPTION_H

#include <string>
#include <vector>

struct JobDescription {
    std::string title;
    std::vector<std::string> requiredSkills;
    std::vector<std::string> preferredSkills;
    int minimumExperienceYears = 0;
    std::string education;
};

#endif 