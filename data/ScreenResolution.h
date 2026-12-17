#if !defined(_SCREEN_RESOLUTION_H_)
#define _SCREEN_RESOLUTION_H_

	#if _MSC_VER > 1000
	#pragma once
	#endif // _MSC_VER > 1000


	// Insert your headers here
	#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

	#ifdef SCREENRESOLUTION_EXPORTS
		#define SCREENRESOLUTION_API __declspec(dllexport)
	#else
		#define SCREENRESOLUTION_API __declspec(dllimport)
	#endif

	#include <windows.h>

	#ifdef __cplusplus  
		extern "C" {
	#endif

	//Define the cluster
	typedef struct {
		long dmPelsWidth;
		long dmPelsHeight;
		long dmDisplayFrequency;
		long dmBitsPerPel;
	} RESOLUTION_CLUSTER;

	//Define the array of clusters
	typedef struct {
		long dimSize;
		RESOLUTION_CLUSTER resolutionCluster[1];
	} CLUSTER_ARRAY;

	//Define a handle to the array of clusters
	typedef CLUSTER_ARRAY **HCLUSTER_ARRAY;

	//Export the functions
	SCREENRESOLUTION_API int getScreenResolution(int *numOfResolution,HCLUSTER_ARRAY *resolutionArray);
	SCREENRESOLUTION_API int setScreenResolution(RESOLUTION_CLUSTER *resolutionCluster);

	#ifdef __cplusplus  
		}
	#endif

#endif // !defined(_SCREEN_RESOLUTION_H_)