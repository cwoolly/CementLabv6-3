// ScreenResolution.cpp : Defines the entry point for the DLL application.
//

#include "ScreenResolution.h"

DEVMODE displayModes;

extern "C" SCREENRESOLUTION_API int getScreenResolution(int *numOfResolution,HCLUSTER_ARRAY *resolutionArray)
{
	BOOL retVal=1;

	displayModes.dmSize=sizeof(DEVMODE);

	DWORD counter=0;

	do
	{
		retVal=EnumDisplaySettings(NULL,counter,&displayModes);

		//Access the individual items of the pre-allocated array of clusters
		(*(*resolutionArray))->resolutionCluster[counter].dmPelsWidth=displayModes.dmPelsWidth;
		(*(*resolutionArray))->resolutionCluster[counter].dmPelsHeight=displayModes.dmPelsHeight;
		(*(*resolutionArray))->resolutionCluster[counter].dmDisplayFrequency=displayModes.dmDisplayFrequency;
		(*(*resolutionArray))->resolutionCluster[counter].dmBitsPerPel=displayModes.dmBitsPerPel;
		counter++;
	}
	while (  retVal  );

	*numOfResolution = counter;

	return retVal;
}

extern "C" SCREENRESOLUTION_API int setScreenResolution(RESOLUTION_CLUSTER *resolutionCluster)
{

	displayModes.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | 
                     DM_BITSPERPEL | DM_DISPLAYFREQUENCY;
	
	//Read the cluster passed in and set parameters accordingly
	displayModes.dmPelsWidth=resolutionCluster->dmPelsWidth;
	displayModes.dmPelsHeight=resolutionCluster->dmPelsHeight;
	displayModes.dmDisplayFrequency=resolutionCluster->dmDisplayFrequency;
	displayModes.dmBitsPerPel=resolutionCluster->dmBitsPerPel;

	ChangeDisplaySettings(&displayModes, 0);

	return 0;
}

