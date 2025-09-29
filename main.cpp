#include <iostream>
#include <vector> 
#include <math.h>
#include <fstream>
#include <string>

std::ofstream myFile;
std::vector<float> X;
std::vector<float> R;
std::vector<float> W;
const int fQ = 1061;
const float lens_radius = 20; // in mm
const float focal_distance = 250; // in mm

const float C4 = -0.048 * 0.525 * 1e-3 * std::pow(3,0.5);
const float C11 = -0.027 * 0.525 * 1e-3 * std::pow(5,0.5);
const float C22 =  -0.006 * 0.525 * 1e-3 * std::pow(7, 0.5);

void clear() {
    X = {};
    R = {}; 
    W = {};
}
void fullX(){ 
    for (int i = 0; i <= fQ; i++) {
        float radius = lens_radius*2*i/fQ - lens_radius;
        X.push_back(radius);
    }
}
void fullW() { 
    for (int i = 0; i <= fQ; i++) {
        float r = std::abs(X[i])/lens_radius;
        float w = C4 * (r*r - 1) + C11 * (6*std::pow(r,4) - 6*std::pow(r,2) + 1);
        // C22 * (20 *std::pow(r,6) - 30*std::pow(r,4) + 12 * std::pow(r,2) - 1);
        W.push_back(w);
        R.push_back(r);
    }
}
float PetzvalDiffernce(float alpha, float x) {
    float xdpd = (focal_distance*std::sin(2*alpha) - x)/std::cos(2*alpha) +x;
    float delta_x = std::tan(2*alpha)*focal_distance - xdpd;
    return delta_x;
}
void vignet(float angle, float distance){ 
    float x_shift = distance * std::tan(2 * angle);
    for (int i = 0; i <= fQ; i ++) {
        if (std::abs(X[i] - x_shift) > lens_radius) {
            R[i] = -1;
            X[i] = -1;
        }
    }
}
void plotR() { 
    for (int i = 0;i <= fQ; i++) {
        if (R[i] == -1) { 
            std::cout << ".";
        }
        else { 
            std::cout << "0";
        }
    }
    std::cout << "\n";
}

float calculate_mean_front(float alpha) { 
    float mean_x = 0;
    int n = 0;
    for (int i = 0;i < fQ; i++) {
        if (W[i+1] != -1 && W[i] != -1 && X[i+1] != -1 && X[i] != -1) {
            float angle_diff = -std::atan((W[i+1] - W[i])/(X[i+1]-X[i]));
            float delta_x = std::tan(2*angle_diff)*focal_distance;
            float delta_x_petzval = -PetzvalDiffernce(alpha + angle_diff, X[i]);
            mean_x += delta_x + delta_x_petzval;
            n++;
        }
    }
    mean_x = mean_x/n;
    return mean_x;
}
void writeFile(float angle, float angle_diff) {
    myFile << angle << " " << angle_diff << "\n";
}

int main() {
    std::vector<int> distances = {200, 500, 700, 1000, 1500};
    for  (int &distance : distances) {
        std::string file_name = std::to_string(distance) + ".txt";
        myFile.open(file_name);
        for (int i = 0; i <= 20; i ++) { 
            clear();
            fullX();
            fullW();
            float angle = 1300*2*i/20 - 1300;
            angle = angle/3600/180*3.14;
            vignet(angle, distance);
            // plotR();
            float angle_diff = std::atan(calculate_mean_front(angle)/focal_distance)/2;
            writeFile(angle * 3600*180/3.14, angle_diff* 3600*180/3.14);
        } 
        myFile.close();
    }
    
    return 0;
}