## Description { data-toc-label="Description" }

The `Moon Dial` module generates an image showing the current phase of the moon surrounded by a "moondial".
The moondial displays:

 - when daytime is
 - when nighttime is
 - when twilights are
 - the time span the moon is above the horizon
 - the current time
 - the moon's current phase

The image is typically added to an image overlay in the Overlay Editor.

The module uses Allsky's latitude and longitude and the system time zone for accurate timings and rendering.

![](/assets/module_images/moondial-sample.png)

/// caption
Typical moondial image
///


## Moondial Pieces { data-toc-label="Moondial Pieces" }

The pieces of the moondial are show here:

![](/assets/module_images/moondial-annotated.png)

/// caption
Various pieces of the moondial
///

and described here:

| Item || Description |
| --- | --- | --- |
| Center image | The Moon | By default the image in the example is used; you can change the image if desired |
|| Shadow on the moon | This is created automatically and gives an indication of the current phase |
|| Illumination % | Optional text on top of moon image indicating the percent of the moon that is not shadowed, e.g., `25%` |
| Outer ring | Light blue portion |  Daytime |
|| Dark blue portion | Nighttime |
|| Shaded portions | Civil, Nautical, Astronomical twilight phases, shown in colors between the daytime and nighttime colors |
|| White band | Represents period from moon rise to set |
|| Time indicator | Small stripe indicating current time like a clock hand |
| Outside outer ring | Hour labels | Will always be in these positions, although you can swap "Midnight" and "Noon" (see the "Midnight Position" setting).

The moon indicator band updates after the moon has set and it is after sunrise.  This is so that the graphic doen't 'jump' at midnight or during nighttime captures.  This is nice for understanding the current or upcoming night and also makes it more useful in startails and timelapses or still images as it doesn't change during the night.


## Settings { data-toc-label="Settings" }
Most pieces of the image are configurable.  The following settings are available in the module:

| Setting | Description | Default |
| --- | --- | --- |
| === Time Indicators | |
| Midnight Position | The location to put "Midnight": either `top` or `bottom`. `top at night` puts "Midnight" at the top after sunset and at the bottom after sunrise. | `top` |
| Dial Label Style | The labels for the four times.  Chooses are:<br>`Midnight 6A Noon 6P`<br>`00 06 12 18`<br>`Custom` | `Midnight 6A Noon 6P` |
| 00,06,12,18 Labels | Only visible when `Custom` is selected for "Dial Label Style".  Comma-separated labels for "Midnight", "6A", "Noon", and "6P". The image will automatically resize depending on the width of the 6A and 6P labels.  | `00,06,12,18` |
| Dial Labels | Color of the dial labels. The labels will have a slight shadow to make them easier to see. | `#FFFFFF` |
| Time Indicator | Color of the current-time indicator. | `#FFFFFF` |
| === Center Moon Image | |
| Moon Tint | Tint of the illuminated portion of the moon image. Try a green color so you can tell your kids, "See, the moon is made of green cheese!" | `#FFFCCC` |
| Illumination % | Enable this to show the moon's illumination percentage. | Yes |
| Illumination % | Color of the illumination percentage text. Only visible when `Illumination %` is selected. | `#6CC744` |
| === Dial Colors | |
| Day | Color of the daytime portion of the dial. | `#54A9F7` |
| Civil | Color of the civil twilight portions. | `#7F8FA9` |
| Nautical | Color of the nautical twilight portions. | `#476584` |
| Astro. | Color of the astronomical twilight portions. | `#354760` |
| Night | Color of the nighttime portion of the dial. | `#01004E` |
| Moon Up | Color of the moon-above-horizon band. | `#EBEBEB` |

### Advanced Settings

Less commonly used options are on the "Adv Settings" tab in the module dialog:

| Setting | Description | Default |
| --- | --- | --- |
| Observer Elevation | The camera's elevation in metres. | 0 |
| Image Update Interval | Minimum time between image updates, in minutes. The module checks this when its flow runs. There is usually no reason to make it shorter than the default. | 15 |
| Update thumbnail with [Test Module] action | Update the overlay thumbnail when testing the module. A missing thumbnail is created regardless of this setting. | No |
| Image Scaling | This specifies how large to make the moondial image. By default a roughly 375x375 pixel image is created which is usually sufficient for an overlay.  If you want a large moondial overlay, increase this number. | 1 |
| Illumination % Number Precision | Specifies how many decimal places the `Illumination %` number should be displayed in. It can be fun to set it to 2 decimal places and watch it change in a timelapse. Generally you'll probably leave this at `0` or `1`. | 0 |
| Custom Moon Image | This is the image of the moon in the center of the moondial, with OUT a shadow on it. | `~/allsky/config/myFiles/modules/moduledata/data/allsky_moondial/images/moon.png`


### Notes

- The moondial image is saved as `~/allsky/config/overlay/images/moondial.png` which is where the Overlay Editor looks.  If you go to the "Image Manager" in the `Overlay Editor` you will see `moondial.png`.
- A thumbnail is also created.
- The update interval is a minimum, not a schedule: the image changes on the first eligible flow run after the interval has elapsed. (Variable publishing is also skipped when the image update is skipped). There is no real reason to have this faster than 15 minutes for good dial progression.


### Variables

- The module publishes these variables on eligible runs:
  - `${MOONDIAL_SUNRISE}`
  - `${MOONDIAL_SUNSET}`
  - `${MOONDIAL_MOONRISE}`
  - `${MOONDIAL_MOONSET}`

These variables do not update at midnight; instead, they update only after the moon has set and it is after sunrise.


## Setup { data-toc-label="Setup" }

1. From the Module Manager, add and enable the `Moon Dial` module in the "Periodic jobs" flow.
2. Click the module's settings button (the gear icon) then click the `[Test Module]` button to create an image, then press `Refresh` to view the image.
3. Change settings as desired then press `[Test Module]` and `Refresh` to see your changes. 
4. When done making changes, click "Save".
5. Save the Periodic jobs flow (the floppy disc icon).
6. In the Overlay Editor, click the "Add Existing Image Field" button (looks like an image).  In the "Image" field, select `moondial.png` and position and size to suit.
7. If you don't see `moondial.png` in the list of images, make sure you clicked on `[Test Module]` at least once.

Note that refreshing does not run the module, it just fetches the last generated image.


## Available in { data-toc-label="Available in" }

=== "Pipelines available In"

    <div class="grid cards" markdown>

    -   :fontawesome-solid-clock:{ .lg .middle } __Periodic__

        ---

          - The Periodic jobs pipeline

    </div>
