## Description { data-toc-label="Description" }

This module applied a mask to an image. This is mainly uised to ensure the areas outside of the image circle are black, serving two purposes:

1. Aesthetically it looks better.
2. It allows for a more consistent background for overlaid data.

For details on how to create masks please refer to the [Creating Masks](../../allsky_guide/overlays/interface.md#the-mask-editor) documentation.


## Settings { data-toc-label="Settings" }
The following setting is available in this module:

| Setting | Description |
|--------|-------------|
| Mask Path | Select the mask to use. |


## Examples { data-toc-label="Examples" }

![](/assets/module_images/mask-unmasked.png){ width="75%" }

/// caption
Example of an unmasked image - notice the curved reflection to the left of the circle
///

![](/assets/module_images/mask-masked.png){ width="75%" }

/// caption
The same image, but masked
///

In the above example the top image has no mask applied resulting in the areas outside of the image circle looking messy. The bottom image has a mask applied giving a much cleaner look.


## Available in { data-toc-label="Available in" }

=== "Pipelines available In"

    <div class="grid cards" markdown>

    -   :fontawesome-solid-sun:{ .lg .middle } __Daytime__

        ---

          - The Day time pipeline

    -   :fontawesome-solid-moon:{ .lg .middle } __Nighttime__

        ---

          - The Night time pipeline

    </div>
