# Allsky Server API
The Allsky Server is a separate process that runs alongside Allsky. Its primary job is to handle longer running processes and to manage GPIO Control. Its core functions are:

- The Allsky dashboard which displays information about Allsky - currently under development.
- The Allsky focuser which allows a camera with a focus motor to be focused - currently under development.
- The Pi's GPIO pins, both digital and PWM.

### Authentication { data-toc-label="Authentication" }
The API requires authentication under the following circumstances:

- You are using the inbuilt Dashboard. In this case the authentication is via a login screen using the same login and password as Allsky.
- You are using the API from an external machine. In this case you will need to request a JWT token from the API.

If you are using the API from the local machine then no authentication is required for any API.

### Requesting a JWT token { data-toc-label="Requesting a JWT token" }
To get a JWT token use the following API endpoint.

POST /login

This expects a username and password and returns a JWT token.

~~~
TODO: Add Hoppscotch examples
~~~

The token is valid for 30 minutes; log in again when it expires. Send it as `Authorization: Bearer <token>`.

### Remote access { data-toc-label="Remote access" }
By default the server only listens on the Pi itself (`127.0.0.1`). To let another computer, for example Home Assistant, connect, enable `Remote Access` in the `Allsky API Server` section of the WebUI's `Allsky Settings` page. The server then listens on all network interfaces, port 8090, and every request that does not come from the Pi itself must authenticate. The server does not use HTTPS, so only enable this on a network you trust.

!!! warning "Warning"
    A reverse proxy running on the Pi makes every request look like it comes from the Pi, so the server treats any request with a `Forwarded`, `X-Forwarded-For` or `X-Real-IP` header as remote.

### Creating users { data-toc-label="Creating users" }
A client that only reads data, such as Home Assistant, should not use the full-access login. Create a read-only user (the password is generated and shown once):

~~~
${ALLSKY_HOME}/venv/bin/python ${ALLSKY_HOME}/server/api_user.py add homeassistant
~~~

A read-only user can only use the `/allsky/status`, `/allsky/variables`, `/allsky/image`, `/allsky/keogram` and `/allsky/startrails` endpoints. Other commands are `passwd USER`, `delete USER` and `list`; add `--full` to `add` to create a user that can do everything. A token already issued stays valid until it expires, even if its user is deleted.

### Keeping the server running { data-toc-label="Keeping the server running" }
The server normally stops and starts with Allsky so it can be updated. Enable `Keep Running` in the same WebUI section to keep it running when Allsky is stopped, so remote clients can still see that Allsky is stopped. Installing or upgrading Allsky still stops the server; it starts again when Allsky does.

## The Available API's { data-toc-label="The Available API's" }
::: modules.allsky
    options:
      heading_level: 3
      show_root_heading: true

::: modules.gpio
    options:
      heading_level: 3
