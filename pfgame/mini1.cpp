#include <iostream>
#include<fstream>
#include<string>
#include<vector>

using namespace std;

struct ImageV {
    vector < vector<int>> ImageData;
    int Columns, Rows, MaxGray;
    string ImageFile;
    string Comment;
    bool ImageLoaded;
    bool ImageModified;

    int loadImage(string ImageName) {
        // Try to open the file for reading data
        ifstream FCIN(ImageName);
        if (!FCIN.is_open())
            return -1;

        string MagicNumber;
        // Read Magic Number and check format
        getline(FCIN, MagicNumber);
        if (MagicNumber != "P2") {
            FCIN.close();
            return -2;
        }

        // Read and Save Existing Optional Comment
        if (FCIN.peek() == '#')
            getline(FCIN, Comment);

        //Read cols, rows and max maxGray _Create_lock_level_ information
        FCIN >> Columns >> Rows >> MaxGray;

        // Create a dynamic 2D array using vector
        ImageData = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                FCIN >> ImageData[r][c];
        // Check if entire image has been loaded
        if (FCIN.fail())
            return -3;

        FCIN.close();
        ImageFile = ImageName;
        ImageLoaded = true;
        ImageModified = false;
        return 0;
    }

    int saveImage(string FileName) {
        if (!ImageLoaded)
            return -2;
        // Open File
        ofstream FCOUT(FileName);

        if (!FCOUT.is_open())
            return -1;
        // Write Magic number, Comment, Cols, Rows and Max Gray level in the PGM file
        FCOUT << "P2\n# Image created by a C++ program\n"
            << Columns << " " << Rows << endl << MaxGray << endl;
        //Write Data in Files
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++)
                FCOUT << ImageData[r][c] << " ";
            FCOUT << endl;
        }
        //Close File
        FCOUT.close();
        ImageModified = false;
        return 0;
    }

    int saveImage() {
        //Default Save Image: Overwrite the Source File
        return saveImage(ImageFile);
    }

    // A Useful function to check if the given row and coluns are within range

    bool InRange(int r, int c) {
        if (0 <= r && r < Rows && 0 < c && c < Columns)
            return true;
        return false;
    }

    void Negative() {
        // Compute Negative of the image
        // i.e. reverse intensity level 

        return;
    }

    void ChangeB(double Mul = 1, int Add = 0) {
        // Change brightness intensity using a multiplicative and additive Factor
        // so new value is Mul * Old Value  + Add

        return;
    }

    void RotateFull(double theta) {
        // Rotate the entire image using inverse mapping 
        // Make sure the entire image remains within the view after rotation
    }

    void RotateClip(double theta) {
        // Rotate the entire image using inverse mapping 
        // Clip the image if not in range

        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);

        vector<vector<int>> I = vector<vector<int>>(Rows + 1, vector<int>(Columns + 1));

        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                int nr = r * ct - c * st;
                int nc = r * st + c * ct;
                if (InRange(nr, nc))
                    I[r][c] = ImageData[nr][nc];
            }
        }
        ImageData = I;
        return;
    }

    void StretchContrast() {
        // In linear contrast streatching the new intensity value is computed using fornula
        // MaxGray * (OldValue - MinVlaue)/(MaxValue - MinValue)
        //MinValue/MaxValue if overall minimum/maximum value in the entire image

        return;
    }

    void VFlip() {
        // Filp the image so that new image is reflection in the y-axis (columns) direction

    }

    void HFlip() {
        // Filp the image so that new image is reflection in the x-axis (rows) direction

        return;
    }

    void Crop(int Left, int Top, int Right, int bottom) {
        // modify the image data so that it is croped part of the image

    }

    void Scale(double Ratio) {
        // Calculate new rows and columns and call the resize function

    }

    void Resize(int NR, int NC) {
        // Resize the image so that it has given number of rows (NR) and columns(NC)   
        // Using the reverse mapping from the target image to source

        double RRatio = Rows / (double)NR, CRatio = Columns / (double)NC;

        vector<vector<int>> I = vector<vector<int>>(NR + 1, vector<int>(NC + 1));

        for (int r = 0; r < NR; r++)
            for (int c = 0; c < NC; c++) {
                int R = r * RRatio, C = c * CRatio;
                if (InRange(R, C))
                    I[r][c] = ImageData[R][C];
            }

        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
    }

    void Threshold(int T) {
        // Apply a threshold so that intensity value greater than threshold 
        // is set to MaxGray and intensity less than or equal to threshold becoms 0
        // i.e. Image becomes binary (Two intensity levels only)

    }

    void IntensityClip(int LowRange, int HighRange) {
        // For the entire image the intensity greate than HighRange is set to HighRange
        //and the intensity less than lowRange is set to LowRange
    }

    void MedianFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the median
        //value of intensities within a neighborhood of spesified size

    }

    void MaxFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the maximum
        //value within a neighborhood of spesified size

    }

    void MinFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the minimum
        //value within the neighborhood of spesified size
    }

    int ApplyFilter(vector<vector<double>> FilterMask, int i, int j) {
        // Apply the given special filter on this image at row i column j
        double S = 0;

        return (int)S;
    }


    void SpatialFilter(vector<vector<double>> FilterMask) {
        // Apply the given special filter on this image
    }

    void H_Cat(ImageV& Second) {
        // Concatenate the second Image to the left of this image
    }

    void V_Cat(ImageV& Second) {
        // Concatenate the second Image to the bottom of this image
    }

    int Blend(ImageV& Second, ImageV& Target, double Alpha) {
        //Blend This image and the second image and copy the result 
        // in the Target image where 0<=Alpha<=1 is a blending factor
        // In this case Target = Alpha*This image + (1-Alpha)*Second image
        // Dont forget to resize the second image to have the same size as this image

        return 0;
    }

    void CrossFade(ImageV& Second, double Step, string OutputPath = "") {
        // This function will crossfade the this image and second image and store each image 
        // in the path specified the parameter OutputPath 

    }

    void Subtract(ImageV& Second) {
        // Subtract Second Image from this image
    }

    double Similarity(ImageV& Tamplate) {
        //Compute similarity (cosine) between the template and this image
        double ANS = 0;

        return ANS;
    }
    int Classify(ImageV& AVE, ImageV& Template) {
        // Write code that will classify the image as a male or female face
        // Assume that the function will be used only for a frontal mugshort
        // This function will subtract an average image from the main image
        // and then compute cosine similarity of resulting image with a reference 
        //template image of a male. The image will be classified as a male is similarity 
        // value is large enough

        return 0;
    }
};

int main() {
    // The main function will present all the functions to the user
    // as a menu driven application


    // Following temporary code is for testing individual functions
    // and will be deleted in the final version

    ImageV Img[2];

    vector<vector<double>> FilterMask = vector<vector<double>>(3, vector<double>(3));
    FilterMask[0][0] = 1.0 / 9;
    FilterMask[0][1] = 1.0 / 9;
    FilterMask[0][2] = 1.0 / 9;
    FilterMask[1][0] = 1.0 / 9;
    FilterMask[1][1] = 1.0 / 9;
    FilterMask[1][2] = 1.0 / 9;
    FilterMask[2][0] = 1.0 / 9;
    FilterMask[2][1] = 1.0 / 9;
    FilterMask[2][2] = 1.0 / 9;

    Img[0].loadImage("C:\\Data\\img.pgm");
    Img[1].loadImage("C:\\Data\\orange.pgm");
    for (int i = 0; i < 10; i++)
        Img[0].SpatialFilter(FilterMask);

    Img[0].saveImage("C:\\Data\\img0.pgm");

    return 0;
}