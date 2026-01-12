#ifndef OUTPUT_H
#define OUTPUT_H

#include <vector>
#include <string>
#include "Candidate.h"
#include "JobDescription.h"

void printRankedCandidates(const std::vector<Candidate> &candidates);
void exportToCSV(const std::vector<Candidate> &candidates, const std::string &filename);
void showCandidateDetails(const JobDescription &job, const Candidate &candidate);

#endif // OUTPUT_H