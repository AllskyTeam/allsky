Let's build a simple module that will:

- Read data from a json file at a location the user specifies.
- Extract a value from the json file and create an Allsky variable.

!!! tip  "Tip"
 
    This module has the **testable** `meta_data` value set which means you can add the module to a pipeline and use the "Test Module" button in the module settings to check on progress. 

We will use the following json file so create it somewhere on the Pi and add the following contents to it:

```json
{
  "example1": 21.22,
  "example2": 45.01
}
```

### Basic Framework { data-toc-label="Basic Framework" }
First we need the very basic framework for a module.  Add the following code to a file called `allsky_example.py`:

```python
import allsky_shared as allsky_shared
from allsky_base import ALLSKYMODULEBASE

class ALLSKYEXAMPLE(ALLSKYMODULEBASE):

  meta_data = {
    "name": "Allsky Example Module",
    "description": "A simple example module for Allsky.",
    "module": "allsky_example",    
    "version": "v1.0.0",
    "group": "Data Capture",
    "events": [ "periodic", "day", "night" ],
    "enabled": "false",    
    "experimental": "true",
    "testable": "true",  
    "centersettings": "false",
    "extradatafilename": "allsky_example.json", 
    "arguments":{
    },
    "argumentdetails": {                     
    },
    "changelog": {
      "v1.0.0" : [
        {
          "author": "Your name here",
          "authorurl": "Your GitHub URL here",
          "changes": "Initial Release"
        }
      ] 
    }
  }

  def run(self):
    result = ''
    return result
  
def example(params, event):
	allsky_example = ALLSKYEXAMPLE(params, event)
	result = allsky_example.run()
	return result    
    
def example_cleanup():   
	moduleData = {
	    "metaData": ALLSKYEXAMPLE.meta_data,
	    "cleanup": {
	        "files": { ALLSKYEXAMPLE.meta_data['extradatafilename'] },
	        "env": {}
	    }
	}
	allsky_shared.cleanupModule(moduleData)
```

This will allow the module to be displayed in the Module Manager for the relevant pipelines but it won't actually do anything just yet.

### Add Arguments { data-toc-label="Add Arguments" }
Next we need to add fields for the user to specify where the file is that contains the json data. This is accomplished by adding values to the `arguments` and `argumentsdetails` sections of the `meta_data`.

Change the `arguments` and `argumentdetails` section of the `meta_data` variable to the following:

```python
    "arguments":{
      "filename": ""
    },
    "argumentdetails": {
      "filename": {
        "required": "true",
		"description": "Filename",
        "help": "The location of the json file to read data from"
      }                
    },
```

This adds a field called `Filename` to the module options dialog box.

### Use the arguments { data-toc-label="Use the arguments" }
Next we need to make use of the arguments to read the json file.

Change the `run()` module method to the following:

```python
  def run(self):
    result = ''

    file_name = self.get_param("filename", "", str, True) 
    json_data = allsky_shared.load_json_file(file_name)
      
    if json_data:
      pass
    else:
      result = f"ERROR: File {file_name} does not contain valid JSON."

    return result
```

Some important points here:

  - `self.get_param` is used to get the value the user entered in the Module Manager. This method must be used to access all values (also called "parameters") from the Module Manager. Refer to the [Base Class](../../allsky_base.md){ target="\_blank" rel="noopener" .external } documentation for details of this method.
  - The `load_json_file` helper function from the `allsky_shared` module is used to read the json file. Refer to the [Shared Module](../../allsky_shared.md){ target="\_blank" rel="noopener" .external } documentation for details of this method.
  - Note how the `result` variable is set in any error condition to ensure more than an empty string is returned.

### Create The Allsky Variable { data-toc-label="Create Allsky Variable" }
Next we need to use the data from the json file to create the Allsky variable which will be available in the Overlay Editor.

Change the `run()` module method to the following:

```python
  def run(self):
    result = ''

    file_name = self.get_param("filename", "", str, True) 
    json_data = allsky_shared.load_json_file(file_name)
      
    if json_data:
      if "example1" in json_data:
        value = json_data["example1"]
        extra_data = {}
        extra_data["AS_EXAMPLE1"] = value
        allsky_shared.save_extra_data(self.meta_data['extradatafilename'], extra_data, 'internal')
        result = f"INFO: Data read from {file_name} and variable AS_EXAMPLE1 created."
      else:
        result = f"ERROR: The 'example1' value is missing from the json file."
        
    else:
      result = f"ERROR: File {file_name} does not contain valid JSON."

    self.log(4, result)
    
    return result
```

This creates the `extra_data` dict and then calls the `allsky_shared.save_extra_data` method to save the data. This will create a file in `~/allsky/tmp/extra` called `allsky_example.json` containing the variable and value, which can then be used in the Overlay Editor.  It also logs the result to the main Allsky log file if the user's ==Debug Level== is 4 or less.

### Define the Allsky Variable { data-toc-label="Define Allsky Variable" }

In the example above Allsky knows nothing about what the variable you have created is; this will cause limitations in the Overlay Editor.

To get the best out of the Overlay Editor it needs to understand what the variable you have created actually is. The `meta_data` structure can be used to define the variable in more detail.

Change the `meta_data` structure to the following:

```python
  meta_data = {
    "name": "Allsky Example Module",
    "description": "A simple example module for Allsky.",
    "module": "allsky_example",    
    "version": "v1.0.0",
    "group": "Data Capture",
    "events": [ "periodic", "day", "night" ],
    "enabled": "false",    
    "experimental": "true",
    "testable": "true",  
    "centersettings": "false",
    "extradatafilename": "allsky_example.json", 
    "extradata": {
      "values": {
        "AS_EXAMPLE1": {
          "name": "${EXAMPLE1}",
          "format": "{dp=0|per}",
          "sample": "",                   
          "group": "User",
          "description": "My Example Value 1",
          "type": "number"
        }
      }      
    },
    "arguments":{
      "filename": ""
    },
    "argumentdetails": {
      "filename": {
        "required": "true",
        "description": "Filename",
        "help": "The location of the json file to read data from"
      }                
    },
    "changelog": {
      "v1.0.0" : [
        {
          "author": "Your name here",
          "authorurl": "Your GitHub URL here",
          "changes": "Initial Release"
        }
      ] 
    }
  }
```


This adds the `extradata` section that defines the variable(s) the module is going to create. The structure of this ection is detailed in [Meta Data](../meta_data_structure.md){ target="_blank" rel="noopener" .external } Documentation.

In the definition we added we are telling Allsky that:

- The variable is a number formatted to 0 decimal places (`dp=0`) with a percent sign added (`per`).
- The variable will be displayed in a group called `User` in the Variable Manager.

### Adding more variables { data-toc-label="Adding more variables" }

Our json file contains a second value so let's add that as well by adding the new variable to the `meta_data` and setting it in the `run()` method.

Make the following changes:

```python
  meta_data = {
    "name": "Allsky Example Module",
    "description": "A simple example module for Allsky.",
    "module": "allsky_example",    
    "version": "v1.0.0",
    "group": "Data Capture",
    "events": [ "periodic", "day", "night" ],
    "enabled": "false",    
    "experimental": "true",
    "testable": "true",  
    "centersettings": "false",
    "extradatafilename": "allsky_example.json", 
    "extradata": {
      "values": {
        "AS_EXAMPLE1": {
          "name": "${EXAMPLE1}",
          "format": "{dp=0|per}",
          "sample": "",                   
          "group": "User",
          "description": "My Example Value 1",
          "type": "number"
        },
        "AS_EXAMPLE2": {
          "name": "${EXAMPLE2}",
          "format": "{dp=2}",
          "sample": "",                   
          "group": "User",
          "description": "My Example Value 2",
          "type": "number"
        }        
      }      
    },
    "arguments":{
      "filename": ""
    },
    "argumentdetails": {
      "filename": {
        "required": "true",
        "description": "Filename",
        "help": "The location of the json file to read data from"
      }                
    },
    "changelog": {
      "v1.0.0" : [
        {
          "author": "Your name here",
          "authorurl": "Your GitHub URL here",
          "changes": "Initial Release"
        }
      ] 
    }
  }
```

```python
  def run(self):
    result = ''

    file_name = self.get_param("filename", "", str, True) 
    json_data = allsky_shared.load_json_file(file_name)
      
    if json_data:
      if "example1" in json_data and "example2" in json_data:
        extra_data = {}
        extra_data["AS_EXAMPLE1"] = json_data["example1"]
        extra_data["AS_EXAMPLE2"] = json_data["example2"]
        allsky_shared.save_extra_data(self.meta_data['extradatafilename'], extra_data, self.meta_data['module'], self.meta_data['extradata'])
        result = f"INFO: Data read from {file_name} and variables AS_EXAMPLE1 nd AS_EXAMPLE2 created."
      else:
        result = f"ERROR: The 'example1' and/or 'example2' variables are missing from the json file."
        
    else:
      result = f"ERROR: File {file_name} does not contain valid JSON."

    self.log(4, result)
    
    return result
```

Now when you test the module two variables will be created. Note that the second variable differs from the first in that its formatted to 2 decimal places and has no trailing percent symbol.
