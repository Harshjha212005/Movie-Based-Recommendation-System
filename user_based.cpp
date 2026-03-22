#include <bits/stdc++.h>
using namespace std;

// Calculate mean
double mean(vector<int>& ratings) {
    double sum = accumulate(ratings.begin(), ratings.end(), 0);
    return sum / ratings.size();
}

// Calculate covariance
double covariance(vector<int>& r1, vector<int>& r2, double m1, double m2) {
    int n = r1.size();
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (r1[i] - m1) * (r2[i] - m2);
    }
    return sum;
}

// Standard deviation
double s_deviation(vector<int>& ratings, double mean) {
    double sum = 0;
    for (int i = 0; i < ratings.size(); i++) {
        sum += (ratings[i] - mean) * (ratings[i] - mean);
    }
    return sqrt(sum);
}

// User-based collaborative filtering
void userBased(vector<vector<int>>& userMoviesMatrix, int user, int k) {
    int totalUsers = userMoviesMatrix.size();

    double mean_u = mean(userMoviesMatrix[user]);

    vector<pair<double, int>> simVector;

    for (int i = 0; i < totalUsers; i++) {
        if (i == user) continue;

        double mean_v = mean(userMoviesMatrix[i]);

        double cov = covariance(userMoviesMatrix[user], userMoviesMatrix[i], mean_u, mean_v);
        double s1 = s_deviation(userMoviesMatrix[user], mean_u);
        double s2 = s_deviation(userMoviesMatrix[i], mean_v);

        if (s1 == 0 || s2 == 0) continue;

        double similarity = cov / (s1 * s2); 

        simVector.push_back({similarity, i});
    }

    sort(simVector.rbegin(), simVector.rend());

    cout << "Top " << k << " similar users:\n";
    for (int i = 0; i < k && i < simVector.size(); i++) {
        cout << "User " << simVector[i].second 
             << " Similarity: " << simVector[i].first << endl;
    }
}

int main() {
    vector<vector<int>> userMoviesMatrix = {
        {5, 3, 0, 1},
        {4, 0, 0, 1},
        {1, 1, 0, 5},
        {1, 0, 0, 4},
        {0, 1, 5, 4}
    };

    int user = 0;
    int k = 2;

    userBased(userMoviesMatrix, user, k);

    return 0;
}