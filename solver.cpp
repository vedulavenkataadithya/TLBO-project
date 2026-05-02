#include <vector>
#include <functional>
#include <random>
#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace std;

class tlbo {

private:

    int learners;
    int dimensions;
    int iterations;
    bool maximize;
    int mode;

    vector<double> lower;
    vector<double> upper;

    vector<vector<double>> population;
    vector<double> fitness;

    vector<double> best_history;
    vector<int> comp_history;

    mt19937 gen;
    uniform_real_distribution<double> dist;

    int computations;

public:

    tlbo(int l, int d, int i, bool m, vector<double> lo, vector<double> up, int md) {

        learners = l;
        dimensions = d;
        iterations = i;
        maximize = m;
        lower = lo;
        upper = up;
        mode = md;

        random_device rd;
        gen = mt19937(rd());
        dist = uniform_real_distribution<double>(0.0, 1.0);

        population = vector<vector<double>>(learners, vector<double>(dimensions));
        fitness = vector<double>(learners);

        computations = 0;
    }

    double r() {
        return dist(gen);
    }

    double clamp(double x, double l, double u) {

        if (x < l) {
            return l;
        }

        if (x > u) {
            return u;
        }

        return x;
    }

    void init() {

        for (int i = 0; i < learners; i++) {

            for (int j = 0; j < dimensions; j++) {

                double val = lower[j] + r() * (upper[j] - lower[j]);
                population[i][j] = val;
            }
        }
    }

    void evaluate(function<double(vector<double>)> f) {

        for (int i = 0; i < learners; i++) {

            double v = f(population[i]);

            if (isnan(v)) {
                v = 1e9;
            }

            if (isinf(v)) {
                v = 1e9;
            }

            fitness[i] = v;
        }
    }

    int best_index() {

        int best = 0;

        for (int i = 1; i < learners; i++) {

            if (maximize == true) {

                if (fitness[i] > fitness[best]) {
                    best = i;
                }
            }
            else {

                if (fitness[i] < fitness[best]) {
                    best = i;
                }
            }
        }

        return best;
    }

    vector<double> mean_vector() {

        vector<double> mean(dimensions);

        for (int j = 0; j < dimensions; j++) {

            mean[j] = 0;
        }

        for (int i = 0; i < learners; i++) {

            for (int j = 0; j < dimensions; j++) {

                mean[j] = mean[j] + population[i][j];
            }
        }

        for (int j = 0; j < dimensions; j++) {

            mean[j] = mean[j] / learners;
        }

        return mean;
    }

    void teacher_phase(function<double(vector<double>)> f) {

        int teacher = best_index();
        vector<double> mean = mean_vector();

        double tf;

        if (mode == 1) {
            tf = 1.0;
        }
        else {
            if (mode == 2) {
                tf = 2.0;
            }
            else {
                if (r() < 0.5) {
                    tf = 1.0;
                }
                else {
                    tf = 2.0;
                }
            }
        }

        for (int i = 0; i < learners; i++) {

            for (int j = 0; j < dimensions; j++) {

                double change = r() * (population[teacher][j] - tf * mean[j]);

                population[i][j] = population[i][j] + change;

                population[i][j] = clamp(population[i][j], lower[j], upper[j]);
            }

            computations = computations + 1;
        }
    }

    void learner_phase(function<double(vector<double>)> f) {

        for (int i = 0; i < learners; i++) {

            int partner = i + 1;

            if (partner == learners) {
                partner = 0;
            }

            vector<double> new_sol = population[i];

            for (int j = 0; j < dimensions; j++) {

                double rnum = r();

                if (fitness[partner] < fitness[i]) {
                    new_sol[j] = new_sol[j] + rnum * (population[partner][j] - population[i][j]);
                }
                else {
                    if (fitness[partner] > fitness[i]) {
                        new_sol[j] = new_sol[j] - rnum * (population[partner][j] - population[i][j]);
                    }
                }

                new_sol[j] = clamp(new_sol[j], lower[j], upper[j]);
            }

            double new_fit = f(new_sol);

            if (maximize == true) {

                if (new_fit > fitness[i]) {
                    population[i] = new_sol;
                    fitness[i] = new_fit;
                }
            }
            else {

                if (new_fit < fitness[i]) {
                    population[i] = new_sol;
                    fitness[i] = new_fit;
                }
            }

            computations = computations + 1;
        }
    }

    vector<double> run(function<double(vector<double>)> f) {

        init();
        evaluate(f);

        for (int t = 0; t < iterations; t++) {

            teacher_phase(f);
            learner_phase(f);
            evaluate(f);

            int b = best_index();

            best_history.push_back(fitness[b]);
            comp_history.push_back(computations);
        }

        return best_history;
    }

    vector<int> get_comp() {
        return comp_history;
    }
};