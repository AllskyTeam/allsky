#!/bin/bash

# Update the specified White Balance settings and restart Allsky.

[[ -z ${ALLSKY_HOME} ]] && export ALLSKY_HOME="$( realpath "$( dirname "${BASH_ARGV0}" )" )"
ME="$( basename "${BASH_ARGV0}" )"

#shellcheck source-path=.
source "${ALLSKY_HOME}/variables.sh" --force			|| exit "${ALLSKY_EXIT_ERROR_STOP}"
#shellcheck source-path=scripts
source "${ALLSKY_SCRIPTS}/functions.sh"					|| exit "${ALLSKY_EXIT_ERROR_STOP}"

usage_and_exit()
{
	local RET=${1}
	exec >&2
	echo
	local USAGE="Usage: ${ME} [--help] [--html]"
	USAGE+="    [--dayRed r] [--dayBlue b] [--nightRed r] [--nightBlue]"
	if [[ ${RET} -ne 0 ]]; then
		wE_ "${USAGE}"
		[[ ${HTML} == "true" ]] && RET="${ALLSKY_EXIT_ERROR_STOP}"
	else
		echo -e "${USAGE}"
	fi

	echo "Arguments:"
	echo "   --help              Displays this message and exits."
	echo "   --html              Display output in HTML format."
	echo "   --dayRed r          The red daytime setting to update."
	echo "   --dayBlue b         The blue daytime setting to update."
	echo "   --nightRed r        The red nighttime setting to update."
	echo "   --nightBlue b       The blue nighttime setting to update."

	echo
	echo "At least one value must be specified."
	echo

	exit "${RET}"
}

OK="true"
DO_HELP="false"
HTML="false"
DAY_RED=""
DAY_BLUE=""
NIGHT_RED=""
NIGHT_BLUE=""
while [[ $# -gt 0 ]]; do
	ARG="${1}"
	case "${ARG,,}" in
		--help)
			DO_HELP="true"
			;;
		--html)
			HTML="true"
			;;
		--dayred)
			DAY_RED="${2}"
			shift
			;;
		--dayblue)
			DAY_BLUE="${2}"
			shift
			;;
		--nightred)
			NIGHT_RED="${2}"
			shift
			;;
		--nightblue)
			NIGHT_BLUE="${2}"
			shift
			;;
		-*)
			wE_ "Unknown argument '${ARG}'." >&2
			OK="false"
			;;
	esac
	shift
done

if [[ ${HTML} == "true" ]]; then
	PRE_S="<pre>"
	PRE_E="</pre>"
else
	PRE_S=""
	PRE_E=""
fi

[[ ${DO_HELP} == "true" ]] && usage_and_exit 0
[[ ${OK} == "false" ]] && usage_and_exit 1
if [[ -z ${DAY_RED} && -z ${DAY_BLUE} && -z ${NIGHT_RED} && -z ${NIGHT_BLUE} ]]; then
	echo "${ME}: ERROR: At least one white balance setting must be specified." >&2
	usage_and_exit 1
fi

# Don't put spaces in arguments - it's easier to code without them.
CHANGES=""
if [[ -n ${DAY_RED} ]]; then
	CHANGES+=" daywbr 'Day_Red_Balance' ${DAY_RED}"
fi
if [[ -n ${DAY_BLUE} ]]; then
	CHANGES+=" daywbb 'Day_Blue_Balance' ${DAY_BLUE}"
fi
if [[ -n ${NIGHT_RED} ]]; then
	CHANGES+=" nightwbr 'Night_Red_Balance' ${NIGHT_RED}"
fi
if [[ -n ${NIGHT_BLUE} ]]; then
	CHANGES+=" nightwbb 'Night_Blue_Balance' ${NIGHT_BLUE}"
fi

stop_Allsky

# shellcheck disable=SC2086
ERR="$( "${ALLSKY_SCRIPTS}/updateJsonFile.sh" --verbosity silent --file "${ALLSKY_SETTINGS_FILE}" ${CHANGES} 2>&1 )"
RET=$?
if [[ ${RET} -eq 0 ]]; then
	echo "${PRE_S}Settings updated and Allsky restarted.${PRE_E}"
else
	echo "${PRE_S}Unable to update settings: ${ERR}${PRE_E}" >&2
fi
start_Allsky

exit "${RET}"
