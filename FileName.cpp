#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

int main() {
	std::string fileName;
	std::string windowName = "My Fuckin' Window; NOT yours >:p";
	cv::Mat img;


	while (fileName != "EXIT") {
		std::cout << "Enter Image File Name To Load or EXIT to Leave: ";
		getline(std::cin, fileName);

		img = cv::imread(fileName);
		if (img.empty() && fileName != "EXIT") {
			std::cout << "Could not open image\n";

			//EXIT THE PROGRAM TO PREVENT EMERGENCY
			//Can implement a try, throw, catch block here	
			//continue loops back to the beginning of the loop
			continue; 
		}
		else if (fileName == "EXIT") {
			
			//DESTROY THE WINDOW INCASE IT EXIST
			if (cv::getWindowProperty(windowName, cv::WND_PROP_VISIBLE) >= 1) {
				cv::destroyWindow(windowName);
			}

			break;
		}

		cv::imshow(windowName, img);
		cv::waitKey(0);

		//The reason a string is required is because the string is the name of the window, in this
		//instance it is "Test, window" so by calling it we can destroy the window to deallocate the memory
		//and reduce the amount of process running.
		cv::destroyWindow(windowName);
		std::cin.ignore(100,'\n');
	}

	//the destroyWindow Method must be called last on any of the objects that are opened
	//This will deallocate the memory and when the loop had ran, whilist this was present, 
	//the program attempted to access deallocated memory or esentially nothing and crashed
	//THIS ONLY APPLIES IF YOU ARE DESTROYING ALL WINDOWS

	const int MIN_ARR_SIZE = 3;
	cv::Mat myImage_array[MIN_ARR_SIZE];
	std::string imageNames[MIN_ARR_SIZE] = {
		"images1.jpeg",
		"images2.jpeg",
		"images3.jpeg"
	};


	//The following code snipet is an experimental lambda expression tht auto 
	//generates the file names for elements within "imageNames". This is done 
	//to generate a multitude of reference images that can be manipulated with 
	//opencv features
	/*
	[](std::string(&arr)[MIN_ARR_SIZE]) {
		int val = 1;
		for (int index = 0; index < MIN_ARR_SIZE; index++) {
			std::string fileName = "images.jpg";
			int target = fileName.find(".");
			fileName.insert(target - 1, std::to_string(val++));
			arr[index] = fileName;
		}
		}(imageNames);
	*/

	std::string windowNames[MIN_ARR_SIZE] = {
	"PhotoFrame1",
	"PhotoFrame2",
	"PhotoFrame3"
	};

	for (int index = 0; index < MIN_ARR_SIZE; index++){
		//the imread function does accept a second argument and the updated method call for 
		//changing image values and colors have changed, book is outdated, so its
		//cv::IMREAD_GRAYSCALE
		//cv::IMREAD_COLOR
		//etc...
		cv::namedWindow(windowNames[index]);
		myImage_array[index] = cv::imread(imageNames[index], cv::IMREAD_GRAYSCALE);
		cv::imshow(windowNames[index], myImage_array[index]);
	}

	//For the cv::imwrite method to function properly, the file location must be translated to a RAW STRING
	//then you must add an additional (\) to the end of the file name, followed by the name you'd like to save the 
	//new image as (in this case grayImg.jpg)
	//ignoring both of these will cause the compiler to assume you'd like to replace or save the image as
	//OpenCV_For_Beginners, which is the name of the file in which our program is located in.
	
	//THIS IS TO SAVE THE IMAGE WITHIN A GIVEN FILE, THIS IS AS IMPLICIT AS ITLL GET {for now~}
	//The imgVl is specified (if is a copy of just a varriation)
	//The 'imgName' is the existing image should take to be saved as
	//The 'fileExtension' is the file extension handle the image should be saved as
	//The 'fileLocation' is the name of the file location to which the image should be saved
	//The 'finalFileName' is the full name of the file save location combined with the title of the save img
	//imwrite takes the full extension and save the grayImg to the file location with the new name.

	for (int index = 0; index < MIN_ARR_SIZE; index++) {
		int imgVal = index + 1;
		std::string fileLocation = R"(C:\Users\aniva\source\repos\OpenCV_For_Beginners\OpenCV_For_Beginners)";
		fileLocation += R"(\)";
		std::string imgName = "grayImg";
		std::string imgVl = std::to_string(imgVal);
		std::string	fileExtension = ".jpg";
		std::string finalFileName = fileLocation + imgName + imgVl + fileExtension;
		
		//THIS STRING CAN BE DISPLAYED TO VERIFY THE FILE LOCATIONS PATHWAY
		//std::cout << fileSaveFull << std::endl;
		
		cv::Mat grayImg = myImage_array[index];
		cv::imwrite(finalFileName, grayImg);
	}
	cv::waitKey(0);
	cv::destroyAllWindows();
	
	return 0;
}