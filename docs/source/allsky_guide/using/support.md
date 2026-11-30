# Getting Support

The **Getting Support** WebUI page exists for a very specific purpose: helping you collect the right diagnostic information when something in Allsky is not working as it should.
It's not just another status page - its job is to guide you through creating a support log that you can attach to a GitHub report so that the Allsky Team has a realistic chance of understanding the problem properly.  The support log (also called a "log") is a zip file containing information about your system.

A support request is much more useful when it includes organised evidence rather than a vague description of symptoms. The Getting Support page is designed to help you move from:

- "something seems wrong"

to:

- "here is information collected from the system at the time of the problem".

!!! warning "Use GitHub For Support"

    The Allsky Team does not actively monitor Facebook for troubleshooting and support requests. Please report problems and ask questions on GitHub.

!!! info "Use The Right GitHub Path"

    Use the Getting Support WebUI page as described here only when something is broken or behaving incorrectly.

    In other cases, use one of these GitHub routes instead:

    - If you have a **question**, [create a new GitHub Q&A Discussion](https://github.com/AllskyTeam/allsky/discussions/new?category=q-a){ target="_blank" }.
    - If you want to request a **new feature**, [create a new GitHub feature request](https://github.com/AllskyTeam/allsky/discussions/new?category=new-feature-requests){ target="_blank" }.
    - If you have **something else that is not a problem**, [create a general GitHub Discussion](https://github.com/AllskyTeam/allsky/discussions/new){ target="_blank" }.

![](/assets/guide_images/support.png){ width="100%" }

/// caption
Getting Support page - no support logs
///

## Security And Privacy Matter Here { data-toc-label="Security & Privacy" }

The Getting Support page deserves to be treated with a little more care than an ordinary status screen, because it creates a diagnostic support log that you will later upload to GitHub.

That log is valuable precisely because it contains technical detail. It is meant to help diagnose problems, which means it gathers a broad snapshot of the system. From a troubleshooting point of view, that is a strength. From a privacy and security point of view, it is something you should take seriously.

Think of a support log as a controlled diagnostic package, not as a harmless throwaway file.  That does not mean the feature is unsafe. It does mean you should understand what it is doing and make a deliberate decision before uploading the result anywhere public.

### Why The Log Needs Broad Information { data-toc-label="Why So Much Data" }

Many real Allsky problems cannot be diagnosed from one log file alone. A developer may need to understand the wider context:

- which version of Allsky is installed,
- what hardware is attached,
- what the configuration looks like,
- what packages are installed,
- what the web server reported,
- what processes were running,
- what the system state looked like at the time of the problem.

That is why the support log contains many text files. The breadth of information is intentional. It increases the chance that the real cause of the problem can be found without a long back-and-forth of repeated questions.

### What Allsky Does To Reduce Risk { data-toc-label="Built-In Protections" }

The support collection process is not designed as a raw dump of everything on the machine.

The documentation and confirmation dialog make clear that the support log is intended to avoid obvious personal information wherever practical. In particular, Allsky notes that:

- IPv4 information is obfuscated (i.e., hidden),
- IPv6 information is obfuscated,
- MAC address information is obfuscated,
- personal information is not intentionally collected.

This is important and worth taking seriously. The support process is designed with privacy in mind, not as an afterthought.

However, "not intentionally collected" does not mean "guaranteed to contain nothing sensitive in every possible installation". Real systems vary. Users add custom scripts, extra services, site-specific configuration, unusual paths, and third-party integrations. Because of that, you should still approach the support log as something that may contain operationally useful detail about your system.

### What You Should Assume Before Uploading { data-toc-label="What To Assume" }

Before uploading a support log to GitHub, it is sensible to assume that the log may include information that is technically useful but still not something you would want to publish casually.  For example, even when obvious secrets are obfuscated, a support log may still reveal things such as:

- what software is installed,
- what services are present,
- what hardware is attached,
- how the system is structured,
- what files and directories are in use,
- what custom integrations you have added,
- what recent error messages occurred.

That kind of information is what makes troubleshooting possible. It is also why you should not treat the file as if it were equivalent to an ordinary screenshot.

## Why This Page Matters { data-toc-label="Why It Matters" }

When people ask for help, the biggest obstacle to resolving a problem is usually a lack of useful information. A short description such as "it stopped working" may be completely accurate from the user's point of view, but doesn't give enough detail for anyone else to diagnose the problem.

The Getting Support page exists to solve that problem in a structured way.

Instead of expecting you to guess which files matter, know which configuration files may be relevant, and then attach a random collection of items to a GitHub report, the Getting Support page automates the process. It creates a single support log with the kind of information needed for real troubleshooting.

That makes the page useful to you and the Allsky Team:

- it helps you avoid missing important diagnostic information,
- it helps the Allsky Team receive support requests in a more consistent and workable form.

## When To Use The Getting Support Page { data-toc-label="When To Use It" }

The Getting Support page should be used when you are dealing with an actual Allsky problem.

That generally means something is:

- failing,
- behaving incorrectly,
- producing unexpected results,
- or otherwise not working the way it should.

## What The Getting Support Page Does { data-toc-label="What It Does" }

The Getting Support page manages support logs.  In everyday use, that means it lets you:

- generate a new support log,
- see the logs that already exist on your system,
- download a log so you can attach it to GitHub,
- link a log to a GitHub Discussion or Issue number,
- delete logs you no longer need.

The page is a small workflow manager for problem reporting. You may use it once for a single problem, or several times while working through a longer troubleshooting process.  For example, after making a change suggested by the Allsky Team, you may be asked to upload a new support log so the team can determine if the fix worked.

## What The Generated Support Log Contains { data-toc-label="What It Contains" }

Before the log is created, the Getting Support page shows a confirmation message explaining what kind of information will be collected. The exact wording may evolve over time, but the overall purpose is stable: gather useful technical information while avoiding obviously sensitive personal details wherever practical.

The generated support log typically includes information such as:

- basic system information,
- filesystem, memory, and network information,
- installed system and Python packages,
- Allsky logs and web server logs,
- connected camera information,
- I2C bus details,
- running process information,
- Allsky configuration files, with sensitive values obfuscated where appropriate.

The page also notes that IPv4, IPv6, and MAC information is obfuscated, and that no personal information is collected. That is reassuring and important. Even so, this is still a diagnostic archive, so you should continue to think critically about where you upload it and who will be able to access it.

If you are using a public GitHub report, remember that the attachment is there to help solve the problem, but will also be visible to others. Treat the log with the same care you would use for any technical support package that reflects the state of your system.

<!--
This is one of the strongest reasons to use the Getting Support page rather than trying to assemble files manually. Consistency matters. If every support request contains a different mixture of logs and settings, troubleshooting becomes slower and more error-prone. A standard log gives everyone a much better starting point.
-->

## Generating A Support Log { data-toc-label="Generating" }

The lower part of the page contains the **Support Logs** panel. This is where support logs are listed and where new ones are created.

The main action here is the **Generate** button.  When you click it the page first shows a confirmation dialog explaining what will be gathered. This gives you a chance to review what is happening and cancel if you are not ready.

If you continue, the page displays a loading overlay while Allsky runs the data collection process and creates the support log. When it finishes, the table refreshes and the new support log appears in the list.

This is useful because the page treats support logs as a history, not as a one-time event. You can create more than one log over time, which is helpful when:

- you are testing several possible fixes,
- an Allsky developer has asked for a fresh log,
- the problem changed after you made adjustments,
- you want to capture the system state at different stages of troubleshooting.

## Understanding The Support Logs List { data-toc-label="Support Logs List" }

Every generated support log appears in the table on the Getting Support page.  The table normally shows:

- the filename,
- the date and time it was created,
- the linked GitHub problem number, if one has been recorded,
- the file size,
- action buttons for download, GitHub linking, and deletion.

You can see what has already been generated, which log went with which GitHub report, and whether a newer log exists.

The filenames themselves are structured so Allsky can track the relationship between the local log and the related GitHub report. In normal use, you should not rename these files by hand. If you want to associate a log with a GitHub report, use the GitHub action in the page so the metadata stays consistent.

## Downloading A Support Log { data-toc-label="Downloading" }

After you generate a support log, the most common next step is to download it.

The download action retrieves the selected support log from the Raspberry Pi through your browser. This is the file you attach to your GitHub report.

The workflow usually looks like this:

1. Reproduce the problem if you can (most, but not all, problems are easily reproducable).
2. Generate a fresh support log.
3. Download that log.
4. Open your GitHub Discussion.
5. Attach the downloaded log there.

It is usually best to generate the support log reasonably close to the time the problem occurred, especially if the issue is reflected in recent logs or current system state. If you wait too long, the log may still be useful, but some of the most relevant context may no longer be current.

## Linking A Log To GitHub { data-toc-label="Linking To GitHub" }

Once you have created a GitHub report and attached the support log, you can return to the Getting Support page and link the local file to that GitHub report.

When you click the GitHub button for a support log, the page asks for:

- the GitHub repository name - choices are **Allsky** and **Allsky Modules**,
- the GitHub ID number - this is the number at the end of the GitHub URL, for example, if the GitHub URL ends in `/123`, then the ID is `123`.

Linking to a GitHub report does not upload anything to GitHub - it simply updates the local support log metadata so the Getting Support page can show a meaningful reference to the related GitHub report.

That may sound small, but it is useful later. If you return to the page after several days or weeks, you can quickly see which support log was attached to which GitHub report. That keeps the support history much easier to follow.

![](/assets/guide_images/support-github.png){ width="100%" }

/// caption
Getting Support page - linked support log
///

## Deleting Old Support Logs { data-toc-label="Deleting" }

Each entry in the list also has a delete action. This removes the selected log from the Raspberry Pi after confirmation.

Deleting a local support log does not remove anything from GitHub. If you already attached the file to a GitHub report, it remains untouched. The delete action only removes the local copy stored by Allsky.

There are several reasonable times to delete a support log:

- the problem has been resolved,
- you created a log by mistake,
- you generated several logs while testing and only want to keep the useful ones,
- you simply want to keep the system tidy.

There is no requirement to delete support logs immediately and you can keep them as long as you want.

## Typical Support Workflow { data-toc-label="Workflow" }

Although the Getting Support page explains the process, it helps to think of the support workflow as a clear sequence.  If you have found an Allsky problem, a sensible workflow is:

1. Reproduce the problem if possible.
2. Open the [Getting Support](/index.php?page=support) page in the WebUI.
3. Click **Generate** and confirm the data collection message.
4. Wait for the new support log to appear in the list.
5. Download that log.
6. Create a GitHub Discussion (not an Issue) if you have not already done so.
7. Attach the support log to the GitHub Discussion.
8. Submit the Discussion.
9. Return to the Getting Support page and record the GitHub Discussion number against the local log.

That final step is easy to skip, but it is worth doing. Later on, it helps you remember which support log was attached to which report.

## Before You Upload A Log { data-toc-label="Before Uploading" }

Because the support log is intentionally detailed, it is worth pausing briefly before you upload it.

A sensible checklist is:

1. Confirm that you are dealing with a real support problem rather than a general question.
2. Generate the log as close as practical to the problem event.
3. Remember that the log contains technical system information, not just one log file.
4. If your installation includes unusual custom scripts, integrations, or local modifications, keep that in mind when sharing the log.
5. Upload it only to the GitHub report that is relevant to the problem.

For most users, that level of caution is enough. The goal is not to create fear around the feature. The goal is to treat the log with the seriousness it deserves.

## If The Automatic Process Does Not Work { data-toc-label="If It Fails" }

The Getting Support page is the preferred method, however, there will be times when that is not possible.
For example:

- the WebUI may be unavailable,
- the automatic support generation failed,
- the system may be in a state where using the Support Log page is not possible,
- the installation of Allsky failed and the WebUI is not working,
- you need to gather the support information directly from the command line.

When that happens switch to the manual reporting method described below.

1. Prepare Allsky to collect the most useful diagnostic information by running:
   ```sh
   allsky-config prepare_logs
   ```
2. If that command reports that it changed the ==Debug Level==, make a note of the original setting so you can restore it later.
3. Reproduce the problem again if possible.
4. Generate the support log manually by running the following, which creates a support log in `~/allsky/html/support`:
   ```sh
   cd ~/allsky
   ./support.sh
   ```
5. Create a GitHub Discussion and attach the generated support log.
6. If you saw errors on the screen, attach screenshots or paste the text into the GitHub report with a line with three tildas (`~~~`) before the text and a another line after the text (it makes text much easier to read).
7. If there are other files that help explain the problem, attach them as files rather than pasting long contents into the GitHub report.

!!! note "GitHub limits"
	GitHub only accepts certain attachment types. If you need to upload a file with an unsupported extension, rename it by appending `.txt` to the filename before uploading it. For example, `settings.json` can be renamed to `settings.json.txt`.

	GitHub will not accept attachments greater than 25 MB.  Allsky attempts to keep the support log within this limit by removing non-critical information when possible.  If the log is still too large you'll receive a message explaining what to do.

## Summary

The **Getting Support** page is the WebUI's structured problem-reporting tool. Its purpose is not simply to show information, but to help you collect the right information in a repeatable way when something has gone wrong.

Used properly, it makes support requests clearer, more organised, and much more likely to be useful. If you have a real Allsky problem, this page is usually the best starting point for creating the diagnostic log you will attach to your GitHub report.
