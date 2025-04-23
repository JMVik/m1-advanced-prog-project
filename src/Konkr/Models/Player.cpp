#include "Konkr/Models/Player.hpp"

Player::Player(int id, const std::string &name, const Color &color)
    : m_id(id), m_name(name), m_color(color)
{
}

int Player::get_id() const {
    return m_id;
}

const std::string &Player::get_name() const {
    return m_name;
}

const Color &Player::get_color() const {
    return m_color;
}

int Player::get_money() const {
    return m_money;
}

int Player::get_score() const {
    return m_score;
}

int Player::get_owned_territories() const {
    return m_owned_territories;
}

int Player::get_owned_buildings() const {
    return m_owned_buildings;
}

void Player::set_name(const std::string &name) {
    m_name = name;
}

void Player::set_color(const Color &color) {
    m_color = color;
}

void Player::set_money(int money) {
    m_money = money;
}

void Player::add_money(int amount) {
    m_money += amount;
}

void Player::remove_money(int amount) {
    m_money -= amount;
}

void Player::set_score(int score) {
    m_score = score;
}

void Player::add_score(int points) {
    m_score += points;
}

void Player::increase_owned_territories() {
    m_owned_territories++;
}

void Player::decrease_owned_territories() {
    m_owned_territories = std::max(0, m_owned_territories - 1);
}

void Player::increase_owned_buildings() {
    m_owned_buildings++;
}

void Player::decrease_owned_buildings() {
    m_owned_buildings = std::max(0, m_owned_buildings - 1);
}

