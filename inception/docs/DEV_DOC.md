<div align=center>
	<h1>DEV DOCUMENTATION</h1>
</div>

## Infrastructure overview

This project runs a WordPress-based web infrastructure using Docker Compose. The services are connected through the `MainNet` bridge network and are built from their respective directories:

- **nginx** — HTTPS reverse proxy and web server
- **mariadb** — WordPress database
- **wordpress** — WordPress application
- **ftp** — Optional FTPS server for file transfers
- **adminer** — Optional database administration interface
- **redis** — Optional Redis service for caching
- **kuma** — Optional monitoring dashboard
- **kuma-mariadb** — MariaDB database used by Kuma

The mandatory services are:

- `nginx`
- `mariadb`
- `wordpress`

The remaining services are optional bonus services, but they are defined in the Compose file and start when the full stack is launched.

## Prerequisites

Install the following software before starting the project:

- Docker Engine
- Docker Compose plugin
- GNU Make
- Git

Verify the installations:

```bash
docker --version
docker compose version
make --version
git --version
```

The project should be run on a Linux environment or another system that supports Docker bind mounts and the required network and port configuration.

The following host ports must be available:

| Port | Service | Purpose |
|---:|---|---|
| `443` | nginx | HTTPS |
| `21` | ftp | FTP control connection |
| `40000-40100` | ftp | Passive FTP connections |

If a port is already in use, stop the conflicting service or update the port mapping in the Compose file.

## Environment configuration

Create a `.env` file in the project root. Docker Compose reads the variables in this file when creating the containers and bind-mounted volumes.

Example:

```dotenv
MARIADB_USERNAME=wordpress
MARIADB_PASSWORD=change-this-password
MARIADB_ROOT_PASSWORD=change-this-root-password

FTP_PASSWORD=change-this-ftp-password

KUMA_USERNAME=kuma
KUMA_PASSWORD=change-this-kuma-password
KUMA_ROOT_PASSWORD=change-this-kuma-root-password
```

Use strong, unique passwords. Do not commit `.env` to version control.

Add the following entries to `.gitignore` if they are not already present:

```gitignore
.env
.cert/
```

The Compose configuration uses these variables as follows:

- `MARIADB_USERNAME` and `MARIADB_PASSWORD` configure the WordPress database user.
- `MARIADB_ROOT_PASSWORD` configures the MariaDB root account.
- `FTP_PASSWORD` configures the FTP account password.
- `KUMA_USERNAME`, `KUMA_PASSWORD`, and `KUMA_ROOT_PASSWORD` configure the Kuma database.

## TLS certificates

The HTTPS and FTPS services use certificates stored in `.cert/`.

Create the directory:

```bash
mkdir -p .cert
```

The following files are required:

```text
.cert/nginx.crt
.cert/nginx.key
.cert/vsftpd.crt
.cert/vsftpd.key
```

For local development, self-signed certificates can be generated with OpenSSL:

```bash
openssl req -x509 -nodes -days 365 \
  -newkey rsa:2048 \
  -keyout .cert/nginx.key \
  -out .cert/nginx.crt \
  -subj "/CN=localhost"

cp .cert/nginx.crt .cert/vsftpd.crt
cp .cert/nginx.key .cert/vsftpd.key
```

For production, replace these files with certificates issued for the actual domain. Ensure that the private key files are readable by Docker but are not committed to the repository.

## Host data directories

The Compose file uses bind-mounted host directories under `$HOME/data`. Create them before starting the stack:

```bash
mkdir -p \
  "$HOME/data/mariadb" \
  "$HOME/data/wordpress" \
  "$HOME/data/logs" \
  "$HOME/data/kuma_db" \
  "$HOME/data/ftp"
```

The directories must be writable by the Docker daemon and by the processes running inside the relevant containers.

The Compose file also references the following project directories:

```bash
mkdir -p adminer/frontend nginx/static
```

## Building and starting the project

Review the available Makefile targets:

```bash
make help
```

A typical workflow:

| Action | Command |
|---|---|
| First-time setup / start | `make up` |
| Stop the stack | `make down` |
| Rebuild then restart | `make re` |
| Full reset (removes `~/data`) | `make reset` |
| Build all images | `docker compose -f srcs/docker-compose.yml build` |
| Start without rebuilding | `docker compose -f srcs/docker-compose.yml up -d` |
| Build and start in one command | `docker compose -f srcs/docker-compose.yml up -d --build` |
| Check container status | `docker compose -f srcs/docker-compose.yml ps` |
| Follow all logs | `docker compose -f srcs/docker-compose.yml logs -f` |

The main endpoints are:

- WordPress: `https://nclavel.42.fr`
- Kuma: `https://kuma.nclavel.42.fr`
- Adminer: `https://adminer.42.fr`
- FTP/FTPS: `nclavel.42.fr:21`

The exact Adminer URL depends on the nginx configuration.

## Automatic WordPress provisioning

The WordPress image installs WP-CLI, and `srcs/wordpress/entrypoint.sh` provisions the site on startup so no manual configuration is needed:

- Generates `wp-config.php` once, with random salts, on first boot.
- Waits for MariaDB to accept connections.
- Runs `wp core install` (URL, title, admin account) when WordPress is not installed yet.
- Installs and activates the bundled Redis Object Cache plugin and its object-cache drop-in.
- Applies the `/%postname%/` permalink structure.
- Restores `nobody` ownership before starting PHP-FPM.

The admin credentials come from the `SC_WORDPRESS_AUTH_PASSWORD` secret (`WORDPRESS_AUTH_PASSWORD` in `.env`). The site URL, title, admin username and email default to `https://nclavel.42.fr`, `Inception`, `nclavel` and `nclavel@student.42.fr`, and can be overridden with the `WORDPRESS_URL`, `WORDPRESS_TITLE`, `WORDPRESS_ADMIN_USER` and `WORDPRESS_ADMIN_EMAIL` environment variables.

Provisioning is idempotent: on later starts the entrypoint detects that WordPress is already installed and only ensures the configuration, plugin and permissions are present.

## Container management

| Action | Command |
|---|---|
| List running containers | `docker compose -f srcs/docker-compose.yml ps` |
| Start existing containers | `docker compose -f srcs/docker-compose.yml start` |
| Stop containers without deleting them | `docker compose -f srcs/docker-compose.yml stop` |
| Restart the entire stack | `docker compose -f srcs/docker-compose.yml restart` |
| Restart one service | `docker compose -f srcs/docker-compose.yml restart wordpress` |
| Stop and remove containers + network | `make down` |
| Same, plus anonymous volumes | `docker compose -f srcs/docker-compose.yml down -v` |
| Open a shell in a container | `docker compose -f srcs/docker-compose.yml exec nginx sh` |
| View resource usage | `docker stats` |

If Bash is available in the image, replace `sh` with `bash`:

```bash
docker compose -f srcs/docker-compose.yml exec wordpress bash
```

Use `down -v` carefully: named volumes removed by this command may contain database or application data.

## Rebuilding images

Rebuild all images after changing a Dockerfile:

```bash
docker compose build --no-cache
```

Rebuild and recreate the affected containers:

```bash
docker compose up -d --build
```

Rebuild only one service:

```bash
docker compose build wordpress
docker compose up -d wordpress
```

Remove unused Docker resources:

```bash
docker system prune
```

This command removes unused containers, networks, images, and build cache. Do not use the `--volumes` option unless you intentionally want to delete unused volumes.

## Volumes and data persistence

The project stores persistent data on the host rather than inside disposable container filesystems.

| Compose volume | Host path | Container path | Contents |
|---|---|---|---|
| `db` | `$HOME/data/mariadb` | `/var/lib/mysql` | WordPress MariaDB data |
| `wordpress_data` | `$HOME/data/wordpress` | `/srv/www/wordpress` | WordPress files and uploads |
| `adminer_page` | `$PWD/adminer/frontend` | `/var/www/adminer/` | Adminer frontend files |
| `static_pages` | `$PWD/nginx/static` | `/srv/www/wordpress/static` | Static website files |
| `logs` | `$HOME/data/logs` | `/var/log/nginx` or `/var/logs/mariadb` | Nginx and MariaDB logs |
| `kuma_data` | `$HOME/data/kuma_db` | `/var/lib/mysql` | Kuma MariaDB data |
| `postgres_gitea` | `$HOME/data/postgres_gitea` | Not currently mounted | Reserved for future Gitea/PostgreSQL use |

The FTP service mounts the same `wordpress_data` volume as WordPress at `/srv/ftp`, so uploaded files land directly in the WordPress tree:

```text
wordpress_data:/srv/ftp
```

For FTP to write into the volume, the FTP login user (`wordpress`) and the PHP-FPM user (`wordpress`) share the same **UID/GID `1000:1000`** in both images. Each entrypoint also fixes ownership/permissions of the mount before starting its service.

The `static_pages` volume is mounted read-only in nginx:

```yaml
o: bind, ro
```

Update static files on the host under `nginx/static/`; nginx can then serve them without allowing the container to modify the source directory.

Because the database, WordPress files, FTP files, Kuma database, and logs are stored in host directories, they persist when containers are stopped, recreated, or rebuilt.

## Inspecting volumes

List Docker volumes:

```bash
docker volume ls
```

Inspect a specific volume:

```bash
docker volume inspect db
docker volume inspect wordpress_data
docker volume inspect kuma_data
```

Because these volumes use bind mounts, the authoritative data is located in the host directories shown in the table above.

To back up the project data, stop the services first and archive the host directories:

```bash
docker compose stop

tar -czf wordpress-backup.tar.gz \
  "$HOME/data/wordpress" \
  "$HOME/data/mariadb" \
  "$HOME/data/kuma_db" \
  "$HOME/data/ftp"
```

Logs can be backed up separately:

```bash
tar -czf logs-backup.tar.gz "$HOME/data/logs"
```

## Troubleshooting

Check service status:

```bash
docker compose ps
```

Inspect recent logs:

```bash
docker compose logs --tail=100 nginx
docker compose logs --tail=100 wordpress
docker compose logs --tail=100 mariadb
```

Validate the Compose configuration:

```bash
docker compose config
```

Check whether required ports are already in use:

```bash
ss -tulpn | grep -E ':(21|80|443|3001)\b'
```

If a container repeatedly exits, inspect its logs and verify:

- The required `.env` variables exist.
- TLS certificate and key files exist under `.cert/`.
- The host data directories exist.
- The host data directories have suitable permissions.
- The required ports are available.
- The database credentials match the credentials expected by the WordPress and database images.

To recreate a single service while preserving persistent data:

```bash
docker compose up -d --force-recreate wordpress
```

Do not delete the database directories when troubleshooting unless the database can be safely reinitialized or has been backed up.
