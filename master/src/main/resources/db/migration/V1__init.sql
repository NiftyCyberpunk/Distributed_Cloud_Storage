create table files (
    file_id bigint auto_increment primary key,
    file_name varchar(255) not null,
    file_size bigint not null,
    status enum('UPLOADING', 'COMPLETED') not null default "UPLOADING",

    created_at timestamp not null default current_timestamp
);

create table chunks (
    chunk_id bigint auto_increment primary key,
    chunk_hash varchar(64) not null unique,
    chunk_size int not null,
    ref_count bigint not null default 0,

    created_at timestamp not null default current_timestamp
);

create table manifest (
    chunk_idx int not null,
    file_id bigint not null,
    chunk_id bigint not null,

    primary key (file_id, chunk_idx),

    constraint fk_file_manifest foreign key(file_id) references files(file_id) on delete cascade,
    constraint fk_chunk_manifest foreign key(chunk_id) references chunks(chunk_id) 
);