#include <vector>
#include <cstdio>
#include "solver.cpp"

using namespace std;

double objective(vector<double> x) {

    double s = 0;

    for (int i = 0; i < x.size(); i++) {
        s = s + x[i] * x[i] - x[i];
    }

    return s;
}

void run_case(int mode, char name, vector<vector<double>> &out, vector<vector<int>> &comp) {

    vector<double> lb(3);
    vector<double> ub(3);

    for (int i = 0; i < 3; i++) {
        lb[i] = -10;
        ub[i] = 10;
    }

    tlbo model(20, 3, 50, false, lb, ub, mode);

    vector<double> result = model.run(objective);

    vector<int> c = model.get_comp();

    out.push_back(result);
    comp.push_back(c);
}

void plot_all(vector<vector<double>> a,
              vector<vector<double>> b,
              vector<vector<double>> c,
              vector<vector<int>> ca,
              vector<vector<int>> cb,
              vector<vector<int>> cc) {

    FILE *gp = popen("gnuplot", "w");

    fprintf(gp, "set terminal pngcairo size 1000,600\n");

    fprintf(gp, "set output 'convergence.png'\n");
    fprintf(gp, "set title 'convergence comparison'\n");
    fprintf(gp, "set grid\n");

    fprintf(gp, "plot '-' w l t 'tf1', '-' w l t 'tf2', '-' w l t 'random'\n");

    for (int i = 0; i < a[0].size(); i++) {
        fprintf(gp, "%d %lf\n", i, a[0][i]);
    }
    fprintf(gp, "e\n");

    for (int i = 0; i < b[0].size(); i++) {
        fprintf(gp, "%d %lf\n", i, b[0][i]);
    }
    fprintf(gp, "e\n");

    for (int i = 0; i < c[0].size(); i++) {
        fprintf(gp, "%d %lf\n", i, c[0][i]);
    }
    fprintf(gp, "e\n");

    fprintf(gp, "set output 'compute.png'\n");
    fprintf(gp, "set title 'computation vs convergence'\n");

    fprintf(gp, "plot '-' w l t 'tf1', '-' w l t 'tf2', '-' w l t 'random'\n");

    for (int i = 0; i < a[0].size(); i++) {
        fprintf(gp, "%d %d\n", ca[0][i], a[0][i]);
    }
    fprintf(gp, "e\n");

    for (int i = 0; i < b[0].size(); i++) {
        fprintf(gp, "%d %d\n", cb[0][i], b[0][i]);
    }
    fprintf(gp, "e\n");

    for (int i = 0; i < c[0].size(); i++) {
        fprintf(gp, "%d %d\n", cc[0][i], c[0][i]);
    }
    fprintf(gp, "e\n");

    pclose(gp);
}

int main() {

    vector<vector<double>> a, b, c;
    vector<vector<int>> ca, cb, cc;

    run_case(1, 'a', a, ca);
    run_case(2, 'b', b, cb);
    run_case(3, 'c', c, cc);

    plot_all(a, b, c, ca, cb, cc);
}