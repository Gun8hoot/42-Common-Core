This project has been created as part of the 42 curriculum by __nclavel__.

<div align=center>
	<h1>Inception</h1>

[User documentation](./docs/USER_DOC.md)
[Developer documentation](./docs/DEV_DOC.md)

</div>

<div align=center>
	<h2>Description</h2>
</div>

Inception is a Docker-based web infrastructure hosting a WordPress site behind an nginx HTTPS entry point, with a MariaDB database and several bonus services (FTP, Adminer, Redis, Uptime Kuma).

### Virtual Machines vs. Docker

| | Virtual Machines | Docker Containers |
|---|---|---|
| **Isolation** | Strong — each VM runs its own full OS kernel | Process-level — containers share the host kernel |
| **Size** | Gigabytes (full OS per instance) | Megabytes (only the app and its dependencies) |
| **Startup time** | Minutes | Seconds |
| **Resource usage** | High memory, storage and CPU overhead | Lightweight, near-native performance |
| **Portability** | Limited by hypervisor and guest OS | Highly portable via images |
| **Best for** | Running a different OS, maximum isolation | Reproducible, isolated app environments |

This project uses **Docker**: the application and its dependencies run in an isolated, reproducible environment without the overhead of a full virtual machine. VMs remain preferable when a completely different OS or stronger isolation is required.

### Secrets vs. Environment Variables

| | Environment Variables | Docker Secrets |
|---|---|---|
| **Storage** | Passed in plain text (Compose file, `.env`, `docker inspect`) | Stored in files, kept outside the image and source code |
| **Exposure** | Visible to anyone who can inspect the container | Only mounted into containers that explicitly request them |
| **Use case** | Non-sensitive configuration (ports, usernames, flags) | Passwords, API keys, certificates |
| **Version control risk** | High — often accidentally committed | Low — `.gitignore`d, never baked into images |

This project uses **environment variables for non-sensitive configuration** and **secrets for confidential information** such as database credentials and TLS keys.

### Docker Network vs. Host Network

| | Docker (bridge) Network | Host Network |
|---|---|---|
| **Isolation** | Containers get private networking, separate from the host | Container shares the host's network stack directly |
| **Service discovery** | Built-in DNS — services reachable by name (`mariadb`, `nginx`) | Only via `localhost` / host IPs |
| **Port management** | Ports stay private unless explicitly published | All container ports occupy host ports — conflict-prone |
| **Performance** | Slight NAT overhead | Marginally faster (no NAT) |
| **Portability** | High — works the same on any Docker host | Low — depends on the host's network layout |

This project uses a **Docker network** (`MainNet`, `DBNetwork`): services communicate by name while staying isolated from the host. Only the ports needed by users (80, 443, 21, 3001, ...) are exposed.

### Docker Volumes vs. Bind Mounts

| | Docker Volumes | Bind Mounts |
|---|---|---|
| **Managed by** | Docker (`docker volume` commands) | The host filesystem |
| **Location** | `/var/lib/docker/volumes/` (opaque path) | Any user-chosen host directory |
| **Portability** | High — independent of host layout | Low — tied to a specific host path |
| **Permissions** | Handled by Docker, few surprises | Host UID/GID must match container expectations |
| **Backups** | Require `docker run`/`tar` helpers | Direct `tar` of a known directory |
| **Best for** | Persistent app data (databases, uploads) | Live-editable source, configs, static files |

This project uses **volumes for persistent data** (databases, WordPress files) that must survive container removal, and **bind mounts for development files** that need to be editable directly on the host.

<div align=center>
	<h2>Instructions</h2>
</div>

| Action | Command |
|---|---|
| Start every microservice | `make up` |
| Stop every microservice | `make down` |
| Rebuild every microservice | `make re` |
| Reset microservices and data | `make reset` |

<div align=center>
	<h2>Resources</h2>
</div>

| Topic | Link |
|---|---|
| Docker Compose file reference | [docs.docker.com/reference/compose-file](https://docs.docker.com/reference/compose-file/) |
| Dockerfile reference | [docs.docker.com/reference/dockerfile](https://docs.docker.com/reference/dockerfile/) |
| Alpine package manager | [pkgs.alpinelinux.org/packages](https://pkgs.alpinelinux.org/packages) |
| VSFTPD configuration guide | [dev.to — Ultimate guide to vsftpd](https://dev.to/sahillearninglinux/ultimate-guide-to-vsftpd-configuration-files-commands-and-secure-sftp-migration-170m) |
| Redis cache for WordPress | [cloudways.com — Install Redis cache WordPress](https://www.cloudways.com/blog/install-redis-cache-wordpress/) |
