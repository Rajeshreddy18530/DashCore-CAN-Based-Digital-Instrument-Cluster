#include "dashboard.h"
#include "dashboard_defines.h"
#include "glcd_graphics.h"
#include "glcd_icons.h"
#include "node3.h"

/* Temperature Display Cache
   Stores the previous temperature values to avoid unnecessary GLCD updates. */

static s16 prevTemperature;

static u8 prevTempAvailable;
static u8 prevTempBar;

/* Fuel Display Cache
   Stores the previous fuel values and bar width. */

static u8 prevFuel;
static u8 prevFuelAvailable;
static u8 prevFuelBar;

/* Communication Status Cache
   Stores the previous CAN, Node 1 and Node 2 statuses. */

static u8 prevCANStatus;

static u8 prevNode1Status;
static u8 prevNode2Status;

/* Warning Display Cache
   Stores the previous warning to avoid rewriting unchanged messages. */

static u8 prevWarning;


/* Reset all dashboard cache values.
   This forces the dashboard to refresh its display when required. */

void Dashboard_Invalidate(void)
{
    prevTemperature = TEMP_ERROR;

    prevTempAvailable = CACHE_INVALID;
    prevTempBar = CACHE_INVALID;

    prevFuel = FUEL_ERROR;

    prevFuelAvailable = CACHE_INVALID;
    prevFuelBar = CACHE_INVALID;

    prevCANStatus = CACHE_INVALID;

    prevNode1Status = CACHE_INVALID;
    prevNode2Status = CACHE_INVALID;

    prevWarning = CACHE_INVALID;
}


/* Draw a horizontal bar graph on the GLCD.
   y             - Vertical position of the bar.
   filledColumns - Number of columns to fill.
   markerX       - Position of the threshold marker.
   available     - Indicates whether the measurement is valid. */

void Dashboard_BarGraph(u8 y,
                        u8 filledColumns,
                        u8 markerX,
                        u8 available)
{
    /* Prevent the filled width from exceeding the bar size. */

    if(filledColumns > BAR_INNER_WIDTH)
        filledColumns = BAR_INNER_WIDTH;

    /* Clear the previous bar contents before drawing the new value. */

    GLCD_ClearRegion(BAR_X, y,
                     BAR_WIDTH,
                     BAR_HEIGHT);

    /* Draw the outer boundary of the bar graph. */

    GLCD_DrawRect(BAR_X, y,
                  BAR_WIDTH,
                  BAR_HEIGHT);

    /* Fill the bar according to the current measurement.
       Do not fill the bar if the measurement is unavailable. */

    if(available && filledColumns)
    {
        GLCD_FillRect(BAR_X + 1,
                      y + 1,
                      filledColumns,
                      BAR_INNER_HEIGHT);
    }

    /* Draw the threshold marker to indicate the warning limit. */

    if(markerX > BAR_X &&
       markerX < (BAR_X + BAR_WIDTH - 1))
    {
        GLCD_InvertRegion(markerX,
                          y + 1,
                          1,
                          BAR_INNER_HEIGHT);
    }
}


/* Display the temperature reading and its corresponding bar graph.
   temp      - Temperature value received from Node 1.
   available - Indicates whether valid temperature data is available. */

void Dashboard_Temperature(s16 temp,
                           u8 available)
{
    u16 integerPart;

    u8 decimalPart;
    u8 filledColumns = 0;

    /* Temporary string used to display temperature on the GLCD. */

    char str[] = "TEMP:    .  C";

    /* Insert the degree symbol into the temperature string. */

    str[11] = DEGREE_SYMBOL;

    /* Validate the temperature value.
       Display an error indication if data is unavailable or out of range. */

    if(!available ||
       temp < TEMP_DISPLAY_MIN ||
       temp > TEMP_DISPLAY_MAX)
    {
        available = 0;
        temp = TEMP_ERROR;
    }
    else
    {
        available = 1;
    }

    /* Update the numerical temperature only when its value changes. */

    if(temp != prevTemperature ||
       available != prevTempAvailable)
    {
        /* Display dashes when temperature data is unavailable. */

        if(!available)
        {
            str[7] = '-';
            str[8] = '-';
            str[10] = '-';
        }
        else
        {
            /* Separate the integer and decimal parts.
               Fixed-point arithmetic is used instead of floating point. */

            integerPart =
                temp / TEMP_DECIMAL_SCALE;

            decimalPart =
                temp % TEMP_DECIMAL_SCALE;

            /* Display the hundreds digit when required. */

            if(integerPart >= 100)
            {
                str[6] =
                    (integerPart / 100)
                    + ASCII_ZERO;
            }

            /* Display the tens digit when required. */

            if(integerPart >= 10)
            {
                str[7] =
                    ((integerPart / DECIMAL_BASE)
                    % DECIMAL_BASE)
                    + ASCII_ZERO;
            }

            /* Display the units digit. */

            str[8] =
                (integerPart % DECIMAL_BASE)
                + ASCII_ZERO;

            /* Display the decimal digit. */

            str[10] =
                decimalPart + ASCII_ZERO;
        }

        /* Write the temperature string into the GLCD framebuffer. */

        GLCD_BufferString(TEMP_TEXT_X,
                          TEMP_TEXT_Y,
                          str);
    }

    /* Calculate the number of filled bar columns.
       The bar width is proportional to the temperature value. */

    if(available)
    {
        filledColumns =
            (u8)(((u32)temp *
                  BAR_INNER_WIDTH) /
                  TEMP_BAR_MAX);
    }

    /* Redraw the bar only if its width or availability has changed. */

    if(filledColumns != prevTempBar ||
       available != prevTempAvailable)
    {
        Dashboard_BarGraph(TEMP_BAR_Y,
                           filledColumns,
                           TEMP_MARKER_X,
                           available);

        prevTempBar = filledColumns;
    }

    /* Store the current values for comparison during the next update. */

    prevTemperature = temp;
    prevTempAvailable = available;
}


/* Display the fuel percentage and its corresponding bar graph.
   fuel      - Fuel percentage received from Node 2.
   available - Indicates whether valid fuel data is available. */

void Dashboard_Fuel(u8 fuel,
                    u8 available)
{
    u8 filledColumns = 0;

    /* Temporary string used to display the fuel percentage. */

    char str[] = "FUEL:    %";

    /* Validate the fuel measurement. */

    if(!available || fuel > FUEL_BAR_MAX)
    {
        available = 0;
        fuel = FUEL_ERROR;
    }
    else
    {
        available = 1;
    }

    /* Update the numerical fuel reading only when it changes. */

    if(fuel != prevFuel ||
       available != prevFuelAvailable)
    {
        /* Display dashes when fuel data is unavailable. */

        if(!available)
        {
            str[7] = '-';
            str[8] = '-';
            str[9] = ' ';
        }
        else
        {
            /* Display the hundreds digit when required. */

            if(fuel >= 100)
            {
                str[6] =
                    (fuel / 100)
                    + ASCII_ZERO;
            }

            /* Display the tens digit when required. */

            if(fuel >= 10)
            {
                str[7] =
                    ((fuel / DECIMAL_BASE)
                    % DECIMAL_BASE)
                    + ASCII_ZERO;
            }

            /* Display the units digit. */

            str[8] =
                (fuel % DECIMAL_BASE)
                + ASCII_ZERO;
        }

        /* Write the fuel string into the GLCD framebuffer. */

        GLCD_BufferString(FUEL_TEXT_X,
                          FUEL_TEXT_Y,
                          str);
    }

    /* Calculate the filled bar width based on fuel percentage. */

    if(available)
    {
        filledColumns =
            (u8)(((u32)fuel *
                  BAR_INNER_WIDTH) /
                  FUEL_BAR_MAX);
    }

    /* Redraw the fuel bar only when its width or availability changes. */

    if(filledColumns != prevFuelBar ||
       available != prevFuelAvailable)
    {
        Dashboard_BarGraph(FUEL_BAR_Y,
                           filledColumns,
                           FUEL_MARKER_X,
                           available);

        prevFuelBar = filledColumns;
    }

    /* Store the current fuel values for the next comparison. */

    prevFuel = fuel;
    prevFuelAvailable = available;
}


/* Display the CAN communication status and individual node statuses. */

void Dashboard_CANStatus(u8 commFault)
{
    u8 canStatus;
    u8 n1Status;
    u8 n2Status;

    /* Determine the overall CAN communication status. */

    if(commFault)
        canStatus = DASH_CAN_FAULT;

    /* During startup, wait until both node heartbeats are received. */

    else if(startupGrace &&
            (!node1HeartbeatReceived ||
             !node2HeartbeatReceived))
        canStatus = DASH_CAN_WAIT;

    /* Communication is considered normal when no fault is detected. */

    else
        canStatus = DASH_CAN_OK;

    /* Determine Node 1 status using its supervision flags. */

    if(node1Offline)
        n1Status = NODE_OFFLINE;

    else if(!node1HeartbeatReceived)
        n1Status = NODE_WAIT;

    /* Check for a stuck heartbeat counter, non-operational state
       or CAN error reported by Node 1. */

    else if(node1CounterStuck ||
            !(node1Status & APP_OPERATIONAL) ||
            (node1Status & STATUS_CAN_ERROR))
        n1Status = NODE_FAULT;

    else
        n1Status = NODE_ONLINE;

    /* Determine Node 2 status using its supervision flags. */

    if(node2Offline)
        n2Status = NODE_OFFLINE;

    else if(!node2HeartbeatReceived)
        n2Status = NODE_WAIT;

    /* Check for a stuck heartbeat counter, non-operational state
       or CAN error reported by Node 2. */

    else if(node2CounterStuck ||
            !(node2Status & APP_OPERATIONAL) ||
            (node2Status & STATUS_CAN_ERROR))
        n2Status = NODE_FAULT;

    else
        n2Status = NODE_ONLINE;

    /* Update the overall CAN status only when it changes. */

    if(canStatus != prevCANStatus)
    {
        if(canStatus == DASH_CAN_FAULT)
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:FAIL");

        else if(canStatus == DASH_CAN_WAIT)
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:WAIT");

        else
            GLCD_BufferString(0,
                              CAN_STATUS_Y,
                              "CAN:OK  ");

        prevCANStatus = canStatus;
    }

    /* Update the Node 1 status on the dashboard. */

    if(n1Status != prevNode1Status)
    {
        if(n1Status == NODE_ONLINE)
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:OK");

        else if(n1Status == NODE_FAULT)
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:ER");

        else
            GLCD_BufferString(54,
                              CAN_STATUS_Y,
                              "N1:--");

        prevNode1Status = n1Status;
    }

    /* Update the Node 2 status on the dashboard. */

    if(n2Status != prevNode2Status)
    {
        if(n2Status == NODE_ONLINE)
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:OK");

        else if(n2Status == NODE_FAULT)
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:ER");

        else
            GLCD_BufferString(90,
                              CAN_STATUS_Y,
                              "N2:--");

        prevNode2Status = n2Status;
    }
}


/* Select and display the warning message on the GLCD.
   commFault       - Indicates a communication fault.
   overheatWarning - Indicates a high-temperature warning.
   lowFuelWarning  - Indicates a low-fuel warning.
   currentTime     - Used to alternate warnings when both are active. */

void Dashboard_Warning(u8 commFault,
                       u8 overheatWarning,
                       u8 lowFuelWarning,
                       u32 currentTime)
{
    u8 warning;
    u8 x;
    u8 length = 0;

    const char *str;
    const char *ptr;

    /* Select one message for the limited GLCD warning region.
       The LED driver independently displays all qualified warnings. */

    /* Communication warnings have the highest priority. */

    if(commFault)
    {
        if(node1Offline || node2Offline)
            warning = DASH_WARN_OFFLINE;
        else
            warning = DASH_WARN_COMM;
    }

    /* Display a sensor fault if either sensor has failed. */

    else if(tempSensorFault || fuelSensorFault)
    {
        warning = DASH_WARN_SENSOR;
    }

    /* Alternate between high-temperature and low-fuel warnings
       when both conditions are active. */

    else if(overheatWarning && lowFuelWarning)
    {
        if((currentTime /
            WARNING_ALT_PERIOD) % 2 == 0)
        {
            warning = DASH_WARN_HIGH_TEMP;
        }
        else
        {
            warning = DASH_WARN_LOW_FUEL;
        }
    }

    /* Display the high-temperature warning. */

    else if(overheatWarning)
    {
        warning = DASH_WARN_HIGH_TEMP;
    }

    /* Display the low-fuel warning. */

    else if(lowFuelWarning)
    {
        warning = DASH_WARN_LOW_FUEL;
    }

    /* Display initializing while the system is waiting
       for the required sensor and warning information. */

    else if(startupGrace &&
            (!tempAvailable || !fuelAvailable ||
             !overheatWarningReady || !lowFuelWarningReady))
    {
        warning = DASH_WARN_STARTUP;
    }

    /* Display normal when no warning condition is active. */

    else
    {
        warning = DASH_WARN_NORMAL;
    }

    /* Do not redraw the warning if it is unchanged. */

    if(warning == prevWarning)
        return;

    /* Select the text corresponding to the warning condition. */

    if(warning == DASH_WARN_OFFLINE)
        str = "NODE OFFLINE";

    else if(warning == DASH_WARN_COMM)
        str = "COMM FAULT";

    else if(warning == DASH_WARN_SENSOR)
        str = "SENSOR FAULT";

    else if(warning == DASH_WARN_HIGH_TEMP)
        str = "HIGH TEMP";

    else if(warning == DASH_WARN_LOW_FUEL)
        str = "LOW FUEL";

    else if(warning == DASH_WARN_STARTUP)
        str = "INITIALIZING";

    else
        str = "NORMAL";

    /* Calculate the number of characters in the warning string. */

    ptr = str;

    while(*ptr != '\0')
    {
        length++;
        ptr++;
    }

    /* Calculate the horizontal position to center the warning text. */

    x = (DASHBOARD_WIDTH -
         (length * DASHBOARD_CHAR_WIDTH)) / 2;

    /* Clear the previous warning message from the framebuffer. */

    GLCD_ClearRegion(WARNING_X,
                     WARNING_Y,
                     DASHBOARD_WIDTH,
                     WARNING_HEIGHT);

    /* Write the new warning message into the framebuffer. */

    GLCD_BufferString(x, WARNING_Y, str);

    /* Invert the warning region to highlight active faults.
       Normal and initializing messages are displayed without inversion. */

    if(warning != DASH_WARN_NORMAL &&
       warning != DASH_WARN_STARTUP)
    {
        GLCD_InvertRegion(WARNING_X,
                          WARNING_Y,
                          DASHBOARD_WIDTH,
                          WARNING_HEIGHT);
    }

    /* Store the current warning for the next update. */

    prevWarning = warning;
}


/* Initialize the complete dashboard display. */

void Init_Dashboard(void)
{
    /* Clear the GLCD framebuffer before drawing the dashboard. */

    GLCD_BufferClear();

    /* Invalidate the GLCD and dashboard caches. */

    GLCD_Invalidate();

    Dashboard_Invalidate();

    /* Display the dashboard title. */

    GLCD_BufferString(TITLE_X,
                      TITLE_Y,
                      "DASHCORE");

    /* Draw the thermometer icon for temperature monitoring. */

    GLCD_DrawBitmap(TEMP_ICON_X,
                    TEMP_ICON_Y,
                    ICON_WIDTH,
                    ICON_HEIGHT,
                    Temp_Icon);

    /* Draw the fuel pump icon for fuel monitoring. */

    GLCD_DrawBitmap(FUEL_ICON_X,
                    FUEL_ICON_Y,
                    ICON_WIDTH,
                    ICON_HEIGHT,
                    Fuel_Icon);

    /* Display unavailable indicators until valid sensor data arrives. */

    Dashboard_Temperature(TEMP_ERROR, 0);

    Dashboard_Fuel(FUEL_ERROR, 0);

    /* Display the initial CAN and node communication statuses. */

    GLCD_BufferString(CAN_STATUS_X,
                      CAN_STATUS_Y,
                      "CAN:WAIT N1:-- N2:--");

    /* Display the initial startup message. */

    GLCD_BufferString(28,
                      WARNING_Y,
                      "INITIALIZING");

    /* Send the initialized framebuffer contents to the GLCD. */

    GLCD_Update();
}


/* Refresh the dashboard with the latest system information.
   currentTime is used for warning message alternation. */

void Dashboard_Update(u32 currentTime)
{
    /* Update the temperature reading and bar graph. */

    Dashboard_Temperature(temperature,
                          tempAvailable);

    /* Update the fuel percentage and bar graph. */

    Dashboard_Fuel(fuelPercentage,
                   fuelAvailable);

    /* Update the CAN communication and node statuses. */

    Dashboard_CANStatus(commFault);

    /* Use the same supervised warning flags as the LED driver. */

    Dashboard_Warning(commFault,
                      overheatWarning,
                      lowFuelWarning,
                      currentTime);

    /* Transfer the modified framebuffer contents to the GLCD. */

    GLCD_Update();
}
