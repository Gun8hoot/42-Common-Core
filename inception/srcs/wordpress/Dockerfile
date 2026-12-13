# https://wordpress.org/plugins/redis-cache/
FROM alpine:3.22
RUN apk update && \
	apk add	lighttpd \
		unzip\
		php83 \
		php83-fpm \
		php83-mysqli \
		php83-pdo \
		php83-pdo_mysql \
		php83-gd \
		php83-xml \
		php83-curl \
		php83-json \
		php83-opcache \
		php83-zlib \
		php83-phar \
		php83-mbstring \
		php83-iconv \
		php83-session \
		php83-tokenizer \
		mariadb-client

# -- INCREASE THE MEMORY LIMIT FOR WP-CLI AND WORDPRESS --
RUN echo "memory_limit = 512M" > /etc/php83/conf.d/99-wordpress.ini

# -- INSTALL WP-CLI (automates the WordPress installation) --
RUN ln -sf /usr/bin/php83 /usr/local/bin/php && \
	wget -q https://raw.githubusercontent.com/wp-cli/builds/gh-pages/phar/wp-cli.phar -O /usr/local/bin/wp && \
	chmod +x /usr/local/bin/wp && \
	wp --info --allow-root >/dev/null

WORKDIR /tmp

COPY ./entrypoint.sh /tmp/entrypoint.sh
COPY ./www.conf /etc/php83/php-fpm.d/www.conf
COPY ./redis-plugin.zip /tmp/redis-plugin.zip

RUN addgroup -g 1000 wordpress && \
	adduser -D -H -u 1000 -G wordpress -s /sbin/nologin wordpress
ENTRYPOINT [ "sh", "/tmp/entrypoint.sh" ]
