"use strict";

class ALLSKYLOGS {
    constructor() {
        this.timer = null;
        this.isActive = false;
        this.currentLogId = null;
        this.offset = null;
        this.follow = true;
        this.maxBytes = 65536;
        this.maxChars = 200000;
        this.buffer = '';
		this.intervalList = 2 * 1000;	// seconds
		this.intervalTail = this.intervalList;

        this.$select = $('#as-system-log-select');
        this.$output = $('#as-system-log-output');
        this.$meta = $('#as-system-log-meta');
        this.$warning = $('#as-system-log-warning');
        this.$follow = $('#as-system-log-follow');

        this.fetchList = this.fetchList.bind(this);
        this.fetchTail = this.fetchTail.bind(this);
    }

    setMeta(text) {
        this.$meta.text(text);
    }

    setWarning(text) {
        if (text) {
            this.$warning.text(text).show();
        } else {
            this.$warning.hide().text('');
        }
    }

    fetchList() {
        if (!this.isActive) {
            return;
        }
        $.ajax({
            url: 'includes/logutil.php?request=LogList',
            method: 'GET',
            cache: false,
            dataType: 'json'
        }).done((list) => {
            this.$select.empty();
            this.setWarning('');
            if (!Array.isArray(list) || list.length === 0) {
                this.setMeta('No logs available.');
                return;
            }
            let defaultId = null;
            list.forEach((item) => {
                const opt = $('<option></option>').val(item.id).text(item.label);
                this.$select.append(opt);
                if (item.default && !defaultId) defaultId = item.id;
            });
            if (defaultId) {
                this.currentLogId = defaultId;
            } else if (!this.currentLogId) {
                this.currentLogId = list[0].id;
            }
            this.$select.val(this.currentLogId);
            this.offset = null;
            this.$output.text('');
            this.fetchTail();
        }).fail(() => {
            const m = 'Unable to load log list.';
            this.setMeta(m);
            this.setWarning(m);
        });
    }

    appendText(text, force) {
        if (!text) return;
        this.buffer += text;
        if (this.buffer.length > this.maxChars) {
            this.buffer = this.buffer.slice(-this.maxChars);
        }
        this.renderBuffer(force);
    }

    renderBuffer(force) {
        const el = this.$output[0];
        el.innerHTML = this.colorize(this.buffer);
        if (this.follow || force) {
            el.scrollTop = el.scrollHeight;
        }
    }

    escapeHtml(text) {
        return text
            .replace(/&/g, "&amp;")
            .replace(/</g, "&lt;")
            .replace(/>/g, "&gt;");
    }

    colorize(text) {
        const safe = this.escapeHtml(text);
        return safe
            .replace(/\bERROR\b/g, '<span class="log-error">ERROR</span>')
            .replace(/\bWARN\b/g,  '<span class="log-warn">WARN</span>')
            .replace(/\bINFO\b/g,  '<span class="log-info">INFO</span>')
		    .replace(/\bDEBUG\b/g, '<span class="log-debug">DEBUG</span>');
    }

    fetchTail(force=false) {
        if (! force && (!this.isActive || !this.currentLogId)) return;

        const params = $.param({
            request: 'LogTail',
            logId: this.currentLogId,
            offset: (this.offset !== null && ! force) ? this.offset : '',
            maxBytes: this.maxBytes
        });

        const m = 'Error reading ' + this.currentLogId + ' log.';
        const w = 'Unable to read ' + this.currentLogId + '. Check file path and permissions for the web server user.';
        $.ajax({
            url: 'includes/logutil.php?' + params,
            method: 'GET',
            cache: false,
            dataType: 'json'
        }).done((data) => {
            if (!data || data.error) {
                this.setMeta(m);
                this.setWarning(w);
                return;
            }

            this.setWarning('');
            if (data.reset) {
                this.buffer = '';
                this.$output.text('');
            }

            this.appendText(data.text || '', force);
            this.offset = (typeof data.nextOffset === 'number' || typeof data.nextOffset === 'string')
                ? data.nextOffset : this.offset;

            const size = typeof data.size === 'number' ? data.size : 0;
            const now = new Date();
            const meta = `Updated ${now.toLocaleTimeString()} | Size ${size} bytes` + (data.truncated ? ' | Truncated' : '');
            this.setMeta(meta);
        }).fail(() => {
            this.setMeta(m);
            this.setWarning(w);
        });
    }

	// Stop checking for updates to the log file.
	disableLog() {
		this.isActive = false;
		if (this.timer !== null) {
			clearInterval(this.timer);
			this.timer = null;
		}
	}
	enableLog(t) {
		this.isActive = true;
		if (t === "List")
			this.fetchList();
		else
			this.fetchTail();
		if (this.timer === null) {
			this.timer = setInterval(() => this.fetchTail(), this.intervalList);
		}
	}

    run() {
        this.$select.on('change', () => {
			// The user changed the log file to display.
            this.currentLogId = this.$select.val();
            this.buffer = '';
            this.offset = null;
            this.$output.text('');
			// Force a display update when not active
			this.fetchTail(! this.isActive);
        });

        this.$follow.on('change', () => {
            this.follow = this.$follow.is(':checked');
			if (this.follow) {
				this.enableLog("Tail");
			} else {
				this.disableLog();
			}
        });

        $('a[href="#as-system-logs"]').on('shown.bs.tab', () => {
            this.isActive = true;
            if (!this.currentLogId || this.$select.children().length === 0) {
				// Normally this is the first time through, so get the list of log files.
                this.fetchList();
            } else {
				// Logs tab is active again
                this.fetchTail();
            }
            if (this.timer === null) {
                this.timer = setInterval(() => this.fetchTail(), this.intervalTail);
            }
        });

        $('a[href="#as-system-logs"]').on('hide.bs.tab', () => {
			// The "Logs" tab is no longer active so stop checking for updates.
            if (this.isActive) {
				this.disableLog();
			}
        });

        if ($('#as-system-logs').hasClass('active') || $('#as-system-logs').hasClass('in')) {
			// TODO: When is this ever true?
			this.enableLog("List");
        }
    }
}

let allskyLogs = new ALLSKYLOGS();
allskyLogs.run();
