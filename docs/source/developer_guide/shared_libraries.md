### The Allsky Base Module { data-toc-label="The Allsky Base Module" }
Every module class must extend this base class. The base class does the following in the constructor:

-	Saves the params and event into class variables.
-	Determines if the module is running in debug mode (i.e. from the "Test Module" button in the Module Manager).
-	Converts any legacy meta data structures to the new meta_data structure.

It also provides the following functions that the module class should use.

#### get_parm { data-toc-label="get_parm" }
This function is used to get a parameter from the module's settings and accepts the following parameters:

|Parameter	|Description|
|-----|-----------|
|param	|The parameter to get which is the name of the value in the `arguments` section. |
|default	|The default value for the parameter. |
|target_type	|The Python type of the variable to return. |
|Use_default_if_blank	|If the `target_type` is a string (`str`) and the found value for the param is an empty string, then use the default value if this parameter is `True`. |

#### log { data-toc-label="log" }
This function logs data to either the console or the Allsky debug logs, and accepts the following parameters:

|Parameter	|Description|
|-----|-----------|
|level	|If this parameter is greater than or equal to the user's ==Debug Level== from the Allsky Settings page, then the message will be output. |
|message	|The message to log. |
|preventNewLine	|(Optional) If `True` no newline will be added at the end of the log message. |
|exitCode	|(Optional) Exit code – Not normally used. |
|sendToAllsky	|(Optional) – Not normally used. |

### The Allsky Shared Module { data-toc-label="The Allsky Shared Module" }
The shared module provides a huge library of functions that can assist module developers.

!!! info  "Detailed SDK"

    For more details on these functions see the [SDK Reference](/allsky_shared.md).
