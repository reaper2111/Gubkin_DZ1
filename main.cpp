#include "Participants.h"
#include "DataSetRegister.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;
const Participant algorithms[] = {participant_1, participant_2, participant_3, participant_4, participant_5};

// Создание тестового графа и проверка ответов не входят в измеряемый участок.
// Каждый вызов алгоритма заново создаёт свою остаточную сеть.
double Measure(Participant algorithm, const DataSet& ds, int repeats) {
    vector<long long> results(repeats);
    auto start = Clock::now();
    for (int i = 0; i < repeats; ++i)
        results[i] = algorithm(ds.graph, ds.source, ds.sink);
    auto stop = Clock::now();
    for (long long result : results)
        if (result != ds.expected) throw runtime_error("Wrong result: " + ds.name);
    return chrono::duration<double, milli>(stop - start).count() / repeats;
}

int main() {
#ifndef NDEBUG
    cerr << "Use Release configuration for timing.\n";
    return 1;
#endif
    try {
        ofstream checks("correctness.tsv"), raw("timing_samples.tsv"), summary("release.txt");
        if (!checks || !raw || !summary) throw runtime_error("Cannot open output files");
        checks << "dataset\talgorithm\texpected\tactual\n";
        auto small = GenerateDataSets();
        vector<DataSet> tests;
        while (!small.empty()) { tests.push_back(small.top()); small.pop(); }
        for (const auto& ds : tests) {
            for (int a = 0; a < 5; ++a) {
                auto result = algorithms[a](ds.graph, ds.source, ds.sink);
                checks << ds.name << "\tparticipant_" << a + 1 << '\t' << ds.expected << '\t' << result << '\n';
                if (result != ds.expected) throw runtime_error("Wrong result: " + ds.name);
            }
        }
        cout << "Correctness: " << tests.size() * 5 << "/" << tests.size() * 5 << " OK\n";
        raw << "dataset\talgorithm\tsample\tbatch_calls\tms_per_call\n" << fixed << setprecision(9);
        summary << "dataset\tvertices\tedges\talgorithm\texpected\tactual\ttime_ms\tmin_ms\tmax_ms\tbatch_calls\tsamples\n";
        summary << fixed << setprecision(9);
        for (const auto& ds : tests) {
            int batch[5];
            vector<double> samples[5];
            for (int a = 0; a < 5; ++a) {
                for (int w = 0; w < 3; ++w) Measure(algorithms[a], ds, 1);
                double t = Measure(algorithms[a], ds, 1);
                batch[a] = max(1, min(20000, static_cast<int>(10.0 / max(t, 0.0001))));
            }
            for (int sample = 0; sample < 21; ++sample) {
                // Меняем порядок, чтобы один участник не был постоянно первым.
                for (int offset = 0; offset < 5; ++offset) {
                    int a = (sample + offset) % 5;
                    double t = Measure(algorithms[a], ds, batch[a]);
                    samples[a].push_back(t);
                    raw << ds.name << "\tparticipant_" << a + 1 << '\t' << sample + 1 << '\t' << batch[a] << '\t' << t << '\n';
                }
            }
            for (int a = 0; a < 5; ++a) {
                sort(samples[a].begin(), samples[a].end());
                summary << ds.name << '\t' << ds.graph.n << '\t' << ds.graph.edges.size()
                        << "\tparticipant_" << a + 1 << '\t' << ds.expected << '\t' << ds.expected
                        << '\t' << samples[a][10] << '\t' << samples[a].front() << '\t' << samples[a].back()
                        << '\t' << batch[a] << "\t21\n";
            }
            cout << ds.name << ": OK\n";
        }
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}
