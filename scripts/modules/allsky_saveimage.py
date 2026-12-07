"""
allsky_saveimage.py

Part of allsky postprocess.py modules.
https://github.com/AllskyTeam/allsky

This module will save the final image after all modules have run. In some cases cv2
fails to save the image. Setting debug level 4 splits the encoding from the save allowing
for more debug info.

"""
from __future__ import annotations

import os
import pathlib
from typing import Any

import cv2
import numpy as np

import allsky_shared as allsky_shared
from allsky_base import ALLSKYMODULEBASE

class ALLSKYSAVEIMAGE(ALLSKYMODULEBASE):

	meta_data: dict[str, Any] = {
		"name": "Save an image",
		"description": "Save the modified image.",
		"module": "allsky_saveimage",
		"version": "v1.0.1",
  	"docs": "docs/allsky_modules/core/save_image.html",    
		"ignorewatchdog": "True",
		"group": "Allsky Core",       
		"events": [
			"day",
			"night"
		],
		"changelog": {
			"v1.0.0" : [
				{
					"author": "Alex Greenland",
					"authorurl": "https://github.com/allskyteam",
					"changes": "Initial Release"
				}
			],
			"v1.0.1" : [
				{
					"author": "Alex Greenland",
					"authorurl": "https://github.com/allskyteam",
					"changes": "Add debug logic at Allsky debug level 4 to use cv2.imencode to encode the image and write it to disk. This is to avoid a bug in cv2.imwrite that can cause a crash when writing large images."
				}
			]
		}
	}

	@staticmethod
	def _describe_image(image: np.ndarray) -> str:
		"""Format an image's dimensions and colour information for logging.

		Args:
			image: Image array to describe.

		Returns:
			A width-by-height description followed by ``mono``, a colour
			channel count, or the available channel information.
		"""
		shape = getattr(image, 'shape', ())
		dimensions = f'{shape[1]}x{shape[0]}' if len(shape) >= 2 else 'unknown'
		if len(shape) == 2:
			channels = 1
		elif len(shape) == 3:
			channels = shape[2]
		else:
			channels = None

		if channels == 1:
			colour_info = 'mono'
		elif channels in (3, 4):
			colour_info = f'colour ({channels} channels)'
		elif channels is not None:
			colour_info = f'{channels} channels'
		else:
			colour_info = 'unknown colour format'
		return f'{dimensions} {colour_info}'

	@staticmethod
	def _describe_encoding_options(quality_flag: int, quality: int) -> str:
		"""Describe an OpenCV image option without exposing its numeric flag.

		Args:
			quality_flag: OpenCV option used for JPEG quality or PNG compression.
			quality: Value supplied for that option.

		Returns:
			The option name, its value and the expected range. Unknown options
			are identified by their numeric flag.
		"""
		if quality_flag == cv2.IMWRITE_JPEG_QUALITY:
			return f'JPEG quality {quality} (0–100)'
		if quality_flag == cv2.IMWRITE_PNG_COMPRESSION:
			return f'PNG compression {quality} (0–9)'
		return f'unknown encoder option {quality_flag}={quality}'

	@staticmethod
	def _normalise_quality(quality: int, file_extension: str) -> tuple[int, str | None]:
		"""Check the encoder range and adjust high PNG compression values.

		Args:
			quality: Configured quality or compression value.
			file_extension: Extension of the image being saved.

		Returns:
			The value to pass to OpenCV and a warning if it was adjusted.

		Raises:
			ValueError: If the value is outside the supported range and cannot
				be adjusted.
		"""
		if file_extension == '.png':
			if quality < 0:
				raise ValueError('PNG compression must be between 0 and 9')
			if quality > 9:
				return 9, f'PNG compression {quality} exceeds 9; using 9'
		elif file_extension == '.jpg' and not 0 <= quality <= 100:
			raise ValueError('JPEG quality must be between 0 and 100')
		return quality, None

	def _write_image(self, image: np.ndarray, path: str, quality: int, debug_level: int | None) -> tuple[bool, str | None]:
		"""Encode and write an image using the configured quality.

		Args:
			image: OpenCV image array to save.
			path: Destination filename, ending in ``.jpg`` or ``.png``.
				An existing file at this path is overwritten.
			quality: JPEG quality (0–100) or PNG compression level (0–9),
				according to the filename extension.
			debug_level: Allsky debug level. Level 4 uses separate encoding
				and file-writing steps; other debug_levels use ``cv2.imwrite``.

		Returns:
			A pair containing whether the image was saved and, on failure,
			a diagnostic message. The message is ``None`` on success.
		"""
		file_extension = pathlib.Path(path).suffix
		quality_flag = cv2.IMWRITE_JPEG_QUALITY if file_extension == '.jpg' else cv2.IMWRITE_PNG_COMPRESSION
		options = [allsky_shared.int(quality_flag), quality]

		if debug_level == 4:
			# Keep encoding separate from disk I/O at level 4 to identify which
			# step failed and avoid the reported cv2.imwrite crash on large images.
			option_description = self._describe_encoding_options(quality_flag, quality)
			self.log(4, f'INFO: Encoding {self._describe_image(image)} image to {path} with {option_description}')
			try:
				encoded_ok, encoded = cv2.imencode(file_extension, image, options)
			except Exception as error:
				return False, self._failure_details(image, path, f'image encoding failed: {type(error).__name__}: {error}')

			if not encoded_ok:
				return False, self._failure_details(image, path, 'cv2.imencode returned False')

			try:
				self.log(4, f'INFO: Writing encoded image to {path}')
				with open(path, 'wb') as output:
					output.write(memoryview(encoded))
			except OSError as error:
				return False, self._failure_details(image, path, f'file write failed: {type(error).__name__}: {error}')
			return True, None

		try:
			written = cv2.imwrite(path, image, options)
		except Exception as error:
			return False, self._failure_details(image, path, f'cv2.imwrite raised {type(error).__name__}: {error}')

		return written, None if written else self._failure_details(image, path, 'cv2.imwrite returned False')

	def _failure_details(self, image: np.ndarray, path: str, cause: str) -> str:
		"""Add image and destination details to a write failure.

		Args:
			image: Image array that could not be saved.
			path: Destination filename.
			cause: Description of the encoding or write failure.

		Returns:
			The cause with image shape and type, directory status and available
			space. A directory inspection error is included if that check fails.
		"""
		parent = pathlib.Path(path).parent
		details = f'{cause}; image shape={getattr(image, "shape", None)}, dtype={getattr(image, "dtype", None)}'
		try:
			details += f'; directory exists={parent.is_dir()}, writable={os.access(parent, os.W_OK)}'
			if parent.is_dir():
				filesystem = os.statvfs(parent)
				details += f', free bytes={filesystem.f_bavail * filesystem.f_frsize}'
		except OSError as error:
			details += f'; directory check failed: {error}'
		return details

	def run(self) -> str:
		"""Save the shared image to its current path.

		This method reads the image, path, quality and debug level from
		``allsky_shared``. PNG compression above 9 is reduced to 9 with a
		warning. A failed save is logged with exit code 1; successful saves
		are logged at level 4.

		Returns:
			A message describing the outcome if logging does not terminate
			the process.
		"""
		debug_level = allsky_shared.get_setting('debuglevel')
		configured_quality = allsky_shared.get_setting('quality')
		if configured_quality is None:
			result = 'Cannot determine the image quality. Image NOT saved'
			self.log(0, f'ERROR: {result}', exitCode=1)
			return result

		try:
			quality = allsky_shared.int(configured_quality)
			file_extension = pathlib.Path(allsky_shared.CURRENTIMAGEPATH).suffix
			quality, warning = self._normalise_quality(quality, file_extension)
		except (TypeError, ValueError) as error:
			result = f'Invalid image quality {configured_quality!r}: {error}. Image NOT saved'
			self.log(0, f'ERROR: {result}', exitCode=1)
			return result

		if warning is not None:
			self.log(1, f'WARNING: {warning}')

		quality_flag = cv2.IMWRITE_JPEG_QUALITY if file_extension == '.jpg' else cv2.IMWRITE_PNG_COMPRESSION
		quality_description = self._describe_encoding_options(quality_flag, quality)
		result = f'Image {allsky_shared.CURRENTIMAGEPATH} Saved, {quality_description}'
		written, error = self._write_image(allsky_shared.image, allsky_shared.CURRENTIMAGEPATH, quality, debug_level)
		if not written:
			result = f'Failed to save {allsky_shared.CURRENTIMAGEPATH}: {error}'
			self.log(0, f'ERROR: {result}', exitCode=1)
		else:
			self.log(4, f'INFO: {result}')

		return result

def saveimage(params: dict[str, Any], event: str) -> str:
	allsky_save_image = ALLSKYSAVEIMAGE(params, event)
	result = allsky_save_image.run()

	return result
