<?php
if (basename(__FILE__) === basename($_SERVER['SCRIPT_FILENAME'])) {
    include_once('functions.php');
    redirect("/index.php");
}

function DisplayLoginPage()
{
    global $csrf_token; // YUK
    header('Cache-Control: no-store, no-cache, must-revalidate, max-age=0');
    header('Pragma: no-cache');
    header('Expires: 0');

    $rememberedUsername = (string)($_COOKIE['allsky_remember_username'] ?? '');
    $rememberedUsername = substr($rememberedUsername, 0, 128);
    $rememberLoginChecked = isset($_COOKIE['allsky_remember']);

    $alert = "";
    if (isset($_SESSION["flash"]) && $_SESSION["flash"] !== "") {
        $message = $_SESSION["flash"];
        $_SESSION["flash"] = "";
        $alert = '<div class="alert alert-danger" role="alert">' . htmlspecialchars($message) . '</div>';
    } else {
        $throttle = new LoginThrottle();
        $retryAfter = 0;
        if (!$throttle->check($retryAfter, $rememberedUsername)) {
            $mins = max(1, ceil($retryAfter / 60));
            $alert = '<div class="alert alert-danger" role="alert">' . "Too many failed attempts. Try again in about {$mins} minute(s)." . '</div>';
        }
    }

    $version = "";
    $versionFile = ALLSKY_HOME . '/version';
    if (file_exists($versionFile)) {
        $contents = file_get_contents($versionFile);
        $version = strtok($contents, "\n");
        $version = "Version " . htmlspecialchars($version);
    }
?>
    <!DOCTYPE html>
    <html lang="en">
        <head>
            <meta charset="utf-8">
            <title>Allsky Login</title>
            <meta name="viewport" content="width=device-width, initial-scale=1">
            <script>
                (function () {
                    var theme = (localStorage.getItem('theme') || '').toLowerCase();
                    if (theme !== 'dark' && theme !== 'light') {
                        theme = (window.matchMedia && window.matchMedia('(prefers-color-scheme: dark)').matches) ? 'dark' : 'light';
                    }
                    document.documentElement.classList.remove('light', 'dark');
                    document.documentElement.classList.add(theme);
                })();
            </script>
            <link rel="icon" type="image/png" href="/favicon-96x96.png" sizes="96x96" />
            <link rel="icon" type="image/svg+xml" href="/favicon.svg" />
            <link rel="shortcut icon" href="/favicon.ico" />
            <link rel="apple-touch-icon" sizes="180x180" href="/apple-touch-icon.png" />
            <link rel="manifest" href="/site.webmanifest" />
            <?php
                echo addAsset([
                    '/js/bootstrap/dist/css/bootstrap.min.css',
                    '/allsky/font-awesome/css/all.min.css',
                    '/css/allsky.css',
                    '/css/login.css'
                ]);            
            ?>
        </head>
        <body class="light">
            <script>
                document.body.classList.remove('light', 'dark');
                document.body.classList.add(document.documentElement.classList.contains('dark') ? 'dark' : 'light');
            </script>
            <canvas id="bgCanvas"></canvas>
            <canvas id="tailCanvas"></canvas>
            <canvas id="planeCanvas"></canvas>
            <canvas id="fxCanvas"></canvas>
            <div class="login-panel noselect">
                <div class="login-avatar" aria-hidden="true"><img src="/logo-alt.png" alt="Allsky Logo" class="login-logo noselect"></div>
                <div class="panel panel-default">
                    <div class="panel-body text-center">
                        <?= $alert ?>
                        <form method="POST" role="form" style="margin-top:15px;">
                            <input type="hidden" name="csrf_token" value="<?= htmlspecialchars($csrf_token) ?>">
                            <div class="form-group text-left">
                                <label for="inputUsername">User Name</label>
                                <input type="text" class="form-control" name="username" id="username" placeholder="Enter user name" value="<?= htmlspecialchars($rememberedUsername) ?>" autocomplete="username" required>
                            </div>
                            <div class="form-group text-left mt-5">
                                <label for="inputPassword">Password</label>
                                <input type="password" class="form-control" name="password" id="password" placeholder="Password" autocomplete="current-password" required>
                            </div>
                            <div class="checkbox text-left mt-3">
                                <label>
                                    <input type="checkbox" name="remember_login" value="1" <?= $rememberLoginChecked ? "checked" : "" ?>> Remember me
                                </label>
                            </div>
                            <button type="submit" class="btn btn-primary btn-block mt-6">Login</button>
                            <small class="flex-right mt-3"><?= $version ?></small>
                        </form>
                    </div>
                </div>
            </div>
            <?php
                echo addAsset([
                    '/js/jquery/dist/jquery.min.js',
                    '/js/login.js'
                ]);            
            ?>            
        </body>
    </html>
<?php
}
