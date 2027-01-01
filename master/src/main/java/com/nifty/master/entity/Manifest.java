package com.nifty.master.entity;

import jakarta.persistence.EmbeddedId;
import jakarta.persistence.Entity;
import jakarta.persistence.FetchType;
import jakarta.persistence.JoinColumn;
import jakarta.persistence.ManyToOne;
import jakarta.persistence.MapsId;
import jakarta.persistence.Table;

@Entity
@Table(name = "manifest")
public class Manifest {
    
    @EmbeddedId
    private ManifestId id;

    @ManyToOne(fetch = FetchType.LAZY, optional = false)
    @MapsId("fileId")
    @JoinColumn(name = "file_id", nullable = false)
    private FileMetadata fileMetadata;

    @ManyToOne(fetch = FetchType.LAZY, optional = false)
    @JoinColumn(name = "chunk_id", nullable = false)
    private ChunkMetadata chunkMetadata;

    public Manifest(){

    }

    public Manifest(FileMetadata fileMetadata, ChunkMetadata chunkMetadata, Integer chunkIdx){
        this.id = new ManifestId(fileMetadata.getId(), chunkIdx);
        this.fileMetadata = fileMetadata;
        this.chunkMetadata = chunkMetadata;
    }
}

