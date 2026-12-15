create database chat_db;

\c chat_db 

create table users (
    id serial primary key,
    login varchar(50) unique not null,
    password varchar(100) not null,
    username varchar(100) not null,
    is_banned boolean default false,
    is_online boolean default false
);

create table messages (
    id serial primary key,
    sender_id integer references users(id) on delete cascade,
    receiver_id integer references users(id) on delete cascade,
    text text not null,
    timestamp timestamp default current_timestamp
);

create table groups (
    id serial primary key,
    name varchar(100) unique not null,
    creator_id integer references users(id) on delete set null
);

create table group_members (
    group_id integer references groups(id) on delete cascade,
    user_id integer references users(id) on delete cascade,
    primary key (group_id, user_id)
);

create table group_messages (
    id serial primary key,
    group_id integer references groups(id) on delete cascade,
    sender_id integer references users(id) on delete cascade,
    text text not null,
    timestamp timestamp default current_timestamp
);