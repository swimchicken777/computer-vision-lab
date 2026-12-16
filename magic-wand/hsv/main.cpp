#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include <stack>

using namespace cv;
using namespace std;


void to_hsv(const Vec3f& a,Vec3f& hsv){
    float r = a[2];
    float g = a[1];
    float b = a[0];

    float MAX = max(r,max(g,b));
    float MIN = min(r,min(g,b));


    // check h
    if (MIN == MAX){
        hsv[0] = 0;
    }
    else if(MAX == r && g >= b){
        hsv[0] = 60 * ((g - b) / MAX - MIN) + 0;
    }
    else if(MAX == r && g < b){
        hsv[0] = 60 * ((g - b) / MAX - MIN) + 360;
    }
    else if(MAX == g){
        hsv[0] = 60 * ((b - r) / MAX - MIN) + 120;
    }
    else if(MAX == b){
        hsv[0] = 60 * ((r - g) / MAX - MIN) + 240;
    }

    //check s
    if (MAX == 0){
        hsv[1] = 0;
    }
    else{
        hsv[1] = 1 - (MAX - MIN);
    }

    //check v
    hsv[2] = MAX;
}

double similarity(const Vec3b& a,const Vec3b& b){
    //hsv轉換
    Vec3f hsv_a, hsv_b;
    to_hsv(a,hsv_a);
    to_hsv(b,hsv_b);


    double up = hsv_a[0] * hsv_b[0] + hsv_a[1] * hsv_b[1] + hsv_a[2] * hsv_b[2];
    double down_1 = sqrt(hsv_a[0] * hsv_a[0] + hsv_a[1] * hsv_a[1] + hsv_a[2] * hsv_a[2]);
    double down_2 = sqrt(hsv_b[0] * hsv_b[0] + hsv_b[1] * hsv_b[1] + hsv_b[2] * hsv_b[2]);
//    double up = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
//    double down_1 = sqrt(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
//    double down_2 = sqrt(b[0] * b[0] + b[1] * b[1] + b[2] * b[2]);

    return up / (down_1 * down_2);
}

int main() {
    // image input
    string image_name;
    cout << "input your image name : \n";
    getline(cin,image_name);
    Mat image = imread(image_name);
    if (image.empty()){
        cout << "no find the image\n" << endl;
    }
    else{
        cout << "i find the image\n" << endl;
    }

    cout << "=======================notice the image is 2048 * 2048====================" << endl;

    // input origin x,y and connected component
    int x,y,cc;
    cout << "your x is(Recommended settings 1197): " << endl;
    cin >> x;
    cout << "your y is(Recommended settings 1382): " << endl;
    cin >> y;
    cout << "your connected component is: " << endl;
    cin >> cc;

    //define origin color and similarity
    double filter = 0.95;
    const Vec3b seed_color = image.at<Vec3b>(y,x);

    // define null canvas
    Mat output(image.size(),CV_8UC3,Scalar(0,0,0));

    //define stack and push origin point
    stack<Point> origin_stack;
    Point start_point(x,y);
    origin_stack.push(start_point);

    while (!origin_stack.empty()){

        // check now (x,y)...
        Point now_point = origin_stack.top();
        origin_stack.pop();
        int now_x = now_point.x;
        int now_y = now_point.y;

        if (output.at<Vec3b>(now_y, now_x) != Vec3b(0, 0, 0)) {
            continue;
        }

        // check now color and similarity_value
        const Vec3b& now_color = image.at<Vec3b>(now_y,now_x);
        double similarity_value = similarity(seed_color,now_color);

        // update new point and cover black color
        if (similarity_value >= filter){

            output.at<Vec3b>(now_y, now_x) = now_color;
            if (now_x > 0){
                if (abs(now_color[0]-seed_color[0]) <= cc && abs(now_color[1]-seed_color[1]) <= cc && abs(now_color[2]-seed_color[2]) <= cc){
                    origin_stack.push({now_x - 1,now_y});
                }
            }
            if (now_x < image.cols - 1){
                if (abs(now_color[0]-seed_color[0]) <= cc && abs(now_color[1]-seed_color[1]) <= cc && abs(now_color[2]-seed_color[2]) <= cc){
                    origin_stack.push({now_x + 1,now_y});
                }
            }
            if (now_y > 0){
                if (abs(now_color[0]-seed_color[0]) <= cc && abs(now_color[1]-seed_color[1]) <= cc && abs(now_color[2]-seed_color[2]) <= cc){
                    origin_stack.push({now_x,now_y - 1});
                }
            }
            if (now_y < image.rows - 1){
                if (abs(now_color[0]-seed_color[0]) <= cc && abs(now_color[1]-seed_color[1]) <= cc && abs(now_color[2]-seed_color[2]) <= cc){
                    origin_stack.push({now_x,now_y + 1});
                }
            }
        }
    }

    imwrite("output.jpg",output);
    return 0;
}
