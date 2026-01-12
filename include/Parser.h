#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include "JobDescription.h"
#include "Candidate.h"

JobDescription parseJobDescription(const std::string &filename);
Candidate parseResume(const std::string &filename);
std::vector<Candidate> parseResumesFile(const std::string &filename);

#endif // PARSER_H