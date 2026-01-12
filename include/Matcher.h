#ifndef MATCHER_H
#define MATCHER_H

#include "JobDescription.h"
#include "Candidate.h"


double computeMatchScore(const JobDescription &job, Candidate &cand);

#endif 