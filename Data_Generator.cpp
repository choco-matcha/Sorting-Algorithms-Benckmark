#include <bits/stdc++.h>
#include <fstream>
#include <cstdlib>
using namespace std;

// GENERATOR

vector<int> generateRandom(int n) {
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = rand() % 1000000;
    }
    return vec;
}

vector<int> generateSorted(int n) {
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = i;
    }
    return vec;
}

vector<int> generateReverse(int n) {
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = n - i;
    }
    return vec;
}

vector<int> generateDuplicates(int n) {
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = rand() % 10;
    }
    return vec;
}

vector<int> generateAlmostSorted(int n) {
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = i;
    }
    for (int i = 0; i < n / 20; i++) {
        int a = rand() % n;
        int b = rand() % n;
        swap(vec[a], vec[b]);
    }
    return vec;
}

/* WORST CASE FOR std::sort */

vector<int> generateMedianOfThreeKiller(int n) {
    vector<int> vec(n);

    for (int i = 0; i < n; i++) {
        if (i % 2 == 0)
            vec[i] = i / 2;
        else
            vec[i] = n - 1 - i / 2;
    }

    return vec;
}

/* SAVE */

void saveToFile(const vector<int>& vec, const string& filename) {
    ofstream out(filename.c_str());
    if (!out) {
        cout << "Error: cannot open file " << filename << endl;
        return;
    }
    for (int x : vec) {
        out << x << " ";
    }
    out.close();
}

void generateAllInputFiles() {
    vector<int> sizes{10000, 50000, 100000, 150000};

#ifdef _WIN32
    system("mkdir input");
#else
    system("mkdir -p input");
#endif

    for (int i = 0; i < (int)sizes.size(); i++) {
        int n = sizes[i];
        cout << "Generating size: " << n << endl;

        saveToFile(generateRandom(n),       "input/random_" + to_string(n) + ".in");
        saveToFile(generateSorted(n),       "input/sorted_" + to_string(n) + ".in");
        saveToFile(generateReverse(n),      "input/reverse_" + to_string(n) + ".in");
        saveToFile(generateDuplicates(n),   "input/duplicates_" + to_string(n) + ".in");
        saveToFile(generateAlmostSorted(n), "input/almostsorted_" + to_string(n) + ".in");
    }

    // Q4/Q5: n = 1,000,000
    {
        int n = 1000000;
        cout << "Generating size: " << n << " (for Q4/Q5)" << endl;

        saveToFile(generateRandom(n),  "input/random_" + to_string(n) + ".in");
        saveToFile(generateReverse(n), "input/reverse_" + to_string(n) + ".in");
        saveToFile(generateMedianOfThreeKiller(n), "input/mediankiller_" + to_string(n) + ".in");
    }

    cout << "All files generated successfully!" << endl;
}

int main() {
    srand(42);
    generateAllInputFiles();
    return 0;
}
