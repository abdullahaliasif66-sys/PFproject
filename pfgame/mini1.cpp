#include <iostream>
#include<fstream>
#include<string>
#include<vector>
#include<cmath>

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
        if (0 <= r && r < Rows && 0 <= c && c < Columns)
            return true;
        return false;
    }

    void Negative() {
        // Compute Negative of the image
        // i.e. reverse intensity level 

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                ImageData[f1][f2] = MaxGray - ImageData[f1][f2];
            }
        }
        return;
    }

    void ChangeB(double Mul = 1, int Add = 0) {
        // Change brightness intensity using a multiplicative and additive Factor
        // so new value is Mul * Old Value  + Add

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                int NewValue = (int)(Mul * ImageData[f1][f2] + Add);
                if (NewValue > MaxGray)
                    NewValue = MaxGray;
                if (NewValue < 0)
                    NewValue = 0;
                ImageData[f1][f2] = NewValue;
            }
        }
        return;
    }

    void RotateFull(double theta) {
        // Rotate the entire image using inverse mapping 
        // Make sure the entire image remains within the view after rotation

        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);

        int NR = (int)(fabs(Rows * ct) + fabs(Columns * st)) + 1;
        int NC = (int)(fabs(Columns * ct) + fabs(Rows * st)) + 1;

        double OldRC = (Rows - 1) / 2.0;
        double OldCC = (Columns - 1) / 2.0;
        double NewRC = (NR - 1) / 2.0;
        double NewCC = (NC - 1) / 2.0;

        vector<vector<int>> I = vector<vector<int>>(NR, vector<int>(NC));

        for (int f1 = 0; f1 < NR; f1++) {
            for (int f2 = 0; f2 < NC; f2++) {
                double dr = f1 - NewRC;
                double dc = f2 - NewCC;
                int sr = (int)(OldRC + dr * ct + dc * st + 0.5);
                int sc = (int)(OldCC - dr * st + dc * ct + 0.5);
                if (InRange(sr, sc))
                    I[f1][f2] = ImageData[sr][sc];
            }
        }
        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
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

        int MinValue = ImageData[0][0];
        int MaxValue = ImageData[0][0];

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                if (ImageData[f1][f2] < MinValue)
                    MinValue = ImageData[f1][f2];
                if (ImageData[f1][f2] > MaxValue)
                    MaxValue = ImageData[f1][f2];
            }
        }

        if (MaxValue == MinValue)
            return;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                ImageData[f1][f2] = MaxGray * (ImageData[f1][f2] - MinValue) / (MaxValue - MinValue);
            }
        }
        return;
    }

    void VFlip() {
        // Filp the image so that new image is reflection in the y-axis (columns) direction

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns / 2; f2++) {
                int temp = ImageData[f1][f2];
                ImageData[f1][f2] = ImageData[f1][Columns - 1 - f2];
                ImageData[f1][Columns - 1 - f2] = temp;
            }
        }
        return;
    }
    
	void HFlip() {
        // Filp the image so that new image is reflection in the x-axis (rows) direction

        for (int f1 = 0; f1 < Rows / 2; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                int temp = ImageData[f1][f2];
                ImageData[f1][f2] = ImageData[Rows - 1 - f1][f2];
                ImageData[Rows - 1 - f1][f2] = temp;
            }
        }
        return;
    }

    void Crop(int Left, int Top, int Right, int bottom) {
        // modify the image data so that it is croped part of the image

        if (Left < 0 || Top < 0 || Right >= Columns || bottom >= Rows)
            return;
        if (Left > Right || Top > bottom)
            return;

        int NR = bottom - Top + 1;
        int NC = Right - Left + 1;
        vector<vector<int>> I = vector<vector<int>>(NR, vector<int>(NC));

        for (int f1 = 0; f1 < NR; f1++) {
            for (int f2 = 0; f2 < NC; f2++) {
                I[f1][f2] = ImageData[Top + f1][Left + f2];
            }
        }
        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
    }

    void Scale(double Ratio) {
        // Calculate new rows and columns and call the resize function

        if (Ratio <= 0)
            return;
        int NR = (int)(Rows * Ratio);
        int NC = (int)(Columns * Ratio);
        if (NR < 1)
            NR = 1;
        if (NC < 1)
            NC = 1;
        Resize(NR, NC);
        return;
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

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                if (ImageData[f1][f2] > T)
                    ImageData[f1][f2] = MaxGray;
                else
                    ImageData[f1][f2] = 0;
            }
        }
        return;
    }

    void IntensityClip(int LowRange, int HighRange) {
        // For the entire image the intensity greate than HighRange is set to HighRange
        //and the intensity less than lowRange is set to LowRange

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                if (ImageData[f1][f2] > HighRange)
                    ImageData[f1][f2] = HighRange;
                if (ImageData[f1][f2] < LowRange)
                    ImageData[f1][f2] = LowRange;
            }
        }
        return;
    }

    void MedianFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the median
        //value of intensities within a neighborhood of spesified size

        int half = NeighborhoodSize / 2;
        vector<vector<int>> I = ImageData;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                vector<int> vals;
                for (int f3 = f1 - half; f3 <= f1 + half; f3++) {
                    for (int f4 = f2 - half; f4 <= f2 + half; f4++) {
                        if (InRange(f3, f4))
                            vals.push_back(ImageData[f3][f4]);
                    }
                }
                int n = vals.size();
                for (int f5 = 0; f5 < n; f5++) {
                    for (int f6 = 0; f6 < n - 1; f6++) {
                        if (vals[f6] > vals[f6 + 1]) {
                            int temp = vals[f6];
                            vals[f6] = vals[f6 + 1];
                            vals[f6 + 1] = temp;
                        }
                    }
                }
                I[f1][f2] = vals[n / 2];
            }
        }
        ImageData = I;
        return;
    }

    void MaxFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the maximum
        //value within a neighborhood of spesified size

        int half = NeighborhoodSize / 2;
        vector<vector<int>> I = ImageData;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                int MaxVal = ImageData[f1][f2];
                for (int f3 = f1 - half; f3 <= f1 + half; f3++) {
                    for (int f4 = f2 - half; f4 <= f2 + half; f4++) {
                        if (InRange(f3, f4) && ImageData[f3][f4] > MaxVal)
                            MaxVal = ImageData[f3][f4];
                    }
                }
                I[f1][f2] = MaxVal;
            }
        }
        ImageData = I;
        return;
    }

    void MinFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the minimum
        //value within the neighborhood of spesified size

        int half = NeighborhoodSize / 2;
        vector<vector<int>> I = ImageData;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                int MinVal = ImageData[f1][f2];
                for (int f3 = f1 - half; f3 <= f1 + half; f3++) {
                    for (int f4 = f2 - half; f4 <= f2 + half; f4++) {
                        if (InRange(f3, f4) && ImageData[f3][f4] < MinVal)
                            MinVal = ImageData[f3][f4];
                    }
                }
                I[f1][f2] = MinVal;
            }
        }
        ImageData = I;
        return;
    }

    int ApplyFilter(vector<vector<double>> FilterMask, int i, int j) {
        // Apply the given special filter on this image at row i column j
		double S = 0;

        int half = FilterMask.size() / 2;

        for (int f1 = 0; f1 < (int)FilterMask.size(); f1++) {
            for (int f2 = 0; f2 < (int)FilterMask[f1].size(); f2++) {
                int r = i - half + f1;
                int c = j - half + f2;
                if (InRange(r, c))
                    S = S + FilterMask[f1][f2] * ImageData[r][c];
            }
        }

        if (S > MaxGray)
            S = MaxGray;
        if (S < 0)
            S = 0;
		
        return (int)S;
    }


    void SpatialFilter(vector<vector<double>> FilterMask) {
        // Apply the given special filter on this image

        vector<vector<int>> I = ImageData;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                I[f1][f2] = ApplyFilter(FilterMask, f1, f2);
            }
        }
        ImageData = I;
        return;
    }

    void H_Cat(ImageV& Second) {
        // Concatenate the second Image to the left of this image

        ImageV Temp = Second;
        if (Temp.Rows != Rows)
            Temp.Resize(Rows, Temp.Columns);

        int NC = Temp.Columns + Columns;
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(NC));

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Temp.Columns; f2++) {
                I[f1][f2] = Temp.ImageData[f1][f2];
            }
            for (int f3 = 0; f3 < Columns; f3++) {
                I[f1][Temp.Columns + f3] = ImageData[f1][f3];
            }
        }
        ImageData = I;
        Columns = NC;
        return;
    }

    void V_Cat(ImageV& Second) {
        // Concatenate the second Image to the bottom of this image

        ImageV Temp = Second;
        if (Temp.Columns != Columns)
            Temp.Resize(Temp.Rows, Columns);

        int NR = Rows + Temp.Rows;
        vector<vector<int>> I = vector<vector<int>>(NR, vector<int>(Columns));

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                I[f1][f2] = ImageData[f1][f2];
            }
        }
        for (int f3 = 0; f3 < Temp.Rows; f3++) {
            for (int f4 = 0; f4 < Columns; f4++) {
                I[Rows + f3][f4] = Temp.ImageData[f3][f4];
            }
        }
        ImageData = I;
        Rows = NR;
        return;
    }

    int Blend(ImageV& Second, ImageV& Target, double Alpha) {
        //Blend This image and the second image and copy the result 
        // in the Target image where 0<=Alpha<=1 is a blending factor
        // In this case Target = Alpha*This image + (1-Alpha)*Second image
        // Dont forget to resize the second image to have the same size as this image

        if (Alpha < 0 || Alpha > 1)
            return -1;

        ImageV Temp = Second;
        Temp.Resize(Rows, Columns);

        Target.ImageData = vector<vector<int>>(Rows, vector<int>(Columns));
        Target.Rows = Rows;
        Target.Columns = Columns;
        Target.MaxGray = MaxGray;
        Target.ImageLoaded = true;
        Target.ImageModified = true;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                Target.ImageData[f1][f2] = (int)(Alpha * ImageData[f1][f2] + (1 - Alpha) * Temp.ImageData[f1][f2]);
            }
        }
        return 0;
    }

    void CrossFade(ImageV& Second, double Step, string OutputPath = "") {
        // This function will crossfade the this image and second image and store each image 
        // in the path specified the parameter OutputPath 

        if (Step <= 0 || Step > 1)
            return;

        int Total = (int)(1 / Step + 0.5);
        ImageV Result;

        for (int f1 = 0; f1 <= Total; f1++) {
            double Alpha = 1 - f1 * Step;
            if (Alpha < 0)
                Alpha = 0;
            Blend(Second, Result, Alpha);
            string Name = OutputPath + "fade" + to_string(f1) + ".pgm";
            Result.saveImage(Name);
        }
        return;
    }

    void Subtract(ImageV& Second) {
        // Subtract Second Image from this image

        ImageV Temp = Second;
        Temp.Resize(Rows, Columns);

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                ImageData[f1][f2] = ImageData[f1][f2] - Temp.ImageData[f1][f2];
                if (ImageData[f1][f2] < 0)
                    ImageData[f1][f2] = 0;
            }
        }
        return;
    }

    double Similarity(ImageV& Tamplate) {
        //Compute similarity (cosine) between the template and this image
        double ANS = 0;

        ImageV Temp = Tamplate;
        Temp.Resize(Rows, Columns);

        double Dot = 0, SumA = 0, SumB = 0;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                Dot = Dot + ImageData[f1][f2] * Temp.ImageData[f1][f2];
                SumA = SumA + ImageData[f1][f2] * ImageData[f1][f2];
                SumB = SumB + Temp.ImageData[f1][f2] * Temp.ImageData[f1][f2];
            }
        }

        if (SumA == 0 || SumB == 0)
            return 0;

        ANS = Dot / (sqrt(SumA) * sqrt(SumB));
        return ANS;
    }
    int Classify(ImageV& AVE, ImageV& Template) {
        // Write code that will classify the image as a male or female face
        // Assume that the function will be used only for a frontal mugshort
        // This function will subtract an average image from the main image
        // and then compute cosine similarity of resulting image with a reference 
        //template image of a male. The image will be classified as a male is similarity 
        // value is large enough

        ImageV Avg = AVE;
        ImageV Temp = Template;
        Avg.Resize(Rows, Columns);
        Temp.Resize(Rows, Columns);

        double Dot = 0, SumA = 0, SumB = 0;

        for (int f1 = 0; f1 < Rows; f1++) {
            for (int f2 = 0; f2 < Columns; f2++) {
                int Diff = ImageData[f1][f2] - Avg.ImageData[f1][f2];
                Dot = Dot + Diff * Temp.ImageData[f1][f2];
                SumA = SumA + Diff * Diff;
                SumB = SumB + Temp.ImageData[f1][f2] * Temp.ImageData[f1][f2];
            }
        }

        if (SumA == 0 || SumB == 0)
            return 0;

        double Sim = Dot / (sqrt(SumA) * sqrt(SumB));
        cout << "Similarity with male template: " << Sim << endl;

        if (Sim > 0.5)
            return 1;
        return 0;
    }
};

int AskImage() {
    int num;
    cout << "Which image? (0 or 1): ";
    cin >> num;
    while (num != 0 && num != 1) {
        cout << "Wrong number, enter 0 or 1: ";
        cin >> num;
    }
    return num;
}

int main() {
    // The main function will present all the functions to the user
    // as a menu driven application

    ImageV Img[2];

    for (int f1 = 0; f1 < 2; f1++) {
        Img[f1].ImageLoaded = false;
        Img[f1].ImageModified = false;
    }

    int choice = -1;

    while (choice != 0) {
        cout << endl;
        cout << "======= PGM IMAGE EDITOR =======" << endl;
        cout << " 1. Load image" << endl;
        cout << " 2. Save image" << endl;
        cout << " 3. Negative" << endl;
        cout << " 4. Change brightness" << endl;
        cout << " 5. Rotate (clip)" << endl;
        cout << " 6. Rotate (full)" << endl;
        cout << " 7. Stretch contrast" << endl;
        cout << " 8. Vertical flip" << endl;
        cout << " 9. Horizontal flip" << endl;
        cout << "10. Crop" << endl;
        cout << "11. Scale" << endl;
        cout << "12. Resize" << endl;
        cout << "13. Threshold" << endl;
        cout << "14. Intensity clip" << endl;
        cout << "15. Median filter" << endl;
        cout << "16. Max filter" << endl;
        cout << "17. Min filter" << endl;
        cout << "18. Spatial filter (mean / sharpen)" << endl;
        cout << "19. Join images side by side" << endl;
        cout << "20. Join images top and bottom" << endl;
        cout << "21. Blend two images" << endl;
        cout << "22. Cross fade" << endl;
        cout << "23. Subtract image" << endl;
        cout << "24. Similarity" << endl;
        cout << "25. Classify male/female" << endl;
        cout << " 0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Bye!" << endl;
        }
        else if (choice < 0 || choice > 25) {
            cout << "Invalid choice, try again." << endl;
        }
        else if (choice == 1) {
            int w = AskImage();
            string name;
            cout << "Enter file name (full path): ";
            cin >> name;
            int result = Img[w].loadImage(name);
            if (result == 0)
                cout << "Image loaded." << endl;
            else if (result == -1)
                cout << "Could not open the file." << endl;
            else if (result == -2)
                cout << "Not a P2 pgm file." << endl;
            else
                cout << "File data is incomplete." << endl;
        }
        else {
            int w = AskImage();
            if (!Img[w].ImageLoaded) {
                cout << "No image loaded in slot " << w << ", load one first." << endl;
                continue;
            }

            if (choice == 2) {
                string name;
                cout << "Enter file name to save (full path): ";
                cin >> name;
                int result = Img[w].saveImage(name);
                if (result == 0)
                    cout << "Image saved." << endl;
                else
                    cout << "Could not save the image." << endl;
            }
            else if (choice == 3) {
                Img[w].Negative();
                cout << "Negative done." << endl;
            }
            else if (choice == 4) {
                double mul;
                int add;
                cout << "Enter multiply factor: ";
                cin >> mul;
                cout << "Enter value to add: ";
                cin >> add;
                Img[w].ChangeB(mul, add);
                cout << "Brightness changed." << endl;
            }
            else if (choice == 5) {
                double angle;
                cout << "Enter angle in degrees: ";
                cin >> angle;
                Img[w].RotateClip(angle);
                cout << "Rotated." << endl;
            }
            else if (choice == 6) {
                double angle;
                cout << "Enter angle in degrees: ";
                cin >> angle;
                Img[w].RotateFull(angle);
                cout << "Rotated." << endl;
            }
            else if (choice == 7) {
                Img[w].StretchContrast();
                cout << "Contrast stretched." << endl;
            }
            else if (choice == 8) {
                Img[w].VFlip();
                cout << "Flipped." << endl;
            }
            else if (choice == 9) {
                Img[w].HFlip();
                cout << "Flipped." << endl;
            }
            else if (choice == 10) {
                int l, t, r, b;
                cout << "Enter left, top, right, bottom: ";
                cin >> l >> t >> r >> b;
                int oldRows = Img[w].Rows;
                int oldCols = Img[w].Columns;
                Img[w].Crop(l, t, r, b);
                if (oldRows == Img[w].Rows && oldCols == Img[w].Columns)
                    cout << "Crop values not valid (or whole image selected)." << endl;
                else
                    cout << "Cropped." << endl;
            }
            else if (choice == 11) {
                double ratio;
                cout << "Enter scale ratio: ";
                cin >> ratio;
                Img[w].Scale(ratio);
                cout << "Scaled." << endl;
            }
            else if (choice == 12) {
                int nr, nc;
                cout << "Enter new rows and new columns: ";
                cin >> nr >> nc;
                if (nr <= 0 || nc <= 0)
                    cout << "Size must be greater than 0." << endl;
                else {
                    Img[w].Resize(nr, nc);
                    cout << "Resized." << endl;
                }
            }
            else if (choice == 13) {
                int t;
                cout << "Enter threshold value: ";
                cin >> t;
                Img[w].Threshold(t);
                cout << "Threshold applied." << endl;
            }
            else if (choice == 14) {
                int low, high;
                cout << "Enter low and high value: ";
                cin >> low >> high;
                Img[w].IntensityClip(low, high);
                cout << "Clipped." << endl;
            }
            else if (choice == 15 || choice == 16 || choice == 17) {
                int size;
                cout << "Enter neighborhood size (odd number like 3, 5): ";
                cin >> size;
                if (size < 1 || size % 2 == 0) {
                    cout << "Size must be odd and positive." << endl;
                }
                else {
                    if (choice == 15)
                        Img[w].MedianFilter(size);
                    else if (choice == 16)
                        Img[w].MaxFilter(size);
                    else
                        Img[w].MinFilter(size);
                    cout << "Filter applied." << endl;
                }
            }
            else if (choice == 18) {
                int type;
                cout << "1 = mean filter, 2 = sharpen filter: ";
                cin >> type;
                vector<vector<double>> FilterMask = vector<vector<double>>(3, vector<double>(3));
                if (type == 1) {
                    for (int f1 = 0; f1 < 3; f1++) {
                        for (int f2 = 0; f2 < 3; f2++) {
                            FilterMask[f1][f2] = 1.0 / 9;
                        }
                    }
                    Img[w].SpatialFilter(FilterMask);
                    cout << "Mean filter applied." << endl;
                }
                else if (type == 2) {
                    FilterMask[0][0] = 0;
                    FilterMask[0][1] = -1;
                    FilterMask[0][2] = 0;
                    FilterMask[1][0] = -1;
                    FilterMask[1][1] = 5;
                    FilterMask[1][2] = -1;
                    FilterMask[2][0] = 0;
                    FilterMask[2][1] = -1;
                    FilterMask[2][2] = 0;
                    Img[w].SpatialFilter(FilterMask);
                    cout << "Sharpen filter applied." << endl;
                }
                else {
                    cout << "Invalid type." << endl;
                }
            }
            else {
                cout << "Now choose the second image." << endl;
                int s = AskImage();
                if (!Img[s].ImageLoaded) {
                    cout << "No image loaded in slot " << s << "." << endl;
                    continue;
                }

                if (choice == 19) {
                    Img[w].H_Cat(Img[s]);
                    cout << "Images joined (second one on the left)." << endl;
                }
                else if (choice == 20) {
                    Img[w].V_Cat(Img[s]);
                    cout << "Images joined (second one at the bottom)." << endl;
                }
                else if (choice == 21) {
                    double alpha;
                    string name;
                    cout << "Enter alpha (0 to 1): ";
                    cin >> alpha;
                    cout << "Enter file name to save result: ";
                    cin >> name;
                    ImageV Result;
                    int check = Img[w].Blend(Img[s], Result, alpha);
                    if (check == 0) {
                        Result.saveImage(name);
                        cout << "Blended image saved." << endl;
                    }
                    else
                        cout << "Alpha must be between 0 and 1." << endl;
                }
                else if (choice == 22) {
                    double step;
                    string path;
                    cout << "Enter step (like 0.1): ";
                    cin >> step;
                    cout << "Enter output folder path (end with \\\\ or leave blank with 0): ";
                    cin >> path;
                    if (path == "0")
                        path = "";
                    Img[w].CrossFade(Img[s], step, path);
                    cout << "Cross fade images saved." << endl;
                }
                else if (choice == 23) {
                    Img[w].Subtract(Img[s]);
                    cout << "Subtracted." << endl;
                }
                else if (choice == 24) {
                    double sim = Img[w].Similarity(Img[s]);
                    cout << "Cosine similarity = " << sim << endl;
                }
                else if (choice == 25) {
                    cout << "Choose the male template image." << endl;
                    int t = AskImage();
                    if (!Img[t].ImageLoaded) {
                        cout << "No image loaded in slot " << t << "." << endl;
                        continue;
                    }
                    int result = Img[w].Classify(Img[s], Img[t]);
                    if (result == 1)
                        cout << "Classified as MALE." << endl;
                    else
                        cout << "Classified as FEMALE." << endl;
                }
            }
        }
    }

    return 0;
}
