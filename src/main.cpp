#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

#include "Parser.h"
#include "Matcher.h"
#include "Output.h"

int main() {
    std::cout << "=============================================\n";
    std::cout << "  Resume Parser and Job Matcher System\n";
    std::cout << "=============================================\n\n";

    std::string jobFile;
    std::cout << "Enter job description file name (e.g., job.txt): ";
    std::getline(std::cin, jobFile);

    JobDescription job = parseJobDescription(jobFile);
    if (job.title.empty() && job.requiredSkills.empty()) {
        std::cerr << "Warning: job description seems empty or failed to parse.\n";
    } else {
        std::cout << "\nLoaded job: " << job.title << "\n";
        std::cout << "Required skills: ";
        for (std::size_t i = 0; i < job.requiredSkills.size(); ++i) {
            std::cout << job.requiredSkills[i];
            if (i + 1 < job.requiredSkills.size()) std::cout << ", ";
        }
        std::cout << "\nMinimum experience (years): " << job.minimumExperienceYears << "\n\n";
    }

    std::string resumesFile;
    std::cout << "Enter resumes file name (e.g., resumes.txt): ";
    std::getline(std::cin, resumesFile);

    std::vector<Candidate> candidates = parseResumesFile(resumesFile);
    if (candidates.empty()) {
        std::cerr << "No candidates parsed from file. Exiting.\n";
        return 0;
    }

    for (auto &cand : candidates) {
        computeMatchScore(job, cand);
    }

    std::sort(candidates.begin(), candidates.end(),
              [](const Candidate &a, const Candidate &b) {
                  return a.matchScore > b.matchScore;
              });

    printRankedCandidates(candidates);
    exportToCSV(candidates, "results.csv");

    char choice;
    std::cout << "Results written to results.csv\n";
    std::cout << "Do you want to inspect a candidate in detail? (y/n): ";
    if (std::cin >> choice && (choice == 'y' || choice == 'Y')) {
        while (true) {
            std::cout << "Enter rank number of candidate to inspect (1–"
                      << candidates.size() << ", 0 to exit): ";
            int rank;
            std::cin >> rank;

            if (!std::cin || rank == 0) {
                break;
            }

            if (rank < 1 || static_cast<std::size_t>(rank) > candidates.size()) {
                std::cout << "Invalid rank. Try again.\n";
                continue;
            }

            const Candidate &selected = candidates[rank - 1];
            showCandidateDetails(job, selected);
        }
    }

    std::cout << "Done.\n";
    return 0;
}