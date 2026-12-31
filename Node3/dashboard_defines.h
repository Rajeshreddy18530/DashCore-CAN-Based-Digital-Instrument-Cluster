#ifndef DASHBOARD_DEFINES_H
#define DASHBOARD_DEFINES_H

#include "node3_defines.h"
#include "glcd_defines.h"

/* Dashboard Display Dimensions */

#define DASHBOARD_WIDTH       128     /* Total display width in pixels. */
#define DASHBOARD_HEIGHT      64      /* Total display height in pixels. */


/* Dashboard Title Position */

#define TITLE_X               40      /* Horizontal position of the title. */
#define TITLE_Y               0       /* Vertical position of the title. */


/* CAN Communication Status Position */

#define CAN_STATUS_X          0       /* Horizontal starting position. */
#define CAN_STATUS_Y          8       /* Vertical position of CAN status. */


/* Temperature Display Region */

/* Position of the thermometer icon. */
#define TEMP_ICON_X           2
#define TEMP_ICON_Y           18

/* Position of the temperature reading. */
#define TEMP_TEXT_X           14
#define TEMP_TEXT_Y           17

/* Vertical position of the temperature bar graph. */
#define TEMP_BAR_Y            27


/* Fuel Display Region */

/* Position of the fuel pump icon. */
#define FUEL_ICON_X           2
#define FUEL_ICON_Y           38

/* Position of the fuel percentage reading. */
#define FUEL_TEXT_X           14
#define FUEL_TEXT_Y           37

/* Vertical position of the fuel bar graph. */
#define FUEL_BAR_Y            47


/* Bar Graph Dimensions */

/* Starting horizontal position and overall dimensions of the bar. */
#define BAR_X                 14
#define BAR_WIDTH             110
#define BAR_HEIGHT            8

/* Inner dimensions available for displaying the measurement level. */
#define BAR_INNER_WIDTH       (BAR_WIDTH - 2)
#define BAR_INNER_HEIGHT      (BAR_HEIGHT - 2)


/* Measurement Display Limits */

/* Minimum and maximum temperature values allowed for display. */
#define TEMP_DISPLAY_MIN      TEMP_MIN
#define TEMP_DISPLAY_MAX      TEMP_MAX

/* Maximum values used to scale the temperature and fuel bar graphs. */
#define TEMP_BAR_MAX          TEMP_MAX
#define FUEL_BAR_MAX          FUEL_MAX


/* Warning Threshold Markers */

/* Temperature warning threshold in the project's temperature scale. */
#define TEMP_THRESHOLD        800UL

/* Low-fuel warning threshold in percentage. */
#define FUEL_THRESHOLD        15UL

/* Calculate the horizontal position of the temperature threshold marker. */
#define TEMP_MARKER_X         \
    (BAR_X + 1 + ((TEMP_THRESHOLD * \
     BAR_INNER_WIDTH) / TEMP_BAR_MAX))

/* Calculate the horizontal position of the fuel threshold marker. */
#define FUEL_MARKER_X         \
    (BAR_X + 1 + ((FUEL_THRESHOLD * \
     BAR_INNER_WIDTH) / FUEL_BAR_MAX))


/* Warning Message Display Region */

/* Starting position and height of the warning display area. */
#define WARNING_X             0
#define WARNING_Y             56
#define WARNING_HEIGHT        8


/* Numerical Conversion Constants */

/* Base value used to separate decimal digits. */
#define DECIMAL_BASE          10

/* Scale factor used to separate integer and decimal temperature parts. */
#define TEMP_DECIMAL_SCALE    10

/* ASCII value of the digit zero, used for number-to-character conversion. */
#define ASCII_ZERO            '0'

/* Degree symbol defined in the GLCD configuration. */
#define DEGREE_SYMBOL         GLCD_DEGREE_CHAR


/* Character Dimensions */

/* Character width obtained from the GLCD configuration. */
#define DASHBOARD_CHAR_WIDTH  GLCD_CHAR_WIDTH


/* Dashboard Timing Configuration */

/* Dashboard refresh interval in milliseconds. */
#define DASHBOARD_PERIOD      200UL

/* Time interval for alternating between warning messages. */
#define WARNING_ALT_PERIOD    1000UL


/* Dashboard Cache Configuration */

/* Special value indicating that a cached display value is invalid. */
#define CACHE_INVALID         0xFFU


/* Individual Node Communication Status */

/* Node heartbeat has not yet been received. */
#define NODE_WAIT             0

/* Node is communicating and operating normally. */
#define NODE_ONLINE           1

/* Node communication is offline. */
#define NODE_OFFLINE          2

/* Node has reported an error or fault condition. */
#define NODE_FAULT            3


/* Overall CAN Communication Display Status */

/* CAN communication is waiting for node information. */
#define DASH_CAN_WAIT         0

/* CAN communication is operating normally. */
#define DASH_CAN_OK           1

/* CAN communication fault has been detected. */
#define DASH_CAN_FAULT        2


/* Dashboard Warning States */

/* No active warning condition. */
#define DASH_WARN_NORMAL      0

/* High-temperature warning. */
#define DASH_WARN_HIGH_TEMP   1

/* Low-fuel warning. */
#define DASH_WARN_LOW_FUEL    2

/* CAN communication fault warning. */
#define DASH_WARN_COMM        3

/* One or more nodes are offline. */
#define DASH_WARN_OFFLINE     4

/* Temperature or fuel sensor fault. */
#define DASH_WARN_SENSOR      5

/* System is waiting for startup information. */
#define DASH_WARN_STARTUP     6

#endif
