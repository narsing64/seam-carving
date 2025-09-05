#include <opencv2/opencv.hpp>
#include <iostream>
using namespace cv;
using namespace std;

Mat calculateEnergy(Mat &img){
    int rows = img.rows;
    int cols = img.cols;
    Vec3b left;
    Vec3b right;
    Vec3b up;
    Vec3b down;
    Mat energy(rows, cols, CV_32F, Scalar(0));
    for(int i = 0;i<rows;i++){
        for(int j = 0;j<cols;j++){
            if(i==0){
              if(j==0){
            left  = img.at<Vec3b>(i, cols - 1);
            right = img.at<Vec3b>(i, j + 1);
            
                }
                else if(j==cols-1){
                    left = img.at<Vec3b>(i,j-1);
                    right = img.at<Vec3b>(i,0);
                }
                else{
             left = img.at<Vec3b>(i,j-1);
             right = img.at<Vec3b>(i,j+1);
                }
             up    = img.at<Vec3b>(rows - 1, j);
             down  = img.at<Vec3b>(i + 1, j);
            }

            else if(j==0){
                if(i == rows-1){
                    up = img.at<Vec3b>(i-1,j);
                    down = img.at<Vec3b>(0,j);
                }
                else{
                    up = img.at<Vec3b>(i-1,j);
                    down = img.at<Vec3b>(i+1,j);
                }
                left  = img.at<Vec3b>(i, cols - 1);
                right = img.at<Vec3b>(i, j + 1);
                
            }
            else if (j==cols-1){
                if(i==rows-1){
                    up = img.at<Vec3b>(i-1,j);
                    down = img.at<Vec3b>(0,j);
                }
                left  = img.at<Vec3b>(i, j- 1);
                right = img.at<Vec3b>(i, 0);
                
            }
            else if (i == rows-1){
               left  = img.at<Vec3b>(i, j - 1);
             right = img.at<Vec3b>(i, j + 1);
             up    = img.at<Vec3b>(i - 1, j);
             down  = img.at<Vec3b>(0, j);
            }
            else{
             left  = img.at<Vec3b>(i, j - 1);
             right = img.at<Vec3b>(i, j + 1);
             up    = img.at<Vec3b>(i - 1, j);
             down  = img.at<Vec3b>(i + 1, j);
            }
             int dy = (down[0] - up[0])*(down[0] - up[0])+(down[1] - up[1])*(down[1] - up[1])+(down[2] - up[2])*(down[2] - up[2]);
             int dx = (right[0] - left[0])*(right[0] - left[0])+(right[1] - left[1])*(right[1] - left[1])+(right[2] - left[2])*(right[2] - left[2]);
            float eval =  sqrt(dx +  dy);
            energy.at<float>(i, j) = eval;
        }
    }
    return energy;

}

Mat verMinEnergy(Mat &energy){

    int rows = energy.rows;
    int cols = energy.cols;

    
    Mat dp(rows, cols, CV_32F, Scalar(0));

    
    for(int j = 0; j < cols; j++){
        dp.at<float>(0,j) = energy.at<float>(0,j);
    }


    for(int i = 1; i < rows; i++){
        for(int j = 0; j < cols; j++){
            float mini;
            if(j == 0){
                mini = min(dp.at<float>(i-1,j), dp.at<float>(i-1,j+1));
            }
            else if(j == cols-1){
                mini = min(dp.at<float>(i-1,j), dp.at<float>(i-1,j-1));
            }
            else{
                mini = min(dp.at<float>(i-1,j),
                          min(dp.at<float>(i-1,j-1), dp.at<float>(i-1,j+1)));
            }

            dp.at<float>(i,j) = energy.at<float>(i,j) + mini;
        }
    }

    return dp;
}
int* findvseam(Mat &dp){
    int rows = dp.rows;
    int cols = dp.cols;
    int* vseam = new int[rows]; 
    
    int j = 0;
    float mini = dp.at<float>(rows-1, 0);
    for(int i = 1; i < cols; i++){
        if(dp.at<float>(rows-1, i) < mini){
            mini = dp.at<float>(rows-1, i);
            j = i;
        }
    }
    vseam[rows-1] = j;

    int minicol = j;
    for(int i = rows-1; i > 0; i--){
    
        float minival = dp.at<float>(i-1, j);

        if(j > 0 && dp.at<float>(i-1, j-1) < minival){
            minival = dp.at<float>(i-1, j-1);
            minicol = j-1;
        }
        if(j < cols-1 && dp.at<float>(i-1, j+1) < minival){
            minival = dp.at<float>(i-1, j+1);
            minicol = j+1;
        }
        j = minicol;
        vseam[i-1] = j;
    }
    return vseam;
}

Mat removevSeam(Mat &img, int seam[]){
    int m = img.rows;
    int n = img.cols;
    Mat finalImage(m, n - 1, CV_8UC3);

    for(int i = 0; i < m; i++){
        int ind = 0;
        for(int j = 0; j < n; j++){
            if(j == seam[i]) continue;  
            finalImage.at<Vec3b>(i, ind) = img.at<Vec3b>(i, j);
            ind++;
        }
    }
    return finalImage;
}
Mat horMinEnergy(Mat &energy){
    int rows = energy.rows;
    int cols = energy.cols;
    Mat dp(rows, cols, CV_32F, Scalar(0));

    
    for(int i = 0; i < rows; i++){
        dp.at<float>(i, 0) = energy.at<float>(i, 0);
    }

    for(int j = 1; j < cols; j++){
        for(int i = 0; i < rows; i++){
            float mini;

            if(i == 0){ 
                mini = min(dp.at<float>(i, j-1), dp.at<float>(i+1, j-1));
            }
            else if(i == rows-1){ 
                mini = min(dp.at<float>(i-1, j-1), dp.at<float>(i, j-1));
            }
            else{ 
                mini = min(dp.at<float>(i-1, j-1), min(dp.at<float>(i, j-1), dp.at<float>(i+1, j-1)));
            }

            dp.at<float>(i, j) = energy.at<float>(i, j) + mini;
        }
    }

    return dp;
}

int* findhseam(Mat &dp){
    int rows = dp.rows;
    int cols = dp.cols;
    int* hseam = new int[cols]; 
    
    int r = 0;
    float mini = dp.at<float>(0, cols-1);
    for(int i = 1; i < rows; i++){
        if(dp.at<float>(i, cols-1) < mini){
            mini = dp.at<float>(i, cols-1);
            r = i;
        }
    }
    hseam[cols-1] = r;

    int i = r;
    for(int j = cols-1; j > 0; j--){
        int minrow = i;
        float minival = dp.at<float>(i, j-1);

        if(i > 0 && dp.at<float>(i-1, j-1) < minival){
            minival = dp.at<float>(i-1, j-1);
            minrow = i-1;
        }
        if(i < rows-1 && dp.at<float>(i+1, j-1) < minival){
            minival = dp.at<float>(i+1, j-1);
            minrow = i+1;
        }
        i = minrow;
        hseam[j-1] = i;
    }
    return hseam;
}
Mat removehSeam(Mat &img, int seam[]){
    int m = img.rows;
    int n = img.cols;
    Mat finalImage(m-1, n, CV_8UC3);

    for(int j = 0; j < n; j++){  
        int ind = 0;
        for(int i = 0; i < m; i++){  
            if(i == seam[j]) continue;  
            finalImage.at<Vec3b>(ind, j) = img.at<Vec3b>(i, j);
            ind++;
        }
    }

    return finalImage;
}

int main(){

    cout<<"Enter the image path : \n";
    string path;
    
    cin>>path;

    Mat img = imread(path);
    cout<<"Image size was : "<<img.size()<<endl;
    cout<<"Enter size less than this \n";
    if(img.empty()){
        cout<<"Error in Loading the image.\n";
        return -1;
    }
int width,height;
cin>>width>>height;
if(width>img.cols||height>img.rows){
cout<<"Invalid pixel sizes\n";
return -1;
}
int a = img.rows-height;
int b = img.cols-width;
Mat energy;
while((a!=0)||(b!=0)) {
    if(b!=0){
    energy = calculateEnergy(img);
    Mat vdp = verMinEnergy(energy);
    int* vseam = findvseam(vdp);
    Mat vseamp = img.clone();
    for(int i = 0; i < vseamp.rows; i++) {
    int j = vseam[i];  
    vseamp.at<Vec3b>(i, j) = Vec3b(0, 0, 255);  
}
    imshow("resized image",vseamp);
    waitKey(10);
    img = removevSeam(img, vseam); 
    b--;
    }
    if(a!=0){
    energy = calculateEnergy(img);
    Mat hdp = horMinEnergy(energy);
    int* hseam = findhseam(hdp);
    Mat hseamp = img.clone();
     for(int i = 0; i < hseamp.cols; i++) {
    int j = hseam[i];  
    hseamp.at<Vec3b>(j, i) = Vec3b(0, 0, 255);  
}
imshow("resized image",hseamp);
waitKey(10);
    img = removehSeam(img,hseam);
    a--;
    }
    imshow("resized image", img);
    waitKey(10);
}
imwrite("Resized Image.jpg", img);


waitKey(0);
return 0;
}   