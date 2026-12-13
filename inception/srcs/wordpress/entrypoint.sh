#!/bin/sh

export MARIADB_USER=$(cat /run/secrets/SC_WORDPRESS_DB_USER)
export MARIADB_PASSWD=$(cat /run/secrets/SC_WORDPRESS_DB_PASSWORD)
export WP_ADMIN_PASSWORD=$(cat /run/secrets/SC_WORDPRESS_AUTH_PASSWORD)

WORDPRESS_PATH=/srv/www/wordpress
WORDPRESS_URL="${WORDPRESS_URL:-https://nclavel.42.fr}"
WORDPRESS_TITLE="${WORDPRESS_TITLE:-Inception}"
WORDPRESS_ADMIN_USER="${WORDPRESS_ADMIN_USER:-nclavel}"
WORDPRESS_ADMIN_EMAIL="${WORDPRESS_ADMIN_EMAIL:-nclavel@student.42.fr}"

# -- GENERATE A RANDOM SALT FOR THE wp-config.php --
rand_salt() {
	head -c 48 /dev/urandom | base64 | tr -d '\n'
}

chown -R wordpress:wordpress "$WORDPRESS_PATH"
chmod -R u+rw "$WORDPRESS_PATH"

# -- CREATE wp-config.php ONLY ONCE (keeps the salts stable across restarts) --
if [ ! -f "$WORDPRESS_PATH/wp-config.php" ]; then
cat > "$WORDPRESS_PATH/wp-config.php" << EOF
<?php
/**
 * The base configuration for WordPress
 *
 * The wp-config.php creation script uses this file during the installation.
 * You don't have to use the website, you can copy this file to "wp-config.php"
 * and fill in the values.
 *
 * This file contains the following configurations:
 *
 * * Database settings
 * * Secret keys
 * * Database table prefix
 * * ABSPATH
 *
 * @link https://developer.wordpress.org/advanced-administration/wordpress/wp-config/
 *
 * @package WordPress
 */

// ** Database settings - You can get this info from your web host ** //
/** The name of the database for WordPress */
define('DB_NAME', 'wordpress');

/** Database username */
define('DB_USER', '$MARIADB_USER');

/** Database password */
define('DB_PASSWORD', '$MARIADB_PASSWD');

/** Database hostname */
define('DB_HOST', 'mariadb'); /* DOCKER RESOLVE 'mariadb' TO THE IP OF THE CONTAINER */

/** Database charset to use in creating database tables. */
define('DB_CHARSET', 'utf8mb4');

/** The database collate type. Don't change this if in doubt. */
define('DB_COLLATE', '');

/**#@+
 * Authentication unique keys and salts.
 *
 * Change these to different unique phrases! You can generate these using
 * the {@link https://api.wordpress.org/secret-key/1.1/salt/ WordPress.org secret-key service}.
 *
 * You can change these at any point in time to invalidate all existing cookies.
 * This will force all users to have to log in again.
 *
 * @since 2.6.0
 */
define('AUTH_KEY', '$(rand_salt)');
define('SECURE_AUTH_KEY', '$(rand_salt)');
define('LOGGED_IN_KEY', '$(rand_salt)');
define('NONCE_KEY', '$(rand_salt)');
define('AUTH_SALT', '$(rand_salt)');
define('SECURE_AUTH_SALT', '$(rand_salt)');
define('LOGGED_IN_SALT', '$(rand_salt)');
define('NONCE_SALT', '$(rand_salt)');

/**#@-*/
\$table_prefix = 'wp_';
/**
 * For developers: WordPress debugging mode.
 *
 * Change this to true to enable the display of notices during development.
 * It is strongly recommended that plugin and theme developers use WP_DEBUG
 * in their development environments.
 *
 * For information on other constants that can be used for debugging,
 * visit the documentation.
 *
 * @link https://developer.wordpress.org/advanced-administration/debug/debug-wordpress/
 */
define('WP_DEBUG', false);

/* Add any custom values between this line and the "stop editing" line. */

/* That's all, stop editing! Happy publishing. */
define('WP_CACHE', true);
define('WP_CACHE_KEY_SALT', 'nclavel.42.fr');

define('WP_REDIS_HOST', 'redis');
define('WP_REDIS_PORT', 6379);
define('WP_REDIS_DATABASE', 0);
define( 'WP_REDIS_TIMEOUT', 1 );
define( 'WP_REDIS_READ_TIMEOUT', 1 );

/** Absolute path to the WordPress directory. */
if (!defined('ABSPATH')) {
	define('ABSPATH', __DIR__ . '/');
}

/** Sets up WordPress vars and included files. */
require_once(ABSPATH . 'wp-settings.php');
EOF
fi

chown wordpress:wordpress "$WORDPRESS_PATH/wp-config.php"

# -- WAIT FOR MARIADB TO ACCEPT CONNECTIONS --
printf "[?] Waiting for the database ...\n"
TO=0
until mariadb -h mariadb -u "$MARIADB_USER" -p"$MARIADB_PASSWD" -e "SELECT 1" >/dev/null 2>&1; do
	if [ "$TO" -ge 30 ]; then
		printf "\x1b[33m[!] FATAL ERROR : DATABASE TIMEOUT\x1b[0m\n"
		exit 1
	fi
	TO=$((TO + 1))
	sleep 1
done

# -- INSTALL AND CONFIGURE WORDPRESS AUTOMATICALLY --
if ! wp core is-installed --path="$WORDPRESS_PATH" --allow-root >/dev/null 2>&1; then
	printf "[?] Installing WordPress automatically ...\n"
	wp core install \
		--path="$WORDPRESS_PATH" \
		--url="$WORDPRESS_URL" \
		--title="$WORDPRESS_TITLE" \
		--admin_user="$WORDPRESS_ADMIN_USER" \
		--admin_password="$WP_ADMIN_PASSWORD" \
		--admin_email="$WORDPRESS_ADMIN_EMAIL" \
		--skip-email \
		--allow-root
	if [ $? -ne 0 ]; then
		printf "\x1b[31m[!] FATAL ERROR : WORDPRESS INSTALLATION FAILED\x1b[0m\n"
		exit 1
	fi
	printf "\x1b[32m[+] WordPress installed (admin: $WORDPRESS_ADMIN_USER)\x1b[0m\n"
else
	printf "\x1b[32m[+] WordPress is already installed\x1b[0m\n"
fi

# -- INSTALL AND ENABLE THE REDIS OBJECT CACHE --
if ! wp plugin is-installed redis-cache --path="$WORDPRESS_PATH" --allow-root >/dev/null 2>&1; then
	printf "[?] Installing the Redis Object Cache plugin ...\n"
	wp plugin install /tmp/redis-plugin.zip --activate \
		--path="$WORDPRESS_PATH" --allow-root
fi
wp plugin activate redis-cache --path="$WORDPRESS_PATH" --allow-root >/dev/null 2>&1

if [ ! -f "$WORDPRESS_PATH/wp-content/object-cache.php" ]; then
	cp "$WORDPRESS_PATH/wp-content/plugins/redis-cache/includes/object-cache.php" \
		"$WORDPRESS_PATH/wp-content/object-cache.php"
fi

# -- APPLY A SENSIBLE PERMALINK STRUCTURE --
wp rewrite structure '/%postname%/' --hard --path="$WORDPRESS_PATH" --allow-root >/dev/null 2>&1

# -- GIVE THE WORDPRESS FILES BACK TO THE PHP-FPM USER --
chown -R wordpress:wordpress "$WORDPRESS_PATH"

php-fpm83 -F
