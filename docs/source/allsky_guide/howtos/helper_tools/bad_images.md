The <b>Bad Images Info</b> Helper Tool displays information on "bad" images,
which are ones that are either "too dark" or "too bright" as defined by the ==Remove Bad Images Threshold Low== and ==Remove Bad Images Threshold High== settings.
When Allsky detects a bad image it deletes it and continues with the next image.

An occasional bad image can be ignored, but if you get a lot of them like in the screenshot below, you should consider changing the settings per the "FIX" line.

![](/assets/howtos_images/bad_images_many.png){ width="75%" }

/// caption
Output indicating a change is needed
///

There are no settings for this Helper Tool.
When you invoke it, it checks for bad images and if there are any, it displays information on them.
When Allsky detects a bad image it writes a record to the Allsky log with information on the image and this Helper Tool looks for those records.

!!! note "Note"
	Because the Tool looks in the log file, the list of bad images will continue to exist even after you change your settings, and will continue to exist until the log file has been replaced, which is usually every week.

	Upgrading Allsky clears out the log file so removes the history of bad images.

<br><br>
If you're lucky you'll see this:

![](/assets/howtos_images/bad_images_none.png){ width="75%" }

/// caption
Ideal output
///
