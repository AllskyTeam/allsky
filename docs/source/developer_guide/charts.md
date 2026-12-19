Charts allows you to display data from Allsky and modules within the WebUI.

![WebUI Charts](/assets/developer_images/webuicharts.png)

/// caption
The Charts Page
///

You can provide custom charts for use with your module. There are sine prerequisites to doing this:

-	The module must be saving data in the database.
-	You should have a good understanding of [Highcharts](https://www.highcharts.com){target="\_blank"} although it is entirley possible to copy and modify existing charts if all you need are basic ones.

There are several charts types available as shown in the example above:

- **Line** - A line graph.
- **Spline** - A smoothed line chart (not shown).
- **Gauge** - A guage.
- **Yes/No** - A chart that displays "Yes" or "No".

There other charts types supported all of which are standard Highcharts so please refer to the [Highcharts](https://www.highcharts.com){target="\_blank"} documentation for details.


## Chart Types { data-toc-label="Chart Types" }

### Line Charts { data-toc-label="Line Charts" }

<div class="grid cards" markdown>

![Line Single](/assets/developer_images/line-single.png) 
/// caption 
Single axis line chart 
///
![Line Multiple](/assets/developer_images/line-multiple.png) 
/// caption 
Multi axes line chart 
///
</div>


#### Single axis { data-toc-label="Single axis" }
The following defines a line chart showing the total number of aircraft seen by the ADS-B Aircraft Tracking Data` module:

| field | Description |
|-----|------|
| icon | Any valid fontawesome icon. |
| group | The group the chart belongs to. When using the Chart Manager, charts will appear in these groups. |
| title | The chart's title. |
| type | The type of chart. |
| main | If `"true"` then this chart will be used in the Module Manager to display the history. |
| table | The table the chart is getting data from. |
| yAxis | Only set the 'text' to the title of the Y axis. |
| series | Set to the Allsky variable containing the data to chart. |


!!! info  "The 'main' chart"

    When creating charts for your module it is strongly suggested that you create a chart with `main` set to `"true"`. There must only be one chart within your module with `main` set to `"true"`.


```json
{
    "icon": "fas fa-chart-line",
    "group": "ADSB",
    "title": "Total Aircraft",
    "type": "line",
    "main": true,
    "table": "allsky_adsb", 
    "yAxis": [
        {
            "title": { "text": "Total Aircraft" }
        }
    ],
    "series": [
        {
            "name": "Aircraft",
            "variable": "AS_TOTAL_AIRCRAFT"
        }
    ]
}
```

#### Multiple axes { data-toc-label="Multiple axes" }
It is possible to create a chart with multiple Y axes.

When using multiple axes there are a few things to bear in mind. The **opposite** setting in the **yAxis** forces the axis to the other axis. The **yAxis** value in the series defines which axis the data will appear against.

```json
{
    "icon": "fas fa-chart-line",
    "group": "Environment",
    "title": "Dew Heater Temp/Humidity",
    "type": "line",
    "table": "allsky_dewheater",
    "main": true,
    "yAxis": [
        {
            "title": { "text": "Temperature" }
        },
        {
            "title": { "text": "Humidity" },
            "opposite": true
        }
    ],
    "series": [
        {
            "name": "Temperature",
            "yAxis": 0,
            "variable": "AS_DEWCONTROLAMBIENT"
        },
        {
            "name": "Humidity",
            "yAxis": 1,
            "variable": "AS_DEWCONTROLHUMIDITY"
        }
    ]
}
```

### Spline Charts { data-toc-label="Spline Charts" }
The configuration for a spline chart is identical to a line chart except the **type** is set to `spline`.

### Gauges { data-toc-label="Gauges" }

![Gauge](/assets/developer_images/gauge.png) 
/// caption 
An example Gauge 
///

Gauges can be built using a very simple config as below:

```json
{
    "title": "Dew Heater PWM %",
    "icon": "fa-solid fa-gauge",
    "type": "gauge",
    "group": "Environment",
    "table": "allsky_dewheater",
    "series": [
        {
            "name": "PWM %",
            "variable": "AS_DEWCONTROLPWMPERCENT"
        }
    ]
}
```

Note that the variable specified in the **variable** field should be a percentage.  Don't use a string variable, a data variable, or others such variables.

Gauges can also be overriden using Highcharts to customise the view.

![Custom Gauge](/assets/developer_images/gauge-custom.png) 
/// caption 
An example custom Gauge 
///

The full extent of customisation is beyond the scope of this document. Please refer to the [Highcharts](https://www.highcharts.com){target="_blank"} documentation for details.
```json
{
    "title": "Total Aircraft",
    "icon": "fa-solid fa-gauge",
    "type": "gauge",
    "group": "ADSB",
    "table": "allsky_adsb",
    "hc": {
        "yAxis": [
            {
                "min": 0,
                "max": 50,
                "tickInterval": 10,
                "tickPosition": "inside",
                "lineWidth": 0,
                "labels": {
                    "distance": 20,
                    "style": { "fontSize": "12px" }
                },
                "plotBands": [
                    {
                        "from": 0,
                        "to": 200,
                        "color": "#2ecc71",
                        "thickness": 30
                    }
                ]
            }
        ],
        "pane": {
            "startAngle": -90,
            "endAngle": 90,
            "center": [
                "50%",
                "75%"
            ],
            "size": "110%",
            "background": null
        }
    },
    "series": [
        {
            "name": "Total Aircraft",
            "variable": "AS_TOTAL_AIRCRAFT",
            "options": {
                "tooltip": { "valueSuffix": "" },
                "dataLabels": { "format": "{y}" },
                "dial": {
                    "radius": "80%",
                    "baseWidth": 16,
                    "baseLength": "0%",
                    "rearLength": "0%"
                },
                "pivot": { "radius": 8 }
            }
        }
    ]
}
```
### Yes/No Charts { data-toc-label="Yes/No Charts" }
These simply display text based upon a thruthy value.

![Yesno Gauge](/assets/developer_images/yesno.png) 
/// caption 
An example Yes / No Chart 
///

The important values here are the **truetext**, **falsetext** and the associated colour fields.

```json
{
    "icon": "fas fa-lightbulb",
    "group": "Environment",
    "title": "Dew Heater State",
    "type": "yesno",
    "table": "allsky_dewheater",
    "hc": {
      "yesNo": {
        "trueText": "On",
        "falseText": "Off",
        "trueColor": "#2ecc71",
        "falseColor": "#e74c3c",
        "fontSize": "72px"
      }
    },        
    "series": [
        {
            "name": "Heater State",
            "yAxis": 0,
            "variable": "AS_DEWCONTROLHEATERINT"
        }
    ]
}
```

## Distributing { data-toc-label="Distributing" }
To include charts with your module simply create the config and add them to the charts folder withing the module repository. The installer will then copy the charts to the correct location within Allsky.
