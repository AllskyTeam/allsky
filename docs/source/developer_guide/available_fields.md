# Available fields

## Text fieldtype { data-toc-label="Text field" }

`text` is the default field type and requires no extra values. This will display a text box allowing the user to enter something:

```python
"textfield_example": {
    "required": "false",
    "description": "Text Field",
    "help": "Example help for the text field.",
    "tab": "Field Types"
}
```


## Select fieldtype { data-toc-label="Select field" }
This displays a drop down list allowing the user to select a value. The only additional value required is the `values` option which is a comma-separated list of the values to display in the dropdown:

```python
"select_example" : {
    "required": "false",
    "description": "Select Field",
    "help": "Example help for a select field.",
    "tab": "Field Types",
    "type": {
        "fieldtype": "select",
        "values": "None,value1,value2,value3"
    }
}
```


## Ajax select fieldtype { data-toc-label="Ajax select field" }
This field type is mainly intended for use by the core Allsky development team. It is similar to the `select` type above, but instead getting the list of items from the `values` field it gets them from a Javascript Ajax request:

```python
"ajaxselect_example": {
    "required": "false",
    "description": "Ajax Select Field",
    "tab": "Field Types",
    "help": "Returns data from an Ajax request.",
    "type": {
        "fieldtype": "ajaxselect",
        "url": "includes/moduleutil.php?request=Onewire",
        "placeholder": "Select a One Wire device"
    }
}
```


## Checkbox fieldtype { data-toc-label="Checkbox field" }
This displays a switch that can be used to turn a value on or off and is presented in the params data as a boolean:

```python
"checkbox_example" : {
    "required": "false",
    "description": "Checkbox Field",
    "help": "Example help for the checkbox field.",
    "tab": "Field Types",
    "type": {
        "fieldtype": "checkbox"
    }
}
```


## Number fieldtype { data-toc-label="Number field" }
This uses the HTML5 spinner control to allow a number to be entered. You can set the minimum, maximum, and step values:

```python
"number_example" : {
    "required": "true",
    "description": "Number Field",
    "help": "Example help for the number field.",
    "tab": "Field Types",
    "type": {
        "fieldtype": "spinner",
        "min": 0,
        "max": 1000,
        "step": 1
    }
}
```


## Colour fieldtype { data-toc-label="Colour field" }
This displays a colour picker so users don't have to type or understand colour codes. The value is passed to the module as a string of three comma-separated numbers from 0 to 255 in **red, green, blue** order, e.g. `255,0,0` for red. Use the same format for the default in `arguments`.

```python
"bordercolour_example" : {
    "required": "false",
    "description": "Border Colour",
    "help": "The colour of the border.",
    "tab": "Field Types",
    "type": {
        "fieldtype": "colour"
    }
}
```

NOTE: **OpenCV** uses blue, green, red order, so reverse the numbers before drawing:

```python
red, green, blue = (int(c) for c in self.get_param('bordercolour', '0,0,0', str, True).split(','))
cv2.rectangle(image, (x1, y1), (x2, y2), (blue, green, red), 2)
```

**Pillow** uses red, green, blue order, so the numbers can be used as they are.


## I2C fieldtype { data-toc-label="I²C Field" }
This displays a dialog allowing the user to select an I²C address. The dialog will display all detected devices on bus zero. A library, courtesy of Adafruit, is also available:
<!-- FIX: How do users get the library? -->

```python
"I2C_example": {
    "required": "false",
    "description": "I2C Address",
    "help": "Example field to select an I2C address.",
    "tab": "Field Types",
    "type": {
        "fieldtype": "I2C"
    }
}
```

![I2C Dialog](/assets/developer_images/i2c.png)

/// caption
The I2C device selection dialog
///

When Allsky is first installed the I2C database has to be built. The `Update Database` button in the dialog will rebuild the database.


## GPIO fieldtype { data-toc-label="GPIO Field" }
This field allows the user to select a GPIO pin using a graphical interface. The user simply needs to click on the pin they require:

```python
"gpio_example": {
    "required": "false",
    "description": "GPIO Field",
    "help": "Example help for the GPIO field.",
    "tab": "Field Types 2",
    "type": {
        "fieldtype": "gpio"
    }
}
```

![GPIO Dialog](/assets/developer_images/gpio.png)

/// caption
The GPIO pin selection dialog
///


## Image fieldtype { data-toc-label="Image Field" }
This allows the user to select or upload an image and is often used when a module requires a mask. This will allow the user to select the mask from the Overlay's Image Manager library:

```python
"image_example" : {
    "required": "false",
    "description": "Image Field",
    "help": "Example help for the image field.",
    "tab": "Field Types 2",
    "type": {
        "fieldtype": "image"
    }
}
```

![Image Dialog](/assets/developer_images/image.png)

/// caption
The image selection dialog
///


## Command File fieldtype { data-toc-label="Command File Field" }
This allows the user to browse the filesystem and select a command or script file. The selected absolute path is stored in the module argument.

```python
"command_example": {
    "required": "false",
    "description": "Command",
    "help": "Select the command or script this module should use.",
    "tab": "Field Types 2",
    "type": {
        "fieldtype": "commandfile",
        "title": "Select some script",
        "requireExecutable": "true"
    }
}
```

The `title` option is optional. If omitted, the selector title defaults to `Select Script`.
The `rootPath` option is optional and must be an absolute path. If omitted, browsing is limited to `ALLSKY_MYFILES_DIR` from `variables.json`.
The `requireExecutable` option is optional. If set to `"true"`, all files are still shown, but only files executable by `ALLSKY_OWNER` from `variables.json` can be selected.


## Region of Interest (ROI) fieldtype { data-toc-label="Region Interest (ROI)" }
This allows the user to select a rectangular Region Of Interest (ROI) in the image. This will then be available to the module. Typically, this would be used for things like sky brightness detection where you only want to run the calculation on a portion of the image.

```python
"roi_example": {
    "required": "false",
    "description": "Region of Interest field",
    "help": "Example help for the region of interest field.",
    "tab": "Field Types 2",
    "type": {
        "fieldtype": "roi"
    }
}
```

![RIO Dialog](/assets/developer_images/roi.png)

/// caption
The ROI selection dialog
///


## Variable fieldtype { data-toc-label="Variable Field" }
If you need the user to select an Allsky variable then use this field type. It will display the Variable Manager allowing a variable to be selected.
The `selectmode` option has two options: `single` or `multi` which determine if the user can select a single variable or multiple. Multiple variables are presented as a comma-separated list.

```python
"variable_example": {
    "required": "false",
    "description": "Allsky Variable",
    "help": "Allows and Allsky variable to be selected.",
    "tab": "Field Types 2",
    "type": {
        "fieldtype": "variable",
        "selectmode": "multi"
    }
}
```

![Variable Dialog](/assets/developer_images/variable.png)

/// caption
The Variable selection dialog
///


## Position fieldtype { data-toc-label="Position Field" }
This field type allows the user to select a position from a map. There are three additional parameters required for this field that refer to the name of the value in the `arguments` section:

1. **lat** – The name of the argument (as specified by the `id` field) to store the latitude in.
2. **lon** – The name of the argument to store the longitue in.
3. **height** – The name of the argument to store the height (i.e., altitude) in. Note that the height may not always be available when selecting on the map.

```python
"position_example": {
    "description": "Position",
    "help": "Allows latitude, longitude, and altitude to be selected from a map.",
    "tab": "Field Types 2",
    "lat": {
        "id": "observer_lat"
    },
    "lon": {
        "id": "observer_lon"
    },
    "height": {
        "id": "observer_height"
    },
    "type": {
        "fieldtype": "position"
    }
}
```

![Position fields](/assets/developer_images/position.png)

/// caption
The Position fields on a module dialog
///

![Position map](/assets/developer_images/position-map.png)

/// caption
The map location selection dialog
///

## URL fieldtype { data-toc-label="URL Field" }
This field allows a URL to be entered. The URL will be checked to ensure it can be connected to.

```python
"url_example": {
    "required": "true",
    "tab": "Field Types 2",
    "description": "Allows a url to be entered and then checked to see if it can be reached",
    "help": "Select a url.",
    "type": {
        "fieldtype": "url"
    }
}
```

![url](/assets/developer_images/url.png)

/// caption
The URL entry field type
///


## Host fieldtype { data-toc-label="Host field" }
This field allows a host and port number to be entered. There are two additional parameters required for this field that refer to the name of the value in the `arguments` section.

1. **url** – The URL or IP address of the host.
2. **port** – The port number of the host.

```python
"host_example": {
    "description": "Host",
    "help": "Allows a host and port to be entered.",
    "tab": "Field Types 2",
    "url": {
        "id": "influxurl"
    },
    "port": {
        "id": "influxport"
    },
    "type": {
        "fieldtype": "host"
    }
}
```

![host](/assets/developer_images/host.png)

/// caption
The Host entry field type
///


## Graph fieldtype { data-toc-label="Graph field" }
This is a special field type that, instead of displaying a field, adds a new tab to the module's settings to display the module's history.

For this field to work these criteria must be met:

1. The module must be saving data to the database.
2. The module must have a "main" chart. See the [Charts page](charts.md) for more details.

```python
"graph_example": {
    "required": "false",
    "tab": "Graph",
    "type": {
        "fieldtype": "graph"
    }
}
```

![graph](/assets/developer_images/graph.png)

/// caption
The Module Graph
///


## Notice fieldtype { data-toc-label="Notice field" }
This field is used to display text on the module's dialog settings. The `alert` setting utilises bootstrap alerts.

```python
"notice_example" : {
    "tab": "Home",
    "message": "This module provides centralised temperature, humidity, and pressure data to other modules. This should be used in favour of dedicated sensors in any other modules which will be removed in a future release.",
    "type": {
        "fieldtype": "text",
        "style": {
            "width": "full",
            "alert": {
                "class": "info"
            }
        }
    }
}
```

![notice](/assets/developer_images/notice.png)

/// caption
The Notice field type
///


## HTML fieldtype { data-toc-label="HTML Field" }
This field is used to display HTML in a module's dialog. The `source` setting determines where the HTML comes from:

- `local` to read the HTML from the `html` field.
- `file` to read the HTML from a file on the Pi using the `file` field to define the source.  `file` is much better for long HTML.

```python
"html_example_0": {
    "tab": "Help",
    "source": "local",
    "html": "<h1>This help text is defined within the module</h1><blockquote>This help is hard coded into the module's config. This is ok for very short text but not good for longer text. For longer text use the file option in the field</blockquote><p>Bacon ipsum dolor amet cow ...<p>",
    "type": {
        "fieldtype": "html"
    }
},

"html_example_1": {
    "tab": "Help 1",
    "source": "file",
    "file": "help.html",
    "type": {
        "fieldtype": "html"
    }
}
```

![html](/assets/developer_images/html.png)

/// caption
The HTML field type
///
