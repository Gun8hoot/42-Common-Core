<div align=center>
	<h1>USER DOCUMENTATION</h1>
</div>

## About the project

This project provides a WordPress website and several supporting services running in Docker containers.

The stack includes:

- **WordPress** — website content management system
- **Nginx** — web server and HTTPS entry point
- **MariaDB** — database used by WordPress
- **Adminer** — web-based database administration tool
- **FTP/FTPS** — file transfer service for managing website files
- **Redis** — caching service for WordPress
- **Kuma** — service monitoring dashboard
- **Kuma MariaDB** — database used by Kuma

The main website is accessed through nginx. Other services are available only through their configured ports or nginx routes.

## Starting the project

Open a terminal in the project directory and use the Make targets:

| Action | Command | Notes |
|---|---|---|
| Start the stack | `make up` | Runs `init.sh` and `check_env.sh`, then starts all services |
| Build and start | `docker compose -f srcs/docker-compose.yml up -d --build` | Equivalent when calling Compose directly |
| Check status | `docker compose -f srcs/docker-compose.yml ps` | All services should show `Up` |

The `-d` option starts the services in the background.

## Stopping the project

| Action | Command | Notes |
|---|---|---|
| Stop containers, keep them | `docker compose -f srcs/docker-compose.yml stop` | Restart later with `docker compose start` |
| Stop and remove containers | `make down` | Also prunes the Compose network; persistent host data is kept |
| Stop and remove volumes | `docker compose down -v` | **Dangerous** — may permanently delete databases and stored data |
| Full reset | `make reset` | Removes containers, images, volumes **and** `~/data` |

Only use `make reset` or `docker compose down -v` when the data is no longer needed or has been backed up.

## Accessing the website

Open the website in a browser:

```text
https://nclavel.42.fr
```

## Accessing the WordPress administration panel

The WordPress administration panel is available at:

```text
https://nclavel.42.fr/wp-admin/
```

If WordPress asks for a login page, use the administrator account created during the WordPress setup.

The administration panel allows administrators to:

- Create and edit pages and posts
- Upload media
- Manage themes and plugins
- Create and manage users
- Change website settings
- View and moderate comments

If `/wp-admin/` does not load, try:

```text
https://nclavel.42.fr/wp-login.php
```

## Accessing Adminer

Adminer is a web interface for managing the WordPress MariaDB database.

The URL depends on the nginx routing configuration. The expected address is commonly:

```text
https://nclavel.42.fr/adminer/
```

If that route is not configured, Adminer may not be directly accessible through the browser. An administrator can verify the nginx configuration or inspect the running services:

```bash
docker compose ps
docker compose logs nginx
```

When signing in to Adminer, use:

| Field | Value |
|---|---|
| System | MySQL or MariaDB |
| Server | `mariadb` |
| Username | Value of `MARIADB_USERNAME` |
| Password | Value of `MARIADB_PASSWORD` |
| Database | The WordPress database configured by the database image |

The database server name is `mariadb` because Adminer connects to MariaDB through the Docker network. Do not use `localhost` from inside the Adminer container.

## Accessing Kuma

Kuma is available on port `3001`:

```text
http://nclavel.42.fr:3001
```

Kuma is used to monitor the availability of project services.

The Kuma database is stored separately from the WordPress database. Its credentials are configured using:

- `KUMA_USERNAME`
- `KUMA_PASSWORD`
- `KUMA_ROOT_PASSWORD`

## FTP access

The FTP service listens on port `21` and uses passive ports `40000` through `40100`.

Use the following connection details:

| Setting | Value |
|---|---|
| Host | Server IP address or hostname |
| Port | `21` |
| Protocol | FTP or FTPS, depending on client configuration |
| Username | `wordpress` |
| Password | Value of `FTP_USER_PASSWORD` |
| Passive ports | `40000-40100` |

The FTP service works in **passive mode only**, which is required behind Docker NAT. Graphical clients (FileZilla, `lftp`) use passive mode by default. With the command-line `ftp` client, enable it before listing:

```text
ftp> passive
ftp> ls
```

or launch the client directly in passive mode:

```bash
ftp -p 127.0.0.1
```

If you see `550 Permission denied` followed by `Illegal PORT command` or `bind: Address already in use`, the client is trying active mode: type `passive` (or reconnect with `ftp -p`).

When TLS is enabled, configure the FTP client to use explicit or implicit FTPS according to the `vsftpd` configuration.

Uploaded files are stored on the host in:

```text
$HOME/data/ftp
```

Use FTP carefully. Changing or deleting WordPress files can make the website unavailable.

## Locating credentials

Credentials are configured in the `.env` file located in the project root:

```text
.env
```

The file contains values similar to:

```dotenv
MARIADB_USERNAME=wordpress
MARIADB_PASSWORD=change-this-password
MARIADB_ROOT_PASSWORD=change-this-root-password
FTP_PASSWORD=change-this-ftp-password
KUMA_USERNAME=kuma
KUMA_PASSWORD=change-this-kuma-password
KUMA_ROOT_PASSWORD=change-this-kuma-root-password
```

The `.env` file should only be readable by authorized administrators. It must not be uploaded to a public repository or shared publicly.

Restrict access to the file on Linux:

```bash
chmod 600 .env
```

TLS private keys are stored in:

```text
.cert/nginx.key
.cert/vsftpd.key
```

These files are also sensitive and must not be shared publicly.

The WordPress administrator account is created automatically the first time the WordPress service starts (via WP-CLI), so no manual web configuration is required.

| Setting | Value |
|---|---|
| Administrator username | `nclavel` |
| Administrator password | Value of `WORDPRESS_AUTH_PASSWORD` in `.env` |
| Administrator email | `nclavel@student.42.fr` |
| Site URL | `https://nclavel.42.fr` |

The Redis Object Cache plugin is also installed and enabled automatically. If the administrator password is lost, change `WORDPRESS_AUTH_PASSWORD` in `.env`, remove the WordPress data volume, and restart the stack so the account is recreated.

## Checking that the services are running

Display the status of all services:

```bash
docker compose ps
```

The mandatory services should be running:

- `nginx`
- `wordpress`
- `mariadb`

If the optional services are enabled, these should also be running:

- `ftp`
- `adminer`
- `redis`
- `kuma`
- `kuma-mariadb`

View logs for a specific service:

```bash
docker compose logs -f nginx
docker compose logs -f wordpress
docker compose logs -f mariadb
docker compose logs -f kuma
```

Or check everything at once:

| Command | Purpose |
|---|---|
| `docker compose ps` | Status of all services |
| `docker compose logs --tail=100` | Last 100 log lines of the stack |
| `docker compose logs -f` | Follow all logs live |
| `docker compose logs --tail=100 SERVICE` | Last logs of one service |

A basic service check can be performed as follows:

| Step | Check |
|---|---|
| 1 | Open `https://nclavel.42.fr` and confirm that the website loads |
| 2 | Open `https://nclavel.42.fr/wp-admin/` and confirm the WordPress login page appears |
| 3 | Open the Adminer route and confirm the login page loads |
| 4 | Open `http://nclavel.42.fr:3001` and confirm Kuma is available |
| 5 | Run `docker compose ps` and confirm the containers remain running |
| 6 | Check the logs for repeated errors or container restarts |

A container with a status such as `Restarting` or `Exited` requires investigation:

```bash
docker compose logs --tail=100 SERVICE_NAME
```

Replace `SERVICE_NAME` with the affected service, for example:

```bash
docker compose logs --tail=100 wordpress
```

## Managing persistent data

Project data is stored on the host and remains available when containers are stopped or recreated.

Important locations include:

```text
$HOME/data/wordpress   WordPress files and uploads
$HOME/data/mariadb     WordPress database
$HOME/data/kuma_db      Kuma database
$HOME/data/ftp          FTP files
$HOME/data/logs         Service logs
```

Do not delete these directories unless the corresponding data is no longer needed or a backup has been created.

Before making major changes, stop the project and create a backup:

```bash
docker compose stop

tar -czf project-backup.tar.gz \
  "$HOME/data/wordpress" \
  "$HOME/data/mariadb" \
  "$HOME/data/kuma_db" \
  "$HOME/data/ftp"
```

Restore procedures should be performed by an administrator and should preserve the original directory ownership and permissions.
