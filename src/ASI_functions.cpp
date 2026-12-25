// This file is #include'd into the capture*.cpp files.
// The CAMERA_TYPE #define must be set.
// For the RPi, functions that mimic the ZWO "ASI" functions were added so the capture
// code for both cameras can be as similar as possible.

#if !defined(CAMERA_TYPE)
#error ERROR: CAMERA_TYPE not defined
#endif

// Forward definitions of variables in capture*.cpp.
extern int iNumOfCtrl;
char *skipType(char *);

#define CC_TYPE_SIZE		10
#define CAMERA_NAME_SIZE	64
#define	MODULE_SIZE			100
// +5 for other characters in name
#define SENSOR_SIZE			(CAMERA_NAME_SIZE + MODULE_SIZE + 5)
#define FULL_SENSOR_SIZE	(2 * SENSOR_SIZE)

// Holds connected camera information, 1 entry per camera.
struct CONNECTED_CAMERAS
{
	char Type[CC_TYPE_SIZE];			// ZWO or RPi
	int cameraID;
	char Sensor[FULL_SENSOR_SIZE];		// full sensor name (what --list-cameras returns)
	size_t Module_len;					// RPi only.  strncmp length.  0 for whole Sensor name
	char Name[CAMERA_NAME_SIZE];		// camera name, e.g., "ASI290MC", "HQ"
};
#define MAX_CAMERAS 10					// We should never get to this many connected cameras.
CONNECTED_CAMERAS connectedCameras[MAX_CAMERAS];
int totalNum_connectedCameras = 0;			// num connected cameras of all types

// One entry per camera Type, so if two RPi cameras are connected there's only 1 entry.
char *connectedCameraTypes[MAX_CAMERAS] = {};	// points to connectedCameras.Type
int num_connectedCameraTypes = 0;

#define MAX_NUM_CONTROL_CAPS 50

#ifdef IS_RPi
// Mirror the ZWO structs as much as possible to keep the code similar (including the "ASI" in the names).
typedef enum ASI_BOOL{
	ASI_FALSE =0,
	ASI_TRUE
} ASI_BOOL;

typedef enum ASI_BAYER_PATTERN {
	ASI_BAYER_RG=0,
	ASI_BAYER_BG,
	ASI_BAYER_GR,
	ASI_BAYER_GB
} ASI_BAYER_PATTERN;

typedef enum ASI_IMG_TYPE {	// Supported Video/Image Formats
	ASI_IMG_RAW8 = 0,
	ASI_IMG_RGB24,
	ASI_IMG_RAW16,
	ASI_IMG_Y8,
	ASI_IMG_END = -1
} ASI_IMG_TYPE;

typedef struct _ASI_CAMERA_INFO
{
	char Module[MODULE_SIZE];				// sensor name; RPi only
	size_t Module_len;						// strncmp length.  0 for whole Module name
	char Name[CAMERA_NAME_SIZE];			// Name of camera
	int CameraID;
	long MaxHeight;							// sensor height
	long MaxWidth;
	ASI_BOOL IsColorCam;					// Is this a color camera?
	ASI_BAYER_PATTERN BayerPattern;
	int SupportedBins[5];	// 1 means bin 1x1 is supported, 2 means 2x2 is supported, etc.
	ASI_IMG_TYPE SupportedVideoFormat[8];	// Supported image formats
	double PixelSize;						// e.g, 5.6 um
	ASI_BOOL IsCoolerCam;
	int BitDepth;
	ASI_BOOL SupportsTemperature;

	// These are RPi only:
	ASI_BOOL SupportsAutoFocus;
	char Sensor[SENSOR_SIZE];				// full sensor name returned by --list-cameras
} ASI_CAMERA_INFO;


// The number and order of these needs to match argumentNames[]
typedef enum ASI_CONTROL_TYPE{
	ASI_GAIN = 0,
	ASI_EXPOSURE,
	ASI_WB_R,
	ASI_WB_B,
	ASI_TEMPERATURE,
	ASI_FLIP,
	ASI_AUTO_MAX_GAIN,				// Max gain in auto-gain mode
	ASI_AUTO_MAX_EXP,				// Max exposure in auto-exposure mode, in ms
	ASI_AUTO_TARGET_BRIGHTNESS,

	// RPI only:
	EV,
	SATURATION,
	CONTRAST,
	SHARPNESS,

	// Put ZWO ones here - they need to be defined
	ASI_GAMMA,
	ASI_OFFSET,
	ASI_BANDWIDTHOVERLOAD,			// ZWO only
	ASI_COOLER_POWER_PERC,
	ASI_TARGET_TEMP,
	ASI_COOLER_ON,
	ASI_FAN_ON,
} ASI_CONTROL_TYPE;


typedef struct _ASI_CONTROL_CAPS
{
	char Name[64];					// the name of the Control like Exposure, Gain etc..
	char Description[128];			// description of this control
	double MaxValue;				// "long" on ZWO
	double MinValue;				// "long" on ZWO
	double DefaultValue;			// "long" on ZWO
	double CurrentValue;			// mimic getting value from camera
	ASI_BOOL IsAutoSupported;		// 1 means this capability support auto mode
	ASI_BOOL IsWritable;			// some controls like temperature can only be read by some cameras 
	ASI_CONTROL_TYPE ControlType;	// this is used to get value and set value of the control
} ASI_CONTROL_CAPS;

typedef enum ASI_ERROR_CODE {
	ASI_SUCCESS=0,
	ASI_ERROR_INVALID_INDEX,		// no camera connected or index value out of boundary
	ASI_ERROR_INVALID_CONTROL_TYPE,	// invalid control type, usually because control isn't supported
	ASI_ERROR_GENERAL_ERROR,		// general error, eg: value is out of valid range
	ASI_ERROR_END
} ASI_ERROR_CODE;

typedef struct _ASI_ID {
	unsigned char id[8];
} ASI_ID;
typedef ASI_ID ASI_SN;
#endif	// IS_RPi

// This array will be populated with pointers to information for cameras physically connected to the Pi.
struct RPI_CAMERAS
{
	ASI_CAMERA_INFO *CameraInfo;
	ASI_CONTROL_CAPS *ControlCaps;
} RPiCameras[MAX_CAMERAS];



// Find the end of the token that begins at "start".
// The end is either "delimeter" or NULL.
// If "delimeter", replace with NULL.

char *getToken(char *start, char delimeter)
{
	// "nextToken" points to the place to look for the next token,
	// or NULL if we're at the end of the line.
	static char *nextToken = NULL;

	if (start == NULL || *start == '\0')
	{
		// If "start" is NULL we're going to start a new line
		// so reset "nextToken".
		nextToken = NULL;
		return(NULL);
	}

	char *startOfToken;
	char *ptr;

	if (nextToken == NULL)
		ptr = start;
	else
		ptr = nextToken;

	if (*ptr == '\0')
		return(NULL);

	startOfToken = ptr;

	// Find end of token.
	while (*ptr != delimeter && *ptr != '\0')
	{
		ptr++;
	}

	if (*ptr == '\0')
	{
		// At the end of the line so reset "nextToken".
		nextToken = ptr;
	}
	else
	{
		// at delimeter.  Assume there is at least 1 more character in the line.
		*ptr = '\0';
		nextToken = (ptr+1);
	}

	return(startOfToken);
}
// Count the number of tokens in the line.
int getTokenCount(char *line, char delimeter)
{
	int num = 0;
	char *ptr = line;
	if (*ptr == '\0') return(0);

	while (*ptr != '\0')
	{
		if (*ptr == delimeter)
			num++;
		ptr++;
	}

	return(++num);		// ++ for the last token
}

// For debugging - display contents of arrays.
void showConnectedCameras()
{
	for (int i=0; i<totalNum_connectedCameras; i++)
	{
		if (i>0) printf("\n");

		CONNECTED_CAMERAS *cC = &connectedCameras[i];
		printf("Camera %d of %d", i+1, totalNum_connectedCameras);
		if (cC->cameraID == CG.cameraNumber && strcmp(cC->Type, CAMERA_TYPE) == 0)
		{
			printf(" (selected)");
		}
		printf(":\n");
		printf("     Type = %s\n", cC->Type);
		printf("     cameraID = %d\n", cC->cameraID);
		printf("     Sensor = %s\n", cC->Sensor);
#ifdef IS_RPi
		printf("     Module_len = %zu\n", cC->Module_len);
#endif
		printf("     Name = %s\n", cC->Name);
	}
	
}


//-----------------------------------------------------------------------------------------
// Info and routines for RPi only
//-----------------------------------------------------------------------------------------

#ifdef IS_RPi


// Control type name, command-line argument name (without leading "day" and "night").
// ControlType is the array index.
// NULL argument name means there is not a command-line argument for it.
char const *argumentNames[][2] = {
	{ "Gain", "gain" },							// day/night
	{ "Exposure", "exposure" },					// day/night
	{ "WB_R", "wbr" },							// day/night
	{ "WB_B", "wbb" },							// day/night
	{ "Temperature", "" },						// read-only so no argument
	{ "Flip", "flip" },
	{ "AutoExpMaxGain", "maxautogain" },		// day/night
	{ "AutoExpMaxExpMS", "maxautoexposure" },	// day/night
	{ "TargetBrightness", "brightness" },		// not used but keep to be consistent with ZWO
	{ "ExposureCompensation", "ev" },
	{ "Saturation", "saturation" },
	{ "Contrast", "contrast" },
	{ "Sharpness", "sharpness" },
};
int const argumentNamesSize =  sizeof(argumentNames) / sizeof(argumentNames[0]);

/* Sample "rpicam-still --list-cameras" ouput:
	1 : imx477 [4056x3040] (/base/soc/i2c0mux/i2c@1/pca@70/i2c@1/imx477@1a)
    	Modes:	'SRGGB10_CSI2P' : 1332x990
 	          	'SRGGB12_CSI2P' : 2028x1080 2028x1520 4056x3040

	Where "Modes" is:
		S<Bayer order><Bit-depth>_<Optional packing> : <Resolution list>
	Command line:   --mode <width>:<height>:<bit-depth>:<packing>
		(bit-depth and packing are optional)
	Some cameras also have additional resolutions for a given mode.
*/


// Put the properties for the specified camera into pASICameraInfo.
ASI_ERROR_CODE ASIGetCameraProperty(ASI_CAMERA_INFO *pASICameraInfo, int iCameraIndex)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
	{
		Log(0, "%s: ERROR: ASIGetCameraProperty(), iCameraIndex (%d) bad (CG.numCameras=%d).\n",
			CG.ME, iCameraIndex, CG.numCameras);
		return(ASI_ERROR_INVALID_INDEX);
	}
	*pASICameraInfo = *(RPiCameras[iCameraIndex].CameraInfo);
	return(ASI_SUCCESS);
}


// Get the number of capabilities supported by this camera and put in piNumberOfControls.
ASI_ERROR_CODE ASIGetNumOfControls(int iCameraIndex, int *piNumberOfControls)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
	{
		Log(0, "%s: ERROR: ASIGetNumOfControls(), iCameraIndex (%d) bad.\n", CG.ME, iCameraIndex);
		return(ASI_ERROR_INVALID_INDEX);
	}
	ASI_CONTROL_CAPS *p = RPiCameras[iCameraIndex].ControlCaps;

	int num = 0;
	for (int i=0; i < MAX_NUM_CONTROL_CAPS; i++)
	{
		if (p[i].ControlType == (ASI_CONTROL_TYPE)-1)
		{
			break;
		}
		num++;
	}
	*piNumberOfControls = num;		// This also sets the global iNumOfCtrl variable
	return(ASI_SUCCESS);
}


// Get the camera control at index iControlIndex in the array, and put in pControlCaps.
// This is typically used in a loop over all the control capabilities.
ASI_ERROR_CODE ASIGetControlCaps(
		int iCameraIndex,
		int iControlIndex,
		ASI_CONTROL_CAPS *pControlCaps)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
		return(ASI_ERROR_INVALID_INDEX);

	int numCaps = iNumOfCtrl != NOT_SET ? iNumOfCtrl : MAX_NUM_CONTROL_CAPS;
	if (iControlIndex < 0 || iControlIndex > numCaps)
		return(ASI_ERROR_INVALID_CONTROL_TYPE);

	*pControlCaps = RPiCameras[iCameraIndex].ControlCaps[iControlIndex];
	return(ASI_SUCCESS);
}


// Get the specified control capability's data value and put in plValue.
ASI_ERROR_CODE ASIGetControlValue(
		int iCameraIndex,
		ASI_CONTROL_TYPE ControlType,
		double *plValue,
		ASI_BOOL *pbAuto)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
		return(ASI_ERROR_INVALID_INDEX);

	int numCaps = iNumOfCtrl != NOT_SET ? iNumOfCtrl : MAX_NUM_CONTROL_CAPS;
	ASI_CONTROL_CAPS *p = RPiCameras[iCameraIndex].ControlCaps;
	for (int i=0; i < numCaps ; i++)
	{
		if (ControlType == p[i].ControlType)
		{
			*plValue = p[i].CurrentValue;
			// It's too much of a hassle to determine if this control type was auto so just return "false".
			// We'd need to see if the control type supports auto and if it was last set to auto (and
			// we're not setting any control values).
			*pbAuto = ASI_FALSE;
		}
		return(ASI_SUCCESS);
	}

	return(ASI_ERROR_INVALID_CONTROL_TYPE);
}


// Empty routines so code compiles.
int stopExposure(int cameraID) { return((int) ASI_SUCCESS); }
int stopVideoCapture(int cameraID) { return((int) ASI_SUCCESS); }
int closeCamera(int cameraID) { return((int) ASI_SUCCESS); }
char const *getZWOexposureType(ZWOexposure t) { return("ZWOend"); }

// Get the camera's serial number.  RPi cameras don't support serial numbers.
ASI_ERROR_CODE  ASIGetSerialNumber(int iCameraIndex, ASI_SN *pSN)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
		return(ASI_ERROR_INVALID_INDEX);

	return(ASI_ERROR_GENERAL_ERROR);		// Not supported on RPi cameras
}

#endif	// RPi

ASI_CAMERA_INFO aci[MAX_CAMERAS];				// Need all camera's data.
ASI_CONTROL_CAPS CCs[MAX_CAMERAS][MAX_NUM_CONTROL_CAPS];

// Helper functions to convert strings to ZWO values.
ASI_BOOL do_ASI_BOOL(char *s, int line)
{
	if (strcmp(s, "ASI_TRUE") == 0) return ASI_TRUE;
	if (strcmp(s, "ASI_FALSE") == 0) return ASI_FALSE;

	Log(0, "Got bad ASI_BOOL value on line %d: %s\n", line, s);
	return ASI_FALSE;
}
ASI_BAYER_PATTERN do_ASI_BAYER_PATTERN(char *s, int line)
{
	if (strcmp(s, "BAYER_RG") == 0) return ASI_BAYER_RG;
	if (strcmp(s, "BAYER_BG") == 0) return ASI_BAYER_BG;
	if (strcmp(s, "BAYER_GR") == 0) return ASI_BAYER_GR;
	if (strcmp(s, "BAYER_GB") == 0) return ASI_BAYER_GB;

	Log(0, "Got bad ASI_BAYER_PATTERN value on line %d: %s\n", line, s);
	return ASI_BAYER_RG;	// this is the most common one so make it the default
}
ASI_IMG_TYPE do_ASI_IMAGE_TYPE(char *s, int line)
{
	if(strcmp(s, "ASI_IMG_RAW8") == 0) return ASI_IMG_RAW8;
	if(strcmp(s, "ASI_IMG_RGB24") == 0) return ASI_IMG_RGB24;
	if(strcmp(s, "ASI_IMG_RAW16") == 0) return ASI_IMG_RAW16;
	if(strcmp(s, "ASI_IMG_Y8") == 0) return ASI_IMG_Y8;
	if(strcmp(s, "ASI_IMG_END") == 0) return ASI_IMG_END;

	Log(0, "Got bad ASI_IMG_TYPE value on line %d: %s\n", line, s);
	return ASI_IMG_RGB24;	// this is the most common one so make it the default

}
ASI_CONTROL_TYPE do_ASI_CONTROL_TYPE(char *s, int line)
{
	if (strcmp(s, "ASI_GAIN") == 0) return ASI_GAIN;
	if (strcmp(s, "ASI_EXPOSURE") == 0) return ASI_EXPOSURE;
	if (strcmp(s, "ASI_WB_R") == 0) return ASI_WB_R;
	if (strcmp(s, "ASI_WB_B") == 0) return ASI_WB_B;
	if (strcmp(s, "ASI_TEMPERATURE") == 0) return ASI_TEMPERATURE;
	if (strcmp(s, "ASI_FLIP") == 0) return ASI_FLIP;
	if (strcmp(s, "ASI_AUTO_MAX_GAIN") == 0) return ASI_AUTO_MAX_GAIN;
	if (strcmp(s, "ASI_AUTO_MAX_EXP") == 0) return ASI_AUTO_MAX_EXP;
	if (strcmp(s, "ASI_AUTO_TARGET_BRIGHTNESS") == 0) return ASI_AUTO_TARGET_BRIGHTNESS;
#ifdef IS_RPi
	if (strcmp(s, "EV") == 0) return EV;
	if (strcmp(s, "SATURATION") == 0) return SATURATION;
	if (strcmp(s, "CONTRAST") == 0) return CONTRAST;
	if (strcmp(s, "SHARPNESS") == 0) return SHARPNESS;
#endif

	return((ASI_CONTROL_TYPE) -1);
}

// Read information on all PHYSICALLY connected cameras of the correct type.
// Return the number of cameras.
// Set the cameraNumber for the camera we're using.
int getConnectedCameras()
{
	Log(5, "========== Reading %s\n", CG.connectedCamerasFile);
	// Read the whole file into memory so we can easily parse it.
	static char *buf = readFileIntoBuffer(&CG, CG.connectedCamerasFile);
	if (buf == NULL)
	{
		Log(0, "%s: ERROR: Unable to read from CG.connectedCamerasFile '%s': %s\n",
			CG.ME, CG.connectedCamerasFile, strerror(errno));
		closeUp(EXIT_ERROR_STOP);
	}

	int numThisType = 0;
	int	currentCameraIndex = -1;
	char *line;
	bool cameraMatch = false;
   	int cameraMatch_onNumber = NOT_SET;
	char *cameraMatch_onModel = NULL; int cameraMatch_onModel_number = NOT_SET;
	char full_line[1000];
	int on_line = 0;
	bool want_cc = false;

	// "camera" entries
	const int RPi_cameraTokens = 17;
	const int ZWO_cameraTokens = 6;
	char *cameraType = NULL;
	int cameraNum = 0;
	char *cameraModule = NULL;
	char *cameraLength = NULL;
	size_t module_len = 0;
	char *cameraName = NULL;

	// "libcamera" entries
	const int controlCapsTokens = 10;
	char *cap_name;
	char *cap_description;
	double cap_max, cap_min, cap_default, cap_current;
	ASI_BOOL cap_auto;
	ASI_BOOL cap_writeable;
	ASI_CONTROL_TYPE cap_control_type;
	int on_cap = -1;

	// Input file format (tab-separated):
	//		camera	  camera_type  camera_number   sensor_name_or_Module  module_len  model  [optional_other_stuff]
	//		1         2            3               4                     5           6
	// Sample lines:
	// 		camera    RPi          0               imx477                0           HQ
	// 		camera    ZWO          1               ASI120MC Mini         0           ASI120MC Mini
	//
	// 		libcamera Gain	Gain  16.0 ...
	// 		libcamera End
	// Model names may have multiple words.

	on_line=0;
	(void) getLine(NULL);		// resets the buffer pointer
	while ((line = getLine(buf)) != NULL)
	{
		on_line++;
		Log(5, "Line %3d: %s\n", on_line, line);
		if (*line == '#' || *line == '\0') {
			continue;
		}
		strcpy(full_line, line);			// use full_line in error messages

		int num_tokens = getTokenCount(line, '\t');
		(void) getToken(NULL, '\t');		// tells getToken() we have a new line.

		char *lt = getToken(line, '\t');	// line type
		if (lt == NULL)
		{
			Log(0, "%s: ERROR: Line %d: no line type found in %s [%s]\n",
				CG.ME, on_line, CG.connectedCamerasFile, full_line);
			continue;
		}

		if (strcmp(lt, "camera") == 0)
		{
			if (totalNum_connectedCameras >= MAX_CAMERAS)
			{
				Log(1, "%s: WARNING: On line %d in '%s', already reached maximum number of cameras (%d); skipping rest of file.\n",
					CG.ME, on_line, basename(CG.connectedCamerasFile), MAX_CAMERAS);
				break;
			}
			on_cap = -1;
			cameraType = getToken(line, '\t');

			int expected = 0;
			if (strcmp(cameraType, "ZWO") == 0) expected = ZWO_cameraTokens;
			else if (strcmp(cameraType, "RPi") == 0) expected = RPi_cameraTokens;
			if (num_tokens != expected)
			{
				Log(0, "%s: ERROR: Line %d: expected %d tokens, found %d in %s [%s].\n",
					CG.ME, on_line, expected, num_tokens, CG.connectedCamerasFile, full_line);
				continue;
			}

			// Save basic camera info on ALL cameras, even ones that aren't our type.
			char *numStr = getToken(line, '\t');
			cameraNum = atoi(numStr);
			cameraModule = getToken(line, '\t');		// sensor on RPi
			cameraLength = getToken(line, '\t');
			module_len = atoi(cameraLength);
			cameraName = getToken(line, '\t');

			Log(5, "  cameraType=[%s], cameraNum=[%d], cameraModule=[%s], cameraName=[%s]\n",
				cameraType, cameraNum, cameraModule, cameraName);

			// Save basic info on ALL connected cameras.
			CONNECTED_CAMERAS *cC = &connectedCameras[totalNum_connectedCameras++];
			strncpy(cC->Type, cameraType, CC_TYPE_SIZE);
			cC->cameraID = cameraNum;
			strncpy(cC->Sensor, cameraModule, SENSOR_SIZE);
			cC->Module_len = module_len;
			strncpy(cC->Name, cameraName, CAMERA_NAME_SIZE);

			// Add to the list of connected camera types if not already there.
			const char *p;
			for (int i=0; i <= num_connectedCameraTypes; i++)
			{
				if (i == num_connectedCameraTypes)
				{
					p = "";
				}
				else
				{
					p = connectedCameraTypes[i];
				}
Log(6, "    p=[%s], cameraType=[%s], num_connectedCameraTypes=[%d]\n", *p != '\0' ? p : "NULL", cameraType, num_connectedCameraTypes);
				if (strcmp(p, cameraType) == 0)
				{
Log(6, "  >> %s already in list; skipping\n", p);
					break;
				} else if (num_connectedCameraTypes == 0 || strcmp(p, cameraType) != 0)
				{
					connectedCameraTypes[num_connectedCameraTypes] = cC->Type;
					num_connectedCameraTypes++;
Log(6, "  NEW TYPE FOUND [%s], num_connectedCameraTypes now = %d\n", cC->Type, num_connectedCameraTypes);
					break;
				}
			}

			// Only continue with additional information for our camera type.
			if (strcmp(cameraType, CAMERA_TYPE) != 0) {
				Log(5, "    Skipping camera type: %s.\n", cameraType);
				continue;
			}

			want_cc = true;

			if (CG.cameraNumber == NOT_SET || cameraNum == CG.cameraNumber)
			{
				cameraMatch_onNumber = cameraNum;
// printf("Got cameraMatch_onNumber, CG.cameraNumber=%d, cameraNum=%d\n", CG.cameraNumber, cameraNum);
			}
			if (*CG.cm == '\0' || strcmp(CG.cm, cameraName) == 0)
			{
				cameraMatch_onModel = cC->Name;
				cameraMatch_onModel_number = cameraNum;
// printf("Got cameraMatch_onModel, cC->Name=%s, cameraNum=%d\n", cC->Name, cameraNum);
			}

			if (cameraMatch_onNumber == cameraNum && cameraMatch_onModel != NULL)
			{
				Log(5, "=========== MATCH\n");
				cameraMatch = true;
				want_cc = true;
				if (CG.cameraNumber == NOT_SET)
				{
					CG.cameraNumber = cameraNum;
				}
			}

			numThisType++;
			currentCameraIndex++;

			aci[currentCameraIndex].CameraID = cameraNum;
			strncpy(aci[currentCameraIndex].Name, cameraName, CAMERA_NAME_SIZE-1);
#ifdef IS_RPi
			// These tokens don't appear on ZWO camera lines.
// TODO: Should we set aci[] for these tokens for ZWO cameras?
			strncpy(aci[currentCameraIndex].Module, cameraModule, MODULE_SIZE-1);
			aci[currentCameraIndex].Module_len = module_len;
			aci[currentCameraIndex].MaxHeight = atol(getToken(line, '\t'));
			aci[currentCameraIndex].MaxWidth = atol(getToken(line, '\t'));
			aci[currentCameraIndex].IsColorCam = do_ASI_BOOL(getToken(line, '\t'), on_line);
			aci[currentCameraIndex].BayerPattern = do_ASI_BAYER_PATTERN(getToken(line, '\t'), on_line);
			char *t;
			int c;
			t = getToken(line, '\t');
			c = sscanf(t, "%d %d %d %d %d",
				&aci[currentCameraIndex].SupportedBins[0],
				&aci[currentCameraIndex].SupportedBins[1],
				&aci[currentCameraIndex].SupportedBins[2],
				&aci[currentCameraIndex].SupportedBins[3],
				&aci[currentCameraIndex].SupportedBins[4]);
			aci[currentCameraIndex].SupportedBins[c] = 0;	// 0 means end of list
											//
			char *svf = getToken(line, '\t');	// a string so needs to be parsed after all the getToken()'s.
			aci[currentCameraIndex].PixelSize = atof(getToken(line, '\t'));
			aci[currentCameraIndex].IsCoolerCam = do_ASI_BOOL(getToken(line, '\t'), on_line);
			aci[currentCameraIndex].BitDepth = atoi(getToken(line, '\t'));
			aci[currentCameraIndex].SupportsTemperature = do_ASI_BOOL(getToken(line, '\t'), on_line);
			aci[currentCameraIndex].SupportsAutoFocus = do_ASI_BOOL(getToken(line, '\t'), on_line);
			strncpy(aci[currentCameraIndex].Sensor, cameraModule, SENSOR_SIZE-1);

			c = getTokenCount(svf, ' ');
			(void) getToken(NULL, ' ');
			for (int i=0; i<c; i++)
			{
				char *f = getToken(svf, ' ');
				aci[currentCameraIndex].SupportedVideoFormat[i] = do_ASI_IMAGE_TYPE(f, on_line);
			}
#endif

			RPiCameras[currentCameraIndex].CameraInfo = &aci[currentCameraIndex];
			if (CG.debugLevel >= 4)
			{
				char *m;
#ifdef IS_RPi
				m = aci[currentCameraIndex].Module;
#else
				m = aci[currentCameraIndex].Name;
#endif
				Log(4, "Saving module [%s], name [%s] from aci[%d] to RPiCameras[%d].CameraInfo\n",
					m, aci[currentCameraIndex].Name, currentCameraIndex, currentCameraIndex);
			}
			Log(4, ">>> Also saving from CCs[%d] to RPiCameras[%d].ControlCaps\n",
				currentCameraIndex, currentCameraIndex);
			// Contents filled in below.
			RPiCameras[currentCameraIndex].ControlCaps = &CCs[currentCameraIndex][0];
			for (int i=0; i < MAX_NUM_CONTROL_CAPS; i++)
			{
				// Mark the end of the list.
				RPiCameras[currentCameraIndex].ControlCaps[i].ControlType = (ASI_CONTROL_TYPE) -1;
			}
		}

		else if (strcmp(lt, "libcamera") == 0)
		{
			if (! want_cc)
				continue;

			// Possible inputs:
			//	libcamera  End
			//	libcamera  cap_name  cap_description  cap_max  cap_min  cap_default  cap_current  cap_auto  cap_writeable  cap_control_type

			cap_name = getToken(line, '\t');
			if (strcmp(cap_name, "End") == 0)
			{
				want_cc = false;
				continue;
			}

			if (num_tokens != controlCapsTokens)
			{
				Log(0, "%s: ERROR: Line %d: expected %d tokens, found %d in %s [%s].\n",
					CG.ME, on_line, controlCapsTokens, num_tokens, CG.connectedCamerasFile, full_line);
				want_cc = false;
				continue;
			}

			on_cap++;

			strcpy(CCs[currentCameraIndex][on_cap].Name, cap_name);

			char *t;
			t = getToken(line, '\t');
			cap_description = t;
			strcpy(CCs[currentCameraIndex][on_cap].Description, cap_description);
			
			t = getToken(line, '\t');
			cap_max = atof(t);
			CCs[currentCameraIndex][on_cap].MaxValue = cap_max;

			t = getToken(line, '\t');
			cap_min = atof(t);
			CCs[currentCameraIndex][on_cap].MinValue = cap_min;

			t = getToken(line, '\t');
			cap_default = atof(t);
			CCs[currentCameraIndex][on_cap].DefaultValue = cap_default;

			t = getToken(line, '\t');
#ifdef IS_RPi
			cap_current = atof(t);
			CCs[currentCameraIndex][on_cap].CurrentValue = cap_current;
#else
			cap_current = cap_current;	// keeps compiler quiet
#endif

			t = getToken(line, '\t');
			cap_auto = do_ASI_BOOL(t, on_line);
			CCs[currentCameraIndex][on_cap].IsAutoSupported = cap_auto;

			t = getToken(line, '\t');
			cap_writeable = do_ASI_BOOL(t, on_line);
			CCs[currentCameraIndex][on_cap].IsWritable = cap_writeable;

			t = getToken(line, '\t');
			cap_control_type = do_ASI_CONTROL_TYPE(t, on_line);
			CCs[currentCameraIndex][on_cap].ControlType = cap_control_type;
// printf("CCs[%d][%d].ControlType=%d\n", currentCameraIndex, on_cap, cap_control_type);
		}
		else
		{
			// "line" ends with newline
			Log(1, "%s: WARNING: skipping invalid line line %d in '%s': %s",
				CG.ME, on_line, basename(CG.connectedCamerasFile), full_line);
		}
	}

#ifdef IS_ZWO
	int  ZWOnum = ASIGetNumOfConnectedCameras();
	if (ZWOnum != numThisType)
	{
		const char *t = "ERROR";
		int logLevel = 0;
		if (CG.refreshMode)
		{
			t = "WARNING";
			logLevel = 1;	// doesn't add message to WebUI
		}
		Log(logLevel, "%s: %s: mismatch with number of ZWO cameras connected: per ZWO SDK: %d, per %s: %d\n",
			CG.ME, t, ZWOnum, CG.connectedCamerasFile, numThisType);

		Log(1, "Physically Attached Cameras:\n");
		ASI_CAMERA_INFO info;
		for (int i=0; i < ZWOnum; i++)
		{
			Log(1, "    Camera # %d: ", i);
			ASI_ERROR_CODE ret = ASIGetCameraProperty(&info, i);
			if (ret != ASI_SUCCESS)
			{
				char *getRetCode(ASI_ERROR_CODE code);
				Log(1, "%s: cannot get information: %s.\n", t, getRetCode(ret));
			}
			else
			{
				Log(1, "Name: %s, CameraID: %d, MaxHeight: %ld, MaxWidth: %ld\n",
					info.Name, info.CameraID, info.MaxHeight, info.MaxWidth);
			}
		}

		if (! CG.refreshMode)
		{
			closeUp(EXIT_ERROR_STOP);
		}
	}
#endif


	// These checks should "never" fail since allsky.sh created the input file
	// based on what's connected.
	if (numThisType == 0)
	{
		Log(0, "%s: ERROR: No %s cameras found.\n", CG.ME, CAMERA_TYPE);
		closeUp(EXIT_NO_CAMERA);
	}
	if (! cameraMatch)
	{
		if (CG.cameraNumber != NOT_SET)
		{
			char more[100];
			if (cameraMatch_onModel != NULL)
			{
				sprintf(more, ", however it was found at position %d.", cameraMatch_onModel_number);
			} else {
				sprintf(more, ".");
			}
			Log(0, "%s: ERROR: '%s' camera not found at position %d%s\n", CG.ME, CG.cm, CG.cameraNumber, more);
		}
		else
		{
			Log(0, "%s: ERROR: camera model [%s] not found.\n", CG.ME, CG.cm);
		}
		closeUp(EXIT_NO_CAMERA);
	}

	return(numThisType);	// Number of cameras
}

#ifdef IS_ZWO

// To keep the compiler quiet, we need to define these - they are RPi only.
// It doesn't matter what the value is.
#define SATURATION	(ASI_CONTROL_TYPE) 0
#define CONTRAST	(ASI_CONTROL_TYPE) 0
#define SHARPNESS	(ASI_CONTROL_TYPE) 0
#define EV			(ASI_CONTROL_TYPE) 0

// Same ideas as for RPi but some different options.
// These must match in number and order to the ASI_CONTROL_TYPE enum in ASICamera2.h.
char const *argumentNames[][2] = {
	{ "Gain", "gain" },								// day/night
	{ "Exposure", "exposure" },						// day/night
	{ "Gamma", "gamma" },
	{ "WB_R", "wbr" },								// day/night
	{ "WB_B", "wbb" },								// day/night
	{ "Offset", "offset" },
	{ "BandWidth", "usb" },
	{ "OverCLK" "" },
	{ "Temperature", "" },							// read-only so no argument
	{ "Flip", "flip" },
	{ "AutoExpMaxGain", "maxautogain" },			// day/night
	{ "AutoExpMaxExpMS", "maxautoexposure" },		// day/night
	{ "AutoExpTargetBrightness", "brightness" },	// day/night
	{ "HardwareBin", "" },
	{ "HighSpeedMode", "" },
	{ "CoolerPowerPerc", "" },						// read-only so no argument
	{ "TargetTemp", "targettemp" },
	{ "CoolerOn", "enablecooler" },					// day/night
	{ "MonoBin", "" },
	{ "FanOn", "??" },				// correct Control name?
	{ "PatternAdjust", "" },		// correct Control name?
	{ "AntiDewHeater", "" },		// correct Control name?
	{ "FanAdjust", "" },
	{ "PwrledBright", "" },
	{ "USBHubReset", "" },
	{ "GPSSupport", "" },
	{ "GPSStartLine", "" },
	{ "GPSEndLine", "" },
	{ "RollingInterval", "" },
	{ "future use 1", "" },		// in case ZWO adds more and we don't realize it
	{ "future use 2", "" },
	{ "future use 3", "" },
};
int const argumentNamesSize =  sizeof(argumentNames) / sizeof(argumentNames[0]);

int stopExposure(int cameraID)
{
	return((int) ASIStopExposure(cameraID));
}
int stopVideoCapture(int cameraID)
{
	return((int) ASIStopVideoCapture(cameraID));
}
int closeCamera(int cameraID)
{
	return((int) ASICloseCamera(cameraID));
}

int getCameraNumber()
{
	return(CG.cameraNumber);
}

ASI_ID cameraID;	// USB 3 cameras only
unsigned char cID[sizeof(cameraID)+1] = { '[', 'n', 'o', 'n', 'e', ']', 0 };
bool hasCameraID = false;

ASI_ID getCameraID(ASI_CAMERA_INFO camInfo)
{
	// To CLEAR the camera ID:		cameraID.id[0] = '\0'; ASISetID(camInfo.CameraID, cameraID);
	cameraID.id[0] = '\0';
	if (camInfo.IsUSB3Camera == ASI_TRUE && ASIGetID(camInfo.CameraID, &cameraID) == ASI_SUCCESS)
	{
		if (cameraID.id[0] != '\0')
		{
			hasCameraID = true;
			unsigned int i;
			for (i=0; i<sizeof(cameraID.id); i++)
				cID[i] = (char) cameraID.id[i];
			cID[i] = '\0';
		}
	}

	return(cameraID);
}

char const *getZWOexposureType(ZWOexposure t)
{
	if (t == ZWOsnap) return("snapshot");
	if (t == ZWOvideoOff) return("video off between frames");
	if (t == ZWOvideo) return("video (original)");
	return("invalid type");
}

#endif		// IS_RPi


//-----------------------------------------------------------------------------------------
// Routines common to all camera types
//-----------------------------------------------------------------------------------------


// Display ASI errors in human-readable format
char *getRetCode(ASI_ERROR_CODE code)
{
	static char retCodeBuffer[100];
	std::string ret;

	if (code == ASI_SUCCESS) ret = "ASI_SUCCESS";
	else if (code == ASI_ERROR_INVALID_INDEX) ret = "ASI_ERROR_INVALID_INDEX";
	else if (code == ASI_ERROR_INVALID_CONTROL_TYPE) ret = "ASI_ERROR_INVALID_CONTROL_TYPE";
	else if (code == ASI_ERROR_GENERAL_ERROR) ret = "ASI_ERROR_GENERAL_ERROR";
#ifdef IS_ZWO
	else if (code == ASI_ERROR_INVALID_ID) ret = "ASI_ERROR_INVALID_ID";
	else if (code == ASI_ERROR_CAMERA_CLOSED) ret = "ASI_ERROR_CAMERA_CLOSED";
	else if (code == ASI_ERROR_CAMERA_REMOVED) ret = "ASI_ERROR_CAMERA_REMOVED";
	else if (code == ASI_ERROR_INVALID_PATH) ret = "ASI_ERROR_INVALID_PATH";
	else if (code == ASI_ERROR_INVALID_FILEFORMAT) ret = "ASI_ERROR_INVALID_FILEFORMAT";
	else if (code == ASI_ERROR_INVALID_SIZE) ret = "ASI_ERROR_INVALID_SIZE";
	else if (code == ASI_ERROR_INVALID_IMGTYPE) ret = "ASI_ERROR_INVALID_IMGTYPE";
	else if (code == ASI_ERROR_OUTOF_BOUNDARY) ret = "ASI_ERROR_OUTOF_BOUNDARY";
	else if (code == ASI_ERROR_TIMEOUT)
	{
		ret = "ASI_ERROR_TIMEOUT";
		if (CG.ZWOexposureType == ZWOvideoOff)
			ret += " (video off between images)";
		else if (CG.ZWOexposureType == ZWOvideo)
			ret += " (original video mode)";
		// else just return ASI_ERROR_TIMEOUT.  Should never happen in ZWOsnap mode.
	}
	else if (code == ASI_ERROR_INVALID_SEQUENCE) ret = "ASI_ERROR_INVALID_SEQUENCE";
	else if (code == ASI_ERROR_BUFFER_TOO_SMALL) ret = "ASI_ERROR_BUFFER_TOO_SMALL";
	else if (code == ASI_ERROR_VIDEO_MODE_ACTIVE) ret = "ASI_ERROR_VIDEO_MODE_ACTIVE";
	else if (code == ASI_ERROR_EXPOSURE_IN_PROGRESS) ret = "ASI_ERROR_EXPOSURE_IN_PROGRESS";
#endif
	else if (code == ASI_ERROR_END) ret = "ASI_ERROR_END";
	else if (code == -1) ret = "Non-ASI ERROR";
	else ret = "UNKNOWN ASI ERROR";

	sprintf(retCodeBuffer, "%s (%d)", ret.c_str(), (int) code);
	return(retCodeBuffer);
}


// Get the number of cameras PHYSICALLY connected, making sure there's at least one.
void processConnectedCameras()
{
	// This also sets global totalNum_connectedCameras.
	CG.numCameras = getConnectedCameras();
	if (CG.numCameras == 0)
	{
		Log(0, "*** %s: ERROR: No Connected Camera...\n", CG.ME);
		closeUp(EXIT_NO_CAMERA);		// If there are no cameras we can't do anything.
	}
	if (CG.cameraNumber >= CG.numCameras)
	{
		Log(0, "*** %s: ERROR: Camera number %d not connected.  Highest number is %d.\n",
			CG.ME, CG.cameraNumber, CG.numCameras-1);
		closeUp(EXIT_NO_CAMERA);
	}

	if (CG.debugLevel >= 5) showConnectedCameras();

	Log(4, "\nAttached %s Cameras:\n", CAMERA_TYPE);
	ASI_CAMERA_INFO info;
	int cam_num = 0;
	// NOTE: CG.numCameras is the number of cameras of the current type, but
	// connectedCameras[] is for all types so may be larger than CG.numCameras.

//x	for (int cc=0; cc < CG.numCameras; cc++)
	for (int cc=0; cc < totalNum_connectedCameras; cc++)
	{
		CONNECTED_CAMERAS *cC = &connectedCameras[cc];

		// Ignore any cameras not of our type.
		if (strcmp(cC->Type, CAMERA_TYPE) != 0)
			continue;

		if (CG.numCameras >= 1 && CG.debugLevel >= 4)
			printf("  - %d", cam_num);


		ASI_ERROR_CODE e = ASIGetCameraProperty(&info, cam_num);
		if (e != ASI_SUCCESS)
		{
#ifdef IS_ZWO	// RPi version already displayed message.
			int logLevel = CG.refreshMode ? 1 : 0;
			Log(logLevel, " %s %s - WARNING: cannot get information for camera: %s\n", cC->Type, cC->Name, getRetCode(e));
#endif
			cam_num++;
			continue;
		}

#ifdef IS_RPi
		snprintf(cC->Sensor, FULL_SENSOR_SIZE, "%s [%s]", info.Name, info.Sensor);
#endif
		if (CG.numCameras >= 1 && CG.debugLevel >= 4)
		{
			char *cm;
#ifdef IS_RPi
			cm = cC->Sensor;
#else
			cm = info.Name;
#endif
			printf(" %s ", cm);
			printf(" %s\n", cam_num == CG.cameraNumber ? " (selected)" : "");
		}

		cam_num++;
	}
}


// Get the camera control with the specified control type.
ASI_ERROR_CODE getControlCapForControlType(
		int iCameraIndex,
		ASI_CONTROL_TYPE ControlType,
		ASI_CONTROL_CAPS *pControlCap)
{
	if (iCameraIndex < 0 || iCameraIndex >= CG.numCameras)
		return(ASI_ERROR_INVALID_INDEX);

	if (iNumOfCtrl == NOT_SET)
		return(ASI_ERROR_GENERAL_ERROR);

	for (int i=0; i < iNumOfCtrl ; i++)
	{
		ASI_CONTROL_CAPS cc;
		ASI_ERROR_CODE ret;
		ret = ASIGetControlCaps(iCameraIndex, i, &cc);
		if (ret != ASI_SUCCESS) {
			Log(3, "%s: ASIGetControlCaps(%d, %i, &cc) failed: %s\n",
				CG.ME, iCameraIndex, i, getRetCode(ret));
			return(ret);
		}
		if (ControlType == cc.ControlType)
		{
			*pControlCap = cc;
			return(ASI_SUCCESS);
		}
	}

	return(ASI_ERROR_INVALID_CONTROL_TYPE);
}


// Get the camera's serial number, if it has one.
char sn[100] = { 0 };
bool hasSerialNumber = true;

char *getSerialNumber(int camNum)
{
	ASI_SN serialNumber;
	ASI_ERROR_CODE asiRetCode = ASIGetSerialNumber(camNum, &serialNumber);
	if (asiRetCode != ASI_SUCCESS)
	{
		hasSerialNumber = false;
		if (asiRetCode == ASI_ERROR_GENERAL_ERROR)
			snprintf(sn, sizeof(sn), "[not supported]");
		else
			Log(1, "*** %s: WARNING: unable to get camera serial number (%s)\n",
				CG.ME, getRetCode(asiRetCode));
	}
	else if (serialNumber.id[0] == '\0')
	{
		snprintf(sn, sizeof(sn), "[none]");
	}
	else
	{
		// TODO: If RPi ever supports serial number, this code may need to change.
		char digit[3];
		for (unsigned int i=0; i<sizeof(serialNumber.id); i++)
		{
			snprintf(digit, sizeof(digit), "%02x", serialNumber.id[i]);
			strcat(sn, digit);
		}
	}

	return(sn);
}

// Remove the camera type from the name if it's there.
// ZWO cameras' names tend to look like: "ZWO ASI178MC" and we just want "ASI178MC".
char *skipType(char *cameraName)
{
	static char *p;
	p = cameraName;
	int l = strlen(CAMERA_TYPE);

	if (strncmp(CAMERA_TYPE, p, l) == 0)
		p += l;
	if (*p == ' ') p++;		// skip optional space
	return(p);
}


// Get the camera model, removing the camera type from the name if it's there.
char *getCameraModel(char *cameraName)
{
	static char cameraModel[CAMERA_NAME_SIZE + 1];
	strcpy(cameraModel, skipType(cameraName));

	return(cameraModel);
}

// Save information on the specified camera.
// This info is used by the WebUI's "Settings" page.
void saveCameraInfo(
		ASI_CAMERA_INFO cameraInfo,
		char const *file,
		int width, int height,
		double pixelSize,
		char const *bayer)
{
	char *sn = getSerialNumber(cameraInfo.CameraID);
	char camModel[CAMERA_NAME_SIZE + 1];
	strncpy(camModel, getCameraModel(cameraInfo.Name), CAMERA_NAME_SIZE);

	FILE *f;
	if (strcmp(file, "-") == 0)
	{
		f = stdout;
		file = "stdout";
	}
	else
	{
		f = fopen(file, "w");
		if (f == NULL)
		{
			Log(0, "%s: ERROR: Unable to open '%s': %s\n", CG.ME, file, strerror(errno));
			closeUp(EXIT_ERROR_STOP);
		}
	}
	Log(4, "saveCameraInfo(): saving to %s\n", file);

	// output basic information on camera as well as all it's capabilities
	fprintf(f, "{\n");
	fprintf(f, "\t\"cameraInfo\" : \"%s;%d;%s", CAMERA_TYPE, CG.cameraNumber, camModel);
#ifdef IS_RPi
	fprintf(f, ";%s", cameraInfo.Sensor);
#endif
	fprintf(f, "\",\n");
		fprintf(f, "\t\"cameras\" : [\n");
		int num = 0;
		bool foundThisModel = false;
		for (int cc=0; cc < totalNum_connectedCameras; cc++)
		{
			CONNECTED_CAMERAS *cC = &connectedCameras[cc];
			if (num > 0)
			{
				fprintf(f, ",");		// comma on all but last one
				fprintf(f, "\n");
			}
			char *cm = getCameraModel(cC->Name);
			Log(4, "cC->Name=%s, cm=%s\n", cC->Name, cm);
			if (strcmp(cm, camModel) == 0)
			{
				foundThisModel = true;
			}
			char m[100];
#ifdef IS_RPi
			snprintf(m, sizeof(m)-1, "%s [%s]", cm, cC->Sensor);
#else
			snprintf(m, sizeof(m)-1, "%s", cm);
#endif
			fprintf(f, "\t\t{ \"value\" : \"%s;%d;%s;%s\", \"label\" : \"%s %s\" }",
				cC->Type, cC->cameraID, cm,
#ifdef IS_RPi
				skipType(cC->Sensor),
#else
				cm,
#endif
				cC->Type, cm
			);

			num++;
		}
		fprintf(f, "\n\t],\n");

// XXXXX TODO OLD: can delete
	fprintf(f, "\t\"cameraType\" : \"%s\",\n", CAMERA_TYPE);
		fprintf(f, "\t\"cameraTypes\" : [\n");
		for (int camType = 0; camType < num_connectedCameraTypes; camType++)
		{
			fprintf(f, "\t\t{ \"value\" : \"%s\", \"label\" : \"%s\" },\n",
				connectedCameraTypes[camType], connectedCameraTypes[camType]);
		}
		fprintf(f, "\t\t{ \"value\" : \"%s\", \"label\" : \"%s\" }\n", "Refresh", "Refresh");
		fprintf(f, "\t],\n");
	fprintf(f, "\t\"cameraName\" : \"%s\",\n", cameraInfo.Name);
	fprintf(f, "\t\"cameraModel\" : \"%s\",\n", camModel);
		fprintf(f, "\t\"cameraModels\" : [\n");
		num = 0;
		foundThisModel = false;
		for (int cc=0; cc < totalNum_connectedCameras; cc++)
		{
			CONNECTED_CAMERAS *cC = &connectedCameras[cc];
			if (strcmp(cC->Type, CAMERA_TYPE) != 0)
				continue;

			if (num > 0)
			{
				fprintf(f, ",");		// comma on all but last one
				fprintf(f, "\n");
			}
			char *cm = getCameraModel(cC->Name);
			if (strcmp(cm, camModel) == 0)
			{
				foundThisModel = true;
			}
			fprintf(f, "\t\t{ \"value\" : \"%s\", \"label\" : \"%s\" }",
				cm,
#ifdef IS_RPi
				skipType(cC->Sensor)
#else
				cm
#endif
			);

			num++;
		}
		fprintf(f, "\n\t],\n");

		if (! foundThisModel)
		{
			Log(0, "%s: ERROR: Currently connected camera '%s %s' not found in '%s'.\n",
				CG.ME, CAMERA_TYPE, camModel, CG.connectedCamerasFile);
			if (f != stdout)
				fclose(f);
			closeUp(EXIT_ERROR_STOP);
		}
#ifdef IS_RPi
	fprintf(f, "\t\"sensor\" : \"%s\",\n", cameraInfo.Sensor);
#endif
#ifdef IS_ZWO
	fprintf(f, "\t\"cameraID\" : \"%s\",\n", hasCameraID ? (char const *)cID : "");
#endif
	fprintf(f, "\t\"cameraNumber\" : %d,\n", CG.cameraNumber);

	fprintf(f, "\t\"serialNumber\" : \"%s\",\n", hasSerialNumber ? sn : "");
	fprintf(f, "\t\"sensorWidth\" : %d,\n", width);
	fprintf(f, "\t\"sensorHeight\" : %d,\n", height);
	fprintf(f, "\t\"pixelSize\" : %1.2f,\n", pixelSize);
	fprintf(f, "\t\"supportedBins\" : [\n");
		for (unsigned int i = 0; i < sizeof(cameraInfo.SupportedBins); ++i)
		{
			int b = cameraInfo.SupportedBins[i];
			if (b == 0)
			{
				break;
			}
			if (i > 0)
			{
				fprintf(f, ",");		// comma on all but last one
				fprintf(f, "\n");
			}
			fprintf(f, "\t\t{ \"value\" : %d, \"label\" : \"%dx%d\" }", b, b, b);
		}
	fprintf(f, "\n\t],\n");

	fprintf(f, "\t\"hasSensorTemperature\" : %s,\n", CG.supportsTemperature ? "true" : "false");
	fprintf(f, "\t\"colorCamera\" : %s,\n", cameraInfo.IsColorCam ? "true" : "false");
	if (cameraInfo.IsColorCam)
		fprintf(f, "\t\"bayerPattern\" : \"%s\",\n", bayer);
	fprintf(f, "\t\"bitDepth\" : %d,\n", cameraInfo.BitDepth);
	if (CG.cmdToUse != NULL)
		fprintf(f, "\t\"acquisitionCommand\" : \"%s\",\n", CG.cmdToUse);

#ifdef IS_RPi
	fprintf(f, "\t\"autoFocus\" : %s,\n", cameraInfo.SupportsAutoFocus ? "true" : "false");
	fprintf(f, "\t\"supportedRotations\": [\n");
		fprintf(f, "\t\t{ \"value\" : 0, \"label\" : \"None\" },\n");
		fprintf(f, "\t\t{ \"value\" : 180, \"label\" : \"180 degrees\" }\n");
	fprintf(f, "\t],\n");
#endif

	fprintf(f, "\t\"supportedImageFormats\": [\n");
		fprintf(f, "\t\t{ ");
		fprintf(f, "\"value\" : %d, ", AUTO_IMAGE_TYPE);
		fprintf(f, "\"label\" : \"%s\"", "auto");
		fprintf(f, " },\n");
		for (unsigned int i = 0; i < sizeof(cameraInfo.SupportedVideoFormat); i++)
		{
			ASI_IMG_TYPE it = cameraInfo.SupportedVideoFormat[i];
			if (it == ASI_IMG_END)
			{
				break;
			}
			if (i > 0)
			{
				fprintf(f, ",");		// comma on all but last one
				fprintf(f, "\n");
			}
			fprintf(f, "\t\t{ ");
			fprintf(f, "\"value\" : %d, ", (int) it);
			fprintf(f, "\"label\" : \"%s\"",
				it == ASI_IMG_RAW8 ?  "RAW8" :
				it == ASI_IMG_RGB24 ?  "RGB24" :
				it == ASI_IMG_RAW16 ?  "RAW16" :
				it == ASI_IMG_Y8 ?  "Y8" :
				"unknown format");
			fprintf(f, " }");
		}
	fprintf(f, "\n\t],\n");


	// Add some other things the camera supports, or the software supports for this camera.
	// Adding it to the "controls" array makes the code that checks what's available easier.
	fprintf(f, "\t\"controls\": [\n");

#ifdef IS_ZWO
	// Setting the sensor width and height with libcamera does a digital zoom,
	// then resizes the resulting image back to the original size.

	// sensor size was also saved above, but this is the size the user can change.
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"sensorWidth\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"width\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");		// TODO: I <think> some ZWO cameras have a min
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", width);
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"sensorHeight\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"height\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");		// TODO: I <think> some ZWO cameras have a min
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", height);
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");
#endif

	// Crop values
	float maxCropPercent = 0.9;	// Don't allow full size
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageCropTop\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imagecroptop\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", int(height * maxCropPercent));
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageCropRight\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imagecropright\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", int(width * maxCropPercent));
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageCropBottom\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imagecropbottom\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", int(height * maxCropPercent));
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageCropLeft\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imagecropleft\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d,\n", int(width * maxCropPercent));
	fprintf(f, "\t\t\t\"DefaultValue\" : 0\n");
	fprintf(f, "\t\t},\n");

	// Max values for images, timelapse, ...
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"timelapseWidth\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"timelapsewidth\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", width);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"timelapseHeight\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"timelapseheight\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", height);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"minitimelapseWidth\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"minitimelapsewidth\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", width);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"minitimelapseHeight\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"minitimelapseheight\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", height);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageresizeuploadsWidth\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imageresizeuploadswidth\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", width);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"imageresizeuploadsHeight\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"imageresizeuploadsheight\",\n");
	fprintf(f, "\t\t\t\"MaxValue\" : %d\n", height);
	fprintf(f, "\t\t},\n");

	// Autogain - RPi should be on, ZWO off (until we implement the RPi autoexposure/gain algorithm on ZWO).
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "dayautogain");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "dayautogain");
	fprintf(f, "\t\t\t\"DefaultValue\" : %s\n",
#ifdef IS_ZWO
		"false"
#else
		"true"
#endif
		);
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "nightautogain");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "nightautogain");
	fprintf(f, "\t\t\t\"DefaultValue\" : %s\n",
#ifdef IS_ZWO
		"false"
#else
		"true"
#endif
		);
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"delayBetweenImages_ms\",\n");
	fprintf(f, "\t\t\t\"argumentName\" : \"delay\",\n");
	fprintf(f, "\t\t\t\"MinValue\" : %ld,\n", CG.minDelay_ms);
	fprintf(f, "\t\t\t\"MaxValue\" : \"%s\"\n", "none");
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "daymean");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "daymean");
	fprintf(f, "\t\t\t\"MinValue\" : 0.0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : 1.0,\n");
	fprintf(f, "\t\t\t\"DefaultValue\" : %.1f\n", CG.myModeMeanSetting.dayMean);
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "DayMeanThreshold");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "daymeanthreshold");
	fprintf(f, "\t\t\t\"MinValue\" : 0.01,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : 1.0,\n");
	fprintf(f, "\t\t\t\"DefaultValue\" : %.2f\n", CG.myModeMeanSetting.dayMean_threshold);
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "nightmean");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "nightmean");
	fprintf(f, "\t\t\t\"MinValue\" : 0.0,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : 1.0,\n");
	fprintf(f, "\t\t\t\"DefaultValue\" : %.1f\n", CG.myModeMeanSetting.nightMean);
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "NightMeanThreshold");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "nightmeanthreshold");
	fprintf(f, "\t\t\t\"MinValue\" : 0.01,\n");
	fprintf(f, "\t\t\t\"MaxValue\" : 1.0,\n");
	fprintf(f, "\t\t\t\"DefaultValue\" : %.2f\n", CG.myModeMeanSetting.nightMean_threshold);
	fprintf(f, "\t\t},\n");

	if (CG.isColorCamera) {
		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "AutoWhiteBalance");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "awb");
		fprintf(f, "\t\t\t\"DefaultValue\" : false\n");
		fprintf(f, "\t\t},\n");
	}
	if (CG.isCooledCamera) {
		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "EnableCooler");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "enablecooler");
		fprintf(f, "\t\t\t\"DefaultValue\" : false\n");
		fprintf(f, "\t\t},\n");
	}
	if (CG.supportsAggression) {
		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "aggression");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "aggression");
		fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
		fprintf(f, "\t\t\t\"MaxValue\" : 100,\n");
		fprintf(f, "\t\t\t\"DefaultValue\" : %ld\n", CG.aggression);
		fprintf(f, "\t\t},\n");
	}
	if (CG.gainTransitionTimeImplemented) {
		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "gaintransitiontime");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "gaintransitiontime");
		fprintf(f, "\t\t\t\"MinValue\" : 0,\n");
		fprintf(f, "\t\t\t\"DefaultValue\" : %ld\n", CG.gainTransitionTime);
		fprintf(f, "\t\t},\n");
	}

#ifdef IS_ZWO
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "autousb");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "autousb");
	fprintf(f, "\t\t\t\"DefaultValue\" : true\n");
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "histogrambox");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "histogrambox");
	fprintf(f, "\t\t\t\"DefaultValue\" : \"%s\"\n", CG.HB.sArgs);
	fprintf(f, "\t\t},\n");

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "ZWOexposureType");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "zwoexposuretype");
	fprintf(f, "\t\t\t\"DefaultValue\" : %d\n", ZWOsnap);
	fprintf(f, "\t\t},\n");
#endif

#ifdef IS_RPi
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "ExtraArguments");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\"\n", "extraargs");
	fprintf(f, "\t\t},\n");

	if (CG.ct == ctRPi) {
		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "TuningFile");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "tuningfile");
		fprintf(f, "\t\t\t\"DefaultValue\" : \"\"\n");
		fprintf(f, "\t\t},\n");

		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "Rotation");
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\"\n", "rotation");
		fprintf(f, "\t\t},\n");
	}
#endif

	double minGain=0.0, maxGain=0.0;
	int div_by;

	for (int i = 0; i < iNumOfCtrl; i++)
	{
		ASI_CONTROL_CAPS cc;
		ASI_ERROR_CODE ret = ASIGetControlCaps(cameraInfo.CameraID, i, &cc);
		if (ret != ASI_SUCCESS) {
			Log(0, "%s: ASIGetControlCaps(%d, %d...) failed with %s\n",
				CG.ME, cameraInfo.CameraID, i, getRetCode(ret));
			continue;
		}
		if (cc.ControlType >= argumentNamesSize) {
			Log(0, "%s: ccControlType (%d) >= argumentNamesSize (%d)\n",
				CG.ME, cc.ControlType, argumentNamesSize);
// TODO: should we exit ??
			continue;
		}

		// blank names means it's unsupported
		if (cc.Name[0] == '\0')
		{
			continue;
		}

		// blank argument name means we don't have a command-line argument for it
		char const *a =  argumentNames[cc.ControlType][1];
		if (a == NULL || a[0] == '\0')
		{
			continue;
		}

		if (strcmp(cc.Name, "Exposure") == 0) {
			// The camera's values are in microseconds (us),
			// but the WebUI displays in milliseconds (ms) so convert.
			div_by = US_IN_MS;
		} else {
			div_by = 1;
		}
		double min = cc.MinValue / (double)div_by;
		double max = cc.MaxValue / (double)div_by;
		double def = cc.DefaultValue / (double)div_by;
#ifdef IS_ZWO
		if (strcmp(cc.Name, "AutoExpMaxExpMS") == 0) {
			// ZWO defaults for this setting are extremely low, so use the max value.
			def = cc.MaxValue / (double)div_by;
		}
#endif

// XXXXXXXXX this is to help determine why some float settings are being output as integers
if (0) {
  if (strcmp(cc.Name,"Gain") == 0 && CG.debugLevel >= 4)
  {
  printf("===== cc.MinValue=%1.2f, min=%1.2f   cc.MaxValue=%1.2f, max=%1.2f, iNumOfCtrl=%d\n",
	(double) cc.MinValue, min, (double) cc.MaxValue, max, iNumOfCtrl);
  printf("MinValue : %s,\n", LorF(min, "%ld", "%.3f"));
  printf("MaxValue : %s,\n", LorF(max, "%ld", "%.3f"));
  }
}

		fprintf(f, "\t\t{\n");
		fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", cc.Name);
		fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", a);
		fprintf(f, "\t\t\t\"MinValue\" : %s,\n", LorF(min, "%ld", "%.3f"));
		fprintf(f, "\t\t\t\"MaxValue\" : %s,\n", LorF(max, "%ld", "%.3f"));
		if (def == NO_DEFAULT)
			fprintf(f, "\t\t\t\"DefaultValue\" : \"none\",\n");
		else
			fprintf(f, "\t\t\t\"DefaultValue\" : %s,\n", LorF(def, "%ld", "%.3f"));
		fprintf(f, "\t\t\t\"IsAutoSupported\" : %s,\n", cc.IsAutoSupported == ASI_TRUE ? "true" : "false");
		fprintf(f, "\t\t\t\"IsWritable\" : %s,\n", cc.IsWritable == ASI_TRUE ? "true" : "false");
		fprintf(f, "\t\t\t\"ControlType\" : %d\n", cc.ControlType);
		fprintf(f, "\t\t},\n");

		if (strcmp(cc.Name, "Gain") == 0) {
			minGain = cc.MinValue;
			maxGain = cc.MaxValue;
		}
	}

	// These override the generic values.

	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "dayexposure");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "dayexposure");
	fprintf(f, "\t\t\t\"DefaultValue\" : %d\n", (int) (0.5 * MS_IN_SEC));
	fprintf(f, "\t\t},\n");
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "nightexposure");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "nightexposure");
	fprintf(f, "\t\t\t\"DefaultValue\" : %d\n", 10 * MS_IN_SEC);
	fprintf(f, "\t\t},\n");

	// Set the day gain to the minimum possible.
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "daygain");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "daygain");
	fprintf(f, "\t\t\t\"DefaultValue\" : %s\n", LorF(minGain, "%ld", "%.3f"));
	fprintf(f, "\t\t},\n");
	// Set the night gain to the half the max.
	fprintf(f, "\t\t{\n");
	fprintf(f, "\t\t\t\"Name\" : \"%s\",\n", "nightgain");
	fprintf(f, "\t\t\t\"argumentName\" : \"%s\",\n", "nightgain");
	fprintf(f, "\t\t\t\"DefaultValue\" : %s\n", LorF(maxGain / 2, "%ld", "%.3f"));
	fprintf(f, "\t\t}\n");		// NO COMMA ON LAST ONE


	// End the list
	fprintf(f, "\t]\n");
	fprintf(f, "}\n");

	if (f != stdout)
		fclose(f);
}

// Output basic camera information.
void outputCameraInfo(ASI_CAMERA_INFO cameraInfo, config cg,
	long width, long height, double pixelSize, char const *bayer)
{
	printf(" Camera Information:\n");
	printf("  - Type: %s\n", CAMERA_TYPE);
	printf("  - Model: %s", getCameraModel(cameraInfo.Name));
	if (strcmp(getCameraModel(cameraInfo.Name), cg.cm) != 0)
	{
		printf(" (%s)", cg.cm);
	}
	printf("\n");
#ifdef IS_ZWO
	printf("  - ID: %s\n", cID);
#endif
	printf("  - Serial Number: %s\n", getSerialNumber(cameraInfo.CameraID));
	if (cg.cameraNumber > 0)
		printf("   Camera number: %d\n", cg.cameraNumber);
	printf("  - Native Resolution: %ldx%ld\n", width, height);
	printf("  - Pixel Size: %1.2f microns\n", pixelSize);
	printf("  - Supported Bins: ");
	for (unsigned int i = 0; i < sizeof(cameraInfo.SupportedBins); ++i)
	{
		if (cameraInfo.SupportedBins[i] == 0)
			break;
		printf("%d ", cameraInfo.SupportedBins[i]);
	}
	printf("\n");

	if (cameraInfo.IsColorCam)
	{
		printf("  - Color camera, bayer pattern: %s\n", bayer);
	}
	else
	{
		printf("  - Mono camera\n");
	}
	if (cameraInfo.IsCoolerCam)
	{
		printf("  - Camera with cooling capabilities\n");
	}
	if (cg.supportsTemperature)
	{
		ASI_BOOL a;
#ifdef IS_ZWO
		long temp = 0;
#else
		double temp = 0.0;
#endif
		ASIGetControlValue(cameraInfo.CameraID, ASI_TEMPERATURE, &temp, &a);
		printf("  - Sensor temperature: ");
#ifdef IS_ZWO
		printf("%0.1f C\n", (float)temp / cg.divideTemperatureBy);
#else
		printf("not available until an image is taken.\n");
#endif
	}
	printf("  - Bit depth: %d\n", cameraInfo.BitDepth);
#ifdef IS_RPi
	printf("  - Auto focus supported: %s\n", yesNo(cameraInfo.SupportsAutoFocus));
#endif

	// Get a few values from the camera that we need elsewhere.
	ASI_CONTROL_CAPS cc;
	for (int i = 0; i < iNumOfCtrl; i++)
	{
		ASIGetControlCaps(cameraInfo.CameraID, i, &cc);
		switch (cc.ControlType) {
		case ASI_EXPOSURE:
			cg.cameraMinExposure_us = cc.MinValue;
			cg.cameraMaxExposure_us = cc.MaxValue;
			break;
		case ASI_AUTO_MAX_EXP:
			// Keep track of the camera's max auto-exposure so we don't try to exceed it.
			// MaxValue is in MS so convert to microseconds
			// If using histogram algorithm we use manual exposure so can use any max we want.
			cg.cameraMaxAutoExposure_us = cc.MaxValue * US_IN_MS;
			break;
		default:	// needed to keep compiler quiet
			break;
		}
	}
	if (cg.debugLevel >= 4)
	{
		printf("Supported image formats:\n");
		size_t s_ = sizeof(cameraInfo.SupportedVideoFormat);
		for (unsigned int i = 0; i < s_; i++)
		{
			ASI_IMG_TYPE it = cameraInfo.SupportedVideoFormat[i];
			if (it == ASI_IMG_END)
			{
				break;
			}
			printf("  - %s\n",
				it == ASI_IMG_RAW8 ?  "RAW8" :
				it == ASI_IMG_RGB24 ?  "RGB24" :
				it == ASI_IMG_RAW16 ?  "RAW16" :
				it == ASI_IMG_Y8 ?  "Y8" :
				"unknown format");
		}

		printf("Control Caps:\n");
		for (int i = 0; i < iNumOfCtrl; i++)
		{
			ASIGetControlCaps(cameraInfo.CameraID, i, &cc);
			printf("  - %s:\n", cc.Name);
			printf("    - Description = %s\n", cc.Description);
			printf("    - MinValue = %s\n", LorF(cc.MinValue, "%'ld", "%'.3f"));
			printf("    - MaxValue = %s\n", LorF(cc.MaxValue, "%'ld", "%'.3f"));
			printf("    - DefaultValue = %s\n", LorF(cc.DefaultValue, "%'ld", "%'.3f"));
			printf("    - IsAutoSupported = %d\n", cc.IsAutoSupported);
			printf("    - IsWritable = %d\n", cc.IsWritable);
			printf("    - ControlType = %d\n", cc.ControlType);
		}
	}
}

// Ensure the exposure values are valid.
bool checkExposureValues(config *cg)
{
	if (cg->dayExposure_us < cg->cameraMinExposure_us)
	{
	 	Log(1, "*** %s: WARNING: daytime exposure %'ld us less than camera minimum of %'ld us; setting to minimum\n",
			cg->ME, cg->dayExposure_us, cg->cameraMinExposure_us);
	 	cg->dayExposure_us = cg->cameraMinExposure_us;
	}
	else if (cg->dayExposure_us > cg->cameraMaxExposure_us)
	{
	 	Log(-1, "*** %s: WARNING: daytime exposure %'ld us greater than camera maximum of %'ld us; setting to maximum\n",
			cg->ME, cg->dayExposure_us, cg->cameraMaxExposure_us);
	 	cg->dayExposure_us = cg->cameraMaxExposure_us;
	}
	else if (cg->dayAutoExposure && cg->dayExposure_us > cg->cameraMaxAutoExposure_us)
	{
	 	Log(-1, "*** %s: WARNING: daytime exposure %'ld us greater than camera maximum of %'ld us; setting to maximum\n",
			cg->ME, cg->dayExposure_us, cg->cameraMaxAutoExposure_us);
	 	cg->dayExposure_us = cg->cameraMaxAutoExposure_us;
	}

	if (cg->nightExposure_us < cg->cameraMinExposure_us)
	{
	 	Log(1, "*** %s: WARNING: nighttime exposure %'ld us less than camera minimum of %'ld us; setting to minimum\n",
			cg->ME, cg->nightExposure_us, cg->cameraMinExposure_us);
	 	cg->nightExposure_us = cg->cameraMinExposure_us;
	}
	else if (cg->nightExposure_us > cg->cameraMaxExposure_us)
	{
	 	Log(-1, "*** %s: WARNING: nighttime exposure %'ld us greater than camera maximum of %'ld us; setting to maximum\n",
			cg->ME, cg->nightExposure_us, cg->cameraMaxExposure_us);
	 	cg->nightExposure_us = cg->cameraMaxExposure_us;
	}
	else if (cg->nightAutoExposure && cg->nightExposure_us > cg->cameraMaxAutoExposure_us)
	{
	 	Log(-1, "*** %s: WARNING: nighttime exposure %'ld us greater than camera maximum of %'ld us; setting to maximum\n",
			cg->ME, cg->nightExposure_us, cg->cameraMaxAutoExposure_us);
	 	cg->nightExposure_us = cg->cameraMaxAutoExposure_us;
	}

	return(true);		// only WARNINGs above
}

// Check that the specified bin is supported by this camera.
static bool checkBin(long b, ASI_CAMERA_INFO ci, char const *field)
{
	bool ok = false;
	for (unsigned int i = 0; i < sizeof(ci.SupportedBins); ++i)
	{
		if (ci.SupportedBins[i] == b)
		{
			ok = true;
			break;
		}
		if (ci.SupportedBins[i] == 0)
			break;
	}
	if (! ok)
		Log(0, "*** %s: ERROR: %s bin of %ldx%ld not supported by camera %s.\n",
			CG.ME, field, b, b, ci.Name);

	return(ok);
}

// Set defaults that depend on camera type or otherwise can't be set at compile time.
// If a value is currently NOT_CHANGED, the user didn't specify so use the default.
// Validate the command-line settings.
bool setDefaults(config *cg, ASI_CAMERA_INFO ci)
{
	if (cg->saveDir == NULL) {
		static char s[256];
		snprintf(s, sizeof(s), "%s/%s", cg->allskyHome, "tmp");
		cg->saveDir = s;
	}

	cg->tty = isatty(fileno(stdout)) ? true : false;
	cg->isColorCamera = ci.IsColorCam == ASI_TRUE ? true : false;
	cg->isCooledCamera = ci.IsCoolerCam == ASI_TRUE ? true : false;

	ASI_ERROR_CODE ret;
	ASI_CONTROL_CAPS cc;
	bool ok = true;

	if (cg->ct == ctZWO) {
		cg->supportsTemperature = true;
		// ZWO cameras return a long which is 10 times the actual temp.
		cg->divideTemperatureBy = 10.0;
		cg->supportsAggression = true;
		cg->supportsMyModeMean = false;
		cg->gainTransitionTimeImplemented = true;
		cg->imagesSavedInBackground = true;
		cg->myModeMeanSetting.dayMean = DEFAULT_DAYMEAN_ZWO;
		cg->myModeMeanSetting.nightMean = DEFAULT_NIGHTMEAN_ZWO;
		cg->myModeMeanSetting.minMean = DEFAULT_MINMEAN_ZWO;	// min number a user should enter
		cg->myModeMeanSetting.maxMean = DEFAULT_MAXMEAN_ZWO;	// max number a user should enter
		cg->myModeMeanSetting.dayMean_threshold = DEFAULT_DAYMEAN_THRESHOLD_ZWO;
		cg->myModeMeanSetting.nightMean_threshold = DEFAULT_NIGHTMEAN_THRESHOLD_ZWO;
		cg->myModeMeanSetting.minMean_threshold = DEFAULT_MINMEAN_THRESHOLD_ZWO;
		cg->myModeMeanSetting.maxMean_threshold = DEFAULT_MAXMEAN_THRESHOLD_ZWO;
		cg->myModeMeanSetting.mean_p0 = DEFAULT_MEAN_P0_ZWO;
		cg->myModeMeanSetting.mean_p1 = DEFAULT_MEAN_P1_ZWO;
		cg->myModeMeanSetting.mean_p2 = DEFAULT_MEAN_P2_ZWO;
		cg->myModeMeanSetting.minMean_p = DEFAULT_MINMEAN_P_ZWO;
		cg->myModeMeanSetting.maxMean_p = DEFAULT_MAXMEAN_P_ZWO;

	} else {	// RPi
#ifdef IS_RPi		// need this so it compiles
		cg->supportsTemperature = ci.SupportsTemperature;	// this field only exists in RPi structure
		cg->divideTemperatureBy = 1.0;
		cg->supportsAutoFocus = ci.SupportsAutoFocus;	// this field only exists in RPi structure
#endif
		cg->supportsAggression = false;
		cg->supportsMyModeMean = true;
		cg->gainTransitionTimeImplemented = false;
		cg->imagesSavedInBackground = false;
		cg->myModeMeanSetting.dayMean = DEFAULT_DAYMEAN_RPi;
		cg->myModeMeanSetting.nightMean = DEFAULT_NIGHTMEAN_RPi;
		cg->myModeMeanSetting.minMean = DEFAULT_MINMEAN_RPi;
		cg->myModeMeanSetting.maxMean = DEFAULT_MAXMEAN_RPi;
		cg->myModeMeanSetting.dayMean_threshold = DEFAULT_DAYMEAN_THRESHOLD_RPi;
		cg->myModeMeanSetting.nightMean_threshold = DEFAULT_NIGHTMEAN_THRESHOLD_RPi;
		cg->myModeMeanSetting.minMean_threshold = DEFAULT_MINMEAN_THRESHOLD_RPi;
		cg->myModeMeanSetting.maxMean_threshold = DEFAULT_MAXMEAN_THRESHOLD_RPi;
		cg->myModeMeanSetting.mean_p0 = DEFAULT_MEAN_P0_RPi;
		cg->myModeMeanSetting.mean_p1 = DEFAULT_MEAN_P1_RPi;
		cg->myModeMeanSetting.mean_p2 = DEFAULT_MEAN_P2_RPi;
		cg->myModeMeanSetting.minMean_p = DEFAULT_MINMEAN_P_RPi;
		cg->myModeMeanSetting.maxMean_p = DEFAULT_MAXMEAN_P_RPi;
	}

	if (cg->imagesSavedInBackground) {
		// Images are saved in a separate thread so need to give time for an image to be saved.
		cg->minDelay_ms = 10;
	} else {
		// The capture program waits for the image to be saved.
		cg->minDelay_ms = 0;
	}

	// The remaining settings are camera-specific and have camera defaults.

	// Get values used in several validations.
	ret = getControlCapForControlType(cg->cameraNumber, ASI_EXPOSURE, &cc);
	if (ret == ASI_SUCCESS)
	{
		cg->cameraMinExposure_us = cc.MinValue;
		cg->cameraMaxExposure_us = cc.MaxValue;

		ret = getControlCapForControlType(cg->cameraNumber, ASI_AUTO_MAX_EXP, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->cameraMaxAutoExposure_us = cc.MaxValue * US_IN_MS;
		} else {
			Log(0, "%s: ASI_AUTO_MAX_EXP failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	} else {
		Log(0, "%s: ASI_EXPOSURE failed with %s\n", cg->ME, getRetCode(ret));
		ok = false;
	}

	signal(SIGINT, IntHandle);		// When run at the command line, this signal terminates us.
	signal(SIGTERM, IntHandle);		// The service sends SIGTERM to end this program.
	signal(SIGHUP, IntHandle);		// SIGHUP means restart.

	return(ok);
}

// If a value is currently NOT_CHANGED, the user didn't specify so use the default.
// Validate the command-line settings.
// For cameras that use an external application to take pictures,
// set any default values specified by the user to IS_DEFAULT so we don't pass the
// value to the external program.
bool validateSettings(config *cg, ASI_CAMERA_INFO ci)
{
	ASI_ERROR_CODE ret;
	ASI_CONTROL_CAPS cc;
	bool ok = true;

	// If this camera model/name is different than the last one it likely means the settings
	// are the the last camera as well, so stop.
	char *model = getCameraModel(ci.Name);
	if (strcmp(model, cg->cm) != 0)
	{
		Log(0, "%s: ERROR: camera model changed; was [%s], now [%s].\n", cg->ME, cg->cm, model);
		closeUp(EXIT_ERROR_STOP);
	}

	// If an exposure value, which was entered on the command-line in MS, is out of range,
	// we want to specify the valid range in MS, not US which we use internally.

	validateFloat(&cg->temp_dayExposure_ms,
		(double)cg->cameraMinExposure_us / US_IN_MS, (double)cg->cameraMaxExposure_us / US_IN_MS,
		"Daytime Exposure", true);
	if (cg->dayAutoExposure)
	{
		validateFloat(&cg->temp_dayMaxAutoExposure_ms,
			(double)cg->cameraMinExposure_us / US_IN_MS, (double)cg->cameraMaxAutoExposure_us / US_IN_MS,
			"Daytime Max Auto-Exposure", true);
	}
	validateFloat(&cg->temp_nightExposure_ms,
		(double)cg->cameraMinExposure_us / US_IN_MS, (double)cg->cameraMaxExposure_us / US_IN_MS,
		"Nighttime Exposure", true);
	if (cg->nightAutoExposure)
	{
		validateFloat(&cg->temp_nightMaxAutoExposure_ms,
			(double)cg->cameraMinExposure_us / US_IN_MS, (double)cg->cameraMaxExposure_us / US_IN_MS,
			"Nighttime Max Auto-Exposure", true);
	}

	// The user entered these in MS on the command line, but we need US, so convert.
	cg->dayExposure_us = cg->temp_dayExposure_ms * US_IN_MS;
	cg->dayMaxAutoExposure_us = cg->temp_dayMaxAutoExposure_ms * US_IN_MS;
	cg->nightExposure_us = cg->temp_nightExposure_ms * US_IN_MS;
	cg->nightMaxAutoExposure_us = cg->temp_nightMaxAutoExposure_ms * US_IN_MS;

	if (! validateFloat(&cg->myModeMeanSetting.dayMean, cg->myModeMeanSetting.minMean,
			cg->myModeMeanSetting.maxMean, "Daytime Mean Target", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.dayMean_threshold,
			cg->myModeMeanSetting.minMean_threshold, cg->myModeMeanSetting.maxMean_threshold,
			"Mean Threshold", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.nightMean, cg->myModeMeanSetting.minMean,
			cg->myModeMeanSetting.maxMean, "Nighttime Mean Target", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.nightMean_threshold,
			cg->myModeMeanSetting.minMean_threshold, cg->myModeMeanSetting.maxMean_threshold,
			"Mean Threshold", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.mean_p0, cg->myModeMeanSetting.minMean_p,
			cg->myModeMeanSetting.maxMean_p, "Mean p0", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.mean_p0, cg->myModeMeanSetting.minMean_p,
			cg->myModeMeanSetting.maxMean_p, "Mean p1", false))
		ok = false;
	if (! validateFloat(&cg->myModeMeanSetting.mean_p2, cg->myModeMeanSetting.minMean_p,
			cg->myModeMeanSetting.maxMean_p, "Mean p2", false))
		ok = false;

	// If there's too short of a delay, pictures won't upload fast enough.
	const int min_delay = 0;
// TODO: determine average speed to save images on this Pi, and use that plus a buffer as min.
	validateLong(&cg->dayDelay_ms, min_delay, NO_MAX_VALUE, "Daytime Delay", true);
	validateLong(&cg->nightDelay_ms, min_delay, NO_MAX_VALUE, "Nighttime Delay", true);

	// SkipFrames only applies if auto-exposure is on.  The max are arbitrary numbers.
	if (cg->dayAutoExposure)
		validateLong(&cg->daySkipFrames, 0, 50, "Daytime Skip Frames", true);
	else
		cg->daySkipFrames = 0;
	if (cg->nightAutoExposure)
		validateLong(&cg->nightSkipFrames, 0, 10, "Nighttime Skip Frames", true);
	else
		cg->nightSkipFrames = 0;

	ret = getControlCapForControlType(cg->cameraNumber, ASI_FLIP, &cc);
	if (ret == ASI_SUCCESS)
	{
		cg->defaultFlip = cc.DefaultValue;
		if (cg->flip == NOT_CHANGED)
			cg->flip = cc.DefaultValue;
		else
			validateLong(&cg->flip, cc.MinValue, cc.MaxValue, "Flip", true);
	} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
		Log(0, "%s: ASI_FLIP failed with %s\n", cg->ME, getRetCode(ret));
		ok = false;
	}

	cg->defaultRotation = 0;
	if (cg->rotation != 0)
	{
		if (cg->ct == ctRPi)
		{
			// libcamera only supports 0 and 180 degree rotation
			if (cg->rotation != 180)
			{
				Log(0, "*** %s: ERROR: Only 0 and 180 degrees are supported for rotation; you entered %ld.\n", cg->ME, cg->rotation);
				ok = false;
			}
		}
		else if (cg->rotation != 90 && cg->rotation != 180 && cg->rotation != 270)
		{
			Log(0, "*** %s: ERROR: Only 0, 90, 180, and 270 degrees are supported for rotation; you entered %ld.\n", cg->ME, cg->rotation);
			ok = false;
		}
	}

	if (cg->ct == ctZWO) {
		validateLong(&cg->aggression, 1, 100, "Aggression", true);

		validateLong(&cg->gainTransitionTime, 0, NO_MAX_VALUE, "Gain Transition Time", true);
		// user specifies minutes but we want seconds.
		cg->gainTransitionTime *= 60;
	}

	if (cg->imageType != AUTO_IMAGE_TYPE)
	{
		ASI_IMG_TYPE highest = ASI_IMG_END;
		for (unsigned int i = 0; i < sizeof(ci.SupportedVideoFormat); i++)
		{
			ASI_IMG_TYPE it = ci.SupportedVideoFormat[i];
			if (it == ASI_IMG_END)
				break;
			highest = it;
		}
		if (! validateLong(&cg->imageType, 0, highest, "Image Type", false))
			ok = false;
	}

	validateLong(&cg->debugLevel, 0, 5, "Debug Level", true);

	cg->defaultBin = 1;
	if (! checkBin(cg->dayBin, ci, "Daytime Binning"))
		ok = false;
	if (! checkBin(cg->nightBin, ci, "Nighttime Binning"))
		ok = false;

	if (! validateLatitudeLongitude(cg))
		ok = false;

	// The remaining settings are camera-specific and have camera defaults.
	// If the user didn't specify anything (i.e., the value is NOT_CHANGED), set it to the default.

	ret = getControlCapForControlType(cg->cameraNumber, ASI_GAIN, &cc);
	if (ret == ASI_SUCCESS)
	{
		cg->defaultGain = cc.DefaultValue;
		cg->cameraMinGain = cc.MinValue;		// used elsewhere
		if (cg->dayGain == NOT_CHANGED)
			cg->dayGain = cc.DefaultValue;
		else
			validateFloat(&cg->dayGain, cc.MinValue, cc.MaxValue, "Daytime Gain", true);
		if (cg->nightGain == NOT_CHANGED)
			cg->nightGain = cc.DefaultValue;
		else
			validateFloat(&cg->nightGain, cc.MinValue, cc.MaxValue, "Nighttime Gain", true);
	} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
		Log(0, "*** %s: ERROR: ASI_GAIN failed with %s\n", cg->ME, getRetCode(ret));
		ok = false;
	}
	ret = getControlCapForControlType(cg->cameraNumber, ASI_AUTO_MAX_GAIN, &cc);
	if (ret == ASI_SUCCESS)
	{
		if (cg->dayMaxAutoGain == NOT_CHANGED)
			cg->dayMaxAutoGain = cc.DefaultValue;
		else
			validateFloat(&cg->dayMaxAutoGain, cc.MinValue, cc.MaxValue, "Daytime Max Auto-Gain", true);

		if (cg->nightMaxAutoGain == NOT_CHANGED)
			cg->nightMaxAutoGain = cc.DefaultValue;
		else
			validateFloat(&cg->nightMaxAutoGain, cc.MinValue, cc.MaxValue, "Nighttime Max Auto-Gain", true);
	} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
		Log(0, "*** %s: ERROR: ASI_AUTO_MAX_GAIN failed with %s\n", cg->ME, getRetCode(ret));
		ok = false;
	}

	if (cg->isColorCamera) {
		ret = getControlCapForControlType(cg->cameraNumber, ASI_WB_R, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->defaultWBR = cc.DefaultValue;
			if (cg->dayWBR == NOT_CHANGED)
				cg->dayWBR = cc.DefaultValue;
			else
				validateFloat(&cg->dayWBR, cc.MinValue, cc.MaxValue, "Daytime Red Balance", true);
	
			if (cg->nightWBR == NOT_CHANGED)
				cg->nightWBR = cc.DefaultValue;
			else
				validateFloat(&cg->nightWBR, cc.MinValue, cc.MaxValue, "Nighttime Red Balance", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s: ERROR: ASI_WB_R failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
		ret = getControlCapForControlType(cg->cameraNumber, ASI_WB_B, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->defaultWBB = cc.DefaultValue;
			if (cg->dayWBB == NOT_CHANGED)
				cg->dayWBB = cc.DefaultValue;
			else
				validateFloat(&cg->dayWBB, cc.MinValue, cc.MaxValue, "Daytime Blue Balance", true);
	
			if (cg->nightWBB == NOT_CHANGED)
				cg->nightWBB = cc.DefaultValue;
			else
				validateFloat(&cg->nightWBB, cc.MinValue, cc.MaxValue, "Nighttime Blue Balance", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s: ERROR: ASI_WB_B failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	}

	if (cg->ct == ctRPi) {
		ret = getControlCapForControlType(cg->cameraNumber, SATURATION, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->defaultSaturation = cc.DefaultValue;
			if (cg->saturation == NOT_CHANGED)
				cg->saturation = cc.DefaultValue;
			else
				validateFloat(&cg->saturation, cc.MinValue, cc.MaxValue, "Saturation", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s: ERROR: SATURATION failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	
		ret = getControlCapForControlType(cg->cameraNumber, CONTRAST, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->defaultContrast = cc.DefaultValue;
			if (cg->contrast == NOT_CHANGED)
				cg->contrast = cc.DefaultValue;
			else
				validateFloat(&cg->contrast, cc.MinValue, cc.MaxValue, "Contrast", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s ERROR: CONTRAST failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	
		ret = getControlCapForControlType(cg->cameraNumber, SHARPNESS, &cc);
		if (ret == ASI_SUCCESS)
		{
			cg->defaultSharpness = cc.DefaultValue;
			if (cg->sharpness == NOT_CHANGED)
				cg->sharpness = cc.DefaultValue;
			else
				validateFloat(&cg->sharpness, cc.MinValue, cc.MaxValue, "Sharpness", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s ERROR: SHARPNESS failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	}
	else if (cg->ct == ctZWO) {
		if (cg->isCooledCamera && (cg->dayEnableCooler || cg->nightEnableCooler)) {
			ret = getControlCapForControlType(cg->cameraNumber, ASI_TARGET_TEMP, &cc);
			if (ret == ASI_SUCCESS)
			{
				if (cg->dayTargetTemp == NOT_CHANGED)
					cg->dayTargetTemp = cc.DefaultValue;
				else
					validateLong(&cg->dayTargetTemp, cc.MinValue, cc.MaxValue,
						"Daytime Target Sensor Temperature", true);

				if (cg->nightTargetTemp == NOT_CHANGED)
					cg->nightTargetTemp = cc.DefaultValue;
				else
					validateLong(&cg->nightTargetTemp, cc.MinValue, cc.MaxValue,
						"Nighttime Target Sensor Temperature", true);
			} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
				Log(0, "*** %s ERROR: ASI_TARGET_TEMP failed with %s\n", cg->ME, getRetCode(ret));
				ok = false;
			}
		}

		ret = getControlCapForControlType(cg->cameraNumber, ASI_BANDWIDTHOVERLOAD, &cc);
		if (ret == ASI_SUCCESS)
		{
			if (cg->asiBandwidth == NOT_CHANGED)
				cg->asiBandwidth = cc.DefaultValue;
			else
				validateLong(&cg->asiBandwidth, cc.MinValue, cc.MaxValue, "USB Bandwidth", true);
		} else if (ret != ASI_ERROR_INVALID_CONTROL_TYPE) {
			Log(0, "*** %s: ERROR: ASI_BANDWIDTHOVERLOAD failed with %s\n", cg->ME, getRetCode(ret));
			ok = false;
		}
	}

	return(ok);
}


