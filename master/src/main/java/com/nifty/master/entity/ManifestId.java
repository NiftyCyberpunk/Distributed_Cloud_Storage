package com.nifty.master.entity;

import java.io.Serializable;
import java.util.Objects;

import jakarta.persistence.Column;
import jakarta.persistence.Embeddable;

@Embeddable
public class ManifestId implements Serializable {

    @Column(name = "file_id", nullable = false)
    private Long fileId;

    @Column(name = "chunk_idx", nullable = false)
    private Integer chunkIdx;

    public Integer getChunkIdx() {
        return chunkIdx;
    }

    public ManifestId() {}

    public ManifestId(Long fileId, Integer chunkIdx){
        this.fileId = fileId;
        this.chunkIdx = chunkIdx;
    }

    public Long getFileId() {
        return fileId;
    }

    public void setChunkIdx(Integer chunkIdx) {
        this.chunkIdx = chunkIdx;
    }

    public void setFileId(Long fileId) {
        this.fileId = fileId;
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) return true;
        if (!(obj instanceof ManifestId other)) return false;

        return Objects.equals(fileId, other.fileId)
                && Objects.equals(chunkIdx, other.chunkIdx);
    }

    @Override
    public int hashCode() {
        return Objects.hash(fileId, chunkIdx);
    }
}
