The <b>Check Allsky</b> Helper Tool points out any items in your Allsky configuration that:

1. May keep Allsky from running ("Error").
2. May keep parts of Allsky from running ("Warning").
3. Will not stop any part of Allsky from running but normally should be changed ("Information").

There are no settings for this Helper Tool.
When you invoke it, it checks your Allsky configuration and if you're lucky you'll see this:

![](/assets/howtos_images/check_allsky_helper_output_no_items.png){ width="90%" }

/// caption
Ideal Check Allsky Helper Tool output
///


If you're not lucky you may see something like this:

![](/assets/howtos_images/check_allsky_helper_output_items.png){ width="90%" }

/// caption
Worst case Check Allsky Helper Tool output
///

Note that each item has a recommended fix.

!!! tip  "Tip"

	We recommend fixing all messages.

	We also recommend running this Helper Tool (or its command-line equivalent `checkAllsky.sh`) after upgrades and whenever you make several changes.
