NAME = inception
COMPOSE = docker compose

$(NAME): up

all: $(NAME)

up:
	# Launching the initialization script
	@bash ./scripts/init.sh
	# Launching the environment variable script
	@bash ./scripts/check_env.sh
	@printf "\e[0;32m[?] Starting Inception services ...\e[0m\n"
	@mkdir -p ~/data/mariadb
	@mkdir -p ~/data/wordpress
	@$(COMPOSE) -f ./srcs/docker-compose.yml up -d
	@printf "\e[0;32m[+] Inception services have been launched ...\e[0m\n"

down:
	@printf "\e[0;33m[?] Stoping Inception services ...\e[0m\n"
	@$(COMPOSE) -f ./srcs/docker-compose.yml down
	@yes | docker network prune 1>/dev/null

ps:
	@printf "\e[0;32m[?] Listing every container up :\e[0m\n"
	@$(COMPOSE) -f ./srcs/docker-compose.yml ps

logs:
	@printf "\e[0;32m[?] Listing every container up :\e[0m\n"
	@$(COMPOSE) -f ./srcs/docker-compose.yml logs

re:
	@$(MAKE) down
	@yes | docker network prune
	@printf "\n\e[0;33m[?] Rebuilding Inception services ...\e[0m\n"
	@$(COMPOSE) -f ./srcs/docker-compose.yml build
	@$(MAKE) up

reset: down
	@sudo rm -rf ~/data
	@rm -rf ./secret

.PHONY: up down re logs ps reset
